// Run with node --test tests/browser/controls.mjs. No disc or downloaded runtime is needed.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import test from 'node:test';

// web/shared.js in gamecube-webgpu 833644c0581bdfa31dde738074c3b977d511468f.
const inputs = ['A', 'B', 'X', 'Y', 'Z', 'Start', 'L', 'R', 'DU', 'DD', 'DL', 'DR',
                'MU', 'MD', 'ML', 'MR', 'CU', 'CD', 'CL', 'CR', 'LA', 'RA'];
const moduleURL = text => 'data:text/javascript;base64,' + Buffer.from(text).toString('base64');
const shared = moduleURL('export const PAD_INPUTS = ' + JSON.stringify(inputs));
const source = await readFile(new URL('../../browser/controls.js', import.meta.url), 'utf8');
const { connectInput } = await import(moduleURL(source.replace('./web/shared.js', shared)));

function setup(t) {
  const window = new EventTarget();
  const document = new EventTarget();
  document.hasFocus = () => true;
  const devices = [];
  const navigator = { getGamepads: () => devices };
  for (const [name, value] of Object.entries({ window, document, navigator })) {
    const original = Object.getOwnPropertyDescriptor(globalThis, name);
    Object.defineProperty(globalThis, name, { configurable: true, value });
    t.after(() => {
      if (original) Object.defineProperty(globalThis, name, original);
      else delete globalThis[name];
    });
  }

  const pad = new Float32Array(new SharedArrayBuffer(inputs.length * 4));
  const update = connectInput({ focus() {} }, pad);
  t.after(() => update.dispose());
  function key(type, code, extra) {
    const event = Object.assign(new Event(type, { cancelable: true }), { code }, extra);
    window.dispatchEvent(event);
    return event.defaultPrevented;
  }
  function expect(active) {
    const expected = inputs.map(name => Math.fround(active[name] ?? 0));
    assert.deepEqual([...pad], expected);
  }
  return { window, document, navigator, devices, pad, update, expect,
           down: (code, options) => key('keydown', code, options), up: code => key('keyup', code) };
}

function controller() {
  return { connected: true, mapping: 'standard', axes: [0, 0, 0, 0],
           buttons: Array.from({ length: 16 }, () => ({ value: 0 })) };
}

test('keyboard matches the displayed GameCube controls and releases each button', t => {
  const { down, up, expect } = setup(t);
  const mappings = {
    KeyX: 'A', KeyZ: 'B', KeyS: 'X', KeyA: 'Y', KeyD: 'Z', Enter: 'Start',
    ArrowUp: 'MU', ArrowDown: 'MD', ArrowLeft: 'ML', ArrowRight: 'MR',
    KeyT: 'DU', KeyG: 'DD', KeyF: 'DL', KeyH: 'DR',
    KeyI: 'CU', KeyK: 'CD', KeyJ: 'CL', KeyL: 'CR',
  };
  for (const [code, input] of Object.entries(mappings)) {
    assert.equal(down(code), true);
    expect({ [input]: 1 });
    up(code);
    expect({});
  }
  down('KeyQ');
  down('KeyW');
  expect({ L: 1, LA: 1, R: 1, RA: 1 });
});

test('held directions resume after a turnaround, repeat and Shift changes', t => {
  const { down, up, update, expect } = setup(t);
  down('ArrowLeft');
  down('ArrowRight');
  down('ArrowLeft', { repeat: true });
  down('ShiftRight');
  down('KeyX');
  update();
  expect({ MR: 0.5, A: 1 });
  up('ArrowRight');
  expect({ ML: 0.5, A: 1 });
  up('ShiftRight');
  expect({ ML: 1, A: 1 });
  up('KeyX');
  expect({ ML: 1 });
});

test('browser shortcuts, unbound keys and Enter on a toolbar button pass through', t => {
  const { window, down, expect } = setup(t);
  for (const modifier of ['metaKey', 'ctrlKey', 'altKey']) {
    assert.equal(down('KeyX', { [modifier]: true }), false);
  }
  assert.equal(down('Tab'), false);
  window.closest = () => ({});
  assert.equal(down('Enter'), false);
  expect({});
});

