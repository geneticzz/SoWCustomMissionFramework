// The framework's entry point: reads the mission files, keeps the pause
// menu's "Custom Missions" screen and the world markers in step with them and
// starts what the player picks.
#include "Files.h"
#include "Game.h"
#include "GameDb.h"
#include "GameThread.h"
#include "Markers.h"
#include "Mission.h"
#include "PauseMenu.h"
#include "World.h"

#include <windows.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {
using namespace cmf;
namespace fs = std::filesystem;

constexpr uint64_t kScanMs = 2000, kCommandMs = 500, kMenuStepMs = 300;
// The menu waits this long after a save is loaded: another mod's menu hooks
// must be in before ours (one of them only goes in over the game's untouched
// string table).
constexpr uint64_t kSettleMs = 8000;
// The pause menu writes its entries in capitals.
constexpr const wchar_t *kMenuEntry = L"CUSTOM MISSIONS", *kMenuTitle = L"Custom Missions";
// What a menu item does: a mission's place in g_missions, or one of these.
// kActHost - n is the Hosts tab's item n.
enum : int { kActNone = -1, kActReinforce = -2, kActAbandon = -3, kActLog = -4, kActHost = -1000 };

std::vector<MissionDef> g_missions; // those of the Missions folder itself first, then pack by pack
std::wstring g_stamp;   // the mission folder as last read: names and write times
Settings g_settings;
std::wstring g_settingsStamp = L"unread";
Progress g_progress;    // how often each mission was finished
bool g_progressRead = false;
bool g_menuStale = true;
std::vector<int> g_menuActs; // what each item of the menu does, counted through all tabs
int g_picked = kActNone;     // what to do once the menus are closed
bool g_pickedFromMenu = false;
bool g_wasRunning = false, g_keyHeld = false;
std::string g_notice;   // why the last pick did not start
// The Hosts tab: the game's missions of this region a mission can run on, and
// the one the player picked for every mission started from now on.
std::vector<std::string> g_hosts;
std::string g_host;
uintptr_t g_hostRegion = 0;
uintptr_t g_player = 0;
uint64_t g_playerSince = 0, g_nextScan = 0, g_nextCommand = 0, g_nextMenuStep = 0;

std::string ReadFile(const fs::path &path) {
  std::ifstream in(path, std::ios::binary);
  std::ostringstream text;
  text << in.rdbuf();
  return text.str();
}

// SoWCustomMissionFramework.ini and .progress.txt next to the DLL.
void ReadSettings() {
  const fs::path path = Folder() + L"SoWCustomMissionFramework.ini";
  std::error_code error;
  const std::wstring stamp = fs::exists(path, error) ? std::to_wstring(fs::last_write_time(path, error).time_since_epoch().count())
                                                     : std::wstring();
  if (stamp != g_settingsStamp) {
    g_settingsStamp = stamp;
    g_settings = ParseSettings(stamp.empty() ? std::string() : ReadFile(path));
    for (const std::string &wrong : g_settings.errors) Log("SoWCustomMissionFramework.ini: %s", wrong.c_str());
    if (!stamp.empty()) Log("settings read: reinforcements on key %d, the Hosts tab lists %s", g_settings.reinforceKey,
                            g_settings.allHosts ? "every kind of mission" : "outposts and forts");
    g_menuStale = true;
  }
  if (!g_progressRead) {
    g_progressRead = true;
    g_progress = ParseProgress(ReadFile(Folder() + L"SoWCustomMissionFramework.progress.txt"));
  }
}

void SaveProgress() {
  std::ofstream(fs::path(Folder() + L"SoWCustomMissionFramework.progress.txt"), std::ios::binary) << FormatProgress(g_progress);
}

// The mission a `requires` line means: of that file name, in the same pack first.
const MissionDef *Needed(const MissionDef &def) {
  const MissionDef *found = nullptr;
  for (const MissionDef &other : g_missions)
    if (_stricmp(other.file.c_str(), def.needs.c_str()) == 0 && (found == nullptr || other.pack == def.pack)) found = &other;
  return found;
}

