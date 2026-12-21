// The launcher authenticates the local request and forwards only the JSON body.
// A room token is scoped to one player. Room codes are invitations, never tokens.
const wait = ms => new Promise(resolve => setTimeout(resolve, ms));

export async function match({ protocol, action, room, signal, showRoom, open, fail }) {
  let token, connection;

  async function request(action, fields = {}) {
    const leave = action === 'leave';
    const body = JSON.stringify({ protocol, action, token, ...fields });
    for (let attempt = 0; ; attempt++) {
      if (!leave) signal.throwIfAborted();
      const timeout = AbortSignal.timeout(5500);
      const response = await fetch('/match', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json', 'X-Player-Key': location.hash.slice(1) },
        credentials: 'omit',
        redirect: 'error',
        referrerPolicy: 'no-referrer',
        keepalive: leave,
        signal: leave ? timeout : AbortSignal.any([signal, timeout]),
        body,
      }).catch(() => null);
      if (leave) return;
      if (response?.ok) {
        const state = await response.json();
        if (
          state?.protocol !== protocol ||
          !Number.isSafeInteger(state.generation) ||
          state.generation < 1 ||
          typeof state.paired !== 'boolean'
        ) {
          throw new Error('Unexpected matchmaking response');
        }
        return state;
      }
      if (response && response.status < 500) {
        if (!connection?.ready) {
          fail(
            response.status === 410
              ? 'Room unavailable. It may be full or expired.'
              : 'Pairing rejected. Use the same build and service.'
          );
        }
        throw new Error('Match ended');
      }
      // A new booking has no idempotency token yet. Retrying it could leave
      // multiple entries in the public queue. Signals and polls are idempotent.
      if (!token || (!connection?.ready && attempt >= 2)) throw new Error('Matchmaker unavailable');
      await wait(1500);
    }
  }

  let state = await request(action, action === 'join' ? { room } : {});
  const { port, iceServers } = state;
  if (
    !/^[A-Za-z0-9_-]{32}$/.test(state.token) ||
    (port !== 0 && port !== 1) ||
    !Array.isArray(iceServers) ||
    iceServers.length > 8 ||
    (action === 'create' && !/^[A-Z2-9]{10}$/.test(state.room))
  ) {
    throw new Error('Invalid match ticket');
  }
  token = state.token;
  const leave = () => request('leave').catch(() => {});
  if (signal.aborted) return leave();
  signal.addEventListener('abort', leave, { once: true });
  if (action === 'create') showRoom(state.room);

  let sent = 0,
    accepted = 0,
    nextRestart = 0;
  while (!signal.aborted) {
    if (state.paired && !connection) connection = open(port, iceServers);
    if (connection) {
      // Both peers may notice an outage. The server coalesces requests with
      // the same generation. Only P1 offers, preserving the original SCTP channel.
      if (
        connection.reconnecting &&
        performance.now() >= nextRestart &&
        sent === state.generation &&
        accepted === state.generation
      ) {
        state = await request('restart', { generation: sent });
      }
      const { generation, code } = state;
      if (generation > 1 && generation > Math.max(sent, accepted)) {
        nextRestart = performance.now() + 12000;
      }
      if (code && accepted < generation) {
        await connection.accept(code);
        accepted = generation;
      }
      if (sent < generation && (port === 0 || accepted === generation)) {
        const local = await connection.describe(port === 0 && generation > 1);
        await request('signal', { generation, code: local });
        sent = generation;
      }
    }
    const healthy =
      connection?.ready && !connection.reconnecting && sent === accepted && sent === state.generation;
    await wait(healthy ? 4000 : 500);
    state = await request('poll');
  }
}
