import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { RollbackTimeline } from "../../browser/rollback.js";
import { WINDOW as windowSize } from "../../browser/rollback-worker.js";

const module = new WebAssembly.Module(readFileSync(process.argv[2]));
const frames = JSON.parse(readFileSync(0, "utf8"));
for (const frame of frames) {
    frame.pads = frame.pads.map(hex => Buffer.from(hex, "hex").readBigUInt64LE());
}

function run(localPort, delay) {
    let pads, effects;
    const env = {
        PADRead(address) {
            memory.fill(0, address, address + 48);
            memory.writeBigUInt64LE(pads[0], address);
            memory.writeBigUInt64LE(pads[1], address + 12);
            memory[address + 34] = memory[address + 46] = 0xff;
            return 0xc0000000;
        },
        PADReset(mask) {
            effects.push([mask >>> 0]);
            return 1;
        },
        PADControlMotor(port, command) {
            effects.push([port, command]);
        },
        __frsqrte: x => 1 / Math.sqrt(x),
        atan2: Math.atan2,
        fn_3_107DB4: () => 0, // No minigame CPU input during Exhibition.
    };
    for (const { name } of WebAssembly.Module.imports(module)) {
        env[name] ??= () => assert.fail(`Unexpected call to ${name} outside pre-pitch and charge`);
    }
    const wasm = new WebAssembly.Instance(module, { env }).exports;
    const memory = Buffer.from(wasm.memory.buffer);
    const globals = memory.subarray(0, wasm.__data_end.value);
    wasm.setup();

    // Exercise the full prediction window used by the browser worker.
    const snapshots = Array.from({ length: windowSize }, () => Buffer.alloc(globals.length));
    const staged = [];
    let published = 0;
    const timeline = new RollbackTimeline({
        localPort,
        windowSize,
        initialRemote: 0n,
        save(tick) {
            snapshots[tick % windowSize].set(globals);
            return tick;
        },
        load: tick => globals.set(snapshots[tick % windowSize]),
        step(tick, p1, p2) {
            assert.ok(tick >= published, "Replay would duplicate published device events");
            pads = [p1, p2];
            effects = [];
            wasm.step();
            const state = {};
            for (const [name, hex] of Object.entries(frames[tick].expected)) {
                const length = hex.length / 2;
                const at = wasm[name].value + (name === "g_ReplayLogic" ? tick * length : 0);
                state[name] = memory.toString("hex", at, at + length);
            }
            staged[tick] = { state, effects };
        },
    });

    // Check that a late A starts the windup and a late Y starts a steal.
    const remote = 1 - localPort;
    const button = remote ? 0x100n : 0x800n;
    const press = frames.findIndex(frame => frame.pads[remote] & button);
    assert.ok(press >= 0 && press + delay <= frames.length, "Missing delayed press in fixture");
    const field = remote ? wasm.g_Pitcher.value + 0x13e : wasm.g_Runners.value + 0x154 + 0x14e;
    for (let clock = 0; clock < frames.length + delay; clock++) {
        const tick = clock - delay;
        if (tick >= 0) {
            if (delay && tick === press) assert.equal(memory[field], remote ? 1 : 0);
            const count = timeline.receive(tick, frames[tick].pads[remote]);
            if (delay && tick === press) {
                assert.equal(count, delay);
                assert.equal(memory[field], remote ? 2 : 1);
            }
        }
        if (clock < frames.length) assert.ok(timeline.advance(frames[clock].pads[localPort]));
        assert.equal(timeline.committed, Math.max(0, tick + 1));
        // Only confirmed effects may escape. Re-simulations replace pending effects.
        while (published < timeline.committed) {
            const { state, effects } = staged[published];
            const frame = frames[published];
            for (const name in frame.expected) {
                assert.equal(state[name], frame.expected[name], `${name} at poll ${published}`);
            }
            assert.deepEqual(effects, frame.effects, `device events at poll ${published}`);
            published++;
        }
    }
    assert.equal(published, frames.length);
    const recording = wasm.g_ReplayLogic.value;
    assert.equal(
        memory.toString("hex", recording, recording + frames.length * 16),
        frames.map(frame => frame.expected.g_ReplayLogic).join("")
    );
    return { globals, replayed: timeline.replayed };
}

const reference = run(0, 0);
assert.equal(reference.replayed, 0);
const peers = [run(0, windowSize), run(1, windowSize)];
for (const peer of peers) assert.deepEqual(peer.globals, reference.globals);
console.log(
    `${frames.length} two-player polls matched PowerPC with ${peers[0].replayed} and ` +
        `${peers[1].replayed} re-simulated polls on the two peers`
);
