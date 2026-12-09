#include "Strings.h"

#include "Game.h"
#include "Records.h"

#include <windows.h>

#include <atomic>
#include <mutex>
#include <string>

namespace cmf::strings {
namespace {
constexpr uint32_t kStringTableVtableRva = 0x2008F70; // +0x48: GetString(self, id, key)
constexpr uint32_t kGetStringRva = 0x472010;         // the game's own GetString
constexpr uintptr_t kGetStringSlot = 0x48;
constexpr size_t kMaxTexts = 2048;

using GetStringFn = const wchar_t *(__fastcall *)(uintptr_t self, uint32_t id, const char *key);

struct Text {
  std::atomic<uint32_t> id{0};
  std::atomic<const wchar_t *> text{nullptr};
};
Text g_texts[kMaxTexts];
std::atomic<size_t> g_count{0};
std::atomic<GetStringFn> g_next{nullptr};
std::mutex g_setMutex;

const wchar_t *__fastcall Hook(uintptr_t self, uint32_t id, const char *key) {
  const size_t count = g_count.load(std::memory_order_acquire);
  for (size_t i = 0; i < count; ++i)
    if (g_texts[i].id.load(std::memory_order_relaxed) == id) return g_texts[i].text.load(std::memory_order_acquire);
  const GetStringFn next = g_next.load(std::memory_order_acquire);
  return next != nullptr ? next(self, id, key) : L"";
}

uintptr_t *Slot() {
  const uintptr_t vtable = At(kStringTableVtableRva);
  return vtable ? reinterpret_cast<uintptr_t *>(vtable + kGetStringSlot) : nullptr;
}

bool WriteSlot(uintptr_t *slot, uintptr_t value) {
  DWORD old = 0;
  if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &old)) return false;
  *slot = value;
  VirtualProtect(slot, sizeof(*slot), old, &old);
  return true;
}
} // namespace

bool EnsureHook() {
  uintptr_t *slot = Slot();
  uintptr_t current = 0;
  if (slot == nullptr || !Read(reinterpret_cast<uintptr_t>(slot), current) || !current) return false;
  const uintptr_t ours = reinterpret_cast<uintptr_t>(&Hook);
  if (current == ours) return true;
  // Once ours is in, anything else in the slot but the game's own function
  // is a hook put in over ours: it calls us, and going in again over it
  // would make the two call each other for ever.
  if (g_next.load() != nullptr && current != At(kGetStringRva)) return true;
  // Whatever answers now (the game, or another mod's hook) answers after us.
  g_next.store(reinterpret_cast<GetStringFn>(current), std::memory_order_release);
  return WriteSlot(slot, ours);
}

void Set(const char *key, std::wstring_view text) {
  const uint32_t id = rec::NameHash(key);
  const wchar_t *kept = KeepWide(text);
  if (kept == nullptr) return;
  std::lock_guard<std::mutex> lock(g_setMutex);
  const size_t count = g_count.load(std::memory_order_acquire);
  for (size_t i = 0; i < count; ++i)
    if (g_texts[i].id.load(std::memory_order_relaxed) == id) {
      g_texts[i].text.store(kept, std::memory_order_release);
      return;
    }
  if (count >= kMaxTexts) return;
  g_texts[count].id.store(id, std::memory_order_relaxed);
  g_texts[count].text.store(kept, std::memory_order_release);
  g_count.store(count + 1, std::memory_order_release);
}

} // namespace cmf::strings
