#include "PauseMenu.h"

#include "Game.h"
#include "GameDb.h"
#include "Records.h"
#include "Strings.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <string>
#include <vector>

namespace cmf::menu {
namespace {
using namespace cmf::rec;

// The menu manager (*(*(base + 0x26FFB08) + 80)): its layer stack is a depth
// at +0x560 over up to 8 layer objects (0x3245F0), and 0x31A560 pops the top
// layer (the last pop closes the menu).
constexpr uint32_t kUiManagerRva = 0x26FFB08;
constexpr uint32_t kPopLayerRva = 0x31A560;
constexpr uintptr_t kMenuManagerOffset = 80, kLayerDepthOffset = 0x560;
// CUITreeNodeComponentButtonData::HandleInput vtable slot (0x1F8B420[10] = 0x194A3F8),
// plus native button pulse (0x46F804) and click SFX (0x7459AC) from sub_745294.
constexpr uint32_t kButtonVtableRva = 0x1F8B420;
constexpr uint32_t kButtonPulseRva = 0x46F804;
constexpr uint32_t kButtonSfxRva = 0x7459AC;
constexpr size_t kHandleInputSlot = 10, kIsEnabledSlot = 8; // 0x745294 asks slot 8 before it takes a press
constexpr uintptr_t kNodeRecordOffset = 40;
// An input a node is offered: +0 what it is (32: a click on the node), +4 the
// key or button that made it, as the game's button records number them.
constexpr uint16_t kPressInput = 32;
constexpr uintptr_t kInputDeviceOffset = 4;

constexpr uint32_t kBaseNodes = NameHash("BaseNodes"), kDetailTree = NameHash("DetailTree"),
                   kOverviewTree = NameHash("OverviewTree"), kComponentData = NameHash("ComponentData"),
                   kPaneDesc = NameHash("PaneDesc"), kCreationPredicates = NameHash("CreationPredicates"),
                   kEnabledPredicates = NameHash("EnabledPredicates"),
                   kStatusHeaderNameOverride = NameHash("StatusHeaderNameOverride"), kName = NameHash("Name"),
                   kLayerToPush = NameHash("LayerToPush"), kPaneImage = NameHash("PaneImage"),
                   kPaneBundle = NameHash("PaneBundle");
constexpr uint32_t kTabIcon = 0xA0831159;   // a menu node's icon texture (name not known)
constexpr uint32_t kNodeLabel = 0x9D7F6E1D; // a pause menu entry's text id (name not known)

// The records the screen is copied from.
enum Source { SrcButton, SrcDetail, SrcOverview, SrcTab, SrcLayer, SrcPauseOptions, SrcPauseTree, SrcCount };
constexpr const char *kSources[SrcCount][2] = {
    // A button of the options screens that only pushes its LayerToPush.
    {"Interface/Menu/MenuTreeNode/ComponentButton", "Display_Gamma"},
    {"Interface/Menu/MenuTreeBase", "Options_DetailTree_Gameplay"},
    {"Interface/Menu/MenuTreeBase", "Options_OverviewTree"},
    {"Interface/Menu/MenuTreeNode/Options", "Gameplay"},
    {"Interface/Menu/MenuLayer/Options", "OptionsLayer"},
    // The pause menu: its entries (Options, Quit, ...) are the BaseNodes of one
    // tree, and Options is a node that only pushes the options layer.
    {"Interface/Menu/MenuTreeNode/GenericAction", "Root_Options"},
    {"Interface/Menu/MenuTreeBase", "MinorSelection"},
};
// A texture path, as the game's own menu nodes hold it.
constexpr const char *kIcon = "interface\\textures\\hud\\questicons\\new\\kraken\\sauron.tex";

constexpr const char *kEntryKey = "CMF_MENU_ENTRY", *kTitleKey = "CMF_MENU_TITLE";
struct ItemKeys {
  char name[40], help[40];
};
ItemKeys KeysOf(size_t item) {
  ItemKeys keys;
  std::snprintf(keys.name, sizeof(keys.name), "CMF_ITEM_%zu", item);
  std::snprintf(keys.help, sizeof(keys.help), "CMF_ITEM_%zu_HELP", item);
  return keys;
}
std::string TabKey(size_t tab) { return "CMF_TAB_" + std::to_string(tab); }

const Allocate kAllocate = Keep;

using ButtonInputFn = uint8_t(__fastcall *)(uintptr_t self, const uint16_t *input);
ButtonInputFn g_buttonInput = nullptr;
uintptr_t *g_buttonInputSlot = nullptr;
// The screen's buttons as the input hook reads them: a count, then that many
// records in item order. Swapped whole, never freed.
std::atomic<const uint64_t *> g_buttons{nullptr};
std::atomic<int> g_clicked{-1};
std::vector<size_t> g_layout; // the screen as built: how many buttons each of its tabs has

// Our entry of the pause menu.
Record *g_entry = nullptr;

// The keys and buttons of the game's own confirm command (Space, Return and
// the gamepad's A in the stock bindings). The game's button only takes the
// click itself and leaves a confirm key to the screen, which then pushes the
// button's LayerToPush; ours have none.
std::atomic<uint32_t> g_confirmDevices[4];

void LoadConfirmDevices() {
  const auto *command = reinterpret_cast<const Record *>(db::Record("Profile/Commands", "MenuEnter"));
  if (command == nullptr) return;
  size_t found = 0;
  for (const char *bindings : {"PCKeyboard", "PCGamepad"}) {
    const Values buttons = Get(*command, NameHash(bindings));
    for (int i = 0; i < buttons.count && found < std::size(g_confirmDevices); ++i) {
      const auto *button = reinterpret_cast<const Record *>(buttons[i]);
      const uint32_t device = button ? static_cast<uint32_t>(Get(*button, NameHash("Device")).First()) : 0;
      if (device) g_confirmDevices[found++].store(device, std::memory_order_release);
    }
  }
}

bool IsPress(const uint16_t *input) {
  if (*input == kPressInput) return true;
  uint32_t device = 0;
  if (!Read(reinterpret_cast<uintptr_t>(input) + kInputDeviceOffset, device) || !device) return false;
  for (const auto &confirm : g_confirmDevices)
    if (confirm.load(std::memory_order_acquire) == device) return true;
  return false;
}

// A press on one of our buttons gets the game's own pulse and click sound
// and is kept for ConsumeClicked; the game's handler is not asked.
// Everything else goes on to the game.
uint8_t __fastcall ButtonInputHook(uintptr_t self, const uint16_t *input) {
  uint8_t handled = 0;
  bool ours = false;
  uintptr_t record = 0;
  const uint64_t *buttons = g_buttons.load(std::memory_order_acquire);
  if (buttons && self && input && IsPress(input) && Read(self + kNodeRecordOffset, record) && record) {
    for (uint64_t i = 0; i < buttons[0] && !ours; ++i) {
      if (buttons[i + 1] != record) continue;
      ours = true;
      __try {
        const auto *vtable = *reinterpret_cast<uintptr_t *const *>(self);
        const bool enabled = vtable && vtable[kIsEnabledSlot] &&
                             reinterpret_cast<uint8_t(__fastcall *)(uintptr_t)>(vtable[kIsEnabledSlot])(self) != 0;
        if (enabled) {
          Call<void>(kButtonPulseRva, self, int{5});
          Call<void>(kButtonSfxRva, self);
          g_clicked.store(static_cast<int>(i), std::memory_order_release);
          handled = 1;
        }
      } __except (EXCEPTION_EXECUTE_HANDLER) {
      }
    }
  }
  if (!ours && g_buttonInput) handled = g_buttonInput(self, input);
  return handled;
}

bool WriteSlot(uintptr_t *slot, uintptr_t value) {
  DWORD old = 0;
  if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &old)) return false;
  *slot = value;
  VirtualProtect(slot, sizeof(*slot), old, &old);
  return true;
}

