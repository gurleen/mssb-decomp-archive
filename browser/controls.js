import { PAD_INPUTS } from './web/shared.js';

const index = Object.fromEntries(PAD_INPUTS.map((name, i) => [name, i]));
const keys = {
  ArrowUp: 'MU', ArrowDown: 'MD', ArrowLeft: 'ML', ArrowRight: 'MR',
  Enter: 'Start', KeyX: 'A', KeyZ: 'B', KeyS: 'X', KeyA: 'Y', KeyD: 'Z',
  KeyQ: 'L', KeyW: 'R',
  KeyT: 'DU', KeyG: 'DD', KeyF: 'DL', KeyH: 'DR',
  KeyI: 'CU', KeyK: 'CD', KeyJ: 'CL', KeyL: 'CR',
};
const buttons = ['A', 'B', 'X', 'Y', 'Z', 'Z', 'LA', 'RA', null, 'Start',
                 null, null, 'DU', 'DD', 'DL', 'DR'];
const opposite = {
  MU: 'MD', MD: 'MU', ML: 'MR', MR: 'ML',
  CU: 'CD', CD: 'CU', CL: 'CR', CR: 'CL',
  DU: 'DD', DD: 'DU', DL: 'DR', DR: 'DL',
};
const deadZone = 0.14;

function standardGamepad() {
  let pads;
  try {
    pads = navigator.getGamepads?.();
  } catch {
    // Browser policy can block the Gamepad API. Keyboard input still works.
    return;
  }
  return pads?.find(g => g?.connected && g.mapping === 'standard');
}

function stick(state, x, y, left, right, up, down) {
  const magnitude = Math.hypot(x, y);
  if (magnitude <= deadZone) return;
  const scale = Math.min(1, (magnitude - deadZone) / (1 - deadZone)) / magnitude;
  const horizontal = index[x < 0 ? left : right];
  const vertical = index[y < 0 ? up : down];
  state[horizontal] = Math.max(state[horizontal], Math.abs(x) * scale);
  state[vertical] = Math.max(state[vertical], Math.abs(y) * scale);
}

// The virtual pad is part of Dolphin's shared memory. Update it immediately
// on key changes as well as once per frame for analog controllers.
export function connectInput(canvas, pad) {
  const pressed = new Set();
  const state = new Float32Array(PAD_INPUTS.length);
  const listeners = new AbortController();
  const options = { signal: listeners.signal };

  function clear() {
    pressed.clear();
    pad.fill(0);
  }

  function update() {
    if (listeners.signal.aborted) return;
    if (document.hidden || !document.hasFocus()) return clear();
    // Keep held inputs visible to the emulator while polling the next state.
    state.fill(0);
    const slow = pressed.has('ShiftLeft') || pressed.has('ShiftRight');
    for (const code of pressed) {
      const name = keys[code];
      if (!name) continue;
      // Set iteration order lets the last direction win until it is released.
      if (opposite[name]) state[index[opposite[name]]] = 0;
      state[index[name]] = slow && name.startsWith('M') ? 0.5 : 1;
    }
    state[index.LA] = state[index.L];
    state[index.RA] = state[index.R];

    const gp = standardGamepad();
    if (gp) {
      for (let i = 0; i < buttons.length; i++) {
        const name = buttons[i];
        if (name) state[index[name]] = Math.max(state[index[name]], gp.buttons[i]?.value ?? 0);
      }
      if (gp.buttons[6]?.value >= 0.9) state[index.L] = 1;
      if (gp.buttons[7]?.value >= 0.9) state[index.R] = 1;
      stick(state, gp.axes[0] ?? 0, gp.axes[1] ?? 0, 'ML', 'MR', 'MU', 'MD');
      stick(state, gp.axes[2] ?? 0, gp.axes[3] ?? 0, 'CL', 'CR', 'CU', 'CD');
    }
    for (let i = 0; i < state.length; i++) {
      if (pad[i] !== state[i]) {
        pad.set(state);
        break;
      }
    }
  }
  window.addEventListener('keydown', event => {
    if (event.metaKey || event.ctrlKey || event.altKey) return;
    if (!Object.hasOwn(keys, event.code) && event.code !== 'ShiftLeft' && event.code !== 'ShiftRight') return;
    if (event.code === 'Enter' && event.target.closest?.('button, a')) return;
    event.preventDefault();
    if (event.repeat) return;
    pressed.add(event.code);
    update();
  }, options);
  window.addEventListener('keyup', event => {
    if (pressed.delete(event.code)) update();
  }, options);
  window.addEventListener('blur', clear, options);
  document.addEventListener('visibilitychange', update, options);
  window.addEventListener('gamepadconnected', update, options);
  window.addEventListener('gamepaddisconnected', update, options);
  update.dispose = () => {
    if (listeners.signal.aborted) return;
    listeners.abort();
    clear();
  };
  canvas.focus({ preventScroll: true });
  update();
  return update;
}