bool Locked(const MissionDef &def) {
  const MissionDef *needed = def.needs.empty() ? nullptr : Needed(def);
  return needed != nullptr && g_progress.count(needed->Key()) == 0;
}

// Reads the folder again when a file was added, removed or saved: the
// missions in it, and those of each folder in it (a pack).
void Scan() {
  std::vector<std::pair<std::wstring, fs::path>> files; // pack, file
  std::wstring stamp;
  std::error_code error;
  for (const fs::directory_entry &entry : fs::directory_iterator(Folder() + L"Missions", error)) {
    if (entry.path().extension() == L".mission") files.emplace_back(L"", entry.path());
    if (!entry.is_directory(error)) continue;
    for (const fs::directory_entry &inner : fs::directory_iterator(entry.path(), error))
      if (inner.path().extension() == L".mission") files.emplace_back(entry.path().filename().wstring(), inner.path());
  }
  std::sort(files.begin(), files.end());
  for (const auto &[pack, file] : files)
    stamp += pack + L'/' + file.filename().wstring() + L'|' +
             std::to_wstring(fs::last_write_time(file, error).time_since_epoch().count()) + L'\n';
  if (stamp == g_stamp) return;
  g_stamp = stamp;
  markers::Reset();
  g_missions.clear();
  for (const auto &[pack, file] : files) {
    MissionDef def = ParseMission(ReadFile(file), Narrow(file.filename().wstring()));
    def.pack = Narrow(pack);
    mission::Validate(def);
    g_missions.push_back(std::move(def));
  }
  for (MissionDef &def : g_missions) {
    if (!def.needs.empty() && Needed(def) == nullptr)
      def.errors.push_back("it requires " + def.needs + ", and no mission file has that name");
    for (const std::string &wrong : def.errors) Log("%s: %s", def.Key().c_str(), wrong.c_str());
  }
  Log("%zu mission file(s) read from the Missions folder", g_missions.size());
  g_menuStale = true;
}

std::string KeyName(int key) {
  if (key >= VK_F1 && key <= VK_F12) return "F" + std::to_string(key - VK_F1 + 1);
  return key ? std::string(1, static_cast<char>(key)) : std::string();
}

// DE_SC_OP1_KillSpearmen reads "Outpost 1: Kill Spearmen".
std::wstring HostLabel(const std::string &name) {
  std::string rest = name, place;
  if (const size_t cut = rest.find("_SC_"); cut != std::string::npos) rest = rest.substr(cut + 4);
  if (rest.size() > 3 && rest.starts_with("OP") && rest[2] >= '0' && rest[2] <= '9' && rest.find('_') != std::string::npos) {
    place = "Outpost " + rest.substr(2, rest.find('_') - 2) + ": ";
    rest = rest.substr(rest.find('_') + 1);
  } else if (rest.starts_with("F_")) {
    place = "Fort: ";
    rest = rest.substr(2);
  }
  std::string words;
  for (size_t i = 0; i < rest.size(); ++i) {
    const char c = rest[i];
    const bool upper = c >= 'A' && c <= 'Z', lowerBefore = i > 0 && rest[i - 1] >= 'a' && rest[i - 1] <= 'z';
    if (c == '_' || (upper && lowerBefore)) words += ' ';
    if (c != '_') words += c;
  }
  return Widen(place + words);
}

// The mission as it is started: with the host picked in the menu, when one
// is, and without rewards that were given already.
MissionDef AsStarted(const MissionDef &def) {
  MissionDef out = def;
  if (def.once && g_progress.count(def.Key())) {
    out.mirian = out.bonusMirian = 0;
    out.rewardItems.clear();
  }
  // The game's mission has goals of its own, so one with stages stays as written.
  if (g_host.empty() || def.Stages() > 1) return out;
  if (def.hostQuest.empty()) {
    // Written to stand alone: it keeps its own rule and count on the host.
    out.ownRule = true;
    out.count = def.Target();
    out.region.clear();
    out.placeQuest.clear();
  }
  out.hostQuest = g_host;
  return out;
}