bool EnsureButtonHook() {
  if (g_buttonInputSlot != nullptr) return true;
  const uintptr_t vtable = At(kButtonVtableRva);
  if (!vtable || !At(kButtonPulseRva) || !At(kButtonSfxRva)) return false;
  auto *slot = reinterpret_cast<uintptr_t *>(vtable + kHandleInputSlot * sizeof(uintptr_t));
  uintptr_t original = 0;
  if (!Read(reinterpret_cast<uintptr_t>(slot), original) || !original) return false;
  g_buttonInput = reinterpret_cast<ButtonInputFn>(original);
  if (!WriteSlot(slot, reinterpret_cast<uintptr_t>(&ButtonInputHook))) return false;
  g_buttonInputSlot = slot;
  return true;
}

template <class Change> bool ChangeRecord(Record *r, Change &&change) {
  DWORD old = 0;
  if (!VirtualProtect(r, sizeof(Record), PAGE_READWRITE, &old)) return false;
  const bool ok = change(*r);
  VirtualProtect(r, sizeof(Record), old, &old);
  return ok;
}

uint64_t Ptr(const void *p) { return reinterpret_cast<uint64_t>(p); }

bool SetOrClear(Record &r, uint32_t hash, uint64_t value) {
  return value ? Set(r, hash, value, kAllocate) : Clear(r, hash, kAllocate);
}

