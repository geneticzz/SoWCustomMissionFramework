// PauseMenu.cpp against a fake game: records, a menu manager and a button
// vtable of our own stand where the game's are. Builds on its own:
//   cl /std:c++20 /EHsc /W4 /I src tests\PauseMenuTests.cpp src\PauseMenu.cpp
#include "Game.h"
#include "GameDb.h"
#include "PauseMenu.h"
#include "Records.h"
#include "Strings.h"

#include <windows.h>

#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using cmf::rec::Get;
using cmf::rec::NameHash;
using cmf::rec::Record;
using cmf::rec::Values;

namespace {
int g_failed = 0;
#define CHECK(x)                                                                                                       \
  do {                                                                                                                 \
    if (!(x)) {                                                                                                        \
      std::printf("FAILED line %d: %s\n", __LINE__, #x);                                                               \
      ++g_failed;                                                                                                      \
    }                                                                                                                  \
  } while (0)

constexpr uint32_t kTabIcon = 0xA0831159, kNodeLabel = 0x9D7F6E1D;

// The fake game.
uintptr_t g_uiGlobal = 0;
uint8_t g_ui[128] = {}, g_menu[0x600] = {};
uintptr_t g_vtable[16] = {};
int g_pops = 0, g_pulses = 0, g_pulseKind = 0, g_sounds = 0, g_stockCalls = 0, g_foreignCalls = 0;
bool g_enabled = true;
uintptr_t g_foreignNext = 0;
using InputFn = uint8_t(__fastcall *)(uintptr_t, const uint16_t *);

void SetDepth(uint32_t depth) { std::memcpy(g_menu + 0x560, &depth, 4); }
uint8_t __fastcall FakePop(uintptr_t menu) {
  ++g_pops;
  --*reinterpret_cast<uint32_t *>(menu + 0x560);
  return 1;
}
void __fastcall FakePulse(uintptr_t, int kind) {
  ++g_pulses;
  g_pulseKind = kind;
}
void __fastcall FakeSound(uintptr_t) { ++g_sounds; }
uint8_t __fastcall FakeEnabled(uintptr_t) { return g_enabled; }
uint8_t __fastcall StockInput(uintptr_t, const uint16_t *) {
  ++g_stockCalls;
  return 7;
}
uint8_t __fastcall ForeignHook(uintptr_t self, const uint16_t *input) {
  ++g_foreignCalls;
  return reinterpret_cast<InputFn>(g_foreignNext)(self, input);
}

std::map<std::string, Record *> g_records; // "list:name"
std::map<std::string, std::wstring> g_texts;
std::string g_hidden; // a record the database says it lacks

struct Prop {
  uint32_t hash;
  std::vector<uint64_t> values;
};
Record *Make(const char *list, const char *name, const std::vector<Prop> &props) {
  auto *r = static_cast<Record *>(std::calloc(1, sizeof(Record)));
  size_t total = 0;
  for (const Prop &p : props) total += p.values.size();
  r->propertyCount = static_cast<uint8_t>(props.size());
  r->flags = cmf::rec::kSortedByFirstHash | cmf::rec::kNamed;
  r->descriptors = static_cast<uint8_t *>(std::calloc(props.size() + 1, 16));
  r->values = static_cast<uint64_t *>(std::calloc(total + 1, 8));
  r->name = name;
  uint16_t first = 0;
  for (size_t i = 0; i < props.size(); ++i) {
    const uint16_t count = static_cast<uint16_t>(props[i].values.size());
    uint8_t *d = r->descriptors + 16 * i;
    std::memcpy(d, &props[i].hash, 4);
    std::memcpy(d + 12, &count, 2);
    std::memcpy(d + 14, &first, 2);
    for (uint16_t k = 0; k < count; ++k) r->values[first + k] = props[i].values[k];
    first = static_cast<uint16_t>(first + count);
  }
  g_records[std::string(list) + ":" + name] = r;
  return r;
}

uint64_t P(const void *p) { return reinterpret_cast<uint64_t>(p); }
const Record *Ref(const Record *r, uint32_t hash) { return reinterpret_cast<const Record *>(Get(*r, hash).First()); }
std::string Text(const Record *r, uint32_t hash) {
  const uint64_t value = Get(*r, hash).First();
  return value ? reinterpret_cast<const char *>(value) : "";
}

struct Node {
  uintptr_t *vtable;
  uint8_t pad[32];
  uint64_t record;
};
static_assert(offsetof(Node, record) == 40);
// An input as the game hands it to a node: what it is, then the key that made it.
struct Input {
  uint16_t kind, pad;
  uint32_t device;
  uint8_t rest[16];
};
uint8_t Press(uint64_t record, uint16_t kind = 32, uint32_t device = 0) {
  Node node{g_vtable, {}, record};
  const Input input{kind, 0, device, {}};
  return reinterpret_cast<InputFn>(g_vtable[10])(reinterpret_cast<uintptr_t>(&node), &input.kind);
}
} // namespace

namespace cmf {
uintptr_t Base() { return reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)); }
uint32_t Rva(uint32_t steam) {
  uintptr_t at = 0;
  switch (steam) {
  case 0x26FFB08: at = reinterpret_cast<uintptr_t>(&g_uiGlobal); break;
  case 0x31A560: at = reinterpret_cast<uintptr_t>(&FakePop); break;
  case 0x1F8B420: at = reinterpret_cast<uintptr_t>(g_vtable); break;
  case 0x46F804: at = reinterpret_cast<uintptr_t>(&FakePulse); break;
  case 0x7459AC: at = reinterpret_cast<uintptr_t>(&FakeSound); break;
  }
  return at ? static_cast<uint32_t>(at - Base()) : 0;
}
void Log(const char *format, ...) {
  va_list args;
  va_start(args, format);
  std::vprintf(format, args);
  va_end(args);
  std::printf("\n");
}
bool ReadBytes(uintptr_t address, void *out, size_t size) {
  if (address == 0) return false;
  std::memcpy(out, reinterpret_cast<const void *>(address), size);
  return true;
}
void *Keep(size_t bytes) { return std::calloc(1, bytes); }
const char *KeepText(std::string_view text) {
  auto *copy = static_cast<char *>(Keep(text.size() + 1));
  std::memcpy(copy, text.data(), text.size());
  return copy;
}
namespace db {
uintptr_t Record(const char *list, const char *name) {
  const std::string key = std::string(list) + ":" + name;
  const auto it = g_records.find(key);
  return key == g_hidden || it == g_records.end() ? 0 : reinterpret_cast<uintptr_t>(it->second);
}
} // namespace db
namespace strings {
bool EnsureHook() { return true; }
void Set(const char *key, std::wstring_view text) { g_texts[key] = std::wstring(text); }
} // namespace strings
} // namespace cmf

