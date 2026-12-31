// Realistic Trunks, a ViceHook plugin for GTA VI build 1.0.2.1.
//
// The game has five trunk sizes and every car uses one of them. We make all five big enough for 25 bags, then hook the
// functions that read them so each car only gets the bags it should.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

#include "main.h"
#include "VehicleTable.h"
#include "minhook/include/MinHook.h"

#define MOD_VERSION "1.0.2"

namespace {

constexpr int MAX_BAGS = 25;
constexpr int MAX_SLOTS = MAX_BAGS + 1; // every trunk also has one slot that isn't for bags

struct TrunkTier {
    uint32_t itemHash;
    uint32_t categoryHash;
    int vanillaBags;
    uint32_t vehicleClassHash; // 0 if we don't know it
};
constexpr TrunkTier TRUNK_TIERS[] = {
    {0x37055C7C, 0x57BD8300, 2, 0x5A35C197},
    {0x7A2BBA25, 0x48958D06, 3, 0},
    {0x53511513, 0x7A36C7FA, 4, 0xEFFB6D24},
    {0xD9F82267, 0x5DB00EED, 6, 0xA53B57A1},
    {0xC6986959, 0x402E7771, 10, 0xF8C87D86},
};
constexpr size_t TIER_COUNT = sizeof(TRUNK_TIERS) / sizeof(TRUNK_TIERS[0]);
constexpr uint32_t DEFAULT_CATEGORY = 0x7A36C7FA; // used by vehicles with no trunk class

constexpr uint32_t NON_BAG_SLOT = 0x1D2757A5;
// The slots a stash bag fits into. The first 16 are the game's own, from its trunks and stash houses. It has no more for
// bags, its other slots belong to containers for other things, so the rest are ours.
constexpr uint32_t BAG_SLOTS[MAX_BAGS] = {
    0x334BDC73, 0x4161789E, 0x487186BE, 0x56FC23D3, 0x69D54985, 0x7A26EA28,
    0x81BF8242, 0xA4F5BFC9, 0xA62B4B19, 0xB566E0AB, 0xB899EFF6, 0xDEED3C7C,
    0xED23D8E9, 0xF2B8DB4E, 0x5AEDB49F, 0x0082F6E2,
    0x52540011, 0x52540012, 0x52540013, 0x52540014, 0x52540015, 0x52540016,
    0x52540017, 0x52540018, 0x52540019
};
constexpr uint32_t STASH_BAG = 0x6A8078FE;
constexpr int MAX_BAG_FITS = 64;

struct HasSlotEntry {
    uint32_t slotHash;
    int16_t maxCount;
    uint16_t unknown06;
    uint32_t categoryHash;
};
static_assert(sizeof(HasSlotEntry) == 12);

struct Guid {
    uint64_t high = 0, low = 0;
};

constexpr uint32_t GAME_BUILD = 1794606036; // PE timestamp of 1.0.2.1

// Offsets into game_scarlett_master.exe, with the first bytes each function should have.
constexpr uintptr_t RVA_ITEM_DATABASE_PTR = 0x0ABB75A0;
constexpr uintptr_t RVA_LOOKUP_ITEM       = 0x0138C5C0;

constexpr uintptr_t RVA_FIND_ITEM = 0x00B1ED80;
constexpr uint8_t EXPECTED_FIND_ITEM[16] = {
    0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x89, 0xD6, 0x48, 0x89, 0xCF, 0xE8, 0x80, 0xFB, 0xE1, 0xFF
};

constexpr uintptr_t RVA_INNER_HAS_SLOT_COUNT = 0x05DC35B0;
constexpr uint8_t EXPECTED_HAS_SLOT_COUNT[16] = {
    0x48, 0x83, 0xEC, 0x28, 0x89, 0xCA, 0x48, 0x8B, 0x0D, 0xE3, 0x3F, 0xDF, 0x04, 0xE8, 0xFE, 0x8F
};
constexpr uintptr_t RVA_INNER_HAS_SLOT_INFO = 0x020A05D0;
constexpr uint8_t EXPECTED_HAS_SLOT_INFO[16] = {
    0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x89, 0xD7, 0x89, 0xCA, 0x48, 0x8B, 0x0D, 0xBF, 0x6F, 0xB1
};
constexpr uintptr_t RVA_INNER_COMPATIBLE_SLOTS = 0x020A04F0;
constexpr uint8_t EXPECTED_COMPATIBLE_SLOTS[16] = {
    0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x89, 0xCF, 0x48
};
constexpr uintptr_t RVA_INNER_GET_INVENTORY_ITEM = 0x03EA7E90;
constexpr uint8_t EXPECTED_GET_INVENTORY_ITEM[16] = {
    0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x30, 0x48, 0x89, 0xD7, 0x89, 0xCA
};
constexpr uintptr_t RVA_VEHICLE_TRUNK_CAPACITY = 0x03706F50;
constexpr uint8_t EXPECTED_TRUNK_CAPACITY[16] = {
    0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x48
};
constexpr uintptr_t RVA_VEHICLE_TRUNK_CONTAINER = 0x016A4570;
constexpr uint8_t EXPECTED_TRUNK_CONTAINER[16] = {
    0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x89, 0xD6, 0x48, 0x89, 0xCF, 0xC7, 0x02, 0xFF, 0xFF
};
constexpr uintptr_t RVA_SCRIPT_ARRAY_SET = 0x053C7F30;
constexpr uint8_t EXPECTED_SCRIPT_ARRAY_SET[16] = {
    0xF6, 0x41, 0x14, 0x01, 0x75, 0x24, 0x4C, 0x8B, 0x49, 0x20, 0x0F, 0xAF, 0x51, 0x10, 0x41, 0xF6
};
constexpr uintptr_t RVA_MODEL_ENTRY = 0x04E929D0;
constexpr uint8_t EXPECTED_MODEL_ENTRY[16] = {
    0x81, 0xE1, 0xFF, 0xFF, 0x3F, 0x00, 0x81, 0xF9, 0xFF, 0xFF, 0x3F, 0x00, 0x74, 0x3B, 0x48, 0x8B
};

using LookupItemFn = uint8_t* (*)(void* database, uint32_t hash);
using HasSlotCountFn = uint32_t (*)(uint32_t categoryHash, uint32_t);
using HasSlotInfoFn = uint8_t (*)(uint32_t categoryHash, int32_t index, uint32_t* out, uint32_t);
using CompatibleSlotsFn = uint8_t (*)(uint32_t itemHash, uint8_t** outArray, uint32_t);
using GetInventoryItemFn = uint8_t (*)(int inventory, const uint64_t* guid, void* out);
using TrunkCapacityFn = int (*)(uint8_t* vehicle);
using TrunkContainerFn = uint8_t* (*)(uint8_t* vehicle, int* inventory);
using ScriptArraySetFn = void (*)(uint8_t* array, uint32_t index, const uint64_t* value);
using ModelEntryFn = uint8_t* (*)(uint32_t id);

HasSlotCountFn g_origHasSlotCount = nullptr;
HasSlotInfoFn g_origHasSlotInfo = nullptr;
CompatibleSlotsFn g_origCompatibleSlots = nullptr;
GetInventoryItemFn g_origGetInventoryItem = nullptr;
TrunkCapacityFn g_origTrunkCapacity = nullptr;
TrunkContainerFn g_trunkContainer = nullptr;
ScriptArraySetFn g_scriptArraySet = nullptr;
ModelEntryFn g_modelEntry = nullptr;
LookupItemFn g_findItem = nullptr;

struct PatchedTier {
    uint8_t* category = nullptr;
    uint64_t vanillaSlots = 0;
    uint16_t vanillaCount = 0;
    uint16_t vanillaCapacity = 0;
    HasSlotEntry slots[MAX_SLOTS] = {};
    // slots[] is sorted by hash. This is the order cars fill it in: vanilla slots first, ours after.
    uint16_t fillOrder[MAX_SLOTS] = {};
    std::atomic<bool> active{false};
};
PatchedTier g_patched[TIER_COUNT];

struct PatchedBag {
    uint8_t* category = nullptr;
    uint64_t vanillaFits = 0;
    uint16_t vanillaCount = 0;
    uint16_t vanillaCapacity = 0;
    uint32_t fits[MAX_BAG_FITS] = {};
};
PatchedBag g_bag;

HMODULE g_module = nullptr;
std::string g_baseDir;
std::string g_logPath;
bool g_enabled = true;
std::unordered_map<uint64_t, int> g_modelLimits; // must not change once the hooks are in

std::vector<int> g_vhHookIds;
std::vector<void*> g_mhHookTargets;
bool g_mhInitialized = false;
std::atomic<uint32_t> g_callsInFlight{0};

struct DetourGuard {
    bool tracked;
    DetourGuard() noexcept : tracked(g_mhInitialized) {
        if (tracked) g_callsInFlight.fetch_add(1, std::memory_order_acq_rel);
    }
    ~DetourGuard() noexcept {
        if (tracked) g_callsInFlight.fetch_sub(1, std::memory_order_acq_rel);
    }
};

SRWLOCK g_trunkLimitLock = SRWLOCK_INIT;
std::unordered_map<uint64_t, int> g_trunkLimits; // trunk GUID (low half) -> bags

// The slot functions only get a category, never the trunk. The game reads the trunk's item right before calling them on
// the same thread, so we remember that one.
thread_local uint64_t t_trunkGuid = 0;
thread_local uint32_t t_trunkCategory = 0;
thread_local int t_trunkUsed = 0;

void LogLine(const char* fmt, ...) {
    FILE* f = nullptr;
    if (fopen_s(&f, g_logPath.c_str(), "a") != 0 || !f) return;
    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}

template <typename T>
bool Read(const void* address, T& out) {
    return memRead(address, &out, sizeof(out));
}

std::string ModuleDir(HMODULE module) {
    char path[MAX_PATH] = {};
    GetModuleFileNameA(module, path, MAX_PATH);
    std::string s(path);
    size_t slash = s.find_last_of("\\/");
    return slash == std::string::npos ? "." : s.substr(0, slash);
}

std::string Trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    return start == std::string::npos ? "" : s.substr(start, s.find_last_not_of(" \t\r\n") - start + 1);
}

