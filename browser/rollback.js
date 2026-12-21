// Ticks count simulation input polls, independent of display refresh or packet arrival.
// save(tick) owns a copy of the pre-tick state, load(state) restores it and step runs
// exactly once per simulation tick. All three callbacks must be synchronous.
// Stage effects by tick, replace them on replay and publish only below committed.
// Use initialRemote: 0n with 64-bit pads to keep predictions in BigInt form.
function checkPad(word) {
  if (typeof word === 'bigint' && word >= 0n && word <= 0xffffffffffffffffn) return;
  if (!Number.isInteger(word) || word < 0 || word > 0xffffffff) {
    throw new RangeError('Expected an unsigned 32-bit Number or 64-bit BigInt controller input');
  }
}

export class RollbackTimeline {
  #save;
  #load;
  #step;
  #window;
  #maxFuture;
  #port;
  #lastRemote;
  #actual = new Map();
  #pending = new Map();
  #tick = 0;
  #confirmed = 0;
  #rollbacks = 0;
  #replayed = 0;
  #stalls = 0;
  #locked = false;

  constructor({
    save,
    load,
    step,
    windowSize = 8,
    maxFuture = windowSize,
    localPort = 0,
    initialRemote = 0,
  }) {
    if (![save, load, step].every(fn => typeof fn === 'function')) {
      throw new TypeError('Expected save, load and step callbacks');
    }
    if (!Number.isSafeInteger(windowSize) || windowSize < 1) throw new RangeError('Invalid rollback window');
    if (!Number.isSafeInteger(maxFuture) || maxFuture < 0) throw new RangeError('Invalid input lead');
    if (localPort !== 0 && localPort !== 1) throw new RangeError('Invalid local port');
    checkPad(initialRemote);
    this.#save = save;
    this.#load = load;
    this.#step = step;
    this.#window = windowSize;
    this.#maxFuture = maxFuture;
    this.#port = localPort;
    this.#lastRemote = initialRemote;
  }

  get tick() {
    return this.#tick;
  } // Next tick to simulate.
  get confirmed() {
    return this.#confirmed;
  } // First missing remote input, possibly ahead of tick.
  get committed() {
    return Math.min(this.#confirmed, this.#tick);
  }
  get rollbacks() {
    return this.#rollbacks;
  }
  get replayed() {
    return this.#replayed;
  }
  get stalls() {
    return this.#stalls;
  }

  // Keep the timeline locked after a failed callback. The simulator may be
  // partway through a tick and cannot continue safely without a fresh session.
  #call(fn, ...args) {
    this.#locked = true;
    const result = fn(...args);
    if (typeof result?.then === 'function') throw new TypeError('Rollback callbacks must be synchronous');
    this.#locked = false;
    return result;
  }

  #simulate(tick, local, replaying) {
    const actual = this.#actual.get(tick);
    const remote = actual ?? this.#lastRemote;
    if (tick >= this.#confirmed) {
      // A known input can still follow a gap. Keep its local input for replay,
      // but only a prediction can be the starting point of a future correction.
      const state = actual === undefined ? this.#call(this.#save, tick) : undefined;
      this.#pending.set(tick, { local, remote, state });
    }
    if (this.#port === 0) this.#call(this.#step, tick, local, remote, replaying);
    else this.#call(this.#step, tick, remote, local, replaying);
    this.#lastRemote = remote;
  }

  // False leaves both the simulation and the next input tick untouched.
  advance(localInput) {
    if (this.#locked) throw new Error('Rollback timeline is busy or closed');
    checkPad(localInput);
    if (this.#tick - this.#confirmed >= this.#window) {
      this.#stalls++;
      return false;
    }
    this.#simulate(this.#tick, localInput, false);
    this.#actual.delete(this.#tick - this.#window);
    this.#tick++;
    return true;
  }

  // Returns the number of re-simulated ticks. Retransmissions are idempotent.
  receive(tick, remoteInput) {
    if (this.#locked) throw new Error('Rollback timeline is busy or closed');
    if (!Number.isSafeInteger(tick) || tick < 0 || tick > this.#tick + this.#maxFuture) {
      throw new RangeError('Invalid remote tick');
    }
    checkPad(remoteInput);
    if (tick < this.#tick - this.#window || this.#actual.get(tick) === remoteInput) return 0;
    if (this.#actual.has(tick)) {
      this.#locked = true;
      throw new Error(`Conflicting remote inputs for tick ${tick}`);
    }

    this.#actual.set(tick, remoteInput);
    let count = 0;
    const frame = this.#pending.get(tick);
    if (frame && frame.remote !== remoteInput) {
      this.#call(this.#load, frame.state);
      // Replay from the first incorrect prediction. Each later prediction
      // must follow the corrected pad history and get a new pre-tick snapshot.
      for (let i = tick; i < this.#tick; i++) {
        this.#simulate(i, this.#pending.get(i).local, true);
      }
      count = this.#tick - tick;
      this.#rollbacks++;
      this.#replayed += count;
    } else if (frame) {
      frame.state = undefined;
    }
    while (this.#actual.has(this.#confirmed)) {
      this.#pending.delete(this.#confirmed++);
    }
    return count;
  }
}
