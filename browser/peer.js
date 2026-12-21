// A non-trickle ICE code contains one data-only session description. Manual
// LAN games always gather host candidates without contacting any server.
const protocol = 'mssb-rollback-v2';
const maxCode = 32768;
const maxMessage = 16384;
const encoder = new TextEncoder();

function readCode(value, type) {
  const prefix = `${protocol}.${type}.`;
  if (value.length > maxCode || !value.startsWith(prefix)) throw new Error('Invalid code');
  const sdp = atob(value.slice(prefix.length));
  const media = sdp.split(/\r?\n/).filter(line => line.startsWith('m='));
  if (media.length !== 1 || !/^m=application \d+ UDP\/DTLS\/SCTP webrtc-datachannel$/.test(media[0])) {
    throw new Error('Expected one data channel');
  }
  return { type, sdp };
}

async function describe(pc, restart, signal) {
  if (restart) await pc.setLocalDescription(await pc.createOffer({ iceRestart: true }));
  else await pc.setLocalDescription();
  // On an ICE restart Chromium can still report the previous gathering
  // cycle as complete until the new offer starts producing candidates.
  if (pc.iceGatheringState !== 'complete' || !pc.localDescription.sdp.includes('a=candidate:')) {
    await new Promise(resolve => {
      const timer = setTimeout(done, 12000);
      function check() {
        if (pc.iceGatheringState === 'complete') done();
      }
      function done() {
        clearTimeout(timer);
        pc.removeEventListener('icegatheringstatechange', check);
        signal.removeEventListener('abort', done);
        resolve();
      }
      pc.addEventListener('icegatheringstatechange', check);
      signal.addEventListener('abort', done, { once: true });
    });
  }
  signal.throwIfAborted();
  const { type, sdp } = pc.localDescription;
  const code = `${protocol}.${type}.${btoa(sdp)}`;
  if (!sdp.includes('a=candidate:') || code.length > maxCode) throw new Error('No usable candidates');
  return code;
}

function checkSize(text) {
  if (typeof text !== 'string' || text.length > maxMessage || encoder.encode(text).length > maxMessage) {
    throw new Error('Invalid message size or type');
  }
}

function checkObject(message) {
  if (!message || typeof message !== 'object' || Array.isArray(message))
    throw new Error('Expected an object');
}