test('polling a controller leaves held buttons visible in shared memory', t => {
  const { navigator, pad, down, update } = setup(t);
  down('KeyX');
  let sampled;
  navigator.getGamepads = () => {
    sampled = pad[inputs.indexOf('A')];
    return [];
  };
  update();
  assert.equal(sampled, 1);
});

test('blur and hidden tabs release inputs and discard stale key repeats', t => {
  const { down, devices, document, window, update, expect } = setup(t);
  const gp = controller();
  gp.buttons[0].value = 1;
  devices.push(gp);
  down('KeyZ');
  expect({ A: 1, B: 1 });
  document.hasFocus = () => false;
  window.dispatchEvent(new Event('blur'));
  expect({});
  update();
  expect({});
  document.hasFocus = () => true;
  down('KeyZ', { repeat: true });
  update();
  expect({ A: 1 });
  down('KeyZ');
  document.hidden = true;
  document.dispatchEvent(new Event('visibilitychange'));
  expect({});
  document.hidden = false;
  document.dispatchEvent(new Event('visibilitychange'));
  expect({ A: 1 });
});

test('standard gamepad maps face buttons, bumpers, Start, D-pad and analog triggers', t => {
  const { devices, update, expect } = setup(t);
  const gp = controller();
  devices.push(gp);
  const mapping = ['A', 'B', 'X', 'Y', 'Z', 'Z', null, null, null, 'Start',
                   null, null, 'DU', 'DD', 'DL', 'DR'];
  mapping.forEach((name, i) => {
    if (!name) return;
    gp.buttons[i].value = 1;
    update();
    expect({ [name]: 1 });
    gp.buttons[i].value = 0;
  });
  gp.buttons[6].value = 0.65;
  gp.buttons[7].value = 0.9;
  update();
  expect({ LA: 0.65, RA: 0.9, R: 1 });
});

test('radial dead zones preserve aim and limit diagonal stick magnitude', t => {
  const { devices, update, expect } = setup(t);
  const gp = controller();
  devices.push(gp);
  gp.axes = [0.08, -0.08, -1, 1];
  update();
  expect({ CL: Math.SQRT1_2, CD: Math.SQRT1_2 });
  gp.axes = [0.6, -0.8, 0.57, 0];
  update();
  expect({ MR: 0.6, MU: 0.8, CR: 0.5 });
});

test('connection and disconnect update player one while preserving held keys', t => {
  const { down, devices, window, update, expect } = setup(t);
  const other = controller();
  other.mapping = '';
  other.buttons[9].value = 1;
  const gp = controller();
  gp.buttons[1].value = 1;
  devices.push(null, other);
  down('KeyX');
  devices.push(gp);
  window.dispatchEvent(new Event('gamepadconnected'));
  expect({ A: 1, B: 1 });
  gp.connected = false;
  window.dispatchEvent(new Event('gamepaddisconnected'));
  expect({ A: 1 });
  devices.length = 0;
  update();
  expect({ A: 1 });
});

test('browser restrictions on gamepads leave keyboard input available', t => {
  const { navigator, down, up, expect } = setup(t);
  navigator.getGamepads = () => { throw new DOMException('Blocked', 'SecurityError'); };
  down('KeyX');
  expect({ A: 1 });
  delete navigator.getGamepads;
  up('KeyX');
  expect({});
});

test('dispose releases the pad and detaches all handlers including stale frames', t => {
  const { down, devices, window, document, update, expect } = setup(t);
  down('KeyX');
  update.dispose();
  expect({});
  const gp = controller();
  gp.buttons[0].value = 1;
  devices.push(gp);
  assert.equal(down('KeyZ'), false);
  window.dispatchEvent(new Event('gamepadconnected'));
  document.dispatchEvent(new Event('visibilitychange'));
  update();
  update.dispose();
  expect({});
});
