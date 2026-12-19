import { initGPU, GpuRenderer } from './web/gpu.js';
import * as shared from './web/shared.js';
import { unlockAudio, attachAudio, detachAudio, setMuted } from './audio/audio.js';
import { connectInput } from './controls.js';

const byId = id => document.getElementById(id);
const canvas = byId('screen');
const play = byId('play');
const stop = byId('stop');
const status = byId('status');
const panel = byId('player');
const key = location.hash.slice(1);
let muted = sessionStorage.getItem('muted') === 'true';

function sound() {
  setMuted(muted);
  byId('sound').ariaLabel = muted ? 'Enable sound' : 'Mute sound';
  byId('sound').title = byId('sound').ariaLabel;
  byId('sound').classList.toggle('muted', muted);
}
sound();
byId('sound').onclick = event => {
  muted = !muted;
  sessionStorage.setItem('muted', muted);
  sound();
  if (!muted) unlockAudio(event);
  if (play.hidden) canvas.focus({ preventScroll: true });
};

byId('fullscreen').hidden = !document.fullscreenEnabled;
byId('fullscreen').onclick = async () => {
  if (document.fullscreenElement) await document.exitFullscreen();
  else await panel.requestFullscreen();
};
document.addEventListener('fullscreenchange', () => {
  const label = document.fullscreenElement ? 'Exit fullscreen' : 'Fullscreen';
  byId('fullscreen').ariaLabel = byId('fullscreen').title = label;
  if (play.hidden) canvas.focus({ preventScroll: true });
});

for (const name of ['keyboard', 'gamepad']) {
  byId(name).onclick = () => {
    for (const device of ['keyboard', 'gamepad']) {
      byId(device).setAttribute('aria-pressed', device === name);
      byId(device + '-help').hidden = name !== device;
    }
    if (play.hidden) canvas.focus({ preventScroll: true });
  };
}

function alertUser(text) {
  byId('notice').hidden = false;
  byId('notice').textContent = text;
}

async function localDisc() {
  const response = await fetch('/disc', { headers: { 'X-Player-Key': key } });
  if (!response.ok) throw new Error('Open the new link printed by python3 play.py.');
  const file = await response.blob();
  if (file.size !== 1459978240) throw new Error('Incomplete local disc. Restart play.py.');
  return file;
}

function run(gpu, disc) {
  return new Promise((resolve, reject) => {
    const worker = new Worker('./web/host-worker.js', { type: 'module' });
    let memory, renderer, ready = false, stopping = false;
    let timeout = setTimeout(() => fail('No video received. Check that hardware acceleration is enabled.'), 45000);
    function fail(reason) {
      clearTimeout(timeout);
      worker.terminate();
      if (memory) detachAudio(memory.buffer);
      renderer?.destroy();
      reject(new Error(reason));
    }
    worker.onerror = event => fail(event.message || 'The emulator worker stopped.');
    gpu.device.lost.then(() => fail('The graphics device disconnected. Reload the page to play again.'));

    function boot() {
      const { buffer, shared: base, audio } = memory;
      const words = new Int32Array(buffer);
      words[(base + shared.GPU_CAPS) / 4] = gpu.dualSrc ? 1 : 0;
      renderer = new GpuRenderer(gpu, canvas, buffer, base, console.debug);
      const pad = new Float32Array(buffer, base + shared.PAD, shared.PAD_INPUTS.length);
      const updatePad = connectInput(canvas, pad);
      attachAudio(buffer, audio);

      const fps = new Float32Array(buffer, base + shared.FPS, 1);
      let nextStats = 0;
      function frame(time) {
        if (stopping) return;
        try {
          updatePad();
          renderer.frame();
          if (renderer.stats.frames && time >= nextStats) {
            if (!byId('poster').hidden) {
              clearTimeout(timeout);
              byId('poster').hidden = true;
              status.textContent = 'Playing';
              stop.hidden = false;
            }
            if (fps[0] > 0) byId('fps').textContent = Math.round(fps[0]) + ' FPS';
            nextStats = time + 1000;
          }
          requestAnimationFrame(frame);
        } catch (error) {
          fail(error.message);
        }
      }
      requestAnimationFrame(frame);

      for (const text of ['set backend WebGPU', 'set cpu 6', 'set dualcore 1', 'set ir 1', 'set speed 1']) {
        worker.postMessage({ t: 'cmd', text });
      }
      worker.postMessage({ t: 'file', name: 'GYQE01.iso', file: disc });
      stop.onclick = () => {
        stopping = true;
        stop.disabled = true;
        status.textContent = 'Closing memory card…';
        // Release any GPU waits before asking the core to flush the card.
        Atomics.store(words, (base + shared.ABORT_WAIT) / 4, 1);
        Atomics.notify(words, (base + shared.SW_ACK) / 4);
        Atomics.notify(words, (base + shared.FRAMES_DONE) / 4);
        worker.postMessage({ t: 'stop-and-flush', id: 1 });
        timeout = setTimeout(() => fail('Memory card did not finish saving. Reload to restart.'), 12000);
      };
    }

    worker.onmessage = ({ data }) => {
      if (data.t === 'memory') memory = data;
      if (data.t === 'notify' && data.kind === 'ready') ready = true;
      if (data.t === 'fatal' || (data.t === 'log' && data.s.startsWith('ABORT '))) return fail(data.s);
      if (data.t === 'notify' && data.kind === 'error') return fail(data.text);
      if (data.t === 'card-error') alertUser('Memory card unavailable. ' + data.s);
      if (data.t === 'card-saved') byId('card').textContent = 'Memory card saved';
      if (data.t === 'fsdata' && data.id === 1 && stopping) {
        if (data.data) return fail('Memory card could not close. ' + data.data);
        clearTimeout(timeout);
        detachAudio(memory.buffer);
        renderer.destroy();
        worker.terminate();
        resolve();
      }
      if (memory && ready && !renderer) {
        try { boot(); } catch (error) { fail(error.message); }
      }
    };
  });
}

async function start(event) {
  play.disabled = true;
  unlockAudio(event);
  try {
    if (!crossOriginIsolated) throw new Error('Use the local server started by python3 play.py.');
    if (!navigator.gpu) throw new Error('Use Chrome or Edge with WebGPU and hardware acceleration enabled.');
    await navigator.locks.request('mssb-memory-card', { ifAvailable: true }, async lock => {
      if (!lock) throw new Error('Stop the game in the other tab first.');
      status.textContent = 'Opening local disc…';
      play.querySelector('span').textContent = 'Loading…';
      const gpu = await initGPU();
      const disc = await localDisc();
      status.textContent = 'Starting game…';
      play.hidden = true;
      await run(gpu, disc);
      // A fresh page releases the full WebAssembly heap and WebGPU device.
      location.reload();
    });
  } catch (error) {
    alertUser(error.message);
    status.textContent = 'Stopped';
    play.hidden = stop.hidden = true;
    byId('reload').hidden = false;
  }
}
play.onclick = start;
byId('reload').onclick = () => location.reload();
