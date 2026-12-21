// Same order as PAD_INPUTS in the pinned Dolphin frontend. Encode the two
// signed sticks and analog triggers as well as the digital controller buttons.
const buttons = [0x100, 0x200, 0x400, 0x800, 0x10, 0x1000, 0x40, 0x20, 8, 4, 1, 2];
export function packPad(input) {
  let bits = 0;
  for (let i = 0; i < buttons.length; i++) if (input[i] >= 0.5) bits |= buttons[i];
  const axis = (positive, negative) => Math.round((input[positive] - input[negative]) * 100) & 255;
  const bytes = [
    axis(15, 14),
    axis(12, 13),
    axis(19, 18),
    axis(16, 17),
    Math.round(255 * input[20]),
    Math.round(255 * input[21]),
  ];
  let word = 0n;
  for (let i = bytes.length - 1; i >= 0; i--) word = (word << 8n) | BigInt(bytes[i]);
  return (word << 16n) | BigInt(bits);
}

// A peer may finish booting before we have opened the local disc. The only
// packet allowed ahead of the two-way ready handshake is a single ready flag.
export function session(peer, onFailure) {
  const local = new BigUint64Array(new SharedArrayBuffer(8));
  let driver,
    ready = false,
    closed = false;
  peer.onmessage = packet => {
    if (closed) return;
    if (!ready) {
      if (packet?.type !== 'ready') return onFailure('Unexpected packet while starting multiplayer.');
      ready = true;
    }
    driver?.postMessage(packet);
  };
  return {
    port: peer.port,
    update(input) {
      Atomics.store(local, 0, packPad(input));
    },
    start({ buffer, shared }, onStats) {
      if (closed) throw new Error('Peer disconnected. Reload to pair again.');
      driver = new Worker('./rollback-worker.js', { type: 'module' });
      driver.onerror = () => onFailure('The rollback worker stopped.');
      driver.onmessage = ({ data }) => {
        if (closed) return;
        if (data.error) return onFailure(data.error);
        if (data.stats) return onStats(data.stats);
        try {
          peer.send(data.packet);
        } catch {
          onFailure('Unable to send controller input.');
        }
      };
      driver.postMessage({ buffer, shared, local, port: peer.port });
      if (ready) driver.postMessage({ type: 'ready' });
    },
    close() {
      closed = true;
      driver?.terminate();
      peer.close();
    },
  };
}
