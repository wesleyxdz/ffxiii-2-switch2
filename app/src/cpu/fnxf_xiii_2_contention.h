// The three places where FF XIII-2's threads fight over one cache line (stack samples, console run 009: the generator's
// counter took 59 % of the four vfx-qix-effect threads' samples, the job queue's spinlock 8 % of the job workers').
// Templates, so tools/contention_test.cpp runs exactly this code. No libnx here.
#pragma once
#include <atomic>
#include <cstdint>

namespace fnxf_xiii_2::contention {

inline uint32_t Swap(uint32_t v) { return __builtin_bswap32(v); }

// ---- the random generator (sub_82BE1FA8, a Mersenne Twister: words [0..624], the counter's address at +2496) ----
// A call takes one number: counter--, word = table[624 - old counter]. Four effect threads do that at the same time on the
// same counter. Here a thread takes `batch` numbers with one exchange and copies their words out at once; it then hands
// them out without touching shared memory. Every number is still handed out exactly once and in the table's order per
// thread; only which thread gets which number differs, and that already depended on the threads' timing.
// The new table (counter at -1), and the game's odd last word (counter at 0), stay with the game's own code.
inline constexpr uint32_t kMaxBatch = 32;
struct alignas(128) RandomSlot {
  std::atomic<uint32_t> owner{0};  // the guest thread's r13; 0 = free. The rest is the owner's alone.
  uint32_t generator = 0, epoch = 0, next = 0, count = 0;
  uint32_t words[kMaxBatch];
};
inline constexpr uint32_t kSlots = 64;

inline RandomSlot* SlotOf(RandomSlot* slots, uint32_t thread) {
  if (!thread) return nullptr;
  RandomSlot& s = slots[(thread * 0x9E3779B1u) >> 26];
  uint32_t have = s.owner.load(std::memory_order_relaxed);
  if (have == thread) [[likely]] return &s;
  if (have == 0 && s.owner.compare_exchange_strong(have, thread, std::memory_order_relaxed)) return &s;
  return nullptr;  // another thread's: that thread keeps it, this one takes the game's own path
}

// True and a raw table word, or false: the caller runs the game's function.
inline bool TakeRandom(RandomSlot* s, uint32_t generator, uint32_t epoch, const uint32_t* table, uint32_t* counter,
                       uint32_t batch, uint32_t& word) {
  if (s->next < s->count && s->generator == generator && s->epoch == epoch) [[likely]] {
    word = Swap(s->words[s->next++]);
    return true;
  }
  uint32_t seen = __atomic_load_n(counter, __ATOMIC_RELAXED);
  uint32_t old;
  do {
    old = Swap(seen);
    if (old < batch || old > 623) return false;  // near the end, or a new table is being made
  } while (!__atomic_compare_exchange_n(counter, &seen, Swap(old - batch), true, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED));
  const uint32_t* const from = table + (624 - old);
  for (uint32_t i = 0; i < batch; ++i) s->words[i] = __atomic_load_n(from + i, __ATOMIC_RELAXED);
  s->generator = generator;
  s->epoch = epoch;
  s->count = batch;
  s->next = 1;
  word = Swap(s->words[0]);
  return true;
}

inline uint32_t Temper(uint32_t y) {
  y ^= y >> 11;
  y ^= (y & 0xFF3A58ADu) << 7;
  y ^= (y << 15) & 0xEFC60000u;
  return y ^ (y >> 18);
}

// ---- the job queue's take (sub_82886250(queue, level, list)) ----
// The game writes 1 to the lock over and over while another thread holds it, and takes it only to find an empty list.
// Here: an empty list is seen without the lock, and a held lock is watched by reading.
// Address: guest address -> host pointer. Pause(n): the n-th look at a held lock.
template <class Address, class Pause>
inline uint32_t TakeJob(uint32_t queue, uint32_t level, uint32_t list, Address&& at, Pause&& pause) {
  const auto load = [&](uint32_t a) { return Swap(__atomic_load_n(at(a), __ATOMIC_RELAXED)); };
  const auto store = [&](uint32_t a, uint32_t v) { __atomic_store_n(at(a), Swap(v), __ATOMIC_RELAXED); };
  uint32_t* const lock = at(queue + 4);
  const uint32_t head = load(queue + 16) + (list + 1) * 8;
  // Empty, and nobody inside: the thread that emptied it has finished its take (its lock store is ordered before its list
  // stores by the fence below).
  if (Swap(__atomic_load_n(at(head + 4), __ATOMIC_ACQUIRE)) == head && __atomic_load_n(lock, __ATOMIC_ACQUIRE) == 0)
    return 0;
  for (uint32_t n = 0;;) {
    uint32_t free = 0;
    if (__atomic_compare_exchange_n(lock, &free, Swap(1), false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED)) break;
    do pause(++n);
    while (__atomic_load_n(lock, __ATOMIC_RELAXED) != 0);
  }
  std::atomic_thread_fence(std::memory_order_seq_cst);
  const uint32_t node = load(head + 4);
  if (node == head) {
    __atomic_store_n(lock, 0, __ATOMIC_RELEASE);
    return 0;
  }
  store(load(node) + 4, load(node + 4));
  store(load(node + 4), load(node));
  const uint32_t to = load(queue + 12) + (level * 5 + list + 1) * 8;
  store(load(to + 4), node);
  store(node + 4, load(to + 4));
  store(node, to);
  store(to + 4, node);
  __atomic_store_n(lock, 0, __ATOMIC_RELEASE);
  return node;
}

}  // namespace fnxf_xiii_2::contention