int main() {
  using namespace cmf::menu;
  const uint32_t kBaseNodes = NameHash("BaseNodes"), kName = NameHash("Name"), kPaneDesc = NameHash("PaneDesc"),
                 kComponentData = NameHash("ComponentData"), kLayerToPush = NameHash("LayerToPush"),
                 kCreation = NameHash("CreationPredicates"), kEnabled = NameHash("EnabledPredicates"),
                 kDetailTree = NameHash("DetailTree"), kOverviewTree = NameHash("OverviewTree"),
                 kTitle = NameHash("StatusHeaderNameOverride");
  const uintptr_t stock = reinterpret_cast<uintptr_t>(&StockInput);
  g_vtable[8] = reinterpret_cast<uintptr_t>(&FakeEnabled);
  g_vtable[10] = stock;
  const uintptr_t menu = reinterpret_cast<uintptr_t>(g_menu);
  std::memcpy(g_ui + 80, &menu, sizeof(menu));
  g_uiGlobal = reinterpret_cast<uintptr_t>(g_ui);

  Record *labelSource = Make("labels", "Gamma", {{kName, {1}}, {kPaneDesc, {2}}});
  Record *buttonSource = Make("Interface/Menu/MenuTreeNode/ComponentButton", "Display_Gamma",
                              {{kComponentData, {P(labelSource)}},
                               {kCreation, {0xAAAA}},
                               {kEnabled, {0xBBBB}},
                               {kLayerToPush, {0xCCCC}}});
  Record *detailSource = Make("Interface/Menu/MenuTreeBase", "Options_DetailTree_Gameplay", {{kBaseNodes, {11, 12}}});
  Make("Interface/Menu/MenuTreeBase", "Options_OverviewTree", {{kBaseNodes, {21, 22, 23}}});
  Make("Interface/Menu/MenuTreeNode/Options", "Gameplay",
       {{kName, {3}}, {kDetailTree, {4}}, {kCreation, {}}, {kTabIcon, {5}}});
  Make("Interface/Menu/MenuLayer/Options", "OptionsLayer", {{kOverviewTree, {6}}, {kTitle, {7}}});
  Make("Interface/Menu/MenuTreeNode/GenericAction", "Root_Options",
       {{kNodeLabel, {8}}, {kLayerToPush, {9}}, {kTabIcon, {10}}});
  Record *tree = Make("Interface/Menu/MenuTreeBase", "MinorSelection", {{kBaseNodes, {31, 32, 33}}});
  Record *space = Make("Profile/Inputs/PC/Buttons", "KeySpace", {{NameHash("Device"), {32}}});
  Make("Profile/Commands", "MenuEnter", {{NameHash("PCKeyboard"), {P(space), 0}}, {NameHash("PCGamepad"), {0, 0}}});
  const uint64_t *const treeValues = tree->values;

  // Nothing is touched when a source record is missing, or without items.
  g_hidden = "Interface/Menu/MenuLayer/Options:OptionsLayer";
  CHECK(!Publish(L"CUSTOM MISSIONS", L"Custom Missions", {{L"Missions", {{L"First", L"help 1"}}}}));
  g_hidden.clear();
  CHECK(!Publish(L"CUSTOM MISSIONS", L"Custom Missions", {}));
  CHECK(!Publish(L"CUSTOM MISSIONS", L"Custom Missions", {{L"Missions", {}}}));
  CHECK(tree->values == treeValues && g_vtable[10] == stock);

  // The entry sits in front of the last one and leads to layer, tab, buttons.
  CHECK(Publish(L"CUSTOM MISSIONS", L"Custom Missions", {{L"Missions", {{L"First", L"help 1"}, {L"Second", L"help 2"}}}}));
  Values nodes = Get(*tree, kBaseNodes);
  CHECK(nodes.count == 4 && nodes[0] == 31 && nodes[1] == 32 && nodes[3] == 33);
  const Record *entry = reinterpret_cast<const Record *>(nodes[2]);
  CHECK(Text(entry, kNodeLabel) == "CMF_MENU_ENTRY" && g_texts["CMF_MENU_ENTRY"] == L"CUSTOM MISSIONS");
  CHECK(Text(entry, kTabIcon).find("sauron.tex") != std::string::npos);
  const Record *layer = Ref(entry, kLayerToPush);
  CHECK(Text(layer, kTitle) == "CMF_MENU_TITLE" && g_texts["CMF_MENU_TITLE"] == L"Custom Missions");
  const Record *overview = Ref(layer, kOverviewTree);
  CHECK(Get(*overview, kBaseNodes).count == 1);
  const Record *tab = Ref(overview, kBaseNodes);
  CHECK(Text(tab, kName) == "CMF_TAB_0" && g_texts["CMF_TAB_0"] == L"Missions");
  const Values buttons = Get(*Ref(tab, kDetailTree), kBaseNodes);
  CHECK(buttons.count == 2);
  const Record *second = reinterpret_cast<const Record *>(buttons[1]);
  const Record *label = Ref(second, kComponentData);
  CHECK(Text(label, kName) == "CMF_ITEM_1" && g_texts["CMF_ITEM_1"] == L"Second");
  CHECK(Text(label, kPaneDesc) == "CMF_ITEM_1_HELP" && g_texts["CMF_ITEM_1_HELP"] == L"help 2");
  CHECK(Get(*second, kCreation).count == 0 && Get(*second, kEnabled).count == 0);
  CHECK(Get(*second, kLayerToPush).count == 0);
  // The game's own records are as they were.
  CHECK(Get(*buttonSource, kLayerToPush).First() == 0xCCCC && Get(*labelSource, kName).First() == 1);
  CHECK(Get(*detailSource, kBaseNodes).count == 2);

  // A press on our button: pulse, sound, reported once, the game's handler not asked.
  CHECK(g_vtable[10] != stock);
  CHECK(Press(buttons[1]) == 1 && g_pulses == 1 && g_pulseKind == 5 && g_sounds == 1 && g_stockCalls == 0);
  CHECK(ConsumeClicked() == 1 && ConsumeClicked() == -1);
  g_enabled = false;
  CHECK(Press(buttons[0]) == 0 && ConsumeClicked() == -1 && g_stockCalls == 0 && g_pulses == 1);
  g_enabled = true;
  // Another input, or another button, is the game's.
  CHECK(Press(buttons[0], 31) == 7 && Press(P(buttonSource)) == 7 && g_stockCalls == 2 && ConsumeClicked() == -1);

  // The game's confirm keys (Space here) press it too; any other key is the game's.
  CHECK(Press(buttons[0], 145, 32) == 1 && ConsumeClicked() == 0);
  CHECK(Press(buttons[0], 373, 40) == 7 && ConsumeClicked() == -1);

  // A new list: the same entry, a new screen, the old buttons are no longer ours.
  CHECK(Press(buttons[0]) == 1);
  CHECK(Publish(L"CUSTOM MISSIONS", L"Custom Missions", {{L"Missions", {{L"New first", L""}, {L"B", L""}, {L"C", L""}}}}));
  CHECK(ConsumeClicked() == -1);
  nodes = Get(*tree, kBaseNodes);
  CHECK(nodes.count == 4 && nodes[2] == P(entry));
  const Record *newLayer = Ref(entry, kLayerToPush);
  CHECK(newLayer != layer && g_texts["CMF_ITEM_0"] == L"New first");
  const Values newButtons = Get(*Ref(Ref(Ref(newLayer, kOverviewTree), kBaseNodes), kDetailTree), kBaseNodes);
  CHECK(newButtons.count == 3);
  CHECK(Press(buttons[1]) == 7 && g_stockCalls == 4);
  CHECK(Press(newButtons[2]) == 1 && ConsumeClicked() == 2);

  // The same number of items: only the texts change.
  CHECK(Press(newButtons[0]) == 1);
  CHECK(Publish(L"CUSTOM MISSIONS", L"Custom Missions", {{L"Missions", {{L"A", L""}, {L"B", L""}, {L"C", L"help C"}}}}));
  CHECK(ConsumeClicked() == -1 && Ref(entry, kLayerToPush) == newLayer && g_texts["CMF_ITEM_2_HELP"] == L"help C");
  CHECK(Press(newButtons[2]) == 1 && ConsumeClicked() == 2);

  // Two tabs: each has its own buttons, a press reports the item's place in the whole list.
  // A tab without items is left out.
  const std::vector<Tab> two = {{L"Missions", {{L"A", L""}, {L"B", L""}}}, {L"Empty", {}}, {L"Hosts", {{L"H1", L"h"}, {L"H2", L""}, {L"H3", L""}}}};
  CHECK(Publish(L"CUSTOM MISSIONS", L"Custom Missions", two));
  const Record *tabbed = Ref(entry, kLayerToPush);
  const Values tabs = Get(*Ref(tabbed, kOverviewTree), kBaseNodes);
  CHECK(tabbed != newLayer && tabs.count == 2);
  const Record *hosts = reinterpret_cast<const Record *>(tabs[1]);
  CHECK(Text(hosts, kName) == "CMF_TAB_1" && g_texts["CMF_TAB_1"] == L"Hosts");
  const Values hostButtons = Get(*Ref(hosts, kDetailTree), kBaseNodes);
  CHECK(hostButtons.count == 3 && Get(*Ref(reinterpret_cast<const Record *>(tabs[0]), kDetailTree), kBaseNodes).count == 2);
  CHECK(Text(Ref(reinterpret_cast<const Record *>(hostButtons[0]), kComponentData), kName) == "CMF_ITEM_2" && g_texts["CMF_ITEM_2"] == L"H1");
  CHECK(Press(hostButtons[1]) == 1 && ConsumeClicked() == 3);
  // While the menu is up only texts may change: another layout is refused, the same one is taken.
  CHECK(!Publish(L"CUSTOM MISSIONS", L"Custom Missions", {{L"Missions", {{L"A", L""}}}}, true));
  CHECK(Ref(entry, kLayerToPush) == tabbed && g_texts["CMF_ITEM_2"] == L"H1");
  const std::vector<Tab> marked = {{L"Missions", {{L"A", L""}, {L"B", L""}}}, {L"Hosts", {{L"> H1", L"h"}, {L"H2", L""}, {L"H3", L""}}}};
  CHECK(Press(hostButtons[0]) == 1);
  CHECK(Publish(L"CUSTOM MISSIONS", L"Custom Missions", marked, true));
  CHECK(Ref(entry, kLayerToPush) == tabbed && g_texts["CMF_ITEM_2"] == L"> H1" && ConsumeClicked() == 2);

  // The layer stack.
  SetDepth(2);
  CHECK(Depth() == 2 && PopLayer() && g_pops == 1 && Depth() == 1);
  SetDepth(9);
  CHECK(Depth() == 0);
  g_uiGlobal = 0;
  CHECK(Depth() == 0 && !PopLayer() && g_pops == 1);
  g_uiGlobal = reinterpret_cast<uintptr_t>(g_ui);

  std::printf(g_failed ? "%d checks failed\n" : "PauseMenuTests: all passed\n", g_failed);
  return g_failed ? 1 : 0;
}