bool WriteDefaultConfig(const std::string& path) {
    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "wbx") != 0 || !f) return false; // x: never overwrite the player's file
    fputs("; Realistic Trunks: how many stash bags fit in each vehicle.\r\n"
          "; Restart the game after editing. Delete this file to go back to the defaults.\r\n"
          "; The limit is 25, and no vehicle goes below its vanilla number.\r\n"
          ";\r\n"
          "; Take the extra bags out before you lower a number, turn the mod off or remove it. You could lose them.\r\n"
          "\r\n[General]\r\nenabled = 1\r\n"
          "\r\n[Bags]\r\n", f);
    const char* vehicleClass = "";
    for (const auto& row : VEHICLE_TABLE) {
        if (strcmp(vehicleClass, row.vehicleClass) != 0) {
            vehicleClass = row.vehicleClass;
            fprintf(f, "\r\n; %s\r\n\r\n", vehicleClass);
        }
        if (row.vanillaBags > 0) fprintf(f, "; %s (vanilla %d)\r\n", row.name, row.vanillaBags);
        else fprintf(f, "; %s\r\n", row.name);
        fprintf(f, "%s = %d\r\n", row.id, row.bags);
    }
    bool ok = !ferror(f);
    return fclose(f) == 0 && ok;
}

void LoadConfig() {
    g_enabled = true;
    g_modelLimits.clear();
    for (const auto& row : VEHICLE_TABLE) g_modelLimits[row.modelKey] = row.bags;

    std::string path = g_baseDir + "\\RealisticTrunks.ini";
    std::ifstream in(path);
    if (!in) {
        if (!WriteDefaultConfig(path)) LogLine("Couldn't create RealisticTrunks.ini, using the defaults.");
        return;
    }
    std::string line, section;
    while (std::getline(in, line)) {
        if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3); // Notepad's BOM
        line = Trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line[0] == '[') {
            section = Trim(line.substr(1, line.find(']') - 1));
            continue;
        }
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = Trim(line.substr(0, eq));
        std::string value = Trim(line.substr(eq + 1, line.find(';', eq) - eq - 1));
        if (_stricmp(section.c_str(), "General") == 0) {
            if (_stricmp(key.c_str(), "enabled") == 0) {
                g_enabled = value == "1" || _stricmp(value.c_str(), "on") == 0 || _stricmp(value.c_str(), "true") == 0;
            }
            continue;
        }
        auto row = std::find_if(std::begin(VEHICLE_TABLE), std::end(VEHICLE_TABLE),
                                [&key](const VehicleRow& r) { return _stricmp(r.id, key.c_str()) == 0; });
        char* end = nullptr;
        long bags = strtol(value.c_str(), &end, 10);
        if (row == std::end(VEHICLE_TABLE) || value.empty() || *end) {
            LogLine("RealisticTrunks.ini: skipped \"%s\"", line.c_str());
            continue;
        }
        g_modelLimits[row->modelKey] = static_cast<int>(std::clamp(bags, 1L, static_cast<long>(MAX_BAGS)));
    }
}

