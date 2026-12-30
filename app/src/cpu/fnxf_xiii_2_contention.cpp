// The hooks of fnxf_xiii_2_contention.h: the random generator, the job queue's take and the job dispatcher's wait.
#include "fnxf_xiii_2_contention.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/ppc/func.h>
#include <rex/system/xmemory.h>
#include <rex/thread/mutex.h>

#include <algorithm>

REXCVAR_DEFINE_INT32(fnxf_xiii_2_random_batch, 16, "fnxf_xiii_2",
                     "The effects' random generator: a thread takes this many numbers at once, so that the four effect "
                     "threads do not fight over its counter. 0 = one at a time, as the game")
    .range(0, 32)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
REXCVAR_DEFINE_BOOL(fnxf_xiii_2_native_job_queue, true, "fnxf_xiii_2",
                    "The job queue's take (sub_82886250) native: an empty list is seen without its lock, and a held lock "
                    "is watched by reading instead of writing")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
REXCVAR_DEFINE_BOOL(fnxf_xiii_2_native_job_wait, true, "fnxf_xiii_2",
                    "The job dispatcher (sub_82886578) native: it waits for the workers by reading their word instead of "
                    "writing it")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

REX_EXTERN(__imp__sub_82BE1FA8);
REX_EXTERN(__imp__sub_82BE2150);
REX_EXTERN(__imp__sub_82886250);
REX_EXTERN(__imp__sub_82886578);
REX_EXTERN(sub_82886250);  // take a job (the hookable name: fnxf_xiii_2_job_diag.cpp may time it)
REX_EXTERN(sub_82886310);  // the workers that have jobs at a level, a bit each; bit 0 = the caller's own
REX_EXTERN(sub_82B620F0);  // SetEvent(handle)
REX_EXTERN(sub_82886D50);  // Sleep(0)
REX_EXTERN(sub_8290FC60);  // the run function every scheduler of the game has
extern "C" void RexSpinYield();

namespace {
using namespace fnxf_xiii_2::contention;

inline uint32_t* At(uint8_t* base, uint32_t address) {
  return reinterpret_cast<uint32_t*>(rex::memory::GuestPtr(base, address));
}
inline uint32_t Load(uint8_t* base, uint32_t address) { return Swap(__atomic_load_n(At(base, address), __ATOMIC_RELAXED)); }
inline void Store(uint8_t* base, uint32_t address, uint32_t v) {
  __atomic_store_n(At(base, address), Swap(v), __ATOMIC_RELAXED);
}
// Modes 1-3 (diagnostics) put a lock around the game's atomics: those runs keep the game's own code.
inline bool PlainAtomics() { return rex::thread::guest_atomic_lock_mode == 0; }

RandomSlot g_random[kSlots];
std::atomic<uint32_t> g_random_epoch{0};
}  // namespace

extern "C" REX_FUNC(sub_82BE1FA8) {
  static const uint32_t batch = uint32_t(std::clamp(REXCVAR_GET(fnxf_xiii_2_random_batch), 0, int(kMaxBatch)));
  if (batch && PlainAtomics()) [[likely]] {
    const uint32_t generator = ctx.r3.u32;
    if (RandomSlot* const s = SlotOf(g_random, ctx.r13.u32)) [[likely]] {
      const uint32_t epoch = g_random_epoch.load(std::memory_order_relaxed);
      uint32_t word;
      bool have = s->next < s->count && s->generator == generator && s->epoch == epoch;
      if (have) [[likely]]
        word = Swap(s->words[s->next++]);
      else
        have = TakeRandom(s, generator, epoch, At(base, generator), At(base, Load(base, generator + 2496)), batch, word);
      if (have) [[likely]] {
        // Temper(word), with every register the game's code leaves (two callers may still read r4 or r10).
        ctx.r9.u64 = word;
        ctx.r8.u64 = word >> 11;
        ctx.r7.u64 = word ^ (word >> 11);
        ctx.r6.u64 = ctx.r7.u32 & 0xFF3A58ADu;
        ctx.r5.u64 = ctx.r6.u32 << 7;
        ctx.r4.u64 = ctx.r5.u32 ^ ctx.r7.u32;
        // The game's two wrapped masks also leave a copy in r3's upper half.
        const uint64_t t = (ctx.r4.u32 << 15) & 0xFFC60000u;
        const uint64_t y = ((t << 32 | t) & 0xFFFFFFFFEFFFFFFFull) ^ ctx.r4.u64;
        ctx.r10.u64 = uint32_t(y) >> 18;
        ctx.r3.u64 = ctx.r10.u64 ^ y;
        return;
      }
    }
  }
  __imp__sub_82BE1FA8(ctx, base);
}