// With `textsOnly` (a menu is up) the screen keeps its buttons and only gets
// new texts.
void PublishMenu(bool textsOnly) {
  if (!textsOnly) {
    g_hostRegion = world::RegionRecord();
    g_hosts = mission::Hosts(g_settings.allHosts);
    if (std::find(g_hosts.begin(), g_hosts.end(), g_host) == g_hosts.end()) g_host.clear();
  }
  std::vector<menu::Tab> tabs(1, menu::Tab{L"Missions", {}});
  std::vector<std::vector<int>> acts(1); // per tab
  std::vector<menu::Item> hosts;
  hosts.push_back({g_host.empty() ? L"> As the mission file says" : L"As the mission file says",
                   L"Every mission runs where its file puts it. Pick one of the game's missions below to run your "
                   L"missions there instead: you are taken to it, it brings its own enemies and its chief."});
  for (const std::string &host : g_hosts)
    hosts.push_back({(host == g_host ? L"> " : L"") + HostLabel(host),
                     Widen("Missions you start from now on run on the game's " + host +
                           ". It stays picked until you leave the region or pick another.")});
  for (size_t i = 0; i < g_missions.size(); ++i) {
    const MissionDef &def = g_missions[i];
    const bool good = def.errors.empty(), locked = good && Locked(def);
    std::string help = !good    ? "This mission cannot start: " + def.errors.front()
                       : locked ? "Locked: finish " + (Needed(def)->name.empty() ? def.needs : Needed(def)->name) + " first. "
                                : std::string();
    if (good) help += def.desc.empty() ? def.objective : def.desc;
    if (good && !help.empty() && help.back() != '.' && help.back() != '!' && help.back() != '?') help += '.';
    if (good && def.Stages() > 1) help += " " + std::to_string(def.Stages()) + " stages.";
    if (good && def.mirian > 0) help += " Reward: " + std::to_string(def.mirian) + " Mirian" + (def.once ? ", the first time." : ".");
    if (good && def.bonusTime > 0)
      help += " Done within " + std::to_string(def.bonusTime) + " seconds: " + std::to_string(def.bonusMirian) + " more.";
    if (good && !def.region.empty()) help += " Its marker is in " + def.region + ".";
    if (good && !def.placeQuest.empty()) help += " It starts where the game's " + def.placeQuest + " does.";
    if (good && !g_host.empty() && def.Stages() == 1)
      help += " It runs on the game's " + g_host + ", picked in the Hosts tab.";
    else if (good && !def.hostQuest.empty())
      help += " It runs on the game's " + def.hostQuest + ".";
    if (const auto done = g_progress.find(def.Key()); done != g_progress.end())
      help += " Finished " + std::to_string(done->second) + (done->second == 1 ? " time." : " times.");
    if (!def.author.empty()) help += " By " + def.author + ".";
    // A pack has its own tab, named like its folder.
    size_t tab = 0;
    if (!def.pack.empty()) {
      const std::wstring title = Widen(def.pack);
      tab = static_cast<size_t>(std::find_if(tabs.begin() + 1, tabs.end(), [&](const menu::Tab &t) { return t.title == title; }) - tabs.begin());
      if (tab == tabs.size()) {
        tabs.push_back({title, {}});
        acts.emplace_back();
      }
    }
    tabs[tab].items.push_back({(locked ? L"[Locked] " : L"") + Widen(def.name.empty() ? def.file : def.name), Widen(help)});
    acts[tab].push_back(static_cast<int>(i));
  }
  const std::string key = KeyName(g_settings.reinforceKey);
  tabs[0].items.push_back({L"Call reinforcements",
                           Widen("Brings the next group of the running mission's reinforcements to your side." +
                                 (key.empty() ? std::string() : " " + key + " does the same while you play.") +
                                 " Groups left to call: " + std::to_string(mission::Current().reinforcements) + ".")});
  tabs[0].items.push_back({L"Abandon mission", Widen("Fails the mission that is running. " + g_notice + " Last result: " + mission::Current().last)});
  tabs[0].items.push_back({L"Log my position", L"For mission authors: writes the line that puts a mission's marker where you stand into "
                                               L"SoWCustomMissionFramework.log."});
  acts[0].insert(acts[0].end(), {kActReinforce, kActAbandon, kActLog});
  tabs.push_back({L"Hosts", hosts});
  acts.emplace_back();
  for (size_t i = 0; i < hosts.size(); ++i) acts.back().push_back(kActHost - static_cast<int>(i));
  // A publish that failed has logged why; it is not tried again until the
  // mission list or the last result changes. One that only waits for the menu
  // to close is.
  const bool done = menu::Publish(kMenuEntry, kMenuTitle, tabs, textsOnly);
  if (done) {
    g_menuActs.clear();
    for (const std::vector<int> &tab : acts) g_menuActs.insert(g_menuActs.end(), tab.begin(), tab.end());
  }
  g_menuStale = textsOnly && !done;
}