int BagsForModel(uint8_t* vehicle, const TrunkTier& tier) {
    uint8_t* model = nullptr;
    uint32_t id = 0;
    uint64_t key = 0;
    if (!Read(vehicle + 0x20, model) || !model || !Read(model + 0x5C, id)) return tier.vanillaBags;
    uint8_t* entry = g_modelEntry(id);
    if (!entry || !Read(entry + 0x60, key)) return tier.vanillaBags;
    auto it = g_modelLimits.find(key);
    return it == g_modelLimits.end() ? tier.vanillaBags : std::max(it->second, tier.vanillaBags);
}

int BagsForTrunk(const TrunkTier& tier, uint64_t guid, int used) {
    int bags = tier.vanillaBags;
    AcquireSRWLockShared(&g_trunkLimitLock);
    auto it = g_trunkLimits.find(guid);
    if (it != g_trunkLimits.end()) bags = it->second;
    ReleaseSRWLockShared(&g_trunkLimitLock);
    // Never hide bags that are already in there, even if the player lowered the number.
    return std::max(bags, std::min(used, MAX_BAGS));
}

void RememberTrunk(uint64_t guid, int bags) {
    AcquireSRWLockShared(&g_trunkLimitLock);
    auto it = g_trunkLimits.find(guid);
    bool known = it != g_trunkLimits.end() && it->second == bags;
    ReleaseSRWLockShared(&g_trunkLimitLock);
    if (known) return;
    AcquireSRWLockExclusive(&g_trunkLimitLock);
    g_trunkLimits[guid] = bags;
    ReleaseSRWLockExclusive(&g_trunkLimitLock);
}

