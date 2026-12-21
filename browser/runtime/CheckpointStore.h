// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <array>
#include <cstdint>
#include <cstring>
#include <memory>
#include <new>

// A single CPU thread streams Dolphin state into this bounded history.
// Large arrays (MEM1, ARAM, FIFO, etc.) use shared, immutable 16 KiB pages.
// Keeping smaller fields separate means a changing DVD queue cannot shift the
// page boundaries of all the memory arrays that follow it in the stream.
class CheckpointStore
{
public:
  static constexpr std::size_t slots = 8;

private:
  using Byte = std::uint8_t;
  using Id = std::uint16_t;
  static constexpr std::size_t mib = 1024 * 1024;
  static constexpr std::size_t page_size = 16 * 1024;
  static constexpr std::size_t small_capacity = 8 * mib;
  static constexpr std::size_t max_pages = 96 * mib / page_size;
  static constexpr std::size_t pool_pages = 224 * mib / page_size;
  static constexpr Id zero_page = 1;
  static_assert(pool_pages < UINT16_MAX);

  struct Slot
  {
    std::unique_ptr<Byte[]> small;
    std::array<Id, max_pages> pages{};
    std::uint32_t field = 0;
    std::size_t count = 0;
    std::size_t bytes = 0;
  };
  std::array<Slot, slots> m_slots;
  std::unique_ptr<Byte[]> m_pool;
  std::array<Id, pool_pages> m_free;
  std::array<Byte, pool_pages + 1> m_refs{};
  std::size_t m_available = pool_pages - 1;
  Slot* m_current = nullptr;
  Slot* m_last = nullptr;
  std::size_t m_pages = 0;
  std::size_t m_bytes = 0;
  bool m_load = false;

  Byte* Page(Id id) { return m_pool.get() + (id - 1) * page_size; }

  static bool EqualPage(const Byte* a, const Byte* b)
  {
    // Compare whole words. A byte-at-a-time memcmp in wasm costs more than
    // copying the page. memcpy here permits unaligned source arrays.
    for (std::size_t offset = 0; offset < page_size; offset += 64)
    {
      std::uint64_t diff = 0;
      for (std::size_t i = 0; i < 64; i += 8)
      {
        std::uint64_t x, y;
        std::memcpy(&x, a + offset + i, 8);
        std::memcpy(&y, b + offset + i, 8);
        diff |= x ^ y;
      }
      if (diff)
        return false;
    }
    return true;
  }

  void Release(Id id)
  {
    if (id > zero_page && --m_refs[id] == 0)
      m_free[m_available++] = id;
  }

  bool TransferPage(Byte* data)
  {
    if (m_pages == max_pages)
      return false;
    auto& id = m_current->pages[m_pages];
    if (m_load)
    {
      if (m_pages >= m_current->count || !id)
        return false;
      std::memcpy(data, Page(id), page_size);
    }
    else
    {
      const Id candidate = m_last && m_pages < m_last->count ? m_last->pages[m_pages] : zero_page;
      if (EqualPage(data, Page(candidate)))
      {
        if (id != candidate)
        {
          if (candidate != zero_page)
            ++m_refs[candidate];
          Release(id);
          id = candidate;
        }
      }
      else
      {
        Release(id);
        id = 0;
        if (!m_available)
          return false;
        id = m_free[--m_available];
        m_refs[id] = 1;
        std::memcpy(Page(id), data, page_size);
      }
    }
    ++m_pages;
    return true;
  }

  bool TransferBytes(Byte* data, std::size_t size)
  {
    while (size >= page_size)
    {
      if (!TransferPage(data))
        return false;
      size -= page_size;
      data += page_size;
    }
    if (!size)
      return true;
    const auto limit = m_load ? m_current->bytes : small_capacity;
    if (m_bytes > limit || size > limit - m_bytes)
      return false;
    Byte* const small = m_current->small.get() + m_bytes;
    if (m_load)
      std::memcpy(data, small, size);
    else
      std::memcpy(small, data, size);
    m_bytes += size;
    return true;
  }

public:
  CheckpointStore() : m_pool(new (std::nothrow) Byte[pool_pages * page_size])
  {
    // Empty VMEM and untouched RAM can share one immutable page, even
    // within the first snapshot. It never participates in reference counts.
    if (m_pool)
      std::memset(Page(zero_page), 0, page_size);
    for (std::size_t i = 0; i < m_available; ++i)
      m_free[i] = static_cast<Id>(pool_pages - i);
  }

  bool Begin(std::size_t slot, bool load, std::uint32_t field, std::uint32_t confirmed)
  {
    if (!m_pool || slot >= slots)
      return false;
    m_current = &m_slots[slot];
    if (load && (!m_current->small || !(m_current->bytes || m_current->count)))
      return false;
    if (load)
      field = m_current->field;
    if (field < confirmed)
      return false;

    // Only predictions take snapshots. Two saves to the same slot can be
    // many scenes apart, so waiting for ring wrap can pin obsolete pages.
    for (auto& state : m_slots)
    {
      if (state.field >= confirmed && state.field <= field)
        continue;
      if (&state == m_last)
        m_last = nullptr;
      for (std::size_t i = 0; i < state.count; ++i)
      {
        Release(state.pages[i]);
        state.pages[i] = 0;
      }
      state.count = state.bytes = 0;
    }
    m_current->field = field;
    if (!m_current->small)
      m_current->small.reset(new (std::nothrow) Byte[small_capacity]);
    m_pages = m_bytes = 0;
    m_load = load;
    return m_current->small != nullptr;
  }

  static bool Transfer(void* context, void* data, std::uint32_t size)
  {
    return static_cast<CheckpointStore*>(context)->TransferBytes(static_cast<Byte*>(data), size);
  }

  std::size_t Finish()
  {
    if (m_load)
    {
      if (m_pages != m_current->count || m_bytes != m_current->bytes)
        return 0;
    }
    else
    {
      for (std::size_t i = m_pages; i < m_current->count; ++i)
      {
        Release(m_current->pages[i]);
        m_current->pages[i] = 0;
      }
      m_current->count = m_pages;
      m_current->bytes = m_bytes;
    }
    m_last = m_current;
    return m_bytes + page_size * m_pages;
  }

  std::size_t SharedBytes() const { return (pool_pages - 1 - m_available) * page_size; }
};
