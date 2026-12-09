#include "Game.h"

#include "PatternScan.h"

#include <windows.h>

#include <share.h>

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <mutex>
#include <vector>

namespace cmf {
namespace {
constexpr unsigned long long kSteamImageSize = 0x73FD000; // the build the addresses were written for

// Sorted by Steam address, as the generator writes them.
constexpr SOWPatterns::Row kRows[] = {
#include "AddressPatterns.inc"
};

HMODULE g_self = nullptr;
std::mutex g_logMutex;
FILE *g_log = nullptr;
std::mutex g_keepMutex;

const IMAGE_NT_HEADERS *Headers(const uint8_t *base) {
  return reinterpret_cast<const IMAGE_NT_HEADERS *>(base + reinterpret_cast<const IMAGE_DOS_HEADER *>(base)->e_lfanew);
}

// Every row, searched once. The search runs on a second mapping of the game's
// file, not on the running code: other mods may already have written their
// hooks into that, which would hide the patterns under them.
const std::vector<uint32_t> &Found() {
  static const std::vector<uint32_t> found = [] {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    const HMODULE fresh = LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_IMAGE_RESOURCE | LOAD_LIBRARY_AS_DATAFILE);
    const auto *base = fresh != nullptr
                           ? reinterpret_cast<const uint8_t *>(reinterpret_cast<uintptr_t>(fresh) & ~uintptr_t{3})
                           : reinterpret_cast<const uint8_t *>(GetModuleHandleW(nullptr));
    const IMAGE_NT_HEADERS *nt = Headers(base);
    const IMAGE_SECTION_HEADER *section = IMAGE_FIRST_SECTION(nt);
    std::vector<SOWPatterns::Section> sections;
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section) {
      const DWORD flags = section->Characteristics;
      const bool code = (flags & IMAGE_SCN_MEM_EXECUTE) != 0;
      sections.push_back({section->VirtualAddress, (std::min)(section->Misc.VirtualSize, section->SizeOfRawData), code,
                          (flags & IMAGE_SCN_MEM_READ) && !(flags & IMAGE_SCN_MEM_WRITE) && !code});
    }
    std::vector<uint32_t> result =
        SOWPatterns::ResolveImage(base, sections.data(), sections.size(), kRows, std::size(kRows));
    if (fresh != nullptr) FreeLibrary(fresh);
    return result;
  }();
  return found;
}

unsigned long long ImageSize() {
  static const unsigned long long size =
      Headers(reinterpret_cast<const uint8_t *>(GetModuleHandleW(nullptr)))->OptionalHeader.SizeOfImage;
  return size;
}

bool CopyGuarded(void *to, const void *from, size_t size) {
  __try {
    std::memcpy(to, from, size);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
} // namespace

void Init(void *selfModule) { g_self = static_cast<HMODULE>(selfModule); }

uintptr_t Base() {
  static const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
  return base;
}

const std::wstring &Folder() {
  static const std::wstring folder = [] {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(g_self, path, MAX_PATH);
    std::wstring text(path);
    const size_t slash = text.find_last_of(L"\\/");
    return slash == std::wstring::npos ? std::wstring() : text.substr(0, slash + 1);
  }();
  return folder;
}

uint32_t Rva(uint32_t steam) {
  // An address may have several rows (alternatives): the first that found a place.
  auto row = std::lower_bound(std::begin(kRows), std::end(kRows), steam,
                              [](const SOWPatterns::Row &r, uint32_t value) { return r.steam < value; });
  for (; row != std::end(kRows) && row->steam == steam; ++row) {
    const uint32_t found = Found()[static_cast<size_t>(row - std::begin(kRows))];
    if (found) return found;
  }
  return ImageSize() == kSteamImageSize ? steam : 0;
}

void LogAddresses() {
  const std::vector<uint32_t> &found = Found();
  size_t addresses = 0, ok = 0;
  for (size_t i = 0; i < found.size();) {
    const uint32_t steam = kRows[i].steam;
    bool any = false;
    for (; i < found.size() && kRows[i].steam == steam; ++i) any = any || found[i] != 0;
    ++addresses;
    if (any)
      ++ok;
    else
      Log("  no pattern match for address 0x%X", steam);
  }
  Log("game image size 0x%llX (%s); addresses found by pattern: %zu of %zu", ImageSize(),
      ImageSize() == kSteamImageSize ? "the Steam build" : "another build", ok, addresses);
}

void Log(const char *format, ...) {
  char text[1024];
  va_list args;
  va_start(args, format);
  std::vsnprintf(text, sizeof(text), format, args);
  va_end(args);
  SYSTEMTIME now;
  GetLocalTime(&now);
  std::lock_guard<std::mutex> lock(g_logMutex);
  if (g_log == nullptr) {
    const std::wstring path = Folder() + L"SoWCustomMissionFramework.log";
    g_log = _wfsopen(path.c_str(), L"w", _SH_DENYNO);
    if (g_log == nullptr) return;
  }
  std::fprintf(g_log, "%02u:%02u:%02u %s\n", now.wHour, now.wMinute, now.wSecond, text);
  std::fflush(g_log); // a crash right after must not eat the line
}

bool ReadBytes(uintptr_t address, void *out, size_t size) {
  return address != 0 && CopyGuarded(out, reinterpret_cast<const void *>(address), size);
}

bool WriteBytes(uintptr_t address, const void *in, size_t size) {
  return address != 0 && CopyGuarded(reinterpret_cast<void *>(address), in, size);
}

std::string ReadText(uintptr_t address, size_t limit) {
  std::string text;
  char c = 0;
  while (text.size() < limit && ReadBytes(address + text.size(), &c, 1) && c != 0) text.push_back(c);
  return text;
}

// ponytail: bump blocks that are never freed. The game keeps pointing into
// records and texts built here, also after the DLL is gone.
void *Keep(size_t bytes) {
  constexpr size_t kBlock = 256 * 1024;
  static uint8_t *block = nullptr;
  static size_t used = 0;
  bytes = (bytes + 15) & ~size_t{15};
  std::lock_guard<std::mutex> lock(g_keepMutex);
  if (bytes > kBlock) return VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
  if (block == nullptr || used + bytes > kBlock) {
    block = static_cast<uint8_t *>(VirtualAlloc(nullptr, kBlock, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    used = 0;
    if (block == nullptr) return nullptr;
  }
  void *p = block + used;
  used += bytes;
  return p;
}

const char *KeepText(std::string_view text) {
  auto *copy = static_cast<char *>(Keep(text.size() + 1));
  if (copy != nullptr) std::memcpy(copy, text.data(), text.size());
  return copy;
}

const wchar_t *KeepWide(std::wstring_view text) {
  auto *copy = static_cast<wchar_t *>(Keep((text.size() + 1) * sizeof(wchar_t)));
  if (copy != nullptr) std::memcpy(copy, text.data(), text.size() * sizeof(wchar_t));
  return copy;
}

std::wstring Widen(std::string_view utf8) {
  if (utf8.empty()) return {};
  const int size = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
  std::wstring wide(static_cast<size_t>(size > 0 ? size : 0), L'\0');
  if (size > 0) MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), wide.data(), size);
  return wide;
}

std::string Narrow(std::wstring_view wide) {
  if (wide.empty()) return {};
  const int size = WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
  std::string text(static_cast<size_t>(size > 0 ? size : 0), '\0');
  if (size > 0) WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), text.data(), size, nullptr, nullptr);
  return text;
}

} // namespace cmf