// The generator seeded again: the numbers the threads still have are the old table's.
extern "C" REX_FUNC(sub_82BE2150) {
  __imp__sub_82BE2150(ctx, base);
  g_random_epoch.fetch_add(1, std::memory_order_release);
}

// sub_82886250, called by its hook in fnxf_xiii_2_job_diag.cpp.
void FnxfTakeJob(PPCContext& __restrict ctx, uint8_t* base) {
  static const bool native = REXCVAR_GET(fnxf_xiii_2_native_job_queue);
  if (!native || !PlainAtomics()) {
    __imp__sub_82886250(ctx, base);
    return;
  }
  ctx.r3.u64 = TakeJob(
      ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, [base](uint32_t a) { return At(base, a); },
      [](uint32_t n) {
        // The lock is held for some 20 instructions; much longer means its holder is off its core.
        if (n % 256 == 0)
          RexSpinYield();
        else
#if defined(__aarch64__)
          __asm__ __volatile__("isb");
#else
          std::atomic_signal_fence(std::memory_order_seq_cst);
#endif
      });
}

// sub_82886578(scheduler, first level, last level, argument), called by its hook in fnxf_xiii_2_job_diag.cpp:
//   per level: wake the workers that have jobs, run jobs from my own list and the shared one, wait for the workers.
void FnxfDispatchJobs(PPCContext& __restrict ctx, uint8_t* base) {
  static const bool native = REXCVAR_GET(fnxf_xiii_2_native_job_wait);
  if (!native || !PlainAtomics()) {
    __imp__sub_82886578(ctx, base);
    return;
  }
  const uint32_t scheduler = ctx.r3.u32, argument = ctx.r6.u32;
  const int32_t last = ctx.r5.s32;
  int32_t level = ctx.r4.s32;
  const uint32_t caller_r1 = ctx.r1.u32;
  Store(base, caller_r1 - 160, caller_r1);
  ctx.r1.u64 = caller_r1 - 160;
  Store(base, Load(base, scheduler + 20), Load(base, argument));
  uint32_t* const busy = At(base, scheduler + 28);
  for (; level <= last; ++level) {
    ctx.r4.s64 = level;
    ctx.r3.u64 = Load(base, scheduler + 12);
    ctx.lr = 0x828865BC;
    sub_82886310(ctx, base);
    const uint32_t have = ctx.r3.u32;
    if (have == 0) continue;
    if (have != 1) {
      Store(base, scheduler + 24, uint32_t(level));
      __atomic_fetch_or(busy, Swap(have & ~1u), __ATOMIC_SEQ_CST);
      std::atomic_thread_fence(std::memory_order_seq_cst);
      for (uint32_t worker = 1; worker < 4; ++worker) {
        if (!(have >> worker & 1)) continue;
        ctx.r3.u64 = Load(base, Load(base, scheduler + 16) + worker * 40 + 32);
        ctx.lr = 0x82886624;
        sub_82B620F0(ctx, base);
      }
    }
    for (int32_t list = 0;;) {
      ctx.r5.s64 = list;
      ctx.r3.u64 = Load(base, scheduler + 12);
      ctx.r4.s64 = level;
      ctx.lr = 0x82886644;
      sub_82886250(ctx, base);
      const uint32_t node = ctx.r3.u32;
      if (node) {
        const uint32_t run = Load(base, scheduler + 32);
        ctx.r4.u64 = node;
        ctx.r5.u64 = argument;
        ctx.r3.s64 = 0;
        ctx.lr = 0x82886664;
        if (run == 0x8290FC60u) [[likely]]
          sub_8290FC60(ctx, base);
        else
          rex::runtime::ResolveIndirectFunction(run)(ctx, base);
        continue;
      }
      if (list == -1) break;
      list = -1;
    }
    if (have != 1) {
      std::atomic_thread_fence(std::memory_order_seq_cst);
      while (__atomic_load_n(busy, __ATOMIC_ACQUIRE) != 0) {
        ctx.lr = 0x828866B8;
        sub_82886D50(ctx, base);
      }
    }
  }
  Store(base, scheduler + 24, uint32_t(-1));
  ctx.r1.u64 = caller_r1;
}