// A pick in the Hosts tab: the menu stays up.
void PickHost(size_t item) {
  g_host = item == 0 || item > g_hosts.size() ? std::string() : g_hosts[item - 1];
  Log("host for the missions started from now on: %s", g_host.empty() ? "as the mission file says" : g_host.c_str());
  PublishMenu(true);
}

void StartMission(const MissionDef &def, bool travel) {
  const std::string wrong = Locked(def) ? "it is locked until " + def.needs + " is finished" : mission::Start(AsStarted(def), travel);
  g_notice = wrong.empty() ? std::string() : def.file + " did not start: " + wrong + ".";
  Log("start %s: %s", def.file.c_str(), wrong.empty() ? "started" : wrong.c_str());
  g_menuStale = true;
}

void LogPosition() {
  world::Position at{};
  if (world::PlayerPosition(at))
    Log("where you stand: marker %s %.0f %.0f %.0f", world::Region().c_str(), at[0], at[1], at[2]);
}

void Reinforce() {
  Log("reinforcements: %s", mission::Reinforce().c_str());
  g_menuStale = true; // the menu says how many groups are left
}

// True while the key is held and the game is the window in front.
bool KeyDown(int key) {
  DWORD process = 0;
  GetWindowThreadProcessId(GetForegroundWindow(), &process);
  return process == GetCurrentProcessId() && (GetAsyncKeyState(key) & 0x8000) != 0;
}

// A pick from the menu (the player is taken to the mission's spot), or a
// marker the player walked into.
void Act(int act, bool fromMenu) {
  if (act >= 0 && static_cast<size_t>(act) < g_missions.size())
    StartMission(g_missions[static_cast<size_t>(act)], fromMenu);
  else if (act == kActReinforce)
    Reinforce();
  else if (act == kActAbandon)
    mission::Fail();
  else if (act == kActLog)
    LogPosition();
}

// SoWCustomMissionFramework.cmd.txt next to the DLL, for mission authors and
// tests: one command a line, the file is deleted once read.
void Commands() {
  const fs::path path = Folder() + L"SoWCustomMissionFramework.cmd.txt";
  std::error_code error;
  if (!fs::exists(path, error)) return;
  std::istringstream lines(ReadFile(path));
  fs::remove(path, error);
  for (std::string line; std::getline(lines, line);) {
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
    const size_t space = line.find(' ');
    const std::string verb = line.substr(0, space), rest = space == std::string::npos ? "" : line.substr(space + 1);
    Log("command: %s", line.c_str());
    if (verb == "start") {
      const auto def = std::find_if(g_missions.begin(), g_missions.end(),
                                    [&](const MissionDef &m) { return m.file == rest || m.Key() == rest; });
      if (def != g_missions.end())
        StartMission(*def, true);
      else
        Log("no mission file called %s", rest.c_str());
    } else if (verb == "fail") {
      mission::Fail();
    } else if (verb == "reinforce") {
      Reinforce();
    } else if (verb == "list") {
      const auto records = db::Records(rest.c_str());
      for (const auto &[name, record] : records) Log("  %s", name.c_str());
      Log("%zu named records in %s", records.size(), rest.c_str());
    } else if (verb == "status") {
      const mission::Status status = mission::Current();
      Log("running %d (%s), state %d, progress %d of %d, menu depth %d, last: %s", status.running, status.name.c_str(),
          status.state, status.progress, status.target, menu::Depth(), status.last.c_str());
      LogPosition();
    } else if (verb == "places") {
      // Where the game's own quests start in this region: names for `place`.
      auto places = mission::Places();
      std::sort(places.begin(), places.end());
      for (const auto &[name, at] : places) Log("  place %s   (%.0f %.0f %.0f)", name.c_str(), at[0], at[1], at[2]);
      Log("%zu quests of the game have a place in %s", places.size(), world::Region().c_str());
    } else if (verb == "icon") {
      // A marker of that type where the player stands, to look at. It stays
      // until the region is left.
      world::Position at{};
      const bool placed = world::PlayerPosition(at) && markers::Create(rest.c_str(), at, "CMF_IconPreview");
      Log("icon %s: %s", rest.c_str(), placed ? "placed where you stand" : "the engine did not create it");
    }
  }
}

