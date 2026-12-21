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
let multiplayer,
  disconnect,
  reconnecting = false;
let muted = false;
try {
  muted = sessionStorage.getItem('muted') === 'true';
} catch {
  /* Storage is optional. */
}

function sound() {
  setMuted(muted);
  byId('sound').ariaLabel = muted ? 'Enable sound' : 'Mute sound';
  byId('sound').title = byId('sound').ariaLabel;
  byId('sound').classList.toggle('muted', muted);
}
sound();
byId('sound').onclick = event => {
  muted = !muted;
  try {
    sessionStorage.setItem('muted', muted);
  } catch {
    /* Storage is optional. */
  }
  sound();
  if (!muted) unlockAudio(event);
  if (play.hidden) canvas.focus({ preventScroll: true });
};

byId('fullscreen').hidden = !document.fullscreenEnabled;
byId('fullscreen').onclick = async () => {
  try {
    if (document.fullscreenElement) await document.exitFullscreen();
    else await panel.requestFullscreen();
  } catch {
    byId('fullscreen').hidden = true;
    if (play.hidden) canvas.focus({ preventScroll: true });
  }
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

if (document.documentElement?.hasAttribute('data-rollback')) {
  play.disabled = true;
  stop.title = 'Disconnect both players';
  status.textContent = 'Pair with a second player';
  byId('card').textContent = 'Temporary memory card';
  byId('card').nextElementSibling.textContent = 'Saves disappear on disconnect. Keep both windows visible.';
  byId('gamepad-help').querySelector('p').textContent = 'Press any button to connect your controller.';
  const [{ pairPlayers }, { session }] = await Promise.all([import('./peer.js'), import('./netplay.js')]);
  const onClose = reason => {
    if (disconnect) return disconnect(reason);
    multiplayer?.close();
    play.disabled = true;
    byId('reload').hidden = false;
    status.textContent = 'Disconnected';
    alertUser(reason);
  };
  pairPlayers({
    onReady(peer) {
      multiplayer = session(peer, onClose);
      peer.onstatechange = state => {
        reconnecting = state === 'reconnecting';
        status.textContent = reconnecting ? 'Reconnecting…' : 'Connection restored';
      };
      play.disabled = false;
      status.textContent = 'Player ' + (peer.port + 1) + ' connected';
    },
    onClose,
  });
}

async function localDisc() {
  const signal = AbortSignal.timeout(120_000);
  const response = await fetch('/disc', { headers: { 'X-Player-Key': key }, signal });
  if (!response.ok) throw new Error('Open the new link printed by python3 play.py.');
  const file = await response.blob();
  if (file.size !== 1459978240) throw new Error('Incomplete local disc. Restart play.py.');
  return file;
}

function run(gpu, disc) {
  return new Promise((resolve, reject) => {
    const worker = new Worker('./web/host-worker.js', { type: 'module' });
    let memory, renderer, updatePad, animation, cardError, stopReason;
    let ready = false,
      started = false,
      stopping = false,
      ended = false;
    let timeout;
    const watchVideo = () =>
      setTimeout(() => closeGame('No video received. Check that hardware acceleration is enabled.'), 45_000);
    if (!multiplayer) timeout = watchVideo();
    else disconnect = closeGame;

    function guardClose(event) {
      event.preventDefault();
      event.returnValue = true;
    }

    function finish(reason) {
      if (ended) return;
      ended = true;
      clearTimeout(timeout);
      cancelAnimationFrame(animation);
      window.removeEventListener('beforeunload', guardClose);
      document.removeEventListener('visibilitychange', resetStats);
      stop.onclick = null;
      updatePad?.dispose();
      multiplayer?.close();
      worker.terminate();
      if (memory) detachAudio(memory.buffer);
      renderer?.destroy();
      byId('fps').textContent = '';
      const failure = [stopReason, reason, cardError].filter(Boolean).join(' ');
      if (failure) reject(new Error(failure));
      else resolve();
    }
    worker.onerror = event => finish(event.message || 'The emulator worker stopped.');
    gpu.device.lost.then(() => closeGame('The graphics device disconnected. Reload to play again.'));

    function closeGame(reason) {
      if (stopping || ended) return;
      if (multiplayer) return finish(reason);
      if (!started) return finish(reason);
      stopping = true;
      stopReason = reason;
      clearTimeout(timeout);
      cancelAnimationFrame(animation);
      stop.disabled = true;
      status.textContent = 'Closing memory card…';
      updatePad.dispose();
      updatePad = null;
      // A renderer failure can leave the emulator waiting for a frame.
      // Unblock both video paths so the worker can still flush the card.
      const words = new Int32Array(memory.buffer);
      const index = offset => (memory.shared + offset) / 4;
      Atomics.store(words, index(shared.ABORT_WAIT), 1);
      Atomics.notify(words, index(shared.SW_ACK));
      Atomics.notify(words, index(shared.FRAMES_DONE));
      timeout = setTimeout(() => finish('Memory card did not finish saving. Reload to restart.'), 12_000);
      worker.postMessage({ t: 'stop-and-flush', id: 1 });
    }

    // Count actual game frames presented by the renderer. Browser refresh
    // rates vary, and the host's FPS field can stay zero during gameplay.
    let sampleTime, sampleFrames, lastVideo, lastHost, heartbeat;
    function resetStats() {
      sampleTime = undefined;
      byId('fps').textContent = '';
    }

    function trackVideo(time, host) {
      const frames = renderer.stats.frames;
      if (!frames || document.hidden) return;
      if (!byId('poster').hidden) {
        clearTimeout(timeout);
        byId('poster').hidden = true;
        if (!multiplayer) status.textContent = 'Playing';
        stop.hidden = false;
      }
      if (sampleTime === undefined) {
        sampleFrames = frames;
        sampleTime = lastVideo = lastHost = time;
      }
      if (host !== heartbeat) {
        heartbeat = host;
        lastHost = time;
      }
      if (time - sampleTime >= 1000) {
        if (frames !== sampleFrames) lastVideo = time;
        const fps = (1000 * (frames - sampleFrames)) / (time - sampleTime);
        byId('fps').textContent = Math.round(fps) + ' FPS';
        sampleTime = time;
        sampleFrames = frames;
      }
      if (reconnecting) lastHost = lastVideo = time;
      if (time - Math.min(lastHost, lastVideo) > 30_000) {
        closeGame('Game stopped responding. Reload to try again.');
      }
    }

    function boot() {
      const { buffer, shared: base, audio } = memory;
      const words = new Int32Array(buffer);
      words[(base + shared.GPU_CAPS) / 4] = gpu.dualSrc ? 1 : 0;
      renderer = new GpuRenderer(gpu, canvas, buffer, base, console.debug);
      const pad = multiplayer
        ? new Float32Array(shared.PAD_INPUTS.length)
        : new Float32Array(buffer, base + shared.PAD, shared.PAD_INPUTS.length);
      updatePad = connectInput(canvas, pad);
      attachAudio(buffer, audio);
      if (multiplayer) {
        stop.hidden = false;
        status.textContent = 'Waiting for both players to start…';
        multiplayer.start(memory, ({ tick, rollbacks, verified }) => {
          if (tick === 1 && byId('poster').hidden === false) timeout = watchVideo();
          if (!reconnecting)
            status.textContent =
              'P' + (multiplayer.port + 1) + ' · ' + rollbacks + ' rollbacks · verified ' + verified;
        });
      }

      function frame(time) {
        if (stopping || ended) return;
        try {
          updatePad();
          multiplayer?.update(pad);
          renderer.frame();
          trackVideo(time, Atomics.load(words, (base + shared.HOST_ALIVE) / 4));
          if (!stopping) animation = requestAnimationFrame(frame);
        } catch (error) {
          closeGame(error.message);
        }
      }
      animation = requestAnimationFrame(frame);

      for (const text of [
        'set backend WebGPU',
        'set cpu 6',
        multiplayer ? 'set dualcore 0' : 'set dualcore 1',
        'set ir 1',
        'set speed 1',
      ]) {
        worker.postMessage({ t: 'cmd', text });
      }
      worker.postMessage({ t: 'file', name: 'GYQE01.iso', file: disc });
      started = true;
      window.addEventListener('beforeunload', guardClose);
      document.addEventListener('visibilitychange', resetStats);
      stop.onclick = () => closeGame();
    }

    worker.onmessage = ({ data }) => {
      if (ended) return;
      if (data.t === 'memory') memory = data;
      if (data.t === 'notify' && data.kind === 'ready') ready = true;
      if (data.t === 'fatal' || (data.t === 'log' && data.s.startsWith('ABORT '))) {
        return finish(data.s.split('\n')[0] || 'The emulator worker stopped.');
      }
      if (data.t === 'notify' && data.kind === 'error') return closeGame(data.text);
      if (data.t === 'notify' && data.kind === 'alert' && !cardError) alertUser(data.text);
      if (data.t === 'card-error') {
        // A failed write may have already left the pending set by Stop.
        cardError = 'Memory card unavailable. ' + data.s;
        byId('card').textContent = 'Save failed';
        alertUser(cardError);
      }
      if (data.t === 'card-saved' && !cardError) byId('card').textContent = 'Memory card saved';
      if (data.t === 'fsdata' && data.id === 1 && stopping) {
        return finish(data.data ? 'Memory card could not close. ' + data.data : null);
      }
      if (memory && ready && !renderer) {
        try {
          boot();
        } catch (error) {
          finish(error.message);
        }
      }
    };
  });
}

async function start(event) {
  play.disabled = true;
  unlockAudio(event);
  try {
    if (!crossOriginIsolated || !key) throw new Error('Open the full link printed by python3 play.py.');
    if (!navigator.gpu) throw new Error('Use Chrome or Edge with WebGPU and hardware acceleration enabled.');
    const lockName = multiplayer ? 'mssb-rollback-' + multiplayer.port : 'mssb-memory-card';
    await navigator.locks.request(lockName, { ifAvailable: true }, async lock => {
      if (!lock) throw new Error('Stop the game in the other tab first.');
      status.textContent = 'Opening local disc…';
      play.querySelector('span').textContent = 'Loading…';
      const gpu = await initGPU();
      try {
        const disc = await localDisc();
        status.textContent = 'Starting game…';
        play.hidden = true;
        await run(gpu, disc);
      } finally {
        gpu.device.destroy();
      }
      // A fresh page releases the full WebAssembly heap.
      location.reload();
    });
  } catch (error) {
    multiplayer?.close();
    alertUser(
      error.name === 'TimeoutError' ? 'Local disc timed out. Restart play.py and reload.' : error.message
    );
    panel.dataset.state = 'error';
    status.textContent = 'Stopped';
    play.hidden = stop.hidden = true;
    byId('reload').hidden = false;
  }
}
play.onclick = start;
byId('reload').onclick = () => location.reload();
