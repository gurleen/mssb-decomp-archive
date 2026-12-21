// Run with node --test tests/browser/rollback.mjs. No emulator or disc required.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import test from 'node:test';

const source = await readFile(new URL('../../browser/rollback.js', import.meta.url));
const { RollbackTimeline } = await import('data:text/javascript;base64,' + source.toString('base64'));

function recording(options = {}) {
  const history = [],
    saves = [],
    loads = [],
    calls = [];
  const timeline = new RollbackTimeline({
    save(tick) {
      assert.equal(tick, history.length);
      saves.push(tick);
      return history.slice();
    },
    load(snapshot) {
      loads.push(snapshot.length);
      history.splice(0, history.length, ...snapshot);
    },
    step(tick, p1, p2, replaying) {
      assert.equal(tick, history.length);
      calls.push([tick, replaying]);
      history.push([p1, p2]);
    },
    ...options,
  });
  return { timeline, history, saves, loads, calls };
}

test('corrections replay in port order, including predictions after known inputs', () => {
  const { timeline: t, history, calls, loads } = recording({ localPort: 1, initialRemote: 0xffffffff });
  assert.equal(t.receive(3, 1), 0);
  for (const word of [10, 11, 12, 13, 0x80000000]) assert.equal(t.advance(word), true);
  assert.deepEqual(
    history.map(([p1]) => p1),
    [0xffffffff, 0xffffffff, 0xffffffff, 1, 1]
  );
  assert.deepEqual(calls, [
    [0, false],
    [1, false],
    [2, false],
    [3, false],
    [4, false],
  ]);

  // Even a correct prediction becomes authoritative when its packet arrives.
  assert.equal(t.receive(2, 0xffffffff), 0);
  assert.equal(t.receive(0, 7), 5);
  assert.deepEqual(calls.slice(5), [
    [0, true],
    [1, true],
    [2, true],
    [3, true],
    [4, true],
  ]);
  assert.deepEqual(history, [
    [7, 10],
    [7, 11],
    [0xffffffff, 12],
    [1, 13],
    [1, 0x80000000],
  ]);
  assert.equal(t.confirmed, 1);
  assert.equal(t.receive(1, 9), 4); // Must load the corrected pre-tick state for tick 1.
  assert.equal(t.confirmed, 4);
  assert.equal(t.receive(1, 9), 0);
  assert.equal(t.advance(15), true);
  assert.equal(t.receive(4, 0), 2); // A release replaces a predicted hold.
  assert.deepEqual(history, [
    [7, 10],
    [9, 11],
    [0xffffffff, 12],
    [1, 13],
    [0, 0x80000000],
    [0, 15],
  ]);
  assert.deepEqual(loads, [0, 1, 4]);
  assert.deepEqual([t.tick, t.committed, t.rollbacks, t.replayed], [6, 5, 3, 11]);
});

test('64-bit pads preserve high bits and replay snapshots use their own pre-tick indices', () => {
  const { timeline: t, history, saves, loads } = recording({ initialRemote: 0n });
  const max = 0xffffffffffffffffn;
  const high = 0x8000000000000000n;
  for (const word of [max, high, 0n, 1n]) assert.ok(t.advance(word));
  assert.deepEqual(saves, [0, 1, 2, 3]);
  assert.deepEqual(
    history.map(([, p2]) => p2),
    [0n, 0n, 0n, 0n]
  );
  assert.equal(t.receive(2, max), 2);
  assert.equal(t.receive(2, max), 0);
  assert.equal(t.receive(0, high), 4);
  assert.equal(t.receive(1, high + 1n), 3);
  assert.deepEqual(saves, [0, 1, 2, 3, 3, 1, 3, 3]);
  assert.deepEqual(loads, [2, 0, 1]);
  assert.deepEqual(history, [
    [max, high],
    [high, high + 1n],
    [0n, max],
    [1n, max],
  ]);
  assert.equal(t.receive(3, max), 0);
  assert.equal(t.committed, 4);
});

test('a full prediction window stalls without consuming local input or taking more snapshots', () => {
  const { timeline: t, history, saves } = recording({ windowSize: 2 });
  t.advance(10);
  t.advance(11);
  t.receive(2, 22);
  assert.equal(t.advance(99), false);
  assert.equal(t.receive(1, 21), 1);
  assert.equal(t.advance(98), false); // Still missing tick 0.
  assert.deepEqual([t.tick, t.confirmed, t.stalls], [2, 0, 2]);
  assert.deepEqual(saves, [0, 1]);
  assert.equal(t.receive(0, 20), 2);
  assert.deepEqual([t.tick, t.confirmed, t.committed], [2, 3, 2]);
  assert.equal(t.advance(12), true);
  assert.deepEqual(history, [
    [10, 20],
    [11, 21],
    [12, 22],
  ]);
  assert.deepEqual(saves, [0, 1]);
});

