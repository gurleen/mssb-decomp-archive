// A dedicated worker can wait on the CPU thread without blocking WebGPU,
// controller sampling, disc I/O or the main thread's WebRTC event handlers.
import { RollbackTimeline } from './rollback.js';

export const WINDOW = 8;
const READY = 1,
  SAVE = 2,
  LOAD = 3,
  ADVANCE = 4,
  REPLAY = 5;
const PERIOD = 60;

function connectCore(buffer, shared) {
  const words = new Int32Array(buffer);
  const at = offset => (shared + offset) / 4;
  const cmd = at(296);
  const pads = new DataView(buffer, shared + 304, 16);

  function wait(op) {
    const deadline = performance.now() + 30_000;
    while (Atomics.load(words, cmd) === op) {
      if (performance.now() >= deadline || Atomics.load(words, at(212))) {
        throw new Error('The emulator stopped at a rollback checkpoint.');
      }
      Atomics.wait(words, cmd, op, 500);
    }
    if (Atomics.load(words, cmd) !== READY)
      throw new Error('Could not save or restore a rollback checkpoint.');
  }
  function command(op, expected) {
    Atomics.store(words, cmd, op);
    Atomics.notify(words, cmd);
    wait(op);
    if (words[at(324)] >>> 0 !== expected)
      throw new Error('The emulator lost its place in the input timeline.');
  }
  wait(0);
  const first = words[at(324)] >>> 0;
  return {
    save(tick) {
      words[at(300)] = tick % WINDOW;
      command(SAVE, first + tick);
      return tick;
    },
    load(tick) {
      words[at(300)] = tick % WINDOW;
      command(LOAD, first + tick);
    },
    step(tick, p1, p2, replaying) {
      pads.setBigUint64(0, p1, true);
      pads.setBigUint64(8, p2, true);
      command(replaying ? REPLAY : ADVANCE, first + tick + 1);
    },
    // Check the PowerPC instruction address and the full 24 MiB of game RAM
    // while the CPU is parked. Host timestamps inside Dolphin saves are excluded.
    checksum() {
      const start = words[at(272)] / 4;
      const end = start + 0x1800000 / 4;
      let hash = words[words[at(268)] / 4];
      for (let i = start; i < end; i++) hash = Math.imul(hash ^ words[i], 16777619);
      return hash >>> 0;
    },
    confirm(tick) {
      Atomics.store(words, at(328), first + tick);
    },
    released() {
      return Math.max(0, Atomics.load(words, at(332)) - first);
    },
    bytes() {
      return words[at(320)];
    },
  };
}

export function run(core, port, local, send, stats, schedule, delay = 0) {
  // Sample ahead so a normal LAN packet can arrive before we need a snapshot.
  // Both peers know the initial neutral fields. The prediction window stays fixed.
  const inputs = Array(delay).fill(0n);
  const hashes = new Map();
  const remote = new Map();
  const timeline = new RollbackTimeline({
    localPort: port,
    initialRemote: 0n,
    windowSize: WINDOW,
    maxFuture: WINDOW + 2 * delay,
    save: core.save,
    load: core.load,
    step(tick, p1, p2, replaying) {
      core.step(tick, p1, p2, replaying);
      // Replay overwrites speculative samples. Only committed digests go on the wire.
      if ((tick + 1) % PERIOD === 0) hashes.set(tick + 1, core.checksum());
    },
  });
  for (let tick = 0; tick < delay; tick++) timeline.receive(tick, 0n);
  let started = false,
    sent = 0,
    verified = 0,
    nextRemote = delay,
    stalled = false;

  function verify() {
    if (timeline.committed >= sent + PERIOD) {
      sent += PERIOD;
      send({ type: 'check', tick: sent, hash: hashes.get(sent) });
    }
    if (sent > verified && remote.has(verified + PERIOD)) {
      verified += PERIOD;
      if (remote.get(verified) !== hashes.get(verified)) {
        throw new Error('Players went out of sync at field ' + verified + '. Reload to reconnect.');
      }
      remote.delete(verified);
      hashes.delete(verified);
    }
    if (sent - verified > PERIOD * 2) throw new Error('Missing peer state check.');
    core.confirm?.(timeline.committed);
  }

  function advance() {
    const tick = timeline.tick;
    if (tick - timeline.confirmed >= WINDOW) {
      stalled = true;
      return;
    }
    const word = Atomics.load(local, 0);
    inputs.push(word);
    send({ type: 'input', tick: tick + delay, pad: word.toString(16) });
    timeline.advance(inputs.shift());
    verify();
    if (tick % 15 === 0)
      stats({
        tick: timeline.tick,
        verified,
        rollbacks: timeline.rollbacks,
        replayed: timeline.replayed,
        bytes: core.bytes(),
        committed: timeline.committed,
        released: core.released?.(),
      });
    schedule(advance);
  }

  send({ type: 'ready' });
  return packet => {
    if (!started && packet?.type === 'ready') {
      started = true;
      schedule(advance);
      return;
    }
    if (!started) throw new Error('Missing peer startup message.');
    const { type, tick, pad, hash } = packet;
    if (
      type === 'check' &&
      tick === verified + PERIOD &&
      !remote.has(tick) &&
      Number.isInteger(hash) &&
      hash >= 0 &&
      hash <= 0xffffffff
    ) {
      remote.set(tick, hash);
    } else if (
      type === 'input' &&
      tick === nextRemote &&
      typeof pad === 'string' &&
      /^[a-f0-9]{1,16}$/.test(pad)
    ) {
      timeline.receive(tick, BigInt('0x' + pad));
      nextRemote++;
      if (stalled) {
        stalled = false;
        schedule(advance);
      }
    } else {
      throw new Error('Invalid multiplayer packet. Reload to reconnect.');
    }
    verify();
  };
}

if (typeof self !== 'undefined') {
  let receive,
    failed = false;
  const guarded = fn => {
    if (failed) return;
    try {
      fn();
    } catch (error) {
      failed = true;
      self.postMessage({ error: error.message });
    }
  };
  // Yield between fields so incoming data is processed without the browser's
  // minimum delay for nested timers. At most one simulation job is pending.
  const jobs = new MessageChannel();
  const schedule = fn => {
    jobs.port1.onmessage = () => guarded(fn);
    jobs.port2.postMessage(null);
  };
  self.onmessage = ({ data }) =>
    guarded(() => {
      if (receive) return receive(data);
      const { buffer, shared, local, port } = data;
      receive = run(
        connectCore(buffer, shared),
        port,
        local,
        packet => self.postMessage({ packet }),
        stats => self.postMessage({ stats }),
        schedule,
        1
      );
    });
}
