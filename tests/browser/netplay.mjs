// Run with node --test tests/browser/netplay.mjs. No browser, disc or emulator required.
import assert from 'node:assert/strict';
import test from 'node:test';
import { packPad, session } from '../../browser/netplay.js';
import { run, WINDOW } from '../../browser/rollback-worker.js';

test('packPad maps Dolphin buttons, signed stick offsets and both triggers into eight bytes', () => {
  const pad = new Float32Array(22);
  assert.equal(packPad(pad), 0n);
  // PAD_INPUTS order: A B X Y Z Start L R Up Down Left Right
  const masks = [256, 512, 1024, 2048, 16, 4096, 64, 32, 8, 4, 1, 2];
  for (const [i, mask] of masks.entries()) {
    pad[i] = 0.49;
    assert.equal(packPad(pad), 0n);
    pad[i] = 0.5;
    assert.equal(packPad(pad), BigInt(mask));
    pad[i] = 0;
  }
  pad[0] = pad[5] = pad[7] = pad[8] = 1;
  pad.set([0.75, 0.25, 1, 0, 0.25, 1, 0.125, 0.375, 0.5, 1], 12);
  // Main (-100, 50), C (25, -75), analog triggers (128, 255).
  assert.equal(packPad(pad), 0xff80b519329c1128n);
});

const ready = { type: 'ready' };
const input = (tick, pad = '0') => ({ type: 'input', tick, pad });
const check = (tick, hash) => ({ type: 'check', tick, hash });

test('an early peer ready survives local boot without sharing emulator memory', t => {
  const original = globalThis.Worker;
  t.after(() => {
    if (original) globalThis.Worker = original;
    else delete globalThis.Worker;
  });
  let worker,
    stopped = false,
    disconnected = false;
  const calls = [],
    sent = [],
    reports = [];
  globalThis.Worker = class {
    constructor() {
      worker = this;
    }
    postMessage(data) {
      calls.push(data);
    }
    terminate() {
      stopped = true;
    }
  };
  const peer = {
    port: 1,
    send: data => sent.push(data),
    close() {
      disconnected = true;
    },
  };
  const game = session(peer, assert.fail);
  peer.onmessage(ready);
  const buffer = new SharedArrayBuffer(512);
  game.start({ buffer, shared: 64 }, data => reports.push(data));
  assert.equal(calls[0].buffer, buffer);
  assert.equal(calls[0].port, 1);
  assert.deepEqual(calls[1], ready);
  worker.onmessage({ data: { packet: ready } });
  worker.onmessage({ data: { stats: { tick: 3 } } });
  assert.deepEqual(reports, [{ tick: 3 }]);
  assert.deepEqual(sent, [ready]);
  game.close();
  assert.ok(stopped && disconnected);
  peer.onmessage(input(1));
  assert.equal(calls.length, 2);
});

function digest(history) {
  let value = 0;
  for (const pads of history) {
    for (const word of pads) {
      value = Math.imul(value, 31) ^ Number(word & 0xffffffffn);
      value = Math.imul(value, 31) ^ Number(word >> 32n);
    }
  }
  return value >>> 0;
}

// Model the core's eight pre-field checkpoint slots, with the complete sequence
// of simulated inputs as state. Each callback runs only when the test advances it.
function player(port = 0, delay = 0) {
  const local = new BigUint64Array(new SharedArrayBuffer(8));
  let confirmed = 0;
  const slots = [],
    history = [],
    replay = [],
    audio = [],
    packets = [],
    stats = [],
    jobs = [];
  const core = {
    save(tick) {
      assert.equal(tick, history.length);
      slots[tick % WINDOW] = history.slice();
      return tick;
    },
    load(tick) {
      const saved = slots[tick % WINDOW];
      assert.equal(saved.length, tick);
      history.splice(0, history.length, ...saved);
    },
    step(tick, p1, p2, replaying) {
      assert.equal(tick, history.length);
      // The mixer sees confirmed inputs at the next field boundary.
      assert.ok(confirmed <= tick);
      while (audio.length < confirmed) audio.push(history[audio.length]);
      if (replaying) replay.push(tick);
      history.push([p1, p2]);
    },
    confirm(tick) {
      assert.ok(tick >= confirmed && tick <= history.length);
      confirmed = tick;
    },
    released: () => audio.length,
    checksum: () => digest(history),
    bytes: () => 4096,
  };
  const receive = run(
    core,
    port,
    local,
    packet => packets.push(JSON.parse(JSON.stringify(packet))),
    report => stats.push(report),
    job => jobs.push(job),
    delay
  );
  function advance(word = 0n) {
    Atomics.store(local, 0, word);
    assert.equal(jobs.length, 1);
    jobs.shift()();
  }
  return { receive, advance, history, replay, audio, packets, stats, jobs };
}

test('a corrected full window releases each confirmed audio field once and in order', () => {
  const p = player();
  p.receive(ready);
  for (let i = 0; i < WINDOW; i++) p.advance(BigInt(i + 1));
  assert.deepEqual(p.audio, []);
  for (let i = 0; i < WINDOW; i++) p.receive(input(i, (i + 1).toString(16)));
  p.advance();
  const expected = Array.from({ length: WINDOW }, (_, i) => [BigInt(i + 1), BigInt(i + 1)]);
  assert.deepEqual(p.audio, expected);
  p.advance();
  assert.deepEqual(p.audio, expected);
});

