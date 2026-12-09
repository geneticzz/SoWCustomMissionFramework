#pragma once
// A quest marker in the world for every mission that names a place in the
// region the player is in. Walking into one starts its mission. The region
// map does not show them (docs/internals.md, "Markers"). Game thread only.
#include "MissionFile.h"
#include "World.h"

#include <vector>

namespace cmf::markers {

// Every pass. Keeps the markers in step with `missions`; none stand while
// `show` is false (no world yet, or a mission is running). Returns the index
// of the mission whose marker the player just walked into, or -1.
int Tick(const std::vector<MissionDef> &missions, bool show);
// The mission list changed: the markers are taken out and made again.
void Reset();
// Where a mission's marker stands in this region. False when it has none here.
bool Spot(size_t mission, world::Position &at);
// One marker of a type (a record name of Interface/NavMarkerTypes) at a
// place. 0 when the engine refused. It stays until the region is left; Tick
// does not look after it.
uintptr_t Create(const char *icon, const world::Position &at, const char *name);

} // namespace cmf::markers
