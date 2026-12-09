#include "Strings.h"

#include "Game.h"
#include "Records.h"

#include <windows.h>

#include <atomic>
#include <iterator>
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
std::atomic<uintptr_t> g_table{0}; // the string table the game asks, seen in the hook
std::mutex g_setMutex;

const wchar_t *__fastcall Hook(uintptr_t self, uint32_t id, const char *key) {
  g_table.store(self, std::memory_order_relaxed);
  const size_t count = g_count.load(std::memory_order_acquire);
  for (size_t i = 0; i < count; ++i)
    if (g_texts[i].id.load(std::memory_order_relaxed) == id) {
      // A text that was taken away again leaves the answer to the game.
      if (const wchar_t *text = g_texts[i].text.load(std::memory_order_acquire)) return text;
      break;
    }
  const GetStringFn next = g_next.load(std::memory_order_acquire);
  return next != nullptr ? next(self, id, key) : L"";
}

const wchar_t *AskGuarded(GetStringFn next, uintptr_t table, uint32_t id, wchar_t *out, size_t room) {
  __try {
    const wchar_t *text = next(table, id, nullptr);
    size_t length = 0;
    for (; text != nullptr && length + 1 < room && text[length] != 0; ++length) out[length] = text[length];
    out[length] = 0;
    return out;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out[0] = 0;
    return out;
  }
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

void Unset(const char *key) {
  const uint32_t id = rec::NameHash(key);
  std::lock_guard<std::mutex> lock(g_setMutex);
  const size_t count = g_count.load(std::memory_order_acquire);
  for (size_t i = 0; i < count; ++i)
    if (g_texts[i].id.load(std::memory_order_relaxed) == id) g_texts[i].text.store(nullptr, std::memory_order_release);
}

std::wstring Stock(uint32_t id) {
  const GetStringFn next = g_next.load(std::memory_order_acquire);
  const uintptr_t table = g_table.load(std::memory_order_relaxed);
  wchar_t text[512];
  return next != nullptr && table ? std::wstring(AskGuarded(next, table, id, text, std::size(text))) : std::wstring();
}

} // namespace cmf::strings