uint32_t LimitSlotCount(const TrunkTier& tier, uint32_t count) {
    int bags = t_trunkCategory == tier.categoryHash ? BagsForTrunk(tier, t_trunkGuid, t_trunkUsed) : tier.vanillaBags;
    return std::min(count, static_cast<uint32_t>(bags) + 1);
}

uint8_t HookGetInventoryItem(int inventory, const uint64_t* guid, void* out) {
    DetourGuard guard;
    uint8_t ok = g_origGetInventoryItem(inventory, guid, out);
    if (!ok || !guid || !out) return ok;
    uint32_t itemHash = 0;
    memcpy(&itemHash, static_cast<uint8_t*>(out) + 0x10, sizeof(itemHash));
    for (const auto& tier : TRUNK_TIERS) {
        if (tier.itemHash != itemHash) continue;
        t_trunkGuid = guid[1];
        t_trunkCategory = tier.categoryHash;
        memcpy(&t_trunkUsed, static_cast<uint8_t*>(out) + 0x38, sizeof(t_trunkUsed));
        break;
    }
    return ok;
}

uint32_t HookHasSlotCount(uint32_t categoryHash, uint32_t arg1) {
    DetourGuard guard;
    uint32_t count = g_origHasSlotCount(categoryHash, arg1);
    for (const auto& tier : TRUNK_TIERS) {
        if (tier.categoryHash == categoryHash) return LimitSlotCount(tier, count);
    }
    return count;
}

uint8_t HookHasSlotInfo(uint32_t categoryHash, int32_t index, uint32_t* out, uint32_t arg3) {
    DetourGuard guard;
    for (size_t t = 0; t < TIER_COUNT; ++t) {
        if (TRUNK_TIERS[t].categoryHash != categoryHash) continue;
        if (g_patched[t].active.load(std::memory_order_acquire) && index >= 0 && index < MAX_SLOTS) {
            index = g_patched[t].fillOrder[index];
        }
        break;
    }
    return g_origHasSlotInfo(categoryHash, index, out, arg3);
}

