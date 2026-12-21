// Manual, non-trickle ICE. A code contains one data-only session description.
// The browser gathers local candidates without contacting a STUN or TURN server.
const protocol = 'mssb-rollback-v1';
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
  const panel = document.createElement('section');
  panel.id = 'lan-pair';
  panel.innerHTML = `
    <h2>LAN multiplayer</h2>
    <p id="lan-warning">Use a trusted LAN. Codes can reveal your IP. Keep your launcher link private.</p>
    <div id="lan-roles">
      <button id="lan-host">Host · P1</button>
      <button id="lan-join">Join · P2</button>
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

  ui('host').onclick = () => start(true);
  ui('join').onclick = () => start(false);
  ui('copy').onclick = async () => {
    output.select();
    try {
      await navigator.clipboard.writeText(output.value);
      ui('copy').textContent = 'Copied';
    } catch {
      ui('copy').textContent = 'Use Ctrl+C or ⌘C';
    }
  };

  function start(host) {
    const port = host ? 0 : 1;
    const expected = host ? 'answer' : 'offer';
    let pc, channel, timer;
    let closed = false;
    let ready = false;
    ui('roles').hidden = true;
    ui('reset').hidden = false;
    ui('reset').onclick = () => close();
    panel.querySelector('label').textContent = `Paste the other player’s ${expected}`;
    apply.textContent = host ? 'Connect' : 'Create answer';
    apply.disabled = false;
    status.textContent = '';

    function clearCodes() {
      ui('enter').hidden = ui('share').hidden = true;
      input.value = output.value = '';
    }

    function close(reason) {
      if (closed) return;
      closed = true;
      clearTimeout(timer);
      window.removeEventListener('pagehide', leave);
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
    function attach(data) {
      if (
        closed ||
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
      const peer = {
        port,
        close: leave,
        onmessage: null,
        send(message) {
          if (closed) throw new Error('Connection closed');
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
        if (closed) return;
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
        if (closed) return;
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

    async function createCode() {
      status.textContent = 'Gathering local addresses…';
      timer = setTimeout(() => close('Could not gather local addresses.'), 12000);
      try {
        await pc.setLocalDescription();
        const publish = () => {
          if (closed || ready || pc.iceGatheringState !== 'complete') return;
          pc.onicegatheringstatechange = null;
          clearTimeout(timer);
          const { type, sdp } = pc.localDescription;
          const code = `${protocol}.${type}.${btoa(sdp)}`;
          if (!sdp.includes('a=candidate:') || code.length > maxCode) {
            return close('No usable local connection. Check your network and retry.');
          }
          output.value = code;
          ui('copy').textContent = 'Copy ' + type;
          status.textContent = `Send this ${type} to the other player.`;
          ui('share').hidden = false;
          ui('enter').hidden = !host;
        };
        pc.onicegatheringstatechange = publish;
        publish();
      } catch {
        close('Could not create a connection code.');
      }
    }

    apply.onclick = async () => {
      apply.disabled = true;
      try {
        await pc.setRemoteDescription(readCode(input.value.trim(), expected));
      } catch {
        if (closed) return;
        status.textContent = `Invalid ${expected}. Paste a complete code from the same build.`;
        apply.disabled = false;
        return;
      }
      if (closed || ready) return;
      clearCodes();
      if (host) {
        status.textContent = 'Connecting…';
        timer = setTimeout(() => close('Connection timed out. Check your LAN and retry.'), 20000);
      } else {
        createCode();
      }
    };

    try {
      pc = new RTCPeerConnection({ iceServers: [] });
      window.addEventListener('pagehide', leave);
      pc.onconnectionstatechange = () => {
        if (['disconnected', 'failed', 'closed'].includes(pc.connectionState)) lost();
      };
      pc.ondatachannel = event => attach(event.channel);
      if (host) {
        attach(pc.createDataChannel(protocol));
        createCode();
      } else {
        ui('enter').hidden = false;
        input.focus();
      }
    } catch {
      close('WebRTC could not start. Check your browser settings.');
    }
  }
}
