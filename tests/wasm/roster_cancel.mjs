import assert from "node:assert/strict";
import { readFileSync } from "node:fs";

const [regions, samples] = JSON.parse(readFileSync(0, "utf8"));
const module = new WebAssembly.Module(readFileSync(process.argv[2]));
let events;
const env = {
    fn_80067AC8() { throw new Error("Unexpected character lookup"); },
};
for (const name of ["fn_800625A4", "sndFXStartEx", "fn_800506E8", "fn_80067B40", "fn_2_1C34"]) {
    env[name] = (...args) => {
        events.push([name, ...args.map(arg => arg >>> 0)]);
        return 0;
    };
}
const wasm = new WebAssembly.Instance(module, {env}).exports;
const memory = Buffer.from(wasm.memory.buffer);
const blocks = regions.map(([name, offset, length]) => {
    const ptr = wasm[name].value + offset;
    return memory.subarray(ptr, ptr + length);
});
function native(hex, width) {
    const bytes = Buffer.from(hex, "hex");
    if (width === 4) return bytes.swap32();
    if (width === 2) return bytes.swap16();
    return bytes;
}
for (const [i, [port, initial, expected, calls]] of samples.entries()) {
    blocks.forEach((block, j) => native(initial[j], regions[j][3]).copy(block));
    events = [];
    wasm.fn_2_CE44(port);
    const label = "roster cancel " + i + " on port " + port;
    assert.deepEqual(events, calls, label);
    blocks.forEach((block, j) => {
        assert.deepEqual(block, native(expected[j], regions[j][3]), label + " " + regions[j][0]);
    });
}
assert.equal(samples.length, 1024);
console.log(samples.length + " roster cancellations and port checks matched PowerPC");
