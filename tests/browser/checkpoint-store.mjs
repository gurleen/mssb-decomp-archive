// Exercise the exact checkpoint header used by the emulator without an SDK or a disc.
import { execFileSync } from 'node:child_process';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { fileURLToPath } from 'node:url';

test('checkpoint pages survive rewinds, slot reuse, changing stream sizes and bounds checks', t => {
  const cwd = mkdtempSync(join(tmpdir(), 'mssb-checkpoints-'));
  t.after(() => rmSync(cwd, { recursive: true, force: true }));
  const include = fileURLToPath(new URL('../../browser/runtime/', import.meta.url));
  const binary = join(cwd, 'checkpoints');
  const input = `
#include "CheckpointStore.h"
#include <cassert>
#include <vector>

using Byte = std::uint8_t;
constexpr unsigned page = 16 * 1024;
constexpr unsigned slots = CheckpointStore::slots;
static_assert(slots == 8);

int main()
{
  CheckpointStore store;
  auto transfer = [&](void* p, unsigned n) { return CheckpointStore::Transfer(&store, p, n); };
  assert(!store.Begin(slots, false, 0, 0) && !store.Begin(slots, true, 0, 0));
  for (unsigned slot = 0; slot < slots; ++slot)
    assert(!store.Begin(slot, true, 0, 0));

  // Vary the small fields before, between and after large arrays. Force
  // unaligned addresses, including a change at the last byte of a shared page.
  auto snapshot = [&](unsigned slot, unsigned tick, bool load) {
    assert(store.Begin(slot, load, 0, 0));
    unsigned total = 0;
    auto block = [&](unsigned size, Byte fill, bool change = false) {
      std::vector<Byte> expected(size + 2, fill);
      if (change && tick >= slots)
      {
        expected[1 + page] = tick >> 8;
        expected[2 * page] = tick & 255;
      }
      std::vector<Byte> actual(size + 2, 0xcc);
      assert(transfer((load ? actual : expected).data() + 1, size));
      if (load)
      {
        assert(actual.front() == 0xcc && actual.back() == 0xcc);
        assert(std::memcmp(actual.data() + 1, expected.data() + 1, size) == 0);
      }
      total += size;
    };
    block(tick % 79, tick);
    block(2 * page + tick % 17, 0x53, true);
    block(1 + tick % 33, tick >> 8);
    block(page, 0x91);
    block(5, tick);
    assert(store.Finish() == total);
  };

  for (unsigned slot = 0; slot < slots; ++slot)
    snapshot(slot, slot, false);
  assert(store.SharedBytes() == 3 * page);
  snapshot(2, 8, false);
  assert(store.SharedBytes() == 4 * page);
  for (unsigned slot = slots; slot-- > 0;)
    snapshot(slot, slot == 2 ? 8 : slot, true);
  snapshot(2, 2, false);
  assert(store.SharedBytes() == 3 * page);

  // The oldest surviving slot is also the next overwrite target.
  for (unsigned tick = slots; tick < 4096; ++tick)
  {
    snapshot(tick % slots, tick, false);
    const auto oldest = tick + 1 - slots;
    snapshot(oldest % slots, oldest, true);
    assert(store.SharedBytes() <= (slots + 2) * page);
  }
  assert(store.SharedBytes() == (slots + 2) * page);
  for (unsigned tick = 4096 - slots; tick < 4096; ++tick)
    snapshot(tick % slots, tick, true);

  // Replacing large snapshots with small ones must return every page to the pool.
  std::array<Byte, page> bytes{};
  for (unsigned slot = 0; slot < slots; ++slot)
  {
    assert(store.Begin(slot, false, 0, 0));
    assert(transfer(bytes.data(), 3) && store.Finish() == 3);
  }
  assert(store.SharedBytes() == 0);
  assert(store.Begin(0, true, 0, 0) && transfer(bytes.data(), 2));
  assert(store.Finish() == 0);  // truncated read
  assert(store.Begin(0, true, 0, 0) && !transfer(bytes.data(), 4));
  assert(store.Begin(0, true, 0, 0) && !transfer(bytes.data(), page));

  // Thousands of empty pages share a permanent zero page without incrementing
  // the one-byte reference counters used by regular pages.
  assert(store.Begin(0, false, 1, 1));
  for (unsigned i = 0; i < 2048; ++i)
    assert(transfer(bytes.data(), page));
  assert(store.Finish() == 2048 * page && store.SharedBytes() == 0);
  assert(store.Begin(0, true, 2, 1));
  for (unsigned i = 0; i < 2048; ++i)
  {
    bytes[0] = 1;
    assert(transfer(bytes.data(), page) && bytes[0] == 0);
  }
  assert(store.Finish() == 2048 * page);

  // Sparse predictions after scene changes should not pin older scenes.
  for (unsigned tick = 1000; tick < 5000; tick += 101)
  {
    assert(store.Begin(tick % slots, false, tick, tick));
    bytes[0] = tick;
    assert(transfer(bytes.data(), page) && store.Finish() == page);
    assert(store.SharedBytes() == page);
    assert(!store.Begin(tick % slots, true, tick + 1, tick + 1));
  }
  for (unsigned tick = 5000; tick < 5008; ++tick)
  {
    assert(store.Begin(tick % slots, false, tick, 5000));
    bytes[0] = tick;
    assert(transfer(bytes.data(), page) && store.Finish() == page);
  }
  assert(store.SharedBytes() == 8 * page);
  assert(store.Begin(3, true, 5008, 5001));
  assert(transfer(bytes.data(), page) && store.Finish() == page);
  assert(bytes[0] == Byte(5003) && store.SharedBytes() == 3 * page);
  assert(!store.Begin(0, true, 5008, 5001));
  assert(!store.Begin(4, true, 5008, 5001));
  assert(store.Begin(7, false, 0, 0) && transfer(bytes.data(), 3) && store.Finish() == 3);

  // Check both per-slot ceilings using one reusable source buffer.
  assert(store.Begin(0, false, 0, 0));
  for (unsigned i = 0; i < 8 * 1024 * 1024 / (page / 2); ++i)
    assert(transfer(bytes.data(), page / 2));
  assert(!transfer(bytes.data(), 1));
  assert(store.Begin(1, false, 0, 0));
  for (unsigned i = 0; i < 96 * 1024 * 1024 / page; ++i)
    assert(transfer(bytes.data(), page));
  assert(!transfer(bytes.data(), page));
  assert(store.Begin(7, true, 0, 0) && transfer(bytes.data(), 3) && store.Finish() == 3);
}
`;
  const flags = ['-std=c++20', '-O2', '-I', include, '-x', 'c++', '-', '-o', binary];
  execFileSync(process.env.CXX || 'c++', flags, { cwd, input });
  execFileSync(binary, { cwd });
});
