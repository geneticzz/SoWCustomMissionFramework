#include "Markers.h"

#include "Game.h"
#include "Mission.h"

#include <windows.h>

#include <algorithm>
#include <string>

namespace cmf::markers {
namespace {
constexpr float kStartRadius = 250.0f, kStartHeight = 300.0f; // centimetres
constexpr uint64_t kRetryMs = 3000;

struct Marker {
  size_t mission;
  uintptr_t object;
  world::Position at;
};
std::vector<Marker> g_markers;
// The world the markers were made for: another player or another region
// record means the engine took them away with the old one.
uintptr_t g_player = 0, g_region = 0;
uintptr_t g_vtable = 0;   // of the engine's NavMarker class, read from the first one made
bool g_placed = false;    // every marker of this world and this mission list is made
bool g_inside = true;     // the player has not stepped out of a marker since it last counted
uint64_t g_nextTry = 0;
int g_made = 0;

bool IsMarker(uintptr_t object) {
  uintptr_t vtable = 0;
  return g_vtable && Read(object, vtable) && vtable == g_vtable;
}

void RemoveAll() {
  for (const Marker &marker : g_markers)
    if (IsMarker(marker.object)) world::RemoveObject(marker.object);
  g_markers.clear();
  g_placed = false;
}

// Makes the markers that are not there yet. While a region loads the engine
// may still refuse; those are tried again.
void Place(const std::vector<MissionDef> &missions) {
  const std::string region = world::Region();
  g_placed = true;
  for (size_t i = 0; i < missions.size(); ++i) {
    const MissionDef &def = missions[i];
    if (!def.errors.empty()) continue;
    if (std::any_of(g_markers.begin(), g_markers.end(), [&](const Marker &marker) { return marker.mission == i; })) continue;
    // Its own spot in this region, or where one of the game's quests starts
    // (which only has a place in its own region).
    world::Position at = def.place;
    const std::string &quest = def.hostQuest.empty() ? def.placeQuest : def.hostQuest;
    if (quest.empty()) {
      if (def.region.empty() || _stricmp(def.region.c_str(), region.c_str()) != 0) continue;
    } else if (!mission::Place(quest, !def.hostQuest.empty(), at)) {
      // The game's quests get their objects late while a region loads, and a
      // quest of another region never has one here: looked up again, quietly.
      g_placed = false;
      continue;
    }
    const std::string name = "CMF_Marker_" + std::to_string(++g_made);
    const uintptr_t object = Create(def.icon.c_str(), at, name.c_str());
    if (object && !g_vtable) Read(object, g_vtable);
    Log("marker for %s in %s at %.0f %.0f %.0f: %s", def.file.c_str(), region.c_str(), at[0], at[1], at[2],
        object ? "placed" : "the engine did not create it (yet)");
    if (object)
      g_markers.push_back({i, object, at});
    else
      g_placed = false;
  }
  g_inside = true;
}
} // namespace

uintptr_t Create(const char *icon, const world::Position &at, const char *name) {
  return world::CreateObject("NavMarker", "Type", icon, at, name);
}

int Tick(const std::vector<MissionDef> &missions, bool show) {
  const uintptr_t player = world::Player(), region = player ? world::RegionRecord() : 0;
  if (player != g_player || region != g_region) {
    g_player = player;
    g_region = region;
    g_markers.clear();
    g_placed = false;
    g_nextTry = 0;
  }
  if (!player || !region) return -1;
  if (!show) {
    if (!g_markers.empty()) RemoveAll();
    g_placed = false;
    return -1;
  }
  if (const uint64_t now = GetTickCount64(); !g_placed && now >= g_nextTry) {
    g_nextTry = now + kRetryMs;
    Place(missions);
  }
  world::Position at{};
  if (g_markers.empty() || !world::PlayerPosition(at)) return -1;
  int hit = -1;
  for (const Marker &marker : g_markers) {
    const world::Position &place = marker.at;
    const float dx = at[0] - place[0], dy = at[1] - place[1], dz = at[2] - place[2];
    if (dx * dx + dz * dz < kStartRadius * kStartRadius && dy > -kStartHeight && dy < kStartHeight)
      hit = static_cast<int>(marker.mission);
  }
  if (hit < 0) {
    g_inside = false;
    return -1;
  }
  if (g_inside) return -1;
  g_inside = true;
  return hit;
}

void Reset() { RemoveAll(); }

bool Spot(size_t mission, world::Position &at) {
  for (const Marker &marker : g_markers)
    if (marker.mission == mission) {
      at = marker.at;
      return true;
    }
  return false;
}

} // namespace cmf::markers