// This one fills a script array straight from the category and skips HasSlotCount, so we trim the array ourselves.
uint8_t HookCompatibleSlots(uint32_t itemHash, uint8_t** outArray, uint32_t arg2) {
    DetourGuard guard;
    uint8_t ok = g_origCompatibleSlots(itemHash, outArray, arg2);
    if (!ok || !outArray || !*outArray) return ok;
    for (const auto& tier : TRUNK_TIERS) {
        if (tier.itemHash != itemHash) continue;
        uint8_t* array = *outArray;
        uint32_t count = 0;
        memcpy(&count, array + 0x08, sizeof(count));
        uint32_t limit = LimitSlotCount(tier, count);
        if (limit == count) break;
        for (uint32_t i = 0; i < limit; ++i) {
            uint32_t slot[3] = {};
            if (!HookHasSlotInfo(tier.categoryHash, static_cast<int32_t>(i), slot, 0)) break;
            uint64_t value = slot[0];
            g_scriptArraySet(array, i, &value);
        }
        memcpy(array + 0x08, &limit, sizeof(limit));
        break;
    }
    return ok;
}

// The number in the trunk prompt. It's also the only place where we get the car and its trunk together.
int HookTrunkCapacity(uint8_t* vehicle) {
    DetourGuard guard;
    int capacity = g_origTrunkCapacity(vehicle);
    if (!vehicle) return capacity;

    int inventory = 0;
    uint8_t* container = g_trunkContainer(vehicle, &inventory);
    Guid guid;
    uint32_t categoryHash = 0, classHash = 0;
    uint16_t used = 0, slots = 0;
    if (container) {
        uint8_t contBuf[0x40];
        uint8_t *item = nullptr, *category = nullptr;
        uint8_t catBuf[0x24];
        if (!Read(container, contBuf)) return capacity;
        memcpy(&used, contBuf + 0x10, sizeof(used));
        memcpy(&guid, contBuf + 0x20, sizeof(guid));
        memcpy(&item, contBuf + 0x38, sizeof(item));
        if (!item || !Read(item, category) || !category || !Read(category, catBuf)) return capacity;
        memcpy(&categoryHash, catBuf + 0x00, sizeof(categoryHash));
        memcpy(&slots, catBuf + 0x20, sizeof(slots));
        guid.low = _rotl64(guid.low, 32); // scripts see the two halves swapped
    } else {
        // A car nobody has opened yet has no trunk container, only a class.
        uint8_t* model = nullptr;
        if (Read(vehicle + 0x20, model) && model) Read(model + 0x138, classHash);
        if (!classHash) categoryHash = DEFAULT_CATEGORY;
    }

    for (const auto& tier : TRUNK_TIERS) {
        if (categoryHash ? tier.categoryHash != categoryHash : tier.vehicleClassHash != classHash) continue;
        int bags = tier.vanillaBags;
        if (container) {
            bool found = false;
            AcquireSRWLockShared(&g_trunkLimitLock);
            auto it = g_trunkLimits.find(guid.low);
            if (it != g_trunkLimits.end()) {
                bags = it->second;
                found = true;
            }
            ReleaseSRWLockShared(&g_trunkLimitLock);
            if (!found) {
                bags = BagsForModel(vehicle, tier);
                RememberTrunk(guid.low, bags);
            }
            // Never hide bags that are already in there, even if the player lowered the number.
            bags = std::max(bags, std::min(static_cast<int>(used), MAX_BAGS));
        } else {
            bags = BagsForModel(vehicle, tier);
            slots = static_cast<uint16_t>(g_origHasSlotCount(tier.categoryHash, 0));
        }
        // The game already took off the space used by other things in the trunk, so subtract instead of replacing.
        return capacity - std::max(0, slots - 1 - bags);
    }
    return capacity;
}

