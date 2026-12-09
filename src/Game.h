#pragma once
// The game process: where its addresses are, safe reads, calls, the log.
// Addresses in the sources are the Steam build's (image base 0x140000000,
// written as offsets from it); Rva() finds each by its byte pattern, so other
// builds work where the pattern is found.
#include <cstdint>
#include <string>
#include <string_view>

namespace cmf {

// First call of all, from DllMain: the framework DLL's own module handle.
void Init(void *selfModule);

// The game module's base, and the framework DLL's own folder (with a
// trailing backslash).
uintptr_t Base();
const std::wstring &Folder();

// Where the Steam build's address is in this build, as an offset from Base().
// 0 when it was not found: every caller must treat that as "feature off".
uint32_t Rva(uint32_t steam);
inline uintptr_t At(uint32_t steam) {
  const uint32_t rva = Rva(steam);
  return rva ? Base() + rva : 0;
}
// How many patterns found their address, for the log line at start-up.
void LogAddresses();

// One line in SoWCustomMissionFramework.log (next to the DLL), flushed at once.
void Log(const char *format, ...);

// Reads and writes that survive a bad pointer.
bool ReadBytes(uintptr_t address, void *out, size_t size);
bool WriteBytes(uintptr_t address, const void *in, size_t size);
template <class T> bool Read(uintptr_t address, T &out) { return ReadBytes(address, &out, sizeof(T)); }
template <class T> bool Write(uintptr_t address, const T &value) { return WriteBytes(address, &value, sizeof(T)); }
// Text at a game pointer, at most `limit` bytes; empty when unreadable.
std::string ReadText(uintptr_t address, size_t limit = 256);

// A game function at a Steam address. The caller guards the call (SEH) and
// checks At(steam) first where the address may be missing.
template <class Result, class... Args> Result Call(uint32_t steam, Args... args) {
  return reinterpret_cast<Result(__fastcall *)(Args...)>(At(steam))(args...);
}

// Memory the game may keep pointing into: zeroed, never freed.
void *Keep(size_t bytes);
const char *KeepText(std::string_view text);
const wchar_t *KeepWide(std::wstring_view text);

std::wstring Widen(std::string_view utf8);
std::string Narrow(std::wstring_view wide);

} // namespace cmf