test('one field of lead allows on-time input and still rewinds three late fields', () => {
  const p = player(0, 1);
  p.receive(ready);
  p.advance(3n);
  assert.deepEqual(p.packets, [ready, input(1, '3')]);
  p.receive(input(1, '4'));
  p.advance(5n);
  assert.deepEqual(p.history, [
    [0n, 0n],
    [3n, 4n],
  ]);
  assert.deepEqual(p.replay, []);
  p.advance(6n);
  p.advance(7n);
  p.advance(8n);
  p.receive(input(2, '9'));
  assert.deepEqual(p.history.slice(-3), [
    [5n, 9n],
    [6n, 9n],
    [7n, 9n],
  ]);
  assert.equal(p.replay.length, 3);
});

test('ready starts one loop, a full window stops it and late inputs resume it exactly once', () => {
  const p = player(1);
  assert.deepEqual(p.packets, [ready]);
  assert.equal(p.jobs.length, 0);
  p.receive(ready);
  assert.equal(WINDOW, 8);
  for (let tick = 0; tick < WINDOW; tick++) p.advance(BigInt(tick + 1));
  p.advance(99n); // A ninth speculative field must wait.
  assert.equal(p.jobs.length, 0);
  assert.equal(p.packets.length, WINDOW + 1);
  p.receive(input(0, '8'));
  p.receive(input(1, '8'));
  assert.deepEqual(
    p.replay,
    Array.from({ length: WINDOW }, (_, i) => i)
  );
  p.advance(9n);
  assert.deepEqual(p.packets.at(-1), input(8, '9'));
  assert.deepEqual(
    p.history,
    Array.from({ length: WINDOW + 1 }, (_, i) => [8n, BigInt(i + 1)])
  );
});

test('two delayed workers converge and exchange only corrected, committed checksums', () => {
  const host = player(0),
    guest = player(1);
  const expected = [],
    checks = [];
  function deliver(from, to) {
    for (const packet of from.packets.splice(0)) {
      if (packet.type === 'check') checks.push(packet);
      to.receive(packet);
    }
  }
  deliver(host, guest);
  deliver(guest, host);
  for (let tick = 0; tick < 180; tick++) {
    const pair = [0x8000000000000001n + BigInt(tick), 0xffffffffffffffffn - BigInt(tick)];
    expected.push(pair);
    host.advance(pair[0]);
    guest.advance(pair[1]);
    if ((tick + 1) % 3) continue;
    // Delay both directions across each checksum boundary. No speculative
    // checksum may escape even though both simulations just crossed it.
    for (const p of [host, guest]) assert.ok(p.packets.every(packet => packet.type === 'input'));
    deliver(host, guest);
    deliver(guest, host);
    deliver(host, guest);
    if ((tick + 1) % 60 === 0) {
      const confirmed = check(tick + 1, digest(expected));
      assert.deepEqual(checks.splice(0), [confirmed, confirmed]);
    }
  }
  for (const p of [host, guest]) {
    assert.deepEqual(p.history, expected);
    p.advance();
    const report = p.stats.at(-1);
    assert.equal(report.verified, 180);
    assert.equal(report.tick, 181);
    assert.equal(report.bytes, 4096);
    assert.ok(report.rollbacks > 0);
    assert.equal(report.replayed, p.replay.length);
  }
});

test('startup, ordered inputs and checks reject malformed, skipped or duplicate packets', () => {
  assert.throws(() => player().receive(input(0)), /startup/);
  const p = player();
  p.receive(ready);
  for (const packet of [
    ready,
    {},
    input(1),
    input(-1),
    input(0, ''),
    input(0, 123),
    input(0, '0x1'),
    input(0, '1'.repeat(17)),
    check(120, 1),
    check(60, -1),
    check(60, 0.1),
    check(60, 0x100000000),
  ]) {
    assert.throws(() => p.receive(packet), /Invalid multiplayer packet/);
  }
  p.receive(input(0));
  assert.throws(() => p.receive(input(0)), /Invalid multiplayer packet/);
  p.receive(check(60, 0xffffffff));
  assert.throws(() => p.receive(check(60, 0xffffffff)), /Invalid multiplayer packet/);
});

test('a different peer checksum fails on commitment of the affected field', () => {
  const p = player();
  p.receive(ready);
  for (let tick = 0; tick < 59; tick++) {
    p.receive(input(tick));
    p.advance();
  }
  p.advance(); // A neutral prediction would match the peer's zero checksum.
  p.receive(check(60, 0));
  assert.throws(() => p.receive(input(59, '1')), /out of sync at field 60/);
});

test('missing peer checks cannot accumulate indefinitely', () => {
  const p = player();
  p.receive(ready);
  for (let tick = 0; tick < 180; tick++) {
    p.receive(input(tick));
    if (tick < 179) p.advance();
    else assert.throws(() => p.advance(), /Missing peer state check/);
  }
});