bool PatchTier(size_t t, uint8_t* category) {
    PatchedTier& patch = g_patched[t];
    if (!category || !Read(category + 0x18, patch.vanillaSlots) || !Read(category + 0x20, patch.vanillaCount) ||
        !Read(category + 0x22, patch.vanillaCapacity)) {
        return false;
    }
    if (!patch.vanillaSlots || patch.vanillaCount == 0 || patch.vanillaCount > MAX_SLOTS) return false;

    std::vector<HasSlotEntry> slots(patch.vanillaCount);
    if (!memRead(reinterpret_cast<void*>(patch.vanillaSlots), slots.data(), slots.size() * sizeof(HasSlotEntry))) {
        return false;
    }
    HasSlotEntry bag = slots.back();
    if (bag.slotHash == NON_BAG_SLOT) return false;
    for (uint32_t hash : BAG_SLOTS) {
        if (slots.size() == MAX_SLOTS) break;
        if (std::any_of(slots.begin(), slots.end(), [hash](const HasSlotEntry& s) { return s.slotHash == hash; })) continue;
        bag.slotHash = hash;
        slots.push_back(bag);
    }
    if (slots.size() != MAX_SLOTS) return false;

    // Has to be sorted: the game does a binary search here and silently refuses bags if it isn't.
    std::copy(slots.begin(), slots.end(), patch.slots);
    std::sort(std::begin(patch.slots), std::end(patch.slots),
              [](const HasSlotEntry& a, const HasSlotEntry& b) { return a.slotHash < b.slotHash; });
    for (int i = 0; i < MAX_SLOTS; ++i) {
        auto at = std::find_if(std::begin(patch.slots), std::end(patch.slots),
                               [&](const HasSlotEntry& s) { return s.slotHash == slots[i].slotHash; });
        patch.fillOrder[i] = static_cast<uint16_t>(at - std::begin(patch.slots));
    }

    patch.category = category;
    uint64_t newSlots = reinterpret_cast<uint64_t>(patch.slots);
    uint16_t newCount = MAX_SLOTS;
    // The array goes in before the count, or the game could read past the end of the old one.
    if (!memWrite(category + 0x18, &newSlots, sizeof(newSlots)) || !memWrite(category + 0x20, &newCount, sizeof(newCount)) ||
        !memWrite(category + 0x22, &newCount, sizeof(newCount))) {
        return false;
    }
    patch.active.store(true, std::memory_order_release);
    return true;
}

// The bag has a list of its own with the slots it fits into. Without our slots in it the game refuses to put a bag there.
bool PatchBag(uint8_t* bag) {
    uint8_t* category = nullptr;
    if (!bag || !Read(bag, category) || !category || !Read(category + 0x28, g_bag.vanillaFits) ||
        !Read(category + 0x30, g_bag.vanillaCount) || !Read(category + 0x32, g_bag.vanillaCapacity)) {
        return false;
    }
    if (!g_bag.vanillaFits || g_bag.vanillaCount == 0 || g_bag.vanillaCount > MAX_BAG_FITS - MAX_BAGS) return false;
    if (!memRead(reinterpret_cast<void*>(g_bag.vanillaFits), g_bag.fits, g_bag.vanillaCount * sizeof(uint32_t))) {
        return false;
    }
    // Has to be sorted as well.
    uint32_t* end = std::copy(std::begin(BAG_SLOTS), std::end(BAG_SLOTS), g_bag.fits + g_bag.vanillaCount);
    std::sort(g_bag.fits, end);
    end = std::unique(g_bag.fits, end);

    g_bag.category = category;
    uint64_t newFits = reinterpret_cast<uint64_t>(g_bag.fits);
    uint16_t newCount = static_cast<uint16_t>(end - g_bag.fits);
    return memWrite(category + 0x28, &newFits, sizeof(newFits)) && memWrite(category + 0x30, &newCount, sizeof(newCount)) &&
           memWrite(category + 0x32, &newCount, sizeof(newCount));
}

bool ApplyPatches() {
    size_t size = 0;
    uint8_t* base = static_cast<uint8_t*>(getGameImage(&size));
    void* database = nullptr;
    if (!base || !Read(base + RVA_ITEM_DATABASE_PTR, database) || !database) {
        LogLine("The item database isn't loaded.");
        return false;
    }
    auto lookupItem = reinterpret_cast<LookupItemFn>(base + RVA_LOOKUP_ITEM);
    bool ok = PatchBag(g_findItem(database, STASH_BAG));
    if (!ok) LogLine("Couldn't change the stash bag.");
    for (size_t t = 0; t < TIER_COUNT; ++t) {
        if (PatchTier(t, lookupItem(database, TRUNK_TIERS[t].categoryHash))) continue;
        LogLine("Couldn't change the %d-bag trunk.", TRUNK_TIERS[t].vanillaBags);
        ok = false;
    }
    return ok;
}

void RemoveHooks() {
    for (int id : g_vhHookIds) hookRemove(id);
    g_vhHookIds.clear();

    if (!g_mhHookTargets.empty() || g_mhInitialized) {
        for (void* target : g_mhHookTargets) {
            MH_DisableHook(target);
            MH_RemoveHook(target);
        }
        g_mhHookTargets.clear();

        for (int i = 0; i < 2000; ++i) {
            if (g_callsInFlight.load(std::memory_order_acquire) == 0) break;
            Sleep(1);
        }
        if (g_callsInFlight.load(std::memory_order_acquire) != 0) {
            HMODULE pinned = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                               reinterpret_cast<LPCWSTR>(&RemoveHooks), &pinned);
            LogLine("A hook detour is still running during unload; keeping module pinned in memory.");
        } else if (g_mhInitialized) {
            MH_Uninitialize();
            g_mhInitialized = false;
        }
    }
}