export function pairPlayers({ onReady, onClose }) {
  const online = document.documentElement.hasAttribute('data-matchmaking');
  const panel = document.createElement('section');
  panel.id = 'lan-pair';
  panel.innerHTML = `
    <h2>${online ? 'Multiplayer' : 'LAN multiplayer'}</h2>
    <p id="lan-warning">${
      online
        ? 'The service and other player can see your IP.'
        : 'Use a trusted LAN. Codes can reveal your IP.'
    } Keep your launcher link private.</p>
    <div id="lan-roles">
      <div id="match-options" ${online ? '' : 'hidden'}>
        <button id="match-public">Find a public match</button>
        <button id="match-create">Create private room</button>
        <div class="lan-row">
          <input id="match-room" placeholder="Room code" aria-label="Room code" maxlength="10"
                 spellcheck="false" autocomplete="off">
          <button id="match-join">Join room</button>
        </div>
        <strong>Manual LAN</strong>
      </div>
      <div class="lan-row">
        <button id="lan-host">Host · P1</button>
        <button id="lan-join">Join · P2</button>
      </div>
    </div>
    <p role="status" id="lan-status"></p>
    <div id="lan-share" hidden>
      <input id="lan-out" aria-label="Your connection code" readonly>
      <button id="lan-copy">Copy</button>
    </div>
    <div id="lan-enter" hidden>
      <label for="lan-in"></label>
      <input id="lan-in" spellcheck="false" autocomplete="off" maxlength="${maxCode}">
      <button id="lan-apply"></button>
    </div>
    <button id="lan-reset" hidden>Cancel</button>`;
  document.querySelector('aside').prepend(panel);
  const ui = name => panel.querySelector('#lan-' + name);
  const status = ui('status');
  const input = ui('in');
  const output = ui('out');
  const apply = ui('apply');
  if (!window.RTCPeerConnection) {
    ui('roles').hidden = true;
    status.textContent = 'This browser does not support WebRTC.';
    return;
  }

  ui('host').onclick = () => start('host');
  ui('join').onclick = () => start('guest');
  if (online) {
    panel.querySelector('#match-public').onclick = () => start('queue');
    panel.querySelector('#match-create').onclick = () => start('create');
    panel.querySelector('#match-join').onclick = () => {
      const room = panel.querySelector('#match-room').value.trim().toUpperCase();
      if (/^[A-Z2-9]{10}$/.test(room)) start('join', room);
      else status.textContent = 'Enter a 10-character room code.';
    };
  }
  ui('copy').onclick = async () => {
    output.select();
    try {
      await navigator.clipboard.writeText(output.value);
      ui('copy').textContent = 'Copied';
    } catch {
      ui('copy').textContent = 'Use Ctrl+C or ⌘C';
    }
  };

  function share(value, label) {
    output.value = value;
    ui('copy').textContent = 'Copy ' + label;
    ui('share').hidden = false;
  }

  async function start(action, room) {
    const lifetime = new AbortController();
    const { signal } = lifetime;
    let pc, channel, timer, grace, peer;
    let ready = false;
    ui('roles').hidden = true;
    ui('reset').hidden = false;
    ui('reset').onclick = () => close();
    apply.disabled = false;
    status.textContent = '';

    function clearCodes() {
      ui('enter').hidden = ui('share').hidden = true;
      input.value = output.value = '';
      panel.querySelector('#match-room').value = '';
    }

    function close(reason) {
      if (signal.aborted) return;
      lifetime.abort();
      clearTimeout(timer);
      clearTimeout(grace);
      clearCodes();
      ui('reset').hidden = true;
      ui('roles').hidden = ready;
      apply.onclick = ui('reset').onclick = null;
      status.textContent = reason || (ready ? 'Disconnected' : '');
      channel?.close();
      pc?.close();
      if (ready && reason) onClose(reason);
    }

    const leave = () => close();
    const lost = () => close('Connection to the other player was lost.');
    window.addEventListener('pagehide', leave, { signal });
    function attach(data, port) {
      if (
        signal.aborted ||
        channel ||
        data.label !== protocol ||
        !data.ordered ||
        data.maxRetransmits !== null ||
        data.maxPacketLifeTime !== null
      ) {
        data.close();
        close('Incompatible multiplayer connection.');
        return;
      }
      channel = data;
      channel.onclose = channel.onerror = lost;
      peer = {
        port,
        close: leave,
        onmessage: null,
        onstatechange: null,
        send(message) {
          if (signal.aborted) throw new Error('Connection closed');
          try {
            checkObject(message);
            const text = JSON.stringify(message);
            checkSize(text);
            if (channel.bufferedAmount > 4 * maxMessage) throw new Error('Send queue full');
            channel.send(text);
          } catch (error) {
            close('Could not send multiplayer data.');
            throw error;
          }
        },
      };
      channel.onmessage = event => {
        if (signal.aborted) return;
        try {
          checkSize(event.data);
          const message = JSON.parse(event.data);
          checkObject(message);
          peer.onmessage(message);
        } catch {
          close('Invalid multiplayer data from the other player.');
        }
      };
      channel.onopen = () => {
        if (signal.aborted) return;
        ready = true;
        clearTimeout(timer);
        clearCodes();
        ui('reset').hidden = ui('warning').hidden = true;
        status.textContent = `Connected · Player ${port + 1}`;
        try {
          onReady(peer);
        } catch {
          close('The browser could not start multiplayer.');
        }
      };
    }

    function open(port, iceServers) {
      signal.throwIfAborted();
      pc = new RTCPeerConnection({ iceServers });
      pc.onconnectionstatechange = () => {
        if (signal.aborted) return;
        const state = pc.connectionState;
        if (state === 'closed' || (state === 'failed' && !ready)) return lost();
        if (!ready) return;
        if (state === 'connected' && grace) {
          clearTimeout(grace);
          grace = undefined;
          status.textContent = `Connected · Player ${port + 1}`;
          peer.onstatechange?.('connected');
        } else if ((state === 'disconnected' || state === 'failed') && !grace) {
          // The ordered channel can survive a brief outage or ICE restart.
          // Keep its sequence numbers and queued inputs until recovery times out.
          grace = setTimeout(lost, 30000);
          status.textContent = 'Reconnecting…';
          peer.onstatechange?.('reconnecting');
        }
      };
      pc.ondatachannel = event => attach(event.channel, port);
      if (port === 0) attach(pc.createDataChannel(protocol), port);
      return {
        get ready() {
          return ready;
        },
        get reconnecting() {
          return Boolean(grace);
        },
        describe: restart => describe(pc, restart, signal),
        accept: code => pc.setRemoteDescription(readCode(code, port ? 'offer' : 'answer')),
      };
    }

    function connecting(timeout) {
      clearCodes();
      status.textContent = 'Connecting…';
      timer = setTimeout(() => close('Connection timed out. Check your network and retry.'), timeout);
    }

    if (action !== 'host' && action !== 'guest') {
      status.textContent = action === 'queue' ? 'Searching for another player…' : 'Opening room…';
      try {
        const { match } = await import('./matchmaking.js');
        await match({
          protocol,
          action,
          room,
          signal,
          fail: close,
          showRoom(code) {
            status.textContent = 'Share this private room code. It expires in two minutes.';
            share(code, 'code');
          },
          open(port, iceServers) {
            connecting(45000);
            return open(port, iceServers);
          },
        });
      } catch {
        // A healthy direct game can continue if the signaling service goes away.
        if (!ready) close('Could not pair. Check your network and matchmaking service.');
      }
      return;
    }

    const host = action === 'host';
    const expected = host ? 'answer' : 'offer';
    panel.querySelector('label').textContent = `Paste the other player’s ${expected}`;
    apply.textContent = host ? 'Connect' : 'Create answer';
    let connection;
    async function createCode(type) {
      status.textContent = 'Gathering local addresses…';
      try {
        const code = await connection.describe(false);
        if (signal.aborted || ready) return;
        share(code, type);
        status.textContent = `Send this ${type} to the other player.`;
        ui('enter').hidden = !host;
      } catch {
        close('No usable local connection. Check your network and retry.');
      }
    }

    apply.onclick = async () => {
      apply.disabled = true;
      try {
        await connection.accept(input.value.trim());
      } catch {
        if (signal.aborted) return;
        status.textContent = `Invalid ${expected}. Paste a complete code from the same build.`;
        apply.disabled = false;
        return;
      }
      if (signal.aborted || ready) return;
      clearCodes();
      if (host) connecting(20000);
      else createCode('answer');
    };

    try {
      connection = open(host ? 0 : 1, []);
      if (host) createCode('offer');
      else {
        ui('enter').hidden = false;
        input.focus();
      }
    } catch {
      close('WebRTC could not start. Check your browser settings.');
    }
  }
}