test('ahead-of-time packets commit only after simulation, retransmissions are bounded', () => {
  const { timeline: t, history, saves } = recording({ windowSize: 1 });
  t.receive(1, 0);
  t.receive(0, 100);
  assert.deepEqual([t.confirmed, t.committed], [2, 0]);
  t.advance(1);
  assert.equal(t.committed, 1);
  t.advance(2);
  assert.deepEqual(saves, []);
  assert.equal(t.receive(0, 999), 0); // Older than retained history, ignored.
  assert.equal(t.receive(1, 0), 0);
  assert.throws(() => t.receive(1, 123), /Conflicting/);
  assert.throws(() => t.advance(3), /closed/);
  assert.throws(() => t.receive(2, 42), /closed/);
  assert.deepEqual(history, [
    [1, 100],
    [2, 0],
  ]);
});

test('reject malformed words, invalid options and excessive lookahead without allocating a frame', () => {
  const { timeline: t, calls, saves } = recording({ windowSize: 3 });
  for (const word of [-1, 1.5, 0x100000000, -1n, 1n << 64n, null, true, NaN, Infinity, '1']) {
    assert.throws(() => t.advance(word), RangeError);
    assert.throws(() => t.receive(0, word), RangeError);
    assert.throws(() => recording({ initialRemote: word }), RangeError);
  }
  for (const tick of [-1, 0.5, 4, NaN, Infinity, '2']) assert.throws(() => t.receive(tick, 0), RangeError);
  for (const options of [{ windowSize: 0 }, { windowSize: 0.5 }, { localPort: 2 }, { initialRemote: -1 }]) {
    assert.throws(() => recording(options), RangeError);
  }
  assert.throws(() => recording({ load: undefined }), TypeError);
  assert.deepEqual([t.tick, t.confirmed, calls, saves], [0, 0, [], []]);
  assert.equal(t.receive(3, 1), 0);
  assert.equal(t.advance(0), true);
});

test('a failed restore or asynchronous callback cannot leave a running timeline', () => {
  const { timeline: t } = recording({
    load() {
      throw new Error('restore failed');
    },
  });
  t.advance(10);
  assert.throws(() => t.receive(0, 3), /restore failed/);
  assert.throws(() => t.advance(11), /closed/);
  const { timeline: async } = recording({ save: async () => 0 });
  assert.throws(() => async.advance(1), /synchronous/);
  assert.throws(() => async.receive(0, 2), /closed/);
});

test('two peers converge and publish each effect once with jitter, loss, retries and duplicates', () => {
  const length = 600,
    windowSize = 8;
  let seed = 0x134c4;
  const random = () => (seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0);
  const pads = Array.from({ length }, () => [random(), random()]);
  const simulate = (state, p1, p2) => (Math.imul(state ^ p1, 16777619) + p2) >>> 0;
  const reference = [];
  let correct = 0;
  for (const [p1, p2] of pads) reference.push((correct = simulate(correct, p1, p2)));

  function peer(localPort) {
    let state = 0,
      presented = 0;
    const effects = new Map();
    const published = [];
    const t = new RollbackTimeline({
      windowSize,
      localPort,
      save: () => state,
      load: snapshot => {
        state = snapshot;
      },
      step(tick, p1, p2, replaying) {
        state = simulate(state, p1, p2);
        if (!replaying) presented++;
        assert.ok(tick >= published.length, 'a published effect cannot be revised');
        effects.set(tick, state);
      },
    });
    function flush() {
      while (published.length < t.committed) {
        const tick = published.length;
        published.push(effects.get(tick));
        effects.delete(tick);
      }
      assert.ok(t.tick - t.committed <= windowSize);
      assert.ok(effects.size <= windowSize);
    }
    function check() {
      assert.deepEqual([t.tick, t.committed, presented, state], [length, length, length, correct]);
      assert.deepEqual(published, reference);
      assert.ok(t.rollbacks > 0 && t.replayed > t.rollbacks && t.stalls > 0);
    }
    return { t, flush, check };
  }

  const peers = [peer(0), peer(1)];
  const deliveries = new Map();
  function send(time, target, tick, input) {
    if (!deliveries.has(time)) deliveries.set(time, []);
    deliveries.get(time).push({ target, tick, input });
  }
  for (let now = 0; now < length * 10; now++) {
    for (const { target, tick, input } of deliveries.get(now) ?? []) {
      peers[target].t.receive(tick, input);
      peers[target].flush();
    }
    deliveries.delete(now);
    for (const [port, { t, flush }] of peers.entries()) {
      const tick = t.tick;
      if (tick === length || !t.advance(pads[tick][port])) continue;
      const input = pads[tick][port];
      // One in seven first transmissions is lost. The retry arrives after the window fills.
      if (random() % 7) send(now + 1 + (random() % 6), 1 - port, tick, input);
      send(now + windowSize + 1 + (random() % 5), 1 - port, tick, input);
      flush();
    }
    if (!deliveries.size && peers.every(p => p.t.committed === length)) break;
  }
  assert.equal(deliveries.size, 0);
  for (const p of peers) p.check();
});