void RestoreAll() {
    for (auto& patch : g_patched) {
        patch.active.store(false, std::memory_order_release);
        if (!patch.category) continue;
        memWrite(patch.category + 0x20, &patch.vanillaCount, sizeof(patch.vanillaCount));
        memWrite(patch.category + 0x22, &patch.vanillaCapacity, sizeof(patch.vanillaCapacity));
        memWrite(patch.category + 0x18, &patch.vanillaSlots, sizeof(patch.vanillaSlots));
        patch.category = nullptr;
    }
    if (g_bag.category) {
        memWrite(g_bag.category + 0x30, &g_bag.vanillaCount, sizeof(g_bag.vanillaCount));
        memWrite(g_bag.category + 0x32, &g_bag.vanillaCapacity, sizeof(g_bag.vanillaCapacity));
        memWrite(g_bag.category + 0x28, &g_bag.vanillaFits, sizeof(g_bag.vanillaFits));
        g_bag.category = nullptr;
    }
    RemoveHooks();
}

std::string Hex(const uint8_t (&bytes)[16]) {
    char text[16 * 3 + 1] = {};
    for (int i = 0; i < 16; ++i) snprintf(text + i * 3, 4, "%02X ", bytes[i]);
    return Trim(text);
}

bool StartsWithJump(const uint8_t (&code)[16]) {
    if (code[0] == 0xE9 || code[0] == 0xEB || (code[0] == 0xFF && code[1] == 0x25)) return true;
    // mov reg, address; jmp reg
    const uint8_t* jump = code + (code[10] == 0x41 ? 11 : 10);
    return (code[0] & 0xFE) == 0x48 && (code[1] & 0xF8) == 0xB8 && jump[0] == 0xFF && (jump[1] & 0xF8) == 0xE0;
}

// Some runners and mods put a jump of their own at the start of a function. It can still be called and hooked, so that's
// fine. Anything else we don't know, so leave the game alone.
bool CheckFunction(const char* name, const uint8_t* address, const uint8_t (&expected)[16], uint8_t (&bytes)[16]) {
    if (!Read(address, bytes)) {
        LogLine("Couldn't read the %s function.", name);
        return false;
    }
    if (memcmp(bytes, expected, sizeof(bytes)) == 0) return true;
    bool ok = StartsWithJump(bytes);
    LogLine("The runner or another mod changed the %s function%s. Found %s, expected %s.", name,
            ok ? ", using it anyway" : "", Hex(bytes).c_str(), Hex(expected).c_str());
    return ok;
}