void OnGameThread() {
  if (!db::Ready()) return;
  const uint64_t now = GetTickCount64();
  const uintptr_t player = world::Player();
  if (player != g_player) {
    g_player = player;
    g_playerSince = now;
  }
  const bool inWorld = player && now - g_playerSince >= kSettleMs;

  mission::Tick();
  const bool running = mission::Running();
  if (g_wasRunning && !running) {
    g_menuStale = true; // the last result changed
    if (const mission::Status ended = mission::Current(); ended.lastWon) {
      ++g_progress[ended.lastKey];
      SaveProgress();
    }
  }
  g_wasRunning = running;

  const bool key = g_settings.reinforceKey != 0 && KeyDown(g_settings.reinforceKey);
  if (key && !g_keyHeld && running && menu::Depth() == 0) Reinforce();
  g_keyHeld = key;

  if (const int clicked = menu::ConsumeClicked(); clicked >= 0 && static_cast<size_t>(clicked) < g_menuActs.size()) {
    const int act = g_menuActs[static_cast<size_t>(clicked)];
    if (act <= kActHost) {
      PickHost(static_cast<size_t>(kActHost - act));
    } else {
      g_picked = act;
      g_pickedFromMenu = true;
    }
  }
  const int reached = markers::Tick(g_missions, player && !running);
  if (reached >= 0 && g_picked == kActNone && inWorld && menu::Depth() == 0) {
    g_picked = reached;
    g_pickedFromMenu = false;
  }
  if (g_picked != kActNone) {
    if (now < g_nextMenuStep) return; // the menu animates between layers
    if (menu::Depth() > 0) {
      menu::PopLayer();
      g_nextMenuStep = now + kMenuStepMs;
      return;
    }
    Act(g_picked, g_pickedFromMenu);
    g_picked = kActNone;
  }
  if (now >= g_nextCommand) {
    g_nextCommand = now + kCommandMs;
    Commands();
  }
  if (now >= g_nextScan) {
    g_nextScan = now + kScanMs;
    if (const int was = world::RaiseAiLimit()) Log("the game's limit of %d characters in the world is now 255", was);
    ReadSettings();
    if (!mission::Running()) Scan();
    if (world::RegionRecord() != g_hostRegion) g_menuStale = true; // another region has other hosts
    if (inWorld && g_menuStale) PublishMenu(menu::Depth() > 0);
  }
}

DWORD WINAPI Worker(LPVOID) {
  Log("SoW Custom Mission Framework " CMF_VERSION);
  LogAddresses();
  // The game's code may not be in place yet this early.
  bool installed = false;
  for (int attempt = 0; attempt < 60 && !(installed = thread::Install(OnGameThread)); ++attempt) Sleep(1000);
  Log("game thread: %s", installed ? "ready" : "the game's event runner was not found, the framework stays off");
  while (installed) {
    Sleep(1000);
    thread::Watch();
  }
  return 0;
}
} // namespace

BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(module);
    cmf::Init(module);
    if (const HANDLE worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr)) CloseHandle(worker);
  }
  return TRUE;
}
