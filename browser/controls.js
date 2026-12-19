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

// The virtual pad is part of Dolphin's shared memory. Update it immediately
// on key changes as well as once per frame for analog controllers.
export function connectInput(canvas, pad) {
  const pressed = new Set();
  function update() {
    pad.fill(0);
    if (!document.hasFocus()) return;
    const slow = pressed.has('ShiftLeft') || pressed.has('ShiftRight');
    for (const code of pressed) {
      const name = keys[code];
      if (name) pad[index[name]] = slow && name.startsWith('M') ? 0.5 : 1;
    }
    pad[index.LA] = pad[index.L];
    pad[index.RA] = pad[index.R];

    const gp = Array.from(navigator.getGamepads?.() ?? []).find(g => g?.mapping === 'standard');
    if (!gp) return;
    buttons.forEach((name, i) => {
      if (name) pad[index[name]] = Math.max(pad[index[name]], gp.buttons[i]?.value ?? 0);
    });
    if (pad[index.LA] >= 0.9) pad[index.L] = 1;
    if (pad[index.RA] >= 0.9) pad[index.R] = 1;
    const axis = (i, negative, positive) => {
      const value = gp.axes[i] ?? 0;
      const input = index[value < 0 ? negative : positive];
      pad[input] = Math.max(pad[input], (Math.abs(value) - 0.14) / 0.86);
    };
    axis(0, 'ML', 'MR');
    axis(1, 'MU', 'MD');
    axis(2, 'CL', 'CR');
    axis(3, 'CU', 'CD');
  }
  window.addEventListener('keydown', event => {
    if (event.metaKey || event.ctrlKey || event.altKey) return;
    if (!(event.code in keys) && event.key !== 'Shift') return;
    if (event.code === 'Enter' && event.target.closest('button, a')) return;
    event.preventDefault();
    pressed.add(event.code);
    update();
  });
  window.addEventListener('keyup', event => {
    if (pressed.delete(event.code)) update();
  });
  window.addEventListener('blur', () => {
    pressed.clear();
    pad.fill(0);
  });
  canvas.focus({ preventScroll: true });
  return update;
}