bool InstallHooks() {
    size_t size = 0;
    uint8_t* base = static_cast<uint8_t*>(getGameImage(&size));
    if (!base) return false;
    if (getGameVersion() != GAME_BUILD) {
        LogLine("Wrong game build. Realistic Trunks needs 1.0.2.1 (%u).", GAME_BUILD);
        return false;
    }

    char hookBuild[128] = {};
    getHookBuild(hookBuild, sizeof(hookBuild));
    bool useViceHook = getHookFeature("hookInstall") > 0;
    bool allowFallback = !useViceHook && (getHookFeature("memRead") > 0 || strstr(hookBuild, "(VISE)") != nullptr);
    if (!useViceHook && !allowFallback) {
        LogLine("ViceHook hookInstall is unavailable (build: %s).", hookBuild[0] ? hookBuild : "unknown");
        return false;
    }
    if (!useViceHook) {
        LogLine("Using built-in MinHook fallback (ViceHook.dll hookInstall unavailable).");
        if (!g_mhInitialized) {
            MH_STATUS st = MH_Initialize();
            if (st != MH_OK && st != MH_ERROR_ALREADY_INITIALIZED) {
                LogLine("Couldn't initialize MinHook (status %d).", static_cast<int>(st));
                return false;
            }
            g_mhInitialized = true;
        }
    }

    auto find = [base](const char* name, uintptr_t rva, const uint8_t (&expected)[16], auto& function) {
        uint8_t bytes[16] = {};
        if (!CheckFunction(name, base + rva, expected, bytes)) return false;
        function = reinterpret_cast<std::remove_reference_t<decltype(function)>>(base + rva);
        return true;
    };
    auto hook = [base, useViceHook](const char* name, uintptr_t rva, const uint8_t (&expected)[16], auto* detour,
                                    auto& original) {
        uint8_t bytes[16] = {};
        if (!CheckFunction(name, base + rva, expected, bytes)) return false;
        if (useViceHook) {
            int id = hookInstall(g_module, base + rva, reinterpret_cast<void*>(detour),
                                 reinterpret_cast<void**>(&original), bytes, sizeof(bytes));
            if (id > 0) {
                g_vhHookIds.push_back(id);
                return true;
            }
            LogLine("Couldn't hook the %s function. Another mod is using it, or Realistic Trunks is installed twice.",
                    name);
            return false;
        }
        MH_STATUS st = MH_CreateHook(base + rva, reinterpret_cast<void*>(detour), reinterpret_cast<void**>(&original));
        if (st == MH_OK) {
            st = MH_EnableHook(base + rva);
            if (st != MH_OK) MH_RemoveHook(base + rva);
        }
        if (st == MH_OK) {
            g_mhHookTargets.push_back(base + rva);
            return true;
        }
        LogLine("Couldn't hook the %s function with MinHook (status %d).", name, static_cast<int>(st));
        return false;
    };

    bool ok = find("script array", RVA_SCRIPT_ARRAY_SET, EXPECTED_SCRIPT_ARRAY_SET, g_scriptArraySet) &&
              find("model entry", RVA_MODEL_ENTRY, EXPECTED_MODEL_ENTRY, g_modelEntry) &&
              find("trunk container", RVA_VEHICLE_TRUNK_CONTAINER, EXPECTED_TRUNK_CONTAINER, g_trunkContainer) &&
              find("item search", RVA_FIND_ITEM, EXPECTED_FIND_ITEM, g_findItem) &&
              hook("slot count", RVA_INNER_HAS_SLOT_COUNT, EXPECTED_HAS_SLOT_COUNT, HookHasSlotCount,
                   g_origHasSlotCount) &&
              hook("slot info", RVA_INNER_HAS_SLOT_INFO, EXPECTED_HAS_SLOT_INFO, HookHasSlotInfo, g_origHasSlotInfo) &&
              hook("compatible slots", RVA_INNER_COMPATIBLE_SLOTS, EXPECTED_COMPATIBLE_SLOTS, HookCompatibleSlots,
                   g_origCompatibleSlots) &&
              hook("inventory item", RVA_INNER_GET_INVENTORY_ITEM, EXPECTED_GET_INVENTORY_ITEM, HookGetInventoryItem,
                   g_origGetInventoryItem) &&
              hook("trunk capacity", RVA_VEHICLE_TRUNK_CAPACITY, EXPECTED_TRUNK_CAPACITY, HookTrunkCapacity,
                   g_origTrunkCapacity);
    if (!ok) RemoveHooks();
    return ok;
}

void ScriptMain() {
    g_baseDir = ModuleDir(g_module);
    g_logPath = g_baseDir + "\\RealisticTrunks.log";
    DeleteFileA(g_logPath.c_str());
    char runner[256] = {};
    getLayerName(runner, sizeof(runner));
    char hookBuild[128] = {};
    getHookBuild(hookBuild, sizeof(hookBuild));
    uint32_t viceHook = getHookVersion();
    LogLine("Realistic Trunks " MOD_VERSION ", ViceHook %u.%u.%u (%s), game build %u, %s", viceHook >> 16,
            (viceHook >> 8) & 0xFF, viceHook & 0xFF, hookBuild[0] ? hookBuild : "unknown", getGameVersion(), runner);
    LoadConfig();

    if (!g_enabled) {
        LogLine("Turned off in RealisticTrunks.ini.");
        showNotification("Realistic Trunks is off");
    } else if (!InstallHooks()) { // before the patches, or every car would get 25 bags
        LogLine("Realistic Trunks is off. If you report this, please send this file and ViceHook.log.");
        showNotification("Realistic Trunks couldn't start, see RealisticTrunks.log");
    } else if (!ApplyPatches()) {
        RestoreAll();
        showNotification("Realistic Trunks couldn't start, see RealisticTrunks.log");
    } else {
        showNotification("Realistic Trunks " MOD_VERSION " loaded");
    }
    for (;;) WAIT(1000);
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
        scriptRegister(module, ScriptMain);
        unloadHandlerRegister(module, RestoreAll);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
    }
    return TRUE;
}
