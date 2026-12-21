// Run with node --test tests/browser/player.mjs. No disc, runtime or browser required.
import assert from 'node:assert/strict';
import { getEventListeners } from 'node:events';
import { readFile } from 'node:fs/promises';
import test from 'node:test';
import { setImmediate as nextTurn } from 'node:timers/promises';

const source = await readFile(new URL('../../browser/player.js', import.meta.url), 'utf8');
const moduleURL = text => 'data:text/javascript;base64,' + Buffer.from(text).toString('base64');
// Byte offsets in gamecube-webgpu 833644c0581bdfa31dde738074c3b977d511468f, web/shared.js.
const shared = { PAD: 0, PAD_INPUTS: Array(22), HOST_ALIVE: 164, FRAMES_DONE: 196,
                 GPU_CAPS: 200, SW_ACK: 208, ABORT_WAIT: 212 };
let instance = 0;

async function setup(size = 1459978240) {
  const window = new EventTarget();
  const document = new EventTarget();
  document.hidden = false;
  document.visibilityState = 'visible';
  document.hasFocus = () => true;
  const elements = {};
  function element(id) {
    return elements[id] ??= Object.assign(new EventTarget(), {
      hidden: ['notice', 'stop', 'reload'].includes(id),
      textContent: '', dataset: {}, classList: { toggle() {} }, focus() {}, setAttribute() {},
      querySelector: () => element(id + '-label'),
    });
  }
  document.getElementById = element;
  element('card').textContent = 'Local memory card';
  const messages = [];
  const calls = [];
  const frames = new Map();
  const timers = new Map();
  let handle = 0;
  let worker;
  let loseDevice;
  const device = {
    lost: new Promise(resolve => { loseDevice = resolve; }),
    destroy() { calls.push('device destroyed'); },
  };
  const runtime = {
    ...shared,
    initGPU: async () => ({ device, dualSrc: true }),
    GpuRenderer: class {
      stats = { frames: 0 };
      frame() { this.stats.frames++; calls.push('draw'); }
      destroy() { calls.push('renderer destroyed'); }
    },
    unlockAudio() {}, setMuted() {},
    attachAudio() { calls.push('audio attached'); },
    detachAudio() { calls.push('audio detached'); },
    connectInput() {
      const update = () => calls.push('input');
      update.dispose = () => calls.push('input disposed');
      return update;
    },
  };
  const environment = {
    window, document, crossOriginIsolated: true,
    location: { hash: '#fixture', reload() { calls.push('reload'); } },
    sessionStorage: { getItem() { return null; }, setItem() {} },
    navigator: { gpu: {}, locks: { request: async (name, options, fn) => fn({ name }) } },
    fetch: async () => ({ ok: true, blob: async () => ({ size }) }),
    AbortSignal: { timeout: () => new AbortController().signal },
    Worker: class {
      constructor() { worker = this; }
      postMessage(message) { messages.push(message); }
      terminate() { calls.push('worker terminated'); }
    },
    requestAnimationFrame(cb) { frames.set(++handle, cb); return handle; },
    cancelAnimationFrame(id) { frames.delete(id); },
    setTimeout(cb) { timers.set(++handle, cb); return handle; },
    clearTimeout(id) { timers.delete(id); },
  };

  // Capture the fixture in module scope. Use a fresh module graph per test so
  // the player cannot retain a previous worker or DOM event handler.
  const key = '__playerFixture' + ++instance;
  const dependency = names => moduleURL('export const { ' + names + ' } = globalThis.' + key + '.runtime;');
  const code = source
    .replace('./web/gpu.js', dependency('initGPU, GpuRenderer'))
    .replace('./audio/audio.js', dependency('unlockAudio, attachAudio, detachAudio, setMuted'))
    .replace('./controls.js', dependency('connectInput'))
    .replace('./web/shared.js', dependency(Object.keys(shared).join(',')));
  globalThis[key] = { environment, runtime };
  try {
    const globals = 'const { ' + Object.keys(environment).join(',') + ' } = globalThis.' + key + '.environment;';
    await import(moduleURL(globals + '\n' + code + '\n//# sourceURL=mocked-player.js'));
  } finally {
    delete globalThis[key];
  }

  const done = element('play').onclick(new Event('click'));
  await nextTurn();
  const count = name => calls.filter(call => call === name).length;
  const send = data => worker.onmessage({ data });
  const buffer = new SharedArrayBuffer(1024);
  const base = 128;
  function frame(time, host = time) {
    Atomics.store(new Int32Array(buffer), (base + shared.HOST_ALIVE) / 4, host);
    assert.equal(frames.size, 1);
    const [[id, draw]] = frames;
    frames.delete(id);
    draw(time);
  }
  function hide(hidden) {
    document.hidden = hidden;
    document.visibilityState = hidden ? 'hidden' : 'visible';
    document.dispatchEvent(new Event('visibilitychange'));
  }
  function expireTimer() {
    assert.equal(timers.size, 1);
    const [[id, callback]] = timers;
    timers.delete(id);
    callback();
  }
  function play() {
    assert.ok(worker);
    send({ t: 'memory', buffer, shared: base, audio: 0 });
    send({ t: 'notify', kind: 'ready' });
    assert.equal(messages.filter(m => m.t === 'file').length, 1);
    frame(1000);
    assert.equal(element('status').textContent, 'Playing');
    assert.equal(count('draw'), 1);
    assert.equal(count('input'), 1);
    assert.equal(count('audio attached'), 1);
    assert.equal(frames.size, 1);
    assert.equal(getEventListeners(window, 'beforeunload').length, 1);
    assert.equal(getEventListeners(document, 'visibilitychange').length, 1);
  }
  function finishFlush() {
    const pending = messages.filter(m => m.t === 'stop-and-flush');
    assert.equal(pending.length, 1);
    assert.equal(count('worker terminated'), 0);
    assert.equal(count('input disposed'), 1);
    assert.equal(frames.size, 0);
    assert.equal(Atomics.load(new Int32Array(buffer), (base + shared.ABORT_WAIT) / 4), 1);
    send({ t: 'fsdata', id: pending[0].id, data: null });
  }
  function cleaned() {
    for (const call of ['input disposed', 'audio detached', 'renderer destroyed', 'device destroyed', 'worker terminated']) {
      assert.equal(count(call), 1, call);
    }
    assert.equal(frames.size, 0, 'animation frame still pending');
    assert.equal(timers.size, 0, 'timeout still pending');
    assert.equal(getEventListeners(window, 'beforeunload').length, 0);
    assert.equal(getEventListeners(document, 'visibilitychange').length, 0);
  }
  function stopped(reason) {
    assert.equal(element('status').textContent, 'Stopped');
    assert.equal(element('notice').hidden, false);
    assert.match(element('notice').textContent, reason);
    assert.equal(element('reload').hidden, false);
    assert.equal(count('reload'), 0, 'failure must remain visible');
  }
  return { element, play, send, done, loseDevice, finishFlush, cleaned, stopped, count, worker,
           frame, hide, expireTimer };
}

