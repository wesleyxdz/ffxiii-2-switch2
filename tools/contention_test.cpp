// Threads against the templates of app/src/cpu/fnxf_xiii_2_contention.h, next to the game's own loops.
// g++ -std=c++23 -O3 -march=armv8.2-a -mno-outline-atomics -pthread tools/contention_test.cpp -o contention_test
#include "../app/src/cpu/fnxf_xiii_2_contention.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>
#include <sched.h>
using namespace fnxf_xiii_2::contention;
static double Now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
template <class F> static double Run(int n, F f) {
  std::atomic<int> ready{0}; std::vector<std::thread> t; double a = 0;
  for (int i = 0; i < n; ++i) t.emplace_back([&, i] { ready++; while (ready < n) sched_yield(); f(i); });
  a = Now(); for (auto& x : t) x.join(); return Now() - a;
}
alignas(256) static uint32_t rng[626]; static RandomSlot slots[kSlots];
static int fails = 0;
static void Check(bool ok, const char* what) { if (!ok) { ++fails; printf("FOUT: %s\n", what); } }
static uint32_t OldTake() {  // the game's take: lwarx / stwcx.
  uint32_t seen, old;
  do { seen = __atomic_load_n(&rng[625], __ATOMIC_RELAXED); old = Swap(seen); }
  while (!__sync_bool_compare_and_swap(&rng[625], seen, Swap(old - 1)));
  return old;
}
static void Random(int threads, uint32_t batch) {
  // Each round: a table of 625 marks; every thread draws until its first refusal, then one by one as the game.
  const int rounds = 20000; std::vector<std::vector<uint32_t>> got(threads); bool good = true;
  for (auto& g : got) g.reserve(1000);
  std::atomic<int> gate{0}, done{0}, checked{0};
  for (auto& s : slots) { s.owner = 0; s.count = s.next = 0; }
  Run(threads, [&](int id) {
    for (int r = 0; r < rounds; ++r) {
      if (id == 0) { while (checked.load() != r) sched_yield();
        for (int i = 0; i < 625; ++i) rng[i] = Swap(uint32_t(r) * 1000 + i); rng[625] = Swap(623); for (auto& g : got) g.clear(); gate = r + 1; }
      else while (gate.load() != r + 1) sched_yield();
      RandomSlot* s = SlotOf(slots, 0x40000 + id * 0x1000); 
      if (!s) { Check(false, "geen plek"); exit(1); }
      uint32_t w; while (TakeRandom(s, 1, r, rng, &rng[625], batch, w)) got[id].push_back(w);
      for (;;) { uint32_t o = OldTake(); if (int32_t(o) <= 0) break; got[id].push_back(Swap(rng[624 - o])); }
      if (++done == (r + 1) * threads) {
        std::vector<uint32_t> all; for (auto& g : got) { if (!std::is_sorted(g.begin(), g.end())) good = false; all.insert(all.end(), g.begin(), g.end()); }
        std::sort(all.begin(), all.end());
        if (all.size() != 623) good = false; else for (int i = 0; i < 623; ++i) if (all[i] != uint32_t(r) * 1000 + i + 1) good = false;
        checked = r + 1;
      }
    }
  });
  char t[80]; snprintf(t, 80, "random %d threads batch %u: elk getal een keer, op volgorde per thread", threads, batch); Check(good, t);
}
static void RandomTime(int threads, uint32_t batch) {
  const int n = 4000000; for (auto& s : slots) { s.owner = 0; s.count = s.next = 0; } rng[625] = Swap(623); std::atomic<uint32_t> sink{0};
  double d = Run(threads, [&](int id) { RandomSlot* s = SlotOf(slots, 0x40000 + id * 0x1000); uint32_t x = 0, w;
    for (int i = 0; i < n; ++i) {
      if (batch && TakeRandom(s, 1, 0, rng, &rng[625], batch, w)) { x ^= Temper(w); continue; }
      uint32_t o = OldTake(); if (int32_t(o) <= 0) { __atomic_store_n(&rng[625], Swap(623), __ATOMIC_SEQ_CST); continue; }
      x ^= Temper(Swap(rng[624 - std::min(o, 623u)])); }
    sink ^= x; });
  printf("random  %d threads batch %2u: %6.1f ns per getal per thread\n", threads, batch, d * 1e9 / n);
}
// The queue: guest memory = an array, addresses = offsets.
static uint8_t* mem; static uint32_t* At(uint32_t a) { return reinterpret_cast<uint32_t*>(mem + a); }
static uint32_t L(uint32_t a) { return Swap(*(volatile uint32_t*)At(a)); } static void S(uint32_t a, uint32_t v) { *(volatile uint32_t*)At(a) = Swap(v); }
static uint32_t OldJob(uint32_t q, uint32_t level, uint32_t list) {
  uint32_t* k = At(q + 4); uint32_t seen;
  do { do seen = __atomic_load_n(k, __ATOMIC_RELAXED); while (!__sync_bool_compare_and_swap(k, seen, Swap(1))); } while (seen);
  std::atomic_thread_fence(std::memory_order_acq_rel);
  uint32_t h = L(q + 16) + (list + 1) * 8, n = L(h + 4);
  if (n != h) { S(L(n) + 4, L(n + 4)); S(L(n + 4), L(n)); uint32_t to = L(q + 12) + (level * 5 + list + 1) * 8;
    S(L(to + 4), n); S(n + 4, L(to + 4)); S(n, to); S(to + 4, n); } else n = 0;
  std::atomic_thread_fence(std::memory_order_acq_rel); __atomic_store_n(k, 0, __ATOMIC_RELAXED); return n;
}
static uint32_t NewJob(uint32_t q, uint32_t level, uint32_t list) {
  return TakeJob(q, level, list, [](uint32_t a) { return At(a); }, [](uint32_t n) { if (n % 256 == 0) sched_yield(); else
#if defined(__aarch64__)
    __asm__ __volatile__("isb");
#else
    ;
#endif
  });
}
static double Jobs(int threads, bool native, int nodes, int rounds, int work) {
  const uint32_t Q = 256, D = 1024, H = 4096, N = 8192; bool good = true; std::atomic<int> gate{0}, done{0}, checked{0}; std::vector<std::atomic<int>> seen(nodes);
  const auto init = [&](uint32_t h) { S(h, h); S(h + 4, h); }; S(Q + 4, 0); S(Q + 12, D); S(Q + 16, H);
  double d = Run(threads, [&](int id) { for (int r = 0; r < rounds; ++r) {
    if (id == 0) { while (checked.load() != r) sched_yield();
      for (int i = 0; i < 5; ++i) init(H + i * 8), init(D + (2 * 5 + i) * 8);
      for (int i = 0; i < nodes; ++i) { seen[i] = 0; uint32_t h = H + (i % 5 % (threads + 1)) * 8, n = N + i * 128, last = L(h); S(n, last); S(n + 4, h); S(last + 4, n); S(h, n); }
      gate = r + 1; } else while (gate.load() != r + 1) sched_yield();
    for (uint32_t list = id;;) { uint32_t n = native ? NewJob(Q, 2, list) : OldJob(Q, 2, list);
      if (n) { seen[(n - N) / 128]++; for (int w = 0; w < work; ++w) __asm__ __volatile__("" ::: "memory"); continue; } if (list == ~0u) break; list = ~0u; }
    if (++done == (r + 1) * threads) {
      for (auto& s : seen) if (s != 1) good = false;
      int c = 0; for (int i = 0; i < 5; ++i) { uint32_t h = D + (10 + i) * 8, b = 0; for (uint32_t n = L(h + 4), p = h; ; p = n, n = L(n + 4)) { if (L(n) != p) good = false; if (n == h) break; ++c; ++b; if (b > 9999) { good = false; break; } } }
      if (c != nodes || L(Q + 4)) good = false; checked = r + 1; } } });
  Check(good, native ? "taken: elke taak een keer, lijsten heel (nieuw)" : "taken (oud)");
  return d * 1e6 / rounds;
}
int main(int argc, char** argv) {
  int max = argc > 1 ? atoi(argv[1]) : 4; mem = (uint8_t*)aligned_alloc(4096, 1 << 20);
  uint32_t y = 0x12345678;  // the temper of the game's code, instruction for instruction
  for (int i = 0; i < 1000000; ++i, y = y * 1664525 + 1013904223) { uint32_t r7 = (y >> 11) ^ y, r4 = ((r7 & 0xFF3A58AD) << 7) ^ r7, r3 = (r4 << 15) & 0xFFFE0000 & 0xFFC7FFFF & 0xEFFFFFFF, r11 = r3 ^ r4; if (((r11 >> 18) ^ r11) != Temper(y)) { Check(false, "temper"); break; } }
  for (int t : {1, 2, max}) for (uint32_t b : {1u, 8u, 16u, 32u}) Random(t, b);
  for (int t : {1, 2, max}) for (uint32_t b : {0u, 8u, 16u, 32u}) RandomTime(t, b);
  for (int t : {1, 2, max}) for (int w : {0, 400}) { double a = 1e9, b = 1e9; for (int k = 0; k < 3; ++k) a = std::min(a, Jobs(t, false, 200, 3000, w)), b = std::min(b, Jobs(t, true, 200, 3000, w)); printf("taken   %d threads werk %3d: oud %7.1f us, nieuw %7.1f us per ronde van 200\n", t, w, a, b); }
  printf(fails ? "MISLUKT %d\n" : "ALLES GOED\n", fails); return fails != 0;
}