bool Fail(const char *why) {
  Log("pause menu: not built: %s", why);
  return false;
}

// A copy of the Options screen with one tab for every entry of `layout`, each
// with that many buttons. `buttons` gets what the input hook reads. The
// records hold text keys and paths as pointers and outlive the DLL, so those
// are kept too.
bool BuildScreen(Record *const *src, const std::vector<size_t> &layout, Record *&layer, const uint64_t *&buttons) {
  size_t count = 0;
  for (const size_t items : layout) count += items;
  const Values labelData = Get(*src[SrcButton], kComponentData);
  if (!labelData.First()) return Fail("the source button has no label");
  const Record &labelSource = *reinterpret_cast<const Record *>(labelData.First());
  // The Gameplay tab's creation rule is an empty one; the source button's own
  // rules (when it shows, when it is greyed out) must not come along.
  const uint64_t always = Get(*src[SrcTab], kCreationPredicates).First();
  const char *titleKey = KeepText(kTitleKey);

  auto *list = static_cast<uint64_t *>(Keep(sizeof(uint64_t) * (count + 1)));
  list[0] = count;
  for (size_t i = 0; i < count; ++i) {
    const ItemKeys keys = KeysOf(i);
    Record *label = Clone(labelSource, kAllocate);
    Record *button = Clone(*src[SrcButton], kAllocate);
    const uint64_t labels[] = {Ptr(label)};
    if (!Set(*label, kName, Ptr(KeepText(keys.name)), kAllocate) ||
        !Set(*label, kPaneDesc, Ptr(KeepText(keys.help)), kAllocate) ||
        !SetList(*button, kComponentData, labels, 1, kAllocate) ||
        !SetOrClear(*button, kCreationPredicates, always) || !SetOrClear(*button, kEnabledPredicates, always))
      return Fail("button");
    Clear(*button, kLayerToPush, kAllocate);
    // The source button's help pane shows a picture (the brightness test).
    Clear(*label, kPaneImage, kAllocate);
    Clear(*button, kPaneBundle, kAllocate);
    list[i + 1] = Ptr(button);
  }

  std::vector<uint64_t> tabs;
  const uint64_t *first = list + 1;
  for (size_t i = 0; i < layout.size(); first += layout[i++]) {
    Record *detail = Clone(*src[SrcDetail], kAllocate);
    Record *tab = Clone(*src[SrcTab], kAllocate);
    if (!SetList(*detail, kBaseNodes, first, static_cast<uint16_t>(layout[i]), kAllocate) ||
        !Set(*tab, kName, Ptr(KeepText(TabKey(i))), kAllocate) || !Set(*tab, kDetailTree, Ptr(detail), kAllocate))
      return Fail("tab");
    Set(*tab, kTabIcon, Ptr(KeepText(kIcon)), kAllocate);
    tabs.push_back(Ptr(tab));
  }

  Record *overview = Clone(*src[SrcOverview], kAllocate);
  layer = Clone(*src[SrcLayer], kAllocate);
  if (!SetList(*overview, kBaseNodes, tabs.data(), static_cast<uint16_t>(tabs.size()), kAllocate) ||
      !Set(*layer, kOverviewTree, Ptr(overview), kAllocate) ||
      !Set(*layer, kStatusHeaderNameOverride, Ptr(titleKey), kAllocate))
    return Fail("screen");
  buttons = list;
  return true;
}