test('an incomplete local disc is rejected before creating a worker', async () => {
  const p = await setup(1459978239);
  await p.done;
  p.stopped(/incomplete local disc/i);
  assert.equal(p.worker, undefined);
  assert.equal(p.count('audio attached'), 0);
  assert.equal(p.count('device destroyed'), 1);
});

test('Stop waits for the worker to flush, cleans up and reloads once', async () => {
  const p = await setup();
  p.play();
  p.element('stop').onclick();
  assert.equal(p.count('reload'), 0);
  p.finishFlush();
  await p.done;
  p.cleaned();
  assert.equal(p.count('reload'), 1);
  assert.equal(p.element('notice').hidden, true);
});

test('a later card-saved message and successful flush cannot clear a card error', async () => {
  const p = await setup();
  p.play();
  p.send({ t: 'card-saved' });
  assert.match(p.element('card').textContent, /memory card saved/i);
  p.send({ t: 'card-error', s: 'quota exceeded' });
  p.send({ t: 'card-saved' });
  assert.match(p.element('card').textContent, /failed/i);
  p.element('stop').onclick();
  p.finishFlush();
  await p.done;
  p.cleaned();
  p.stopped(/quota exceeded/i);
  assert.match(p.element('card').textContent, /failed/i);
});

test('a lost GPU requests a flush before reporting the graphics failure', async () => {
  const p = await setup();
  p.play();
  p.loseDevice({ reason: 'unknown' });
  await nextTurn();
  p.finishFlush();
  await p.done;
  p.cleaned();
  p.stopped(/graphics device|GPU/i);
});

test('a worker fatal error releases the renderer, input and animation frame', async () => {
  const p = await setup();
  p.play();
  p.send({ t: 'fatal', s: 'Worker crashed' });
  await p.done;
  p.cleaned();
  p.stopped(/worker crashed/i);
});

test('time in a hidden tab does not trigger a stall after resuming', async () => {
  const p = await setup();
  p.play();
  p.frame(2000);
  assert.equal(p.element('fps').textContent, '1 FPS');
  p.hide(true);
  assert.equal(p.element('fps').textContent, '');
  p.frame(3000, 2000);
  p.frame(45000, 2000);
  p.hide(false);
  p.frame(90000, 2000);
  assert.equal(p.element('status').textContent, 'Playing');
  p.frame(91000);
  assert.equal(p.element('fps').textContent, '1 FPS');
  p.element('stop').onclick();
  p.finishFlush();
  await p.done;
  p.cleaned();
  assert.equal(p.count('reload'), 1);
});

test('a stalled host closes the card even while video keeps drawing', async () => {
  const p = await setup();
  p.play();
  p.frame(15000, 1000);
  assert.equal(p.element('status').textContent, 'Playing');
  p.frame(32000, 1000);
  p.finishFlush();
  await p.done;
  p.cleaned();
  p.stopped(/stopped responding/i);
});

test('a stalled card flush times out and ignores a late success', async () => {
  const p = await setup();
  p.play();
  p.element('stop').onclick();
  p.expireTimer();
  await p.done;
  p.send({ t: 'fsdata', id: 1, data: null });
  p.cleaned();
  p.stopped(/did not finish saving/i);
});
