#include "GameThread.h"

#include "Game.h"

#include <windows.h>

#include <atomic>
#include <cstring>

namespace cmf::thread {
namespace {
// The engine's event runner: a 5-byte "jmp implementation" thunk with one
// caller, on the game thread. Our redirect replaces only the jump's target.
constexpr uint32_t kRunnerThunkRva = 0x1015560, kRunnerRva = 0x10154D0;
constexpr uint64_t kMinTickMs = 15; // the runner may be called many times a frame

Callback g_callback = nullptr;
uint8_t *g_stub = nullptr;
uint64_t *g_stubTarget = nullptr; // inside the stub: where it jumps on to
std::atomic<uint64_t> g_lastTick{0};
std::atomic<bool> g_inside{false};

void OnRunner() {
  const uint64_t now = GetTickCount64();
  if (now - g_lastTick.load(std::memory_order_relaxed) < kMinTickMs) return;
  if (g_inside.exchange(true)) return;
  g_lastTick.store(now, std::memory_order_relaxed);
  if (g_callback != nullptr) g_callback();
  g_inside.store(false);
}

// Memory within reach of a rel32 from `origin`.
uint8_t *AllocateNear(uintptr_t origin, size_t size) {
  SYSTEM_INFO info;
  GetSystemInfo(&info);
  const uintptr_t step = info.dwAllocationGranularity;
  const uintptr_t reach = 0x70000000;
  for (uintptr_t at = (origin - reach) & ~(step - 1); at < origin + reach; at += step) {
    if (at < 0x10000) continue;
    void *p = VirtualAlloc(reinterpret_cast<void *>(at), size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (p != nullptr) return static_cast<uint8_t *>(p);
  }
  return nullptr;
}

// Saves every register a caller may keep live across the call (the game is
// built with whole-program optimisation), calls OnRunner, restores them and
// jumps on to the address stored behind the code.
bool BuildStub(uintptr_t thunk) {
  static const uint8_t kHead[] = {0x9C, 0x50, 0x51, 0x52, 0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53, // pushfq; push rax rcx rdx r8-r11
                                  0x48, 0x81, 0xEC, 0x88, 0x00, 0x00, 0x00};                             // sub rsp, 88h
  static const uint8_t kTail[] = {0x48, 0x81, 0xC4, 0x88, 0x00, 0x00, 0x00,                               // add rsp, 88h
                                  0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58, 0x5A, 0x59, 0x58, 0x9D, // pop r11-r8 rdx rcx rax; popfq
                                  0xFF, 0x25, 0x00, 0x00, 0x00, 0x00};                                    // jmp [rip+0]
  g_stub = AllocateNear(thunk, 256);
  if (g_stub == nullptr) return false;
  uint8_t *p = g_stub;
  std::memcpy(p, kHead, sizeof(kHead));
  p += sizeof(kHead);
  for (uint8_t i = 0; i < 6; ++i) { // movups [rsp+20h+16*i], xmm_i
    const uint8_t save[] = {0x0F, 0x11, static_cast<uint8_t>(0x44 | (i << 3)), 0x24, static_cast<uint8_t>(0x20 + 16 * i)};
    std::memcpy(p, save, sizeof(save));
    p += sizeof(save);
  }
  *p++ = 0x48; // mov rax, OnRunner
  *p++ = 0xB8;
  const uint64_t handler = reinterpret_cast<uint64_t>(&OnRunner);
  std::memcpy(p, &handler, 8);
  p += 8;
  *p++ = 0xFF; // call rax
  *p++ = 0xD0;
  for (uint8_t i = 0; i < 6; ++i) { // movups xmm_i, [rsp+20h+16*i]
    const uint8_t load[] = {0x0F, 0x10, static_cast<uint8_t>(0x44 | (i << 3)), 0x24, static_cast<uint8_t>(0x20 + 16 * i)};
    std::memcpy(p, load, sizeof(load));
    p += sizeof(load);
  }
  std::memcpy(p, kTail, sizeof(kTail));
  p += sizeof(kTail);
  g_stubTarget = reinterpret_cast<uint64_t *>(p);
  FlushInstructionCache(GetCurrentProcess(), g_stub, 256);
  return true;
}

// Where the thunk's jump goes now, or 0 when it is not a jump.
uintptr_t ThunkTarget(uintptr_t thunk) {
  uint8_t opcode = 0;
  int32_t rel = 0;
  if (!Read(thunk, opcode) || opcode != 0xE9 || !Read(thunk + 1, rel)) return 0;
  return thunk + 5 + static_cast<intptr_t>(rel);
}

bool PointThunkAtStub(uintptr_t thunk) {
  const intptr_t rel = reinterpret_cast<intptr_t>(g_stub) - static_cast<intptr_t>(thunk + 5);
  if (rel != static_cast<int32_t>(rel)) return false;
  DWORD old = 0;
  if (!VirtualProtect(reinterpret_cast<void *>(thunk), 5, PAGE_EXECUTE_READWRITE, &old)) return false;
  // One locked store: the game thread may be running through the jump.
  InterlockedExchange(reinterpret_cast<volatile LONG *>(thunk + 1), static_cast<LONG>(rel));
  VirtualProtect(reinterpret_cast<void *>(thunk), 5, old, &old);
  FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void *>(thunk), 5);
  return true;
}
} // namespace

bool Install(Callback callback) {
  const uintptr_t thunk = At(kRunnerThunkRva);
  const uintptr_t target = thunk ? ThunkTarget(thunk) : 0;
  if (!target) return false;
  g_callback = callback;
  if (g_stub == nullptr && !BuildStub(thunk)) return false;
  if (target == reinterpret_cast<uintptr_t>(g_stub)) return true;
  *g_stubTarget = target;
  return PointThunkAtStub(thunk);
}

void Watch() {
  const uintptr_t thunk = At(kRunnerThunkRva);
  if (!thunk || g_stub == nullptr) return;
  // Another mod that took its own hook out wrote the game's bytes back, and
  // ours went with them. A hook put in on top of ours still runs through us
  // and is left alone.
  if (ThunkTarget(thunk) == At(kRunnerRva)) {
    *g_stubTarget = At(kRunnerRva);
    if (PointThunkAtStub(thunk)) Log("game thread: redirect put back");
  }
}

} // namespace cmf::thread