// The menu's layer stack; 0 when no menu is up.
uintptr_t MenuManager() {
  const uintptr_t global = At(kUiManagerRva);
  uintptr_t ui = 0, menu = 0;
  return global && Read(global, ui) && ui && Read(ui + kMenuManagerOffset, menu) ? menu : 0;
}
} // namespace

bool Publish(const std::wstring &entryLabel, const std::wstring &screenTitle, const std::vector<Tab> &tabs,
             bool textsOnly) {
  std::vector<size_t> layout;
  std::vector<const Tab *> shown;
  for (const Tab &tab : tabs)
    if (!tab.items.empty()) {
      layout.push_back(tab.items.size());
      shown.push_back(&tab);
    }
  const uint64_t *buttons = g_buttons.load(std::memory_order_acquire);
  const bool built = buttons != nullptr && layout == g_layout;
  if (textsOnly && !built) return false;
  Record *src[SrcCount] = {};
  for (int i = 0; i < SrcCount; ++i) {
    src[i] = reinterpret_cast<Record *>(db::Record(kSources[i][0], kSources[i][1]));
    if (src[i] == nullptr) {
      Log("pause menu: not built: %s:%s missing", kSources[i][0], kSources[i][1]);
      return false;
    }
  }
  // The game was never seen with a tab that holds no widget.
  if (layout.empty()) return Fail("no items");
  Record *tree = src[SrcPauseTree];
  const Values current = Get(*tree, kBaseNodes);
  if (!current.count) return Fail("the pause menu has no entries");
  if (!strings::EnsureHook()) return Fail("the string table was not found");
  if (!EnsureButtonHook()) return Fail("the button input hook could not be put in");
  LoadConfirmDevices();

  strings::Set(kEntryKey, entryLabel);
  strings::Set(kTitleKey, screenTitle);
  size_t item = 0;
  for (size_t i = 0; i < shown.size(); ++i) {
    strings::Set(TabKey(i).c_str(), shown[i]->title);
    for (const Item &entry : shown[i]->items) {
      const ItemKeys keys = KeysOf(item++);
      strings::Set(keys.name, entry.label);
      strings::Set(keys.help, entry.help);
    }
  }
  if (textsOnly) return true;

  // The records hold keys, not texts, so only other tabs or another number
  // of buttons need a new screen. The entry (a copy of the pause menu's
  // Options entry) then pushes that one; the old one stays, the game may
  // still point at it.
  if (!built) {
    Record *layer = nullptr;
    if (!BuildScreen(src, layout, layer, buttons)) return false;
    g_layout = layout;
    if (g_entry == nullptr) {
      Record *node = Clone(*src[SrcPauseOptions], kAllocate);
      if (!Set(*node, kNodeLabel, Ptr(KeepText(kEntryKey)), kAllocate)) return Fail("pause menu entry");
      Set(*node, kTabIcon, Ptr(KeepText(kIcon)), kAllocate);
      g_entry = node;
    }
    if (!Set(*g_entry, kLayerToPush, Ptr(layer), kAllocate)) return Fail("pause menu entry");
  }

  // In front of the last entry (Quit), unless the pause menu has it already.
  const uint64_t *begin = current.data, *end = begin + current.count;
  if (std::find(begin, end, Ptr(g_entry)) == end) {
    std::vector<uint64_t> list(begin, end);
    list.insert(list.end() - 1, Ptr(g_entry));
    if (!ChangeRecord(tree, [&](Record &live) {
          Privatize(live, kAllocate);
          return SetList(live, kBaseNodes, list.data(), static_cast<uint16_t>(list.size()), kAllocate);
        }))
      return Fail("the pause menu's list could not be changed");
  }

  g_buttons.store(buttons, std::memory_order_release);
  g_clicked.store(-1, std::memory_order_release);
  return true;
}

int ConsumeClicked() { return g_clicked.exchange(-1, std::memory_order_acq_rel); }

int Depth() {
  uint32_t depth = 0;
  const uintptr_t menu = MenuManager();
  return menu && Read(menu + kLayerDepthOffset, depth) && depth <= 8 ? static_cast<int>(depth) : 0;
}

bool PopLayer() {
  const uintptr_t menu = MenuManager();
  if (!menu || !At(kPopLayerRva)) return false;
  __try {
    return Call<uint8_t>(kPopLayerRva, menu) != 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

} // namespace cmf::menu
