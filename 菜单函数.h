#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <cstddef>
#include "HashEntry.h"
#include "游戏功能页面ID.h"
#include "首页数值修改ID.h"
#include "任务编辑页面ID.h"

// 把 VK 码转成可读字符串 (供 菜单函数.h 和 主菜单.h 共用)
static const char* MenuHotkeyName(int vk)
{
    static char buf[16];
    if (vk >= '0' && vk <= '9') { snprintf(buf, sizeof(buf), "%c", vk); return buf; }
    if (vk >= 'A' && vk <= 'Z') { snprintf(buf, sizeof(buf), "%c", vk); return buf; }
    if (vk >= VK_F1 && vk <= VK_F12) { snprintf(buf, sizeof(buf), "F%d", vk - VK_F1 + 1); return buf; }
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) { snprintf(buf, sizeof(buf), "Num%d", vk - VK_NUMPAD0); return buf; }
    switch (vk)
    {
    case VK_LSHIFT: case VK_RSHIFT: case VK_SHIFT: return "Shift";
    case VK_LCONTROL: case VK_RCONTROL: case VK_CONTROL: return "Ctrl";
    case VK_LMENU: case VK_RMENU: case VK_MENU: return "Alt";
    case VK_SPACE: return "Space";
    case VK_RETURN: return "Enter";
    case VK_TAB: return "Tab";
    case VK_ESCAPE: return "Esc";
    case VK_BACK: return "BackSpace";
    case VK_OEM_3: return "`";
    case VK_OEM_MINUS: return "-";
    case VK_OEM_PLUS: return "=";
    case VK_OEM_4: return "[";
    case VK_OEM_6: return "]";
    case VK_OEM_5: return "\\";
    case VK_OEM_1: return ";";
    case VK_OEM_7: return "'";
    case VK_OEM_COMMA: return ",";
    case VK_OEM_PERIOD: return ".";
    case VK_OEM_2: return "/";
    case VK_LBUTTON: return "MouseL";
    case VK_RBUTTON: return "MouseR";
    case VK_MBUTTON: return "MouseM";
    case VK_XBUTTON1: return "Mouse4";
    case VK_XBUTTON2: return "Mouse5";
    case VK_INSERT: return "Insert";
    case VK_DELETE: return "Delete";
    case VK_HOME: return "Home";
    case VK_END: return "End";
    case VK_PRIOR: return "PgUp";
    case VK_NEXT: return "PgDn";
    case VK_UP: return "Up";
    case VK_DOWN: return "Down";
    case VK_LEFT: return "Left";
    case VK_RIGHT: return "Right";
    default: snprintf(buf, sizeof(buf), "VK_%02X", vk); return buf;
    }
}

enum FieldType : uint8_t { FT_FLOAT = 0, FT_INT32 = 1, FT_UINT32 = 2, FT_BOOL = 3, FT_UINT64 = 4, FT_BALLISTIC = 5, FT_UINT16 = 6 };

struct FieldDesc {
    const char* nameZh;
    const char* nameEn;
    uint16_t    offset;
    uint8_t     type;  // FieldType
};

static const FieldDesc g_DSSBombFields[] = {
    { "生成计时最小 X", "SpawnTimerMinX",  0x00, FT_FLOAT },
    { "生成计时最小 Y", "SpawnTimerMinY",  0x04, FT_FLOAT },
    { "生成计时最大 X", "SpawnTimerMaxX",  0x08, FT_FLOAT },
    { "生成计时最大 Y", "SpawnTimerMaxY",  0x0C, FT_FLOAT },
    { "生成实体(hash)", "SpawnEntity(hash)",  0x10, FT_UINT64 },
    { "随机偏移距离 X", "RandOffsetDistX", 0x18, FT_FLOAT },
    { "随机偏移距离 Y", "RandOffsetDistY", 0x1C, FT_FLOAT },
    { "缩放率",                  "ScaleRate",          0x20, FT_BOOL  },
    { "原点生成",     "SpawnOnOrigin",      0x21, FT_BOOL  },
    { "导航网格生成", "SpawnOnNavmesh", 0x22, FT_BOOL  },
    { "生成时暂停", "PauseWhileSpawned", 0x23, FT_BOOL  },
    { "初始激活",     "StartActive",        0x24, FT_BOOL  },
    { "避开物体距离", "AvoidObjLocDist", 0x28, FT_FLOAT },
};
static const int g_DSSBombFieldCount = _countof(g_DSSBombFields);

static const FieldDesc g_DSSEagleFields[] = {
    { "存活时间最小", "LifetimeMin",       0x00, FT_FLOAT },
    { "存活时间最大", "LifetimeMax",       0x04, FT_FLOAT },
    { "生成冷却最小", "SpawnCooldownMin",  0x08, FT_FLOAT },
    { "生成冷却最大", "SpawnCooldownMax",  0x0C, FT_FLOAT },
    { "鹰击风暴半径", "EagleStormRadius",  0x10, FT_FLOAT },
    { "鹰击类型",                         "EagleType",         0x14, FT_INT32 },
};
static const int g_DSSEagleFieldCount = _countof(g_DSSEagleFields);

/* ============================================================
 *  Feature Table State (independent AOB scan, not using EditorState)
 * ============================================================ */

struct FeatureTable {
    uintptr_t dataBase = 0;
    uint32_t  stride = 0;
    uint32_t  dataOffset = 0;  // offset from raw table to field data area
    uintptr_t gameStructPtr = 0;  // address of game struct pointer global
    uint32_t  structOffset = 0;  // offset within game struct to table pointer
    int       maxEntries = 0;  // cached max entry count
    int       selected = 0;
    bool      valid = false;
    bool      scanDone = false;
    char      hashBuf[32] = {}; // per-table hash input buffer

    uintptr_t Entry() const {
        return (valid && dataBase) ? dataBase + (uintptr_t)stride * selected : 0;
    }
    // Total hash slots in the lookup table (each slot is 16 bytes)
    int TotalSlots() const { return dataOffset ? (int)(dataOffset / 16) : 0; }
    // Base of hash lookup area
    uintptr_t HashBase() const { return (valid && dataBase && dataOffset) ? (dataBase - dataOffset) : 0; }
};

static FeatureTable g_tblBombardment;
static FeatureTable g_tblEagle;
static FeatureTable g_tblDSSBomb;
static FeatureTable g_tblDSSEagle;

/* Language helper: returns Chinese text if g_bLangCN, English otherwise */
static const char* T(const char* zh, const char* en)
{
    return g_bLangCN ? zh : en;
}

static std::string GetConfigDir()
{
    char exePath[MAX_PATH] = {};
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    // Strip filename: "...\Helldivers 2\bin\helldivers2.exe" -> "...\Helldivers 2\bin\"
    char* lastSlash = strrchr(exePath, '\\');
    if (lastSlash) *(lastSlash + 1) = '\0';
    // Go up from bin\ to game root: "...\Helldivers 2\bin\" -> "...\Helldivers 2\"
    std::string dir = exePath;
    // Strip trailing "bin\" if present
    if (dir.size() >= 4 && dir.substr(dir.size() - 4) == "bin\\")
        dir = dir.substr(0, dir.size() - 4);
    dir += "BOX\\";
    // 确保 BOX 文件夹存在(幂等, 已存在返回 ERROR_ALREADY_EXISTS 不影响)
    CreateDirectoryA(dir.c_str(), nullptr);
    return dir;
}


static void EnsureHashFilesLoaded()
{
    static bool s_loaded = false;
    if (s_loaded) return;
    s_loaded = true;
}

/* ============================================================
 *  INI Save / Load / Auto Apply
 *  Matches original: sub_18018C300 (save), sub_18018DA70 (apply)
 * ============================================================ */

 // Simple key=value INI writer
static bool SaveEditorINI(const char* filename, uint32_t id, uint64_t hash,
    const std::vector<std::pair<std::string, std::string>>& fields)
{
    std::string path = GetConfigDir() + filename;
    std::ofstream f(path);
    if (!f.is_open()) { Log("Failed to write %s", path.c_str()); return false; }
    f << "[Editor]\n";
    f << "ID=" << id << "\n";
    f << "Hash=" << hash << "\n";
    for (auto& kv : fields)
        f << kv.first << "=" << kv.second << "\n";
    Log("Saved config to %s", filename);
    return true;
}

// Simple key=value INI reader
static bool LoadEditorINI(const char* filename, std::map<std::string, std::string>& out)
{
    std::string path = GetConfigDir() + filename;
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::string line;
    while (std::getline(f, line))
    {
        if (line.empty() || line[0] == '[') continue;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        out[line.substr(0, eq)] = line.substr(eq + 1);
    }
    return true;
}

static bool HashComboGetter(void* data, int idx, const char** out_text)
{
    auto* entries = (const std::vector<HashEntry>*)data;
    if (idx < 0 || idx >= (int)entries->size()) return false;
    const auto& e = (*entries)[idx];
    if (g_bLangCN && e.HasNameZh())
        *out_text = e.NameZh();
    else
        *out_text = e.Name();
    return true;
}
static bool HashCombo(const char* label, uint64_t* currentValue, std::vector<HashEntry>& entries, bool* dropdownState = nullptr, float fixedWidth = 0.0f)
{
    bool changed = false;

    // Determine mode: if no dropdown state or entries empty, raw input only
    bool useCombo = (dropdownState && *dropdownState && !entries.empty());

    // Calculate width: use fixedWidth if > 0, otherwise auto-fill
    float reserveWidth = (dropdownState && !entries.empty()) ? 100.0f : 0.0f;
    float itemWidth = (fixedWidth > 0.0f) ? fixedWidth : (ImGui::GetContentRegionAvail().x - reserveWidth);
    if (itemWidth < 100.0f) itemWidth = 100.0f;

    if (useCombo)
    {
        int currentIdx = -1;
        for (int i = 0; i < (int)entries.size(); i++)
        {
            if (entries[i].hash == *currentValue) { currentIdx = i; break; }
        }
        ImGui::SetNextItemWidth(itemWidth);
        // popup_max_height_in_items = 20，默认为 8 项；内容不足时 ImGui 自动按实际内容收缩
        if (ImGui::Combo(label, &currentIdx, HashComboGetter, (void*)&entries, (int)entries.size(), 20))
        {
            if (currentIdx >= 0 && currentIdx < (int)entries.size())
            {
                *currentValue = entries[currentIdx].hash;
                changed = true;
            }
        }
    }
    else
    {
        char buf[32];
        snprintf(buf, sizeof(buf), "%llu", (unsigned long long) * currentValue);
        ImGui::SetNextItemWidth(itemWidth);
        // EnterReturnsTrue 之外, 输入过程中内容变化也立即写入(避免"改了没按回车=没生效")
        if (ImGui::InputText(label, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
        {
            *currentValue = strtoull(buf, nullptr, 10);
            changed = true;
        }
    }

    // Dropdown toggle checkbox (same line, after the combo/input)
    if (dropdownState && !entries.empty())
    {
        ImGui::SameLine();
        char cbLabel[64];
        snprintf(cbLabel, sizeof(cbLabel), T("下拉框%s", "Dropdown%s"), label);
        ImGui::Checkbox(cbLabel, dropdownState);
    }

    return changed;
}

struct EditorState
{
    bool      initialized = false;
    bool      initFailed = false;  // sig scan failed (permanent)
    bool      sigFound = false;  // sig matched, but deref might be null (retryable)
    char      statusMsg[256] = {};
    uintptr_t sigMatch = 0;     // cached AOB match address
    uintptr_t dataTable = 0;
    uint32_t  entryStride = 0;    // from BA instruction: bytes per data entry
    uint32_t  mapOffset = 0;    // from imul*16: mapping table size / dataTable offset
    uint32_t  maxId = 0;    // computed from mapping table at runtime
    uint32_t  currentId = 0;
    uint64_t  currentHash = 0;

    // Hash->ID mapping table (sits at dataTable - mapOffset in game memory)
    // Format: 16 bytes per entry = [hash:uint64][id:uint32][pad:uint32]
    // Count = mapOffset / 16
    uintptr_t MappingBase() const { return dataTable ? dataTable - mapOffset : 0; }
    uint32_t  MappingCount() const { return mapOffset / 16; }

    // Lookup: find ID for a given hash, returns true if found
    bool LookupIdByHash(uint64_t hash, uint32_t& outId) const
    {
        uintptr_t base = MappingBase();
        uint32_t count = MappingCount();
        if (!base || !count) return false;
        for (uint32_t i = 0; i < count; i++)
        {
            uint64_t entryHash = *(uint64_t*)(base + 16 * i);
            uint32_t entryId = *(uint32_t*)(base + 16 * i + 8);
            if ((entryHash | entryId) && entryHash == hash)
            {
                outId = entryId;
                return true;
            }
        }
        return false;
    }

    // Lookup: find hash for current ID
    uint64_t LookupHashById() const
    {
        uintptr_t base = MappingBase();
        uint32_t count = MappingCount();
        if (!base || !count) return 0;
        for (uint32_t i = 0; i < count; i++)
        {
            uint64_t entryHash = *(uint64_t*)(base + 16 * i);
            uint32_t entryId = *(uint32_t*)(base + 16 * i + 8);
            if ((entryHash | entryId) && entryId == currentId)
                return entryHash;
        }
        return 0;
    }
};



static bool ResolveTable(uintptr_t match, uintptr_t gameBasePtr, EditorState& state, const char* editorName, bool useMountSearch = false, bool silent = false)
{
    // 1. Extract ENTRY STRIDE from backward search (NOT max_id!)
    //    Original stores this as qword_XXXX90 and uses it for: entry = dataTable + entryStride * id
    state.entryStride = 0;
    if (useMountSearch)
    {
        for (uintptr_t s = match; s > match - 128; s--)
        {
            if (*(uint16_t*)s == 0x8D44 && *(uint8_t*)(s + 2) == 0x42)
            {
                state.entryStride = *(uint32_t*)(s - 4); break;
            }
        }
    }
    else
    {
        // Original has NO distance limit - search until found
        for (uintptr_t s = match; s > match - 512; s--)
        {
            if (*(uint8_t*)s == 0xBA)
            {
                state.entryStride = *(uint32_t*)(s + 1); break;
            }
        }
    }
    if (!silent) Log("[%s] EntryStride: %u", editorName, state.entryStride);

    // 2. Find first E8 (call) forward from match
    uintptr_t callSite = 0;
    for (uintptr_t s = match; s < match + 32; s++)
    {
        if (*(uint8_t*)s == 0xE8) { callSite = s; break; }
    }
    if (!callSite) { if (!silent) Log("[%s] No call found", editorName); return false; }
    uintptr_t callTarget = ResolveRIP(callSite, 1, 5);
    if (!silent) Log("[%s] Call target: 0x%llX", editorName, callTarget);

    // 1b. entryStride 回退: 若前面没搜到 (如阵营), 从 call 目标里搜 "imul r64,r64,imm" 取条目大小。
    //     call 目标内常有 "imul rax,rcx,<stride>" 算条目地址 (48 6B Cx imm8 或 48 69 Cx imm32)。
    if (state.entryStride == 0)
    {
        for (uintptr_t s = callTarget; s < callTarget + 256; s++)
        {
            // 48 6B Cx imm8 (REX.W imul reg,r/m,imm8)
            if (*(uint8_t*)s == 0x48 && *(uint8_t*)(s + 1) == 0x6B && (*(uint8_t*)(s + 2) & 0xC0) == 0xC0)
            {
                state.entryStride = *(uint8_t*)(s + 3); break;
            }
            // 48 69 Cx imm32 (REX.W imul reg,r/m,imm32)
            if (*(uint8_t*)s == 0x48 && *(uint8_t*)(s + 1) == 0x69 && (*(uint8_t*)(s + 2) & 0xC0) == 0xC0)
            {
                state.entryStride = *(uint32_t*)(s + 3); break;
            }
        }
        if (!silent) Log("[%s] EntryStride(fallback): %u", editorName, state.entryStride);
    }

    // 3. Find "4C 8B 90" -> extract table_offset
    uint32_t tableOffset = 0;
    for (uintptr_t s = callTarget; s < callTarget + 256; s++)
    {
        if (*(uint8_t*)s == 0x4C && *(uint8_t*)(s + 1) == 0x8B && *(uint8_t*)(s + 2) == 0x90)
        {
            tableOffset = *(uint32_t*)(s + 3); break;
        }
    }
    if (!silent) Log("[%s] TableOffset: 0x%X", editorName, tableOffset);

    // 4. Find "69 Cx" -> mapOffset = rawStride * 16 (mapping table size, NOT entry stride!)
    uint32_t rawStride = 0;
    for (uintptr_t s = callTarget; s < callTarget + 256; s++)
    {
        if (*(uint8_t*)s == 0x69 && (*(uint8_t*)(s + 1) & 0xF0) == 0xC0)
        {
            rawStride = *(uint32_t*)(s + 2); break;
        }
    }
    state.mapOffset = rawStride * 16;
    // 回退: 挂载这类 mapping 表大小是硬编码的, call 目标里没有 imul(69 Cx),
    //       而是 "add rax, imm32" (48 05 ?? ?? ?? ??) 直接加上数据区偏移。
    //       (反编译: return mapBase + entryId*stride + 0x1400; 那个 0x1400 即 mapOffset)
    if (state.mapOffset == 0)
    {
        for (uintptr_t s = callTarget; s < callTarget + 256; s++)
        {
            if (*(uint8_t*)s == 0x48 && *(uint8_t*)(s + 1) == 0x05)
            {
                state.mapOffset = *(uint32_t*)(s + 2); break;
            }
        }
    }
    if (!silent) Log("[%s] MapOffset=0x%X (raw=%u)", editorName, state.mapOffset, rawStride);

    // 5. Deref pointer chain: dataTable = tablePtr + mapOffset
    //    根指针: 游戏更新后, 各编辑器用的全局根指针不再等于共享 gameBasePtr。
    //    sig 自身就含一条 "mov reg,[rip+disp]" 加载它自己的根 (挂载/装备是 48 8B 0D,
    //    阵营是 4C 8B 05)。优先从 sig 附近解析出该编辑器自己的根指针, 失败再回退 gameBasePtr。
    uintptr_t rootPtr = 0;
    for (uintptr_t s = match; s < match + 24; s++)
    {
        // 48 8B 0D (mov rcx,[rip+d]) 或 48 8B 1D (mov rbx) 或 4C 8B 05 (mov r8) 等 RIP 相对取全局
        if ((*(uint8_t*)s == 0x48 || *(uint8_t*)s == 0x4C) && *(uint8_t*)(s + 1) == 0x8B)
        {
            uint8_t modrm = *(uint8_t*)(s + 2);
            // modrm = 00 xxx 101 (mod=00, rm=101 => RIP相对); xxx=reg, 任意
            if ((modrm & 0xC7) == 0x05)
            {
                rootPtr = ResolveRIP(s, 3, 7);
                break;
            }
        }
    }
    if (!rootPtr) rootPtr = gameBasePtr;   // 回退
    if (!silent) Log("[%s] RootPtr: 0x%llX", editorName, rootPtr);

    uintptr_t base = *(uintptr_t*)rootPtr;
    if (!base) { if (!silent) Log("[%s] Game base is null", editorName); return false; }
    uintptr_t tablePtr = *(uintptr_t*)(base + tableOffset);
    if (!tablePtr) { if (!silent) Log("[%s] Table ptr is null", editorName); return false; }

    state.dataTable = tablePtr + state.mapOffset;
    if (!silent) Log("[%s] DataTable: 0x%llX", editorName, state.dataTable);

    // 6. Compute real maxId by scanning mapping table (original: dword_XXXX98)
    state.maxId = 0;
    uintptr_t mapBase = state.MappingBase();
    uint32_t mapCount = state.MappingCount();
    if (mapBase && mapCount)
    {
        for (uint32_t i = 0; i < mapCount; i++)
        {
            uint64_t h = *(uint64_t*)(mapBase + 16 * i);
            uint32_t id = *(uint32_t*)(mapBase + 16 * i + 8);
            if ((h | id) && id > state.maxId)
                state.maxId = id;
        }
    }
    if (!silent) Log("[%s] MaxID: %u (from mapping table)", editorName, state.maxId);
    return true;
}
#pragma pack(push, 1)
struct MountSlot
{
    uint64_t itemHash;
    uint32_t attachNode;
    uint32_t mountSide;
    uint8_t  _pad[8];
};
#pragma pack(pop)

static const char* g_MountSideNames[] = {
    "Common", "Left", "Right", "Top", "Bottom", "Front", "Back"
};
static const int g_MountSideCount = 7;

static EditorState g_mount;
static EditorState g_inventory;
static EditorState g_faction;


// --- Bombardment Entry (stride 0xB8) ---
#pragma pack(push, 1)
struct BombardmentEntry {
    float    InitialDelay;              // +0x00
    int32_t  NumberOfBombs;             // +0x04
    float    BombInterval;              // +0x08
    float    BombIntervalRandomOffset;  // +0x0C
    float    WanderOffsetRadiusMin;     // +0x10
    float    WanderOffsetRadiusMax;     // +0x14
    int32_t  NumberOfSalvos;            // +0x18
    float    SalvoInterval;             // +0x1C
    float    SalvoIntervalRandomOffset; // +0x20
    float    AreaSize;                  // +0x24
    float    WanderStartAreaRadius;     // +0x28
    float    FireFromHeight;            // +0x2C
    float    FiringAngleOffsetX;        // +0x30
    float    FiringAngleOffsetY;        // +0x34
    float    FiringAngleOffsetZ;        // +0x38
    uint8_t  FireFromShip;              // +0x3C
    uint8_t  _pad0[3];
    uint32_t ProjectileIDs[8];          // +0x40 ~ +0x5F
    float    WalkSpeed;                 // +0x60
    uint8_t  _gap0[20];
    float    StartDelay;                // +0x78
    float    WalkAngleDegree;           // +0x7C
    float    WalkOffsetFraction;        // +0x80
};
#pragma pack(pop)

// --- Eagle Entry (stride 0x98) ---
#pragma pack(push, 1)
struct EagleEntry {
    uint8_t  _unk0[8];                  // +0x00
    float    FlybyDistance;              // +0x08
    float    FlybyCooldown;             // +0x0C
    int32_t  PayloadType;               // +0x10
    int32_t  PatternType;               // +0x14
    int32_t  ProjectileTypeID;          // +0x18
    float    TargetAngle;               // +0x1C
    uint8_t  _gap0[4];
    float    SearchRadius;              // +0x24
    float    FireDuration;              // +0x28
    float    BombInterval;              // +0x2C
    float    BombPredictionInterval;    // +0x30
    float    ApproachDistanceMin;       // +0x34
    float    ApproachDistanceMax;       // +0x38
    float    ApproachHeightMin;         // +0x3C
    float    ApproachHeightMax;         // +0x40
    float    NumberOfAnglesToTry;       // +0x44
    float    NumberOfHeightToTry;       // +0x48
    float    AttackMovement;            // +0x4C
    float    EvadeMovement;             // +0x50
    float    DamagedMovementSpeed;      // +0x54
    float    Acceleration;              // +0x58
    float    Deceleration;              // +0x5C
    float    DamageCooldown;            // +0x60
    float    MasterTargetPosAdj;        // +0x64
    float    MasterTargetEnemyCount;    // +0x68
    float    StrafingRunLength;         // +0x6C
    float    StrafingRunTargetAdj;      // +0x70
    float    StrafingRunTargetBiasTime; // +0x74
    float    StrafingRunFireDistance;   // +0x78
};
#pragma pack(pop)

// --- DSS Bombardment Entry (stride 0x38) ---
#pragma pack(push, 1)
struct DSSBombardmentEntry {
    float    SpawnTimerMinX;             // +0x00
    float    SpawnTimerMinY;             // +0x04
    float    SpawnTimerMaxX;             // +0x08
    float    SpawnTimerMaxY;             // +0x0C
    uint64_t SpawnEntity;                // +0x10
    float    RandomOffsetDistRangeX;     // +0x18
    float    RandomOffsetDistRangeY;     // +0x1C
    uint8_t  ScaleRateOnObjComp;         // +0x20
    uint8_t  SpawnOnOrigin;              // +0x21
    uint8_t  SpawnOnNavmesh;             // +0x22
    uint8_t  PauseWhileSpawned;          // +0x23
    uint8_t  StartActive;                // +0x24
    uint8_t  _pad0[3];
    float    AvoidObjLocDistance;         // +0x28
};
#pragma pack(pop)

// --- DSS Eagle Entry (single entry) ---
#pragma pack(push, 1)
struct DSSEagleEntry {
    float    LifetimeMin;                // +0x00
    float    LifetimeMax;                // +0x04
    float    SpawnCooldownMin;           // +0x08
    float    SpawnCooldownMax;           // +0x0C
    float    EagleStormRadius;           // +0x10
    int32_t  EagleType;                  // +0x14
};
#pragma pack(pop)

/* ============================================================
 *  Mission Editor Structures & State
 *  (Ported from HD2_MissionEditor / structures.h)
 * ============================================================ */

constexpr uint32_t MISSION_COUNT = 162;
constexpr uint32_t OBJECTIVE_COUNT = 32;
constexpr uint32_t QUEST_TYPE_COUNT = 4;
// 任务数组地址 (SuperMissionEditor CT v1.0.4.1.3 / 1.007.100: game.dll+0x3773420, 注释 C8859069)
// 结构 1.007.100: Unk1 后插入 28 字节, questType 从 8 缩到 4, 单条 0x368 -> 0x380
//   (0x2A1A6F0/148 → 0x2A76290/161 → 0x3773420/162)
static uintptr_t MISSION_OFFSET = 0x3773420;
constexpr uint32_t MISSION_VALIDATION = 0xA954D7AA;
constexpr uint32_t MISSION_NAME_OFF = 0x340;

#pragma pack(push, 1)
struct MissionObjective {
    uint32_t ID1;               // +0x00
    uint32_t ID2;               // +0x04
    uint8_t  UnkX;              // +0x08
    uint8_t  _pad0[3];          // +0x09
    uint32_t objectiveType;     // +0x0C
    uint32_t MinGenerate;       // +0x10
    uint32_t MaxGenerate;       // +0x14
};
static_assert(sizeof(MissionObjective) == 24, "MissionObjective size mismatch");

struct Mission {
    uint32_t         Unk0;                          // +0x000
    uint8_t          generateInOperation;           // +0x004
    uint8_t          _pad0[3];                      // +0x005
    uint32_t         Faction;                       // +0x008
    uint32_t         MinLvl;                        // +0x00C
    uint32_t         MaxLvl;                        // +0x010
    uint32_t         Unk1;                          // +0x014
    uint8_t          _padNew[28];                   // +0x018  1.007.100 新增
    uint8_t          questType[QUEST_TYPE_COUNT];   // +0x034  (原 8 字节, 现 4)
    uint64_t         Unk2;                          // +0x038
    MissionObjective Objectives[OBJECTIVE_COUNT];   // +0x040  (768 bytes)
    uint32_t         MissionName;                   // +0x340
    uint32_t         MissionShortDesc;              // +0x344
    uint32_t         MissionDesc;                   // +0x348
    uint32_t         Unk3;                          // +0x34C
    uint8_t          Unk4[8];                       // +0x350
    uint64_t         Unk5;                          // +0x358
    uint64_t         Unk6;                          // +0x360
    uint64_t         Unk7;                          // +0x368
    uint32_t         Unk8;                          // +0x370
    uint8_t          _pad1[4];                      // +0x374
    uint64_t         Unk9;                          // +0x378
};
static_assert(sizeof(Mission) == 0x380, "Mission size mismatch");
static_assert(offsetof(Mission, MissionName) == MISSION_NAME_OFF, "MissionName offset mismatch");
#pragma pack(pop)

static Mission* g_pMissions = nullptr;
static Mission   g_missionBackup[MISSION_COUNT] = {};
static bool      g_missionInitDone = false;
static bool      g_missionValid = false;
static int       g_missionSelected = 0;
static int       g_objSelected = 0;
static bool      g_objId1Dropdown = false;

static const char* FactionName(uint32_t f) {
    switch (f) {
    case 2: return "虫族 (Terminid)";
    case 3: return "机械 (Automaton)";
    case 4: return "光明 (Illuminate)";
    default: return "未知";
    }
}

// 下拉框列表: 值与显示文本一比一取自 SuperMissionEditor CT v1.0.4.0
static const uint32_t g_MsnFactionVals[] = { 2, 3, 4 };
static const char* g_MsnFactionItemsZh[] = { "2: 虫族", "3: 机械", "4: 光明" };
static const char* g_MsnFactionItems[]   = { "2: Terminid", "3: Automaton", "4: Illuminate" };

static const uint8_t g_MsnQuestVals[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static const char* g_MsnQuestItemsZh[] = {
    "1: 普通地图1 40分钟", "2: 歼灭 15分钟", "3: 普通地图2 40分钟", "4: 普通地图 15分钟",
    "5: 教程", "6: 闪电战 12分钟", "7: 普通地图3 40分钟", "8: 突击队 40分钟",
};
static const char* g_MsnQuestItems[] = {
    "1: NormalMap1 40min", "2: 15min Eradicate map", "3: NormalMap2 40min", "4: NormalMap 15min",
    "5: Tutorial", "6: Blitz 12min", "7: NormalMap3 40min", "8: Commando 40min",
};

static const uint32_t g_MsnObjVals[] = { 0, 1, 2, 3, 4, 5 };
static const char* g_MsnObjItemsZh[] = {
    "0: 主要目标", "1: 次要目标", "2: 可选(始终显示1)",
    "3: 可选(始终显示0)", "4: 可选(显示全部)", "5: 撤离?",
};
static const char* g_MsnObjItems[] = {
    "0: Main Objective", "1: Sub Objective", "2: Optional (Always Display 1)",
    "3: Optional (Always Display 0)", "4: Optional (Always Display all)", "5: Extraction?",
};

static const char* QuestTypeName(uint8_t t) {
    switch (t) {
    case 1: return "普通地图1 40分钟";
    case 2: return "歼灭 15分钟";
    case 3: return "普通地图2 40分钟";
    case 4: return "普通地图 15分钟";
    case 5: return "教程";
    case 6: return "闪电战 12分钟";
    case 7: return "普通地图3 40分钟";
    case 8: return "突击队 40分钟";
    default: return "未知";
    }
}

static const char* ObjectiveTypeName(uint32_t t) {
    switch (t) {
    case 0: return "主要目标";
    case 1: return "次要目标";
    case 2: return "可选(始终显示1)";
    case 3: return "可选(始终显示0)";
    case 4: return "可选(显示全部)";
    case 5: return "撤离";
    default: return "未知";
    }
}

// --- Field descriptor tables ---
static const FieldDesc g_BombardmentFields[] = {
    { "初始生成延迟",   "InitialSpawnDelay",           0x00, FT_FLOAT },
    { "弹药类型数量",   "ProjectileTypeCount",         0x04, FT_INT32 },
    { "炸弹间隔",       "BombInterval",                0x08, FT_FLOAT },
    { "炸弹间隔随机偏移", "BombIntervalRandOffset", 0x0C, FT_FLOAT },
    { "偏移最小半径", "OffsetRadiusMin",        0x10, FT_FLOAT },
    { "偏移最大半径", "OffsetRadiusMax",        0x14, FT_FLOAT },
    { "轰炸次数",       "BombardmentCount",            0x18, FT_INT32 },
    { "每一次炸弹间隔", "PerSalvoBombInterval",      0x1C, FT_FLOAT },
    { "每次炸弹随机间隔偏移", "PerSalvoBombIntervalRand", 0x20, FT_FLOAT },
    { "范围大小",       "AreaSize",                    0x24, FT_FLOAT },
    { "开始范围大小", "StartAreaSize",          0x28, FT_FLOAT },
    { "发射高度",       "FireFromHeight",              0x2C, FT_FLOAT },
    { "发射角度偏移 X", "FiringAngleOffsetX", 0x30, FT_FLOAT },
    { "发射角度偏移 Y", "FiringAngleOffsetY", 0x34, FT_FLOAT },
    { "发射角度偏移 Z", "FiringAngleOffsetZ", 0x38, FT_FLOAT },
    { "从舰船发射", "FireFromShip",          0x3C, FT_BOOL  },
    { "弹药ID 1", "ProjectileID #1", 0x40, FT_BALLISTIC },
    { "弹药ID 2", "ProjectileID #2", 0x44, FT_BALLISTIC },
    { "弹药ID 3", "ProjectileID #3", 0x48, FT_BALLISTIC },
    { "弹药ID 4", "ProjectileID #4", 0x4C, FT_BALLISTIC },
    { "弹药ID 5", "ProjectileID #5", 0x50, FT_BALLISTIC },
    { "弹药ID 6", "ProjectileID #6", 0x54, FT_BALLISTIC },
    { "弹药ID 7", "ProjectileID #7", 0x58, FT_BALLISTIC },
    { "弹药ID 8", "ProjectileID #8", 0x5C, FT_BALLISTIC },
    { "行走速度", "WalkSpeed",              0x60, FT_FLOAT },
    { "起始延迟", "StartDelay",             0x78, FT_FLOAT },
    { "行走角度", "WalkAngleDegree",        0x7C, FT_FLOAT },
    { "行走偏移比例", "WalkOffsetFraction", 0x80, FT_FLOAT },
};
static const int g_BombardmentFieldCount = _countof(g_BombardmentFields);

static const FieldDesc g_EagleFields[] = {
    { "飞越距离", "FlybyDistance",           0x08, FT_FLOAT },
    { "冷却", "FlybyCooldown",               0x0C, FT_FLOAT },
    { "载荷类型", "PayloadType",             0x10, FT_INT32 },
    { "模式类型", "PatternType",             0x14, FT_INT32 },
    { "弹头ID", "ProjectileTypeID",          0x18, FT_BALLISTIC },
    { "目标角度", "TargetAngle",             0x1C, FT_FLOAT },
    { "搜索半径", "SearchRadius",            0x24, FT_FLOAT },
    { "开火持续时间", "FireDuration",   0x28, FT_FLOAT },
    { "炸弹间隔", "BombInterval",            0x2C, FT_FLOAT },
    { "重新投放炸弹间隔", "BombRedropInterval", 0x30, FT_FLOAT },
    { "最小接近距离", "ApproachDistMin", 0x34, FT_FLOAT },
    { "最大接近距离", "ApproachDistMax", 0x38, FT_FLOAT },
    { "最小接近高度", "ApproachHtMin",   0x3C, FT_FLOAT },
    { "最大接近高度", "ApproachHtMax",   0x40, FT_FLOAT },
    { "角度数量", "NumAnglesToTry",  0x44, FT_FLOAT },
    { "高度数量", "NumHeightToTry",  0x48, FT_FLOAT },
    { "攻击速度", "AttackMovement",          0x4C, FT_FLOAT },
    { "躲避速度", "EvadeMovement",           0x50, FT_FLOAT },
    { "受伤移动速度", "DamagedMoveSpeed", 0x54, FT_FLOAT },
    { "加速度", "Acceleration",            0x58, FT_FLOAT },
    { "减速度", "Deceleration",            0x5C, FT_FLOAT },
    { "受伤维修增加cd", "DamageCooldown",    0x60, FT_FLOAT },
    { "目标位置调整", "MasterTargetPosAdj", 0x64, FT_FLOAT },
    { "目标敌人数", "MasterTargetEnemyCnt", 0x68, FT_FLOAT },
    { "扫射长度", "StrafingRunLength",       0x6C, FT_FLOAT },
    { "扫射目标调整", "StrafingRunTargetAdj", 0x70, FT_FLOAT },
    { "扫射目标偏移时间", "StrafingRunBiasTime", 0x74, FT_FLOAT },
    { "扫射距离", "StrafingRunFireDist", 0x78, FT_FLOAT },
};
static const int g_EagleFieldCount = _countof(g_EagleFields);

// 武器编辑扩展字段: 与外部读取器 main.cpp 的 F_RECOIL / F_RELOAD 一比一对应。
// 带分组名, 渲染时按 group 断行, 所以单独一个结构而不复用 FieldDesc。
struct WeapFieldDesc {
    const char* zh;
    const char* en;
    uint16_t    off;
    uint8_t     type;   // FieldType
    const char* group;  // 非空则在此字段前插入分组标题
};

// 射击模式枚举: 与游戏 datalib FireMode 一比一 (uint32, iota)
//   0 None / 1 Automatic / 2 Single / 3 Burst
//   4 Safety_Off / 5 Charge_Safety_On / 6 Charge_Safety_Off / 7 Safety_On
// 旧表只有 6 项且顺序错位 (0=半自动 实际是无, 1=保险 实际是全自动),
// 值 6/7 还会把 Combo 顶出范围, 退化成数字框。
static const char* g_FireModeItems[]   = {
    "None", "Auto", "Semi", "Burst",
    "Safety Off", "Charge Safety On", "Charge Safety Off", "Safety On"
};
static const char* g_FireModeItemsZh[] = {
    "无", "全自动", "半自动", "连发",
    "保险关", "蓄力保险开", "蓄力保险关", "保险开"
};
static const int   g_FireModeCount     = _countof(g_FireModeItems);
// 用本文件私有类型标记走下拉分支(不动全局 FieldType 枚举)
static const uint8_t FT_FIREMODE      = 200;
static const uint8_t FT_NOISETEMPLATE = 201;

static bool DrawFireModeCombo(const char* uid, int32_t* v)
{
    if (*v >= 0 && *v < g_FireModeCount) {
        int cur = (int)*v;
        const char** items = g_bLangCN ? g_FireModeItemsZh : g_FireModeItems;
        if (ImGui::Combo(uid, &cur, items, g_FireModeCount)) {
            *v = (int32_t)cur;
            return true;
        }
        return false;
    }
    return ImGui::InputInt(uid, v);
}

// 后坐力表(0x158 字节)按 UI 分区拆开, 每区一个折叠框。偏移与 main.cpp F_RECOIL 一致。
static const WeapFieldDesc g_Fields后坐力[] = {
    { "水平值",     "Horizontal",        0x000, FT_FLOAT, nullptr },
    { "垂直值",     "Vertical",          0x004, FT_FLOAT, nullptr },
    { "相机-水平值", "Camera Horizontal", 0x014, FT_FLOAT, nullptr },
    { "相机-垂直值", "Camera Vertical",   0x018, FT_FLOAT, nullptr },
};
static const WeapFieldDesc g_Fields散布[] = {
    { "散布-水平值", "Spread Horizontal", 0x044, FT_FLOAT, nullptr },
    { "散布-垂直值", "Spread Vertical",   0x048, FT_FLOAT, nullptr },
    { "全部摇摆",   "Sway All",          0x054, FT_FLOAT, nullptr },
    { "开镜摇摆",   "Sway Scoped",       0x070, FT_FLOAT, nullptr },
};
// 2026-09: 人体工学 0x154 → 0x164 (game.dll+75884A: 查后坐力表后 movss xmm1,[rax+164] 作为第一个输出字段)
static const WeapFieldDesc g_Fields人体工学[] = {
    { "人体工学",   "Ergonomics",        0x164, FT_FLOAT, nullptr },
};
// 后坐力条目 0x4D0。旧 0x158 布局里噪声模板/连发/射击模式在 0x74~0x8C,
// 中间插了几路 1.0 浮点 (开镜/第三人称倍率一类), 整型段后移 0x10:
//   0x078 枪声能见度 (仍是 float, 所以旧页这一项看起来正常)
//   0x084 噪声模板 (int, 0~28)
//   0x08C 连发数
//   0x090~0x09C 四档射击模式
// 旧偏移 0x07C/0x080/0x088 读到的是 1.0f 的位型 1065353216。
static const WeapFieldDesc g_Fields其他[] = {
    { "枪噪声模板", "Noise Template",         0x084, FT_NOISETEMPLATE, nullptr },
    { "枪声能见度", "Noise Visibility",       0x078, FT_FLOAT,         nullptr },
    { "连续射击数量", "Burst Count",          0x08C, FT_INT32,         nullptr },
    { "主要射击模式", "Fire Mode 1",          0x090, FT_FIREMODE,      nullptr },
    { "次要射击模式", "Fire Mode 2",          0x094, FT_FIREMODE,      nullptr },
    { "三级射击模式", "Fire Mode 3",          0x098, FT_FIREMODE,      nullptr },
    { "四级射击模式", "Fire Mode 4",          0x09C, FT_FIREMODE,      nullptr },
    { "瞄准跟随",   "Constrained Aim Leading", 0x168, FT_BOOL,         nullptr },
};
static const WeapFieldDesc g_ReloadFields[] = {
    { "是否可以移动装填", "Can Move While Reloading", 0x01, FT_BOOL,  nullptr },
    { "装填时间",         "Reload Time",              0x38, FT_FLOAT, nullptr },
};
static const int g_ReloadFieldCount = _countof(g_ReloadFields);
/* ============================================================
 *  Strategy Editor Renderer (ImGui)
 * ============================================================ */

 // 策略编辑状态


static void Render策略配置工具栏();   // 定义在 保存配置.h
static void RenderStrategyEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
        return;
    }

    float labelW = 150.0f;
    ImGui::Text(T("策略ID:", "Strategy ID:"));
    ImGui::SameLine(labelW);

    uint64_t curHash = (uint64_t)g_stratEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_stratIdDropdown)
    {
        int ci = -1;
        for (int i = 0; i < (int)策略ID.size(); i++)
            if (策略ID[i].hash == curHash) { ci = i; break; }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##StratIDCombo", &ci, HashComboGetter, (void*)&策略ID, (int)策略ID.size()))
        {
            if (ci >= 0 && ci < (int)策略ID.size()) { g_stratEditId = (int)策略ID[ci].hash; g_stratEditHash = 策略ID[ci].hash; }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tmp = g_stratEditId;
        if (ImGui::InputInt("##StratIDInput", &tmp, 1, 10))
        {
            if (tmp < 0) tmp = 0; g_stratEditId = tmp; g_stratEditHash = (uint64_t)tmp;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##SID", "Dropdown##SID"), &g_stratIdDropdown);

    uintptr_t tableEntry = mod.base + 偏移_策略修改地址 + (uintptr_t)g_stratEditId * 8;
    uintptr_t entryAddr = 0;
    __try { entryAddr = *(uintptr_t*)tableEntry; }
    __except (EXCEPTION_EXECUTE_HANDLER) { entryAddr = 0; }

    if (!entryAddr)
    {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("请选择要修改的策略查看数据", "Please select a strategy to modify and view its data"));
        Render策略配置工具栏();
        return;
    }
    ImGui::Separator();

    __try
    {
        // Name已移除，按钮移到底部

        // Category +3C 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x3C); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("类别:", "Category:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratCategory", &dv, 策略类别ID, &g_stratCategoryDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Uses +50 4B
        {
            int32_t* p = (int32_t*)(entryAddr + 0x50); int32_t v = *p;
            ImGui::Text("%s", T("使用次数:", "Uses:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##StratUses", &v, 1, 10)) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Spawn Time +54 Float
        { float* p = (float*)(entryAddr + 0x54); float v = *p; ImGui::Text("%s", T("生成时间:", "Spawn Time:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##StratSpawnT", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Spawn Radius +58 Float
        { float* p = (float*)(entryAddr + 0x58); float v = *p; ImGui::Text("%s", T("生成半径:", "Spawn Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##StratSpawnR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Beacon Linger Time +60 Float
        { float* p = (float*)(entryAddr + 0x60); float v = *p; ImGui::Text("%s", T("信标停留时间:", "Beacon Linger:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##StratBeaconL", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Extra Travel Time +64 Float
        { float* p = (float*)(entryAddr + 0x64); float v = *p; ImGui::Text("%s", T("额外飞行时间:", "Extra Travel:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##StratExtraT", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Cooldown +68 Float
        { float* p = (float*)(entryAddr + 0x68); float v = *p; ImGui::Text("%s", T("冷却时间:", "Cooldown:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##StratCooldown", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Cooldown If Fail +6C Float
        { float* p = (float*)(entryAddr + 0x6C); float v = *p; ImGui::Text("%s", T("失败冷却:", "Cooldown If Fail:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##StratCooldownFail", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Origin Type +70 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x70); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("来源类型:", "Origin Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratOrigin", &dv, 策略来源类型ID, &g_stratOriginTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Call In Type +74 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x74); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("呼叫类型:", "Call In Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratCallIn", &dv, 策略呼叫类型ID, &g_stratCallInTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Objective Requirement +7C 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x7C); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("目标要求:", "Objective Req:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratObjReq", &dv, 策略目标要求ID, &g_stratObjectiveReqDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Cooldown Type +94 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x94); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("冷却类型:", "Cooldown Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratCdType", &dv, 策略冷却类型ID, &g_stratCooldownTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Payload №1 +0x98二级指针 → ptr+0 8B
        {
            uintptr_t payPtr = 0; __try { payPtr = *(uintptr_t*)(entryAddr + 0x98); }
            __except (EXCEPTION_EXECUTE_HANDLER) { payPtr = 0; }
            if (payPtr) {
                uint64_t* p = (uint64_t*)(payPtr + 0); uint64_t dv = *p; bool ch = false;
                ImGui::Text("%s", T("载荷 1:", "Payload 1:")); ImGui::SameLine(labelW);
                if (HashCombo("##StratPay1", &dv, 空投物品ID, &g_stratPayloadDropdown)) ch = true;
                if (ch) { WriteGameMemory(p, &dv, sizeof(dv)); }
            }
            else { ImGui::Text("%s", T("载荷 1:", "Payload 1:")); ImGui::SameLine(labelW); ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "N/A"); }
        }

        // Payload №2 +0x98二级指针 → ptr+8 8B
        {
            uintptr_t payPtr = 0; __try { payPtr = *(uintptr_t*)(entryAddr + 0x98); }
            __except (EXCEPTION_EXECUTE_HANDLER) { payPtr = 0; }
            if (payPtr) {
                uint64_t* p = (uint64_t*)(payPtr + 8); uint64_t dv = *p; bool ch = false;
                ImGui::Text("%s", T("载荷 2:", "Payload 2:")); ImGui::SameLine(labelW);
                if (HashCombo("##StratPay2", &dv, 空投物品ID, &g_stratPayloadDropdown)) ch = true;
                if (ch) { WriteGameMemory(p, &dv, sizeof(dv)); }
            }
            else { ImGui::Text("%s", T("载荷 2:", "Payload 2:")); ImGui::SameLine(labelW); ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "N/A"); }
        }

        // Payload Spawn Position +A0 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xA0); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("载荷生成位置:", "Payload Spawn Pos:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratPaySpawn", &dv, 生成位置ID, &g_stratPaySpawnDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Package +A8 8B
        {
            uint64_t* p = (uint64_t*)(entryAddr + 0xA8); uint64_t dv = *p; bool ch = false;
            ImGui::Text("%s", T("包裹模型:", "Package:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratPkg", &dv, 包裹模型ID, &g_stratPackageDropdown)) ch = true;
            if (ch) { WriteGameMemory(p, &dv, sizeof(dv)); }
        }

        // Icon +B0 8B
        {
            uint64_t* p = (uint64_t*)(entryAddr + 0xB0); uint64_t dv = *p; bool ch = false;
            ImGui::Text("%s", T("图标:", "Icon:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratIcon", &dv, 策略图标ID, &g_stratIconDropdown)) ch = true;
            if (ch) { WriteGameMemory(p, &dv, sizeof(dv)); }
        }

        // HUD Type +B8 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xB8); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("HUD类型:", "HUD Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratHUD", &dv, HUD类型ID, &g_stratHUDDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Cost +BC 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xBC); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("费用:", "Cost:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##StratCost", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Is Enabled? +C0 4B (0:No 1:Yes)
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xC0); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("已启用:", "Enabled:")); ImGui::SameLine(labelW);
            static const char* ynItems[] = { "No","Yes" }; ImGui::SetNextItemWidth(-1);
            if (ImGui::Combo("##StratEnabled", &tv, ynItems, 2)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Depends On +C4 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xC4); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("依赖策略:", "Depends On:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratDepOn", &dv, 策略ID, &g_stratDependsOnDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Additional Stratagems +C8 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xC8); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("额外策略:", "Additional Strat:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratAddStrat", &dv, 策略ID, &g_stratAddStratDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Max in Loadout +CC 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xCC); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("最大携带:", "Max in Loadout:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##StratMaxLoad", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Beacon Color +D4 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xD4); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("信标颜色:", "Beacon Color:")); ImGui::SameLine(labelW);
            if (HashCombo("##StratBeaconColor", &dv, 策略颜色ID, &g_stratBeaconColorDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Ship Laser Pointer +D8 4B (0:No 1:Yes)
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xD8); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("舰船激光指示:", "Ship Laser Pointer:")); ImGui::SameLine(labelW);
            static const char* ynItems[] = { "No","Yes" }; ImGui::SetNextItemWidth(-1);
            if (ImGui::Combo("##StratShipLaser", &tv, ynItems, 2)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Use Alternate Cooldown +130 4B (0:No 1:Yes)
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x130); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("使用替代冷却:", "Use Alt Cooldown:")); ImGui::SameLine(labelW);
            static const char* ynItems[] = { "No","Yes" }; ImGui::SetNextItemWidth(-1);
            if (ImGui::Combo("##StratAltCd", &tv, ynItems, 2)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Extra Hellpods +134 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x134); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("额外地狱舱:", "Extra Hellpods:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##StratExtraHellpod", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // 标志位区域(6个一行) + Call In Logic Flags +78位域 + 任务特定/可选择/触发战争
        ImGui::Spacing(); ImGui::Separator();
        {
            struct { const char* zh; const char* en; uint32_t* addr; int bit; } items[] = {
                {"使用目标位置","Use Obj Pos",(uint32_t*)(entryAddr + 0x78),0},{"目标所有者","Owner",(uint32_t*)(entryAddr + 0x78),1},
                {"主机确认","Host Confirm",(uint32_t*)(entryAddr + 0x78),2},{"主机确认唯一实例","Host Confirm Unique",(uint32_t*)(entryAddr + 0x78),3},
                {"主机确认目标策略","Host Confirm Strat",(uint32_t*)(entryAddr + 0x78),4},{"未知","Unknown",(uint32_t*)(entryAddr + 0x78),5},
                {"被策略封锁器阻挡","Blocked",(uint32_t*)(entryAddr + 0x78),6},{"未知","Unknown2",(uint32_t*)(entryAddr + 0x78),7},
                {"任务结束后可用","Avail After Mission",(uint32_t*)(entryAddr + 0x78),8},
                {"任务特定","Mission Specific",(uint32_t*)(entryAddr + 0x80),0},{"可选择","Selectable",(uint32_t*)(entryAddr + 0x80),1},
                {"触发战争","Triggers War",(uint32_t*)(entryAddr + 0x90),0},
            };
            for (int fi = 0; fi < 12; fi++)
            {
                uint32_t cur = *(items[fi].addr);
                bool b = (cur & (1 << items[fi].bit)) != 0;
                ImGui::Text("%s", T(items[fi].zh, items[fi].en)); ImGui::SameLine();
                char flbl[32]; snprintf(flbl, sizeof(flbl), "##StratFlag%d", fi);
                if (ImGui::Checkbox(flbl, &b))
                {
                    uint32_t nv = b ? (cur | (1 << items[fi].bit)) : (cur & ~(1 << items[fi].bit));
                    WriteGameMemory(items[fi].addr, &nv, sizeof(nv));
                }
                if (fi != 5 && fi != 11) ImGui::SameLine();
            }
        }

        // 按钮区域(移到底部) 两行:5+4
        ImGui::Spacing(); ImGui::Separator();
        {
            const char* btnLabels[] = { "按钮1","按钮2","按钮3","按钮4","按钮5","按钮6","按钮7","按钮8","按钮9" };
            uintptr_t btnPtrBase = 0;
            __try { btnPtrBase = *(uintptr_t*)(entryAddr + 0x40); }
            __except (EXCEPTION_EXECUTE_HANDLER) { btnPtrBase = 0; }
            if (btnPtrBase)
            {
                for (int b = 0; b < 9; b++)
                {
                    uint32_t* p = (uint32_t*)(btnPtrBase + b * 4); uint32_t v = *p;
                    int ci = -1;
                    for (int j = 0; j < (int)策略按钮ID.size(); j++) { if (策略按钮ID[j].hash == v) { ci = j; break; } }
                    char bid[32]; snprintf(bid, sizeof(bid), "##StratBtn%d", b);
                    ImGui::SetNextItemWidth(80);
                    if (ImGui::Combo(bid, &ci, HashComboGetter, (void*)&策略按钮ID, (int)策略按钮ID.size()))
                    {
                        if (ci >= 0 && ci < (int)策略按钮ID.size()) { uint32_t nv = (uint32_t)策略按钮ID[ci].hash; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    ImGui::SameLine();
                    ImGui::Text("%s", btnLabels[b]);
                    if (b < 4 || (b >= 5 && b < 8)) ImGui::SameLine();
                    else if (b == 4) ImGui::Spacing();
                }
            }
            else
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取按钮指针失败", "Failed to read button ptr"));
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败", "Failed to read address"));
    }

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render策略配置工具栏();
}

// ========== 轨道编辑器 ==========
static void RenderOrbitEditor()
{
    ImGui::Checkbox(T("启用轨道编辑", "Enable Orbit Edit"), &Menu::轨道编辑);

    if (!Menu::轨道编辑)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选\"启用轨道编辑\"以启用", "Check \"Enable Orbit Edit\" to enable"));
        return;
    }

    if (!g_轨道编辑指针)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内扔一次要修改的轨道策略", "Please drop the orbital strategy you want to modify once in the game"));
        return;
    }

    uintptr_t bv = g_轨道编辑指针;
    if (!bv)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("轨道编辑指针为空", "Orbit ptr is null"));
        return;
    }

    float labelW = 180.0f;
    __try
    {
        // Initial Delay	Float	bombardmentValue + 0
        {
            float* p = (float*)(bv + 0); float v = *p;
            ImGui::Text("%s", T("初始延迟:", "Initial Delay:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_InitDelay", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Number of Bombs	4 Bytes	bombardmentValue + 4
        {
            int32_t* p = (int32_t*)(bv + 4); int32_t v = *p;
            ImGui::Text("%s", T("炸弹数量:", "Number of Bombs:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Orbit_NumBombs", &v, 1, 10)) { if (v < 0) v = 0; WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Bomb Interval	Float	bombardmentValue + 8
        {
            float* p = (float*)(bv + 8); float v = *p;
            ImGui::Text("%s", T("炸弹间隔:", "Bomb Interval:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_BombInterval", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Bomb Interval Random Offset	Float	bombardmentValue + C
        {
            float* p = (float*)(bv + 0xC); float v = *p;
            ImGui::Text("%s", T("炸弹间隔随机偏移:", "Bomb Interval Random:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_BombIntervalRand", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Wander offset Radius Min	Float	bombardmentValue + 10
        {
            float* p = (float*)(bv + 0x10); float v = *p;
            ImGui::Text("%s", T("偏移半径(最小):", "Wander Radius Min:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_WanderMin", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Wander offset Radius Max	Float	bombardmentValue + 14
        {
            float* p = (float*)(bv + 0x14); float v = *p;
            ImGui::Text("%s", T("偏移半径(最大):", "Wander Radius Max:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_WanderMax", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Number of Salvos	4 Bytes	bombardmentValue + 18
        {
            int32_t* p = (int32_t*)(bv + 0x18); int32_t v = *p;
            ImGui::Text("%s", T("齐射次数:", "Number of Salvos:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Orbit_NumSalvos", &v, 1, 10)) { if (v < 0) v = 0; WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Salvo Interval	Float	bombardmentValue + 1C
        {
            float* p = (float*)(bv + 0x1C); float v = *p;
            ImGui::Text("%s", T("齐射间隔:", "Salvo Interval:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_SalvoInterval", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Salvo Interval Random Offset	Float	bombardmentValue + 20
        {
            float* p = (float*)(bv + 0x20); float v = *p;
            ImGui::Text("%s", T("齐射间隔随机偏移:", "Salvo Interval Random:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_SalvoIntervalRand", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Area Size	Float	bombardmentValue + 24
        {
            float* p = (float*)(bv + 0x24); float v = *p;
            ImGui::Text("%s", T("区域大小:", "Area Size:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_AreaSize", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Wander Start Area Radius	Float	bombardmentValue + 28
        {
            float* p = (float*)(bv + 0x28); float v = *p;
            ImGui::Text("%s", T("起始区域半径:", "Wander Start Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_WanderStart", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Fire from Height	Float	bombardmentValue + 2C
        {
            float* p = (float*)(bv + 0x2C); float v = *p;
            ImGui::Text("%s", T("开火高度:", "Fire Height:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_FireHeight", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Firing Angle offset X	Float	bombardmentValue + 30
        {
            float* p = (float*)(bv + 0x30); float v = *p;
            ImGui::Text("%s", T("发射角度 X:", "Fire Angle X:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_AngleX", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Firing Angle offset Y	Float	bombardmentValue + 34
        {
            float* p = (float*)(bv + 0x34); float v = *p;
            ImGui::Text("%s", T("发射角度 Y:", "Fire Angle Y:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_AngleY", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Firing Angle offset Z	Float	bombardmentValue + 38
        {
            float* p = (float*)(bv + 0x38); float v = *p;
            ImGui::Text("%s", T("发射角度 Z:", "Fire Angle Z:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_AngleZ", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Fire from Ship?	Binary (bit 0)	bombardmentValue + 3C
        {
            uint32_t* p = (uint32_t*)(bv + 0x3C); uint32_t v = *p; bool b = (v & 1) != 0;
            ImGui::Text("%s", T("从舰船开火:", "Fire from Ship:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##Orbit_FireFromShip", &b))
            {
                uint32_t nv = b ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Projectile ID #1~#8 (可折叠)
        if (ImGui::CollapsingHeader(T("抛射物 ID", "Projectile IDs"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            for (int i = 0; i < 8; i++)
            {
                uint32_t offsetCode;
                if (i < 7)
                    offsetCode = 0x40 + i * 4;
                else
                    offsetCode = 0x60; // #8 is at +60

                uint32_t* p = (uint32_t*)(bv + offsetCode); uint64_t dv = (uint64_t)(*p);
                char lbl[64]; snprintf(lbl, sizeof(lbl), "##Orbit_Proj_%d", i);
                char lblZh[64]; snprintf(lblZh, sizeof(lblZh), T("抛射物 #%d:", "Proj #%d:"), i + 1);
                ImGui::Text("%s", lblZh); ImGui::SameLine(labelW);
                if (HashCombo(lbl, &dv, 弹道ID, &g_bombBallisticDropdown[i]))
                {
                    uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
                }
            }
        }

        // Walk Speed	Float	bombardmentValue + 64
        {
            float* p = (float*)(bv + 0x64); float v = *p;
            ImGui::Text("%s", T("行走速度:", "Walk Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_WalkSpeed", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Muzzle Flash	8 Bytes	bombardmentValue + 68
        {
            uint64_t* p = (uint64_t*)(bv + 0x68); uint64_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("枪口闪光:", "Muzzle Flash:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Orbit_MuzzleFlash", &tv, 1, 10)) { if (tv < 0) tv = 0; uint64_t nv = (uint64_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Start Delay	Float	bombardmentValue + 70
        {
            float* p = (float*)(bv + 0x70); float v = *p;
            ImGui::Text("%s", T("开始延迟:", "Start Delay:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_StartDelay", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Walk Angle Degree (Clockwise)	Float	bombardmentValue + 74
        {
            float* p = (float*)(bv + 0x74); float v = *p;
            ImGui::Text("%s", T("行走角度(顺时针):", "Walk Angle (CW):")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_WalkAngle", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Walk offset Fraction	Float	bombardmentValue + 78
        {
            float* p = (float*)(bv + 0x78); float v = *p;
            ImGui::Text("%s", T("行走偏移比例:", "Walk Offset Fraction:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Orbit_WalkOffset", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Destroyer Stratagem Fire	4 Bytes	bombardmentValue + 7C
        {
            uint32_t* p = (uint32_t*)(bv + 0x7C); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("驱逐舰策略开火:", "Destroyer Strat Fire:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Orbit_DestroyerFire", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Destroyer Stratagem Fire Stop	4 Bytes	bombardmentValue + 80
        {
            uint32_t* p = (uint32_t*)(bv + 0x80); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("驱逐舰策略停火:", "Destroyer Strat Stop:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Orbit_DestroyerStop", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}

// ========== 轨道激光编辑器 ==========
static void RenderOrbitLaserEditor()
{
    ImGui::Checkbox(T("启用轨道激光", "Enable Orbit Laser"), &Menu::轨道激光);

    if (!Menu::轨道激光)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选\"启用轨道激光\"以启用", "Check \"Enable Orbit Laser\" to enable"));
        return;
    }
    
    static uintptr_t g_targetFunc = 0;
    static uintptr_t g_sentinelAddr = 0;   // 函数内 cmp eax,[rip+x] 比较的"无效ID"全局
    static bool g_bInit = false;
    static int64_t g_lastResult = 0;
    static uint64_t g_lastTime = 0;
    if (!g_bInit) {
        ModuleInfo mod = GetGameModule();
        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_轨道激光);
        if (addr) {
            uintptr_t callAddr = addr + 0x8;
            int32_t offset = *(int32_t*)(callAddr + 1);
            uintptr_t fn = callAddr + 5 + offset;
            // 2026版 game.dll+512E20: sub rsp,28; mov r10,rcx; test rcx,rcx; jnz; ...; mov eax,[rcx+8]; cmp eax,[rip+x] (+0x16)
            // 参数 {u64 资源哈希; u32 实体ID}, 实体ID == 无效ID 时才按哈希查。旧代码传 0,
            // 运行时无效ID 若不是 0 就会拿 0 去查实体表, 表未初始化时直接崩。
            uint8_t b[0x1C] = {};
            if (安全读内存(b, fn, sizeof(b)) &&
                b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[3] == 0x28 &&
                b[0x16] == 0x3B && b[0x17] == 0x05)
            {
                g_targetFunc = fn;
                g_sentinelAddr = fn + 0x1C + *(int32_t*)(b + 0x18);
            }
            g_bInit = true;
        }
    }
    if (g_targetFunc) {
        uint64_t now = GetTickCount64();
        if (now - g_lastTime >= 200) {
            struct Query {
                uint64_t hash;
                int32_t  extra;
            };
            // 在渲染线程直接调游戏函数: 不在任务里时内部全局表可能为空, 必须兜住异常
            __try {
                Query q{ 0xEC3575E7A93793BB, *(int32_t*)g_sentinelAddr };
                auto func = (int64_t(*)(Query*))g_targetFunc;
                int64_t blk = func(&q);
                g_lastResult = blk ? blk + 0x1C8 : 0;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) { g_lastResult = 0; }

            g_lastTime = now;
        }
    }
    uintptr_t bv = g_lastResult;
    
    if (!bv)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内扔一次轨道激光策略", "Please drop the Orbital Laser stratagem once in the game"));
        return;
    }

    float labelW = 200.0f;
    __try
    {
        // Segment Pause	Float	+0x00
        {
            float* p = (float*)(bv + 0x00); float v = *p;
            ImGui::Text("%s", T("分段暂停时间:", "Segment Pause:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_SegPause", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Duration	Float	+0x04
        {
            float* p = (float*)(bv + 0x04); float v = *p;
            ImGui::Text("%s", T("持续时间:", "Duration:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_Duration", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Remove Time	Float	+0x08
        {
            float* p = (float*)(bv + 0x08); float v = *p;
            ImGui::Text("%s", T("移除时间:", "Remove Time:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_RemoveTime", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Movement Speed	Float	+0x0C
        {
            float* p = (float*)(bv + 0x0C); float v = *p;
            ImGui::Text("%s", T("移动速度:", "Movement Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_MoveSpeed", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Search Radius	Float	+0x10
        {
            float* p = (float*)(bv + 0x10); float v = *p;
            ImGui::Text("%s", T("搜索半径:", "Search Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_SearchRadius", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Damage ID	4 Bytes	+0x14 (伤害ID 下拉)
        {
            uint32_t* p = (uint32_t*)(bv + 0x14); uint64_t dv = (uint64_t)(*p);
            ImGui::Text("%s", T("伤害ID:", "Damage ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##Laser_DamageID", &dv, 伤害ID, &g_orbitLaserDmgIdDropdown))
            {
                uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Interval	Float	+0x18
        {
            float* p = (float*)(bv + 0x18); float v = *p;
            ImGui::Text("%s", T("间隔时间:", "Interval:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_Interval", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Shape	4 Bytes	+0x1C (0:球形 1:盒形 2:胶囊)
        {
            int32_t* p = (int32_t*)(bv + 0x1C); int v = *p;
            const char* items = T("球形(Sphere)\0盒形(Box)\0胶囊(Capsule)\0", "Sphere\0Box\0Capsule\0");
            ImGui::Text("%s", T("形状:", "Shape:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::Combo("##Laser_Shape", &v, items, 20)) { int32_t nv = v; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Size X/Y/Z	Float	+0x20 / +0x24 / +0x28
        {
            float* p = (float*)(bv + 0x20); float v = *p;
            ImGui::Text("%s", T("尺寸 X:", "Size X:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_SizeX", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }
        {
            float* p = (float*)(bv + 0x24); float v = *p;
            ImGui::Text("%s", T("尺寸 Y:", "Size Y:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_SizeY", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }
        {
            float* p = (float*)(bv + 0x28); float v = *p;
            ImGui::Text("%s", T("尺寸 Z:", "Size Z:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_SizeZ", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Gib Corpses	4 Bytes	+0x2C (bit 0)
        {
            uint32_t* p = (uint32_t*)(bv + 0x2C); uint32_t v = *p; bool b = (v & 1) != 0;
            ImGui::Text("%s", T("肢解尸体:", "Gib Corpses:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##Laser_GibCorpses", &b))
            {
                uint32_t nv = b ? (v | 1) : (v & ~1u); WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Surface Impact	4 Bytes	+0x30 (表面碰撞类型ID 下拉)
        {
            uint32_t* p = (uint32_t*)(bv + 0x30); uint64_t dv = (uint64_t)(*p);
            ImGui::Text("%s", T("表面冲击:", "Surface Impact:")); ImGui::SameLine(labelW);
            if (HashCombo("##Laser_SurfImp", &dv, 表面碰撞类型ID, &g_orbitLaserSurfaceImpactDropdown))
            {
                uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Ship Effect Is Laser Pointer	4 Bytes	+0x40 (bit 0)
        {
            uint32_t* p = (uint32_t*)(bv + 0x40); uint32_t v = *p; bool b = (v & 1) != 0;
            ImGui::Text("%s", T("舰船效果为激光笔:", "Ship Effect Laser Pointer:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##Laser_ShipLaserPtr", &b))
            {
                uint32_t nv = b ? (v | 1) : (v & ~1u); WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Projectile ID	4 Bytes	+0x4C (弹道ID 下拉)
        {
            uint32_t* p = (uint32_t*)(bv + 0x4C); uint64_t dv = (uint64_t)(*p);
            ImGui::Text("%s", T("投射物ID:", "Projectile ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##Laser_ProjID", &dv, 弹道ID, &g_orbitLaserProjectileDropdown))
            {
                uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Projectile Spawn Height	Float	+0x50
        {
            float* p = (float*)(bv + 0x50); float v = *p;
            ImGui::Text("%s", T("投射物生成高度:", "Proj Spawn Height:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_ProjSpawnH", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Projectile Spawn Delay	Float	+0x54
        {
            float* p = (float*)(bv + 0x54); float v = *p;
            ImGui::Text("%s", T("投射物生成延迟:", "Proj Spawn Delay:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_ProjSpawnD", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Target List Update Time	Float	+0x58
        {
            float* p = (float*)(bv + 0x58); float v = *p;
            ImGui::Text("%s", T("目标列表更新时间:", "Target List Update:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Laser_TargetUpd", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}

// ========== 飞鹰编辑器 ==========
static void RenderEagleEditor()
{
    ImGui::Checkbox(T("启用飞鹰编辑", "Enable Eagle Edit"), &Menu::飞鹰编辑);

    if (!Menu::飞鹰编辑)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选\"启用飞鹰编辑\"以启用", "Check \"Enable Eagle Edit\" to enable"));
        return;
    }

    uintptr_t ev = g_飞鹰编辑指针;
    if (!ev)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内扔一次要修改的飞鹰策略", "Please throw out the Eagle stratagem you want to modify once in the game"));
        return;
    }

    float labelW = 180.0f;
    __try
    {
        // Flyby Distance	Float	+8
        {
            float* p = (float*)(ev + 8); float v = *p;
            ImGui::Text("%s", T("飞越距离:", "Flyby Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_FlybyDist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Flyby Cooldown	Float	+C
        {
            float* p = (float*)(ev + 0xC); float v = *p;
            ImGui::Text("%s", T("飞越冷却:", "Flyby Cooldown:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_FlybyCd", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Payload Type	4 Bytes (Enum)	+10
        {
            uint32_t* p = (uint32_t*)(ev + 0x10); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("有效载荷类型:", "Payload Type:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Eagle_PayloadType", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Airstrike Pattern Type	4 Bytes (Enum)	+14
        {
            uint32_t* p = (uint32_t*)(ev + 0x14); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("空袭模式类型:", "Airstrike Pattern:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Eagle_PatternType", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Projectile Type ID	4 Bytes	+18 (弹道ID)
        {
            uint32_t* p = (uint32_t*)(ev + 0x18); uint64_t dv = (uint64_t)(*p);
            ImGui::Text("%s", T("弹道ID:", "Projectile Type ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##Eagle_ProjType", &dv, 弹道ID, &g_bombBallisticDropdown[0]))
            {
                uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Target Angle	Float	+1C
        {
            float* p = (float*)(ev + 0x1C); float v = *p;
            ImGui::Text("%s", T("目标角度:", "Target Angle:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_TargetAngle", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Search Radius	Float	+24
        {
            float* p = (float*)(ev + 0x24); float v = *p;
            ImGui::Text("%s", T("搜索半径:", "Search Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_SearchRadius", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Fire Duration	Float	+28
        {
            float* p = (float*)(ev + 0x28); float v = *p;
            ImGui::Text("%s", T("开火持续时间:", "Fire Duration:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_FireDuration", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Bomb Interval	Float	+2C
        {
            float* p = (float*)(ev + 0x2C); float v = *p;
            ImGui::Text("%s", T("炸弹间隔:", "Bomb Interval:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_BombInterval", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Bomb Prediction Interval	Float	+30
        {
            float* p = (float*)(ev + 0x30); float v = *p;
            ImGui::Text("%s", T("炸弹预测间隔:", "Bomb Prediction:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_BombPred", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Approach Distance Min	Float	+34
        {
            float* p = (float*)(ev + 0x34); float v = *p;
            ImGui::Text("%s", T("接近距离(最小):", "Approach Dist Min:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_AppDistMin", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Approach Distance Max	Float	+38
        {
            float* p = (float*)(ev + 0x38); float v = *p;
            ImGui::Text("%s", T("接近距离(最大):", "Approach Dist Max:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_AppDistMax", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Approach Height Min	Float	+3C
        {
            float* p = (float*)(ev + 0x3C); float v = *p;
            ImGui::Text("%s", T("接近高度(最小):", "Approach Height Min:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_AppHtMin", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Approach Height Max	Float	+40
        {
            float* p = (float*)(ev + 0x40); float v = *p;
            ImGui::Text("%s", T("接近高度(最大):", "Approach Height Max:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_AppHtMax", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Number of Angles to try	Float	+44
        {
            float* p = (float*)(ev + 0x44); float v = *p;
            ImGui::Text("%s", T("尝试角度数:", "Angles to try:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_NumAngles", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Number of Height to try	Float	+48
        {
            float* p = (float*)(ev + 0x48); float v = *p;
            ImGui::Text("%s", T("尝试高度数:", "Heights to try:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_NumHeights", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Attack Movement	Float	+4C
        {
            float* p = (float*)(ev + 0x4C); float v = *p;
            ImGui::Text("%s", T("攻击移动:", "Attack Movement:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_AtkMove", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Evade Movement	Float	+50
        {
            float* p = (float*)(ev + 0x50); float v = *p;
            ImGui::Text("%s", T("闪避移动:", "Evade Movement:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_EvadeMove", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Damaged Movement Speed	Float	+54
        {
            float* p = (float*)(ev + 0x54); float v = *p;
            ImGui::Text("%s", T("受损移动速度:", "Damaged Move Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_DmgMoveSpeed", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Acceleration	Float	+58
        {
            float* p = (float*)(ev + 0x58); float v = *p;
            ImGui::Text("%s", T("加速度:", "Acceleration:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_Accel", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Deceleration	Float	+5C
        {
            float* p = (float*)(ev + 0x5C); float v = *p;
            ImGui::Text("%s", T("减速度:", "Deceleration:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_Decel", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Damage Cooldown	Float	+60
        {
            float* p = (float*)(ev + 0x60); float v = *p;
            ImGui::Text("%s", T("伤害冷却:", "Damage Cooldown:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_DmgCd", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Master Target Position Adjustment	Float	+64
        {
            float* p = (float*)(ev + 0x64); float v = *p;
            ImGui::Text("%s", T("主目标位置调整:", "Master Target Pos Adj:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_MasterPosAdj", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Master Target Enemy Count	Float	+68
        {
            float* p = (float*)(ev + 0x68); float v = *p;
            ImGui::Text("%s", T("主目标敌人数:", "Master Target Enemy Count:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_MasterEnemyCnt", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Strafing Run Length	Float	+6C
        {
            float* p = (float*)(ev + 0x6C); float v = *p;
            ImGui::Text("%s", T("扫射长度:", "Strafing Run Length:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_StrafeLen", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Strafing Run Target Adjustment	Float	+70
        {
            float* p = (float*)(ev + 0x70); float v = *p;
            ImGui::Text("%s", T("扫射目标调整:", "Strafe Target Adj:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_StrafeTgtAdj", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Strafing Run target bias time	Float	+74
        {
            float* p = (float*)(ev + 0x74); float v = *p;
            ImGui::Text("%s", T("扫射偏向时间:", "Strafe bias time:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_StrafeBias", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Strafing Run fire distance	Float	+78
        {
            float* p = (float*)(ev + 0x78); float v = *p;
            ImGui::Text("%s", T("扫射开火距离:", "Strafe fire dist:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Eagle_StrafeFireDist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}

// ========== 炮台属性编辑器 (Turret Detection Editor) ==========
static void RenderTurretEdit()
{
    ImGui::Checkbox(T("启用炮台属性", "Enable Turret Detection"), &Menu::炮台属性);

    if (!Menu::炮台属性)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选\"启用炮台属性\"以启用", "Check \"Enable Turret Detection\" to enable"));
        return;
    }

    uintptr_t ep = g_炮台检测存值.entityPtr;
    if (!ep)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内扔一次要修改的炮台策略", "Please throw out the turret stratagem you want to modify once in the game"));
        return;
    }

    uintptr_t pd = ep; // p_detectionData = entityPtr
    float labelW = 200.0f;
    __try
    {
        // Zero Enemy Perception (Byte at +8)
        {
            uint8_t* p = (uint8_t*)(pd + 0x08);
            bool v = (*p != 0);
            ImGui::Text("%s", T("零敌人感知:", "Zero Enemy Perception:"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##Turret_ZeroPercept", &v))
            {
                uint8_t nv = v ? 1 : 0;
                WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        ImGui::Separator();
        ImGui::TextColored(ImVec4(0, 1, 1, 1), "%s", T("检测数据 (Detection Data):", "Detection Data:"));

        // Distance (Float +0)
        {
            float* p = (float*)(pd + 0); float v = *p;
            ImGui::Text("%s", T("距离:", "Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_Dist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Peripheral Distance (Float +4)
        {
            float* p = (float*)(pd + 4); float v = *p;
            ImGui::Text("%s", T("周边距离:", "Peripheral Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_PeriphDist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Back Distance (Float +8)
        {
            float* p = (float*)(pd + 8); float v = *p;
            ImGui::Text("%s", T("背后距离:", "Back Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_BackDist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Angle Horizontal (Float +C)
        {
            float* p = (float*)(pd + 0xC); float v = *p;
            ImGui::Text("%s", T("水平角度:", "Angle Horizontal:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_AngH", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Angle Vertical (Float +10)
        {
            float* p = (float*)(pd + 0x10); float v = *p;
            ImGui::Text("%s", T("垂直角度:", "Angle Vertical:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_AngV", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Sight Node (4 Bytes +14)
        {
            uint32_t* p = (uint32_t*)(pd + 0x14); uint32_t v = *p; int tv = (int)v;
            ImGui::Text("%s", T("视野节点:", "Sight Node:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##Turret_SightNode", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Use Sight Node For Direction? (Byte +18)
        {
            uint8_t* p = (uint8_t*)(pd + 0x18); bool v = (*p != 0);
            ImGui::Text("%s", T("使用视野节点确定方向:", "Use Sight Node For Direction:"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##Turret_UseSightDir", &v)) { uint8_t nv = v ? 1 : 0; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Vision Raycast Template (4 Bytes +1C)
        {
            uint32_t* p = (uint32_t*)(pd + 0x1C); uint64_t dv = (uint64_t)(*p);
            ImGui::Text("%s", T("视野射线模板:", "Vision Raycast Template:")); ImGui::SameLine(labelW);
            static bool _vcDropdown = false;
            if (HashCombo("##Turret_VisionRC", &dv, 视野模版射线ID, &_vcDropdown))
            {
                uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Eye Type (4 Bytes +20)
        {
            uint32_t* p = (uint32_t*)(pd + 0x20); uint64_t dv = (uint64_t)(*p);
            ImGui::Text("%s", T("眼睛类型:", "Eye Type:")); ImGui::SameLine(labelW);
            static bool _etDropdown = false;
            if (HashCombo("##Turret_EyeType", &dv, 眼睛类型ID, &_etDropdown))
            {
                uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv));
            }
        }

        // Ignore Inside Foliage Distance (Float +24)
        {
            float* p = (float*)(pd + 0x24); float v = *p;
            ImGui::Text("%s", T("忽略内部植被距离:", "Ignore Inside Foliage Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_IgnFoliageDist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        // Inside Foliage Distance (Float +28)
        {
            float* p = (float*)(pd + 0x28); float v = *p;
            ImGui::Text("%s", T("内部植被距离:", "Inside Foliage Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##Turret_FoliageDist", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
        }

        ImGui::Separator();
        ImGui::TextColored(ImVec4(0, 1, 1, 1), "%s", T("旋转数据 (Rotation Data):", "Rotation Data:"));

        uintptr_t rv = g_炮台旋转存值;
        if (rv)
        {
            // Horizontal Turn Speed (Float +8)
            {
                float* p = (float*)(rv + 8); float v = *p;
                ImGui::Text("%s", T("水平旋转速度:", "Horizontal Turn Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_HorizTurn", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }

            // Vertical Turn Speed (Float +C)
            {
                float* p = (float*)(rv + 0xC); float v = *p;
                ImGui::Text("%s", T("垂直旋转速度:", "Vertical Turn Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_VertTurn", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }

            // Ratio Component (Float +10)
            {
                float* p = (float*)(rv + 0x10); float v = *p;
                ImGui::Text("%s", T("比例分量:", "Ratio Component:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_RatioComp", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }

            // Vertical Limit Min (Float +14)
            {
                float* p = (float*)(rv + 0x14); float v = *p;
                ImGui::Text("%s", T("垂直限制(最小):", "Vertical Limit Min:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_VertLimMin", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }

            // Vertical Limit Max (Float +18)
            {
                float* p = (float*)(rv + 0x18); float v = *p;
                ImGui::Text("%s", T("垂直限制(最大):", "Vertical Limit Max:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_VertLimMax", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }

            // Horizontal Limit Min (Float +1C)
            {
                float* p = (float*)(rv + 0x1C); float v = *p;
                ImGui::Text("%s", T("水平限制(最小):", "Horizontal Limit Min:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_HorizLimMin", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }

            // Horizontal Limit Max (Float +20)
            {
                float* p = (float*)(rv + 0x20); float v = *p;
                ImGui::Text("%s", T("水平限制(最大):", "Horizontal Limit Max:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat("##Turret_HorizLimMax", &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(p, &v, sizeof(v)); }
            }
        }
        else
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("旋转数据指针为空 (炮台未进入检测范围)", "Rotation ptr null (turret not in detection range)"));
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}

static void InitMountEditor()
{
    if (g_mount.initialized || g_mount.initFailed) return;

    // If sig already found, skip scan and just retry pointer deref
    if (g_mount.sigFound)
    {
        if (!ResolveTable(g_mount.sigMatch, g_gameBasePtr, g_mount, "Mount", true, true))
        {
            snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "Waiting: Mount table ptr null (retrying...)"); return;
        }
        g_mount.initialized = true;
        snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "OK: Table=0x%llX Max=%u Stride=0x%X", g_mount.dataTable, g_mount.maxId, g_mount.entryStride);
        Log("[Mount] %s", g_mount.statusMsg);
        return;
    }

    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "Failed: Cannot get game module"); g_mount.initFailed = true; return;
    }

    if (!EnsureGameBase(mod.base, mod.size))
    {
        snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "Failed: Game base sig not found"); g_mount.initFailed = true; return;
    }

    uintptr_t match = PatternScan(mod.base, mod.size, SIG_MOUNT_TABLE);
    if (!match)
    {
        snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "Failed: Mount sig not found"); g_mount.initFailed = true; return;
    }
    Log("[Mount] Sig at 0x%llX", match);

    g_mount.sigMatch = match;
    g_mount.sigFound = true;
    if (!ResolveTable(match, g_gameBasePtr, g_mount, "Mount", true))
    {
        snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "Waiting: Mount table ptr null (retrying...)");
        return; // Don't set initFailed - will retry next frame
    }

    g_mount.initialized = true;
    snprintf(g_mount.statusMsg, sizeof(g_mount.statusMsg), "OK: Table=0x%llX Max=%u Stride=0x%X",
        g_mount.dataTable, g_mount.maxId, g_mount.entryStride);
    Log("[Mount] %s", g_mount.statusMsg);
}

static uintptr_t GetMountEntryAddr()
{
    if (!g_mount.initialized || !g_mount.dataTable) return 0;
    return g_mount.dataTable + (uintptr_t)g_mount.currentId * g_mount.entryStride;
}

static MountSlot* GetMountSlot(uintptr_t entryAddr, int idx)
{
    if (!entryAddr || idx < 0 || idx >= 5) return nullptr;
    return (MountSlot*)(entryAddr + idx * sizeof(MountSlot));
}

static void Save游戏作弊Config()
{
    std::vector<std::pair<std::string, std::string>> fields;

    auto addB = [&](const char* key, bool v) { fields.push_back({ key, v ? "1" : "0" }); };
    auto addI = [&](const char* key, int32_t v) { char b[32]; snprintf(b,sizeof(b),"%d",v); fields.push_back({key,b}); };
    auto addF = [&](const char* key, float v)   { char b[32]; snprintf(b,sizeof(b),"%.6f",v); fields.push_back({key,b}); };

    // 人物作弊
    addB("超级无敌",Menu::超级无敌); addB("无限手雷",Menu::无限手雷); addB("无限耐力",Menu::无限耐力);
    addB("无限子弹",Menu::无限子弹); addB("无限针管",Menu::无限针管); addB("无限兴奋",Menu::无限兴奋);
    addB("无限背包",Menu::无限背包); addB("无限弹夹",Menu::无限弹夹); addB("无限补给",Menu::无限补给);
    addB("武器无后",Menu::武器无后); addB("准星不晃",Menu::准星不晃); addB("无需换弹",Menu::无需换弹);
    addB("两枪秒杀",Menu::两枪秒杀); addB("怪物跟随",Menu::怪物跟随); addB("超级霸体",Menu::超级霸体);
    addB("消除伤害",Menu::消除伤害); addB("地图资源",Menu::地图资源);
    addB("背包CD",Menu::背包CD);     addB("移除减速",Menu::移除减速); addB("坠落无伤",Menu::坠落无伤);
    addB("移动射击",Menu::移动射击); addB("无视干扰",Menu::无视干扰); addB("单人开门",Menu::单人开门);
    addB("护甲穿透",Menu::护甲穿透); addB("武器舒适",Menu::武器舒适);
    addB("无限刺激",Menu::无限刺激);
    addB("单人载具",Menu::单人载具);

    // 策略作弊
    addB("无限策略",Menu::无限策略); addB("无次数限制",Menu::无次数限制); addB("指令球无碰撞",Menu::指令球无碰撞); addB("解锁装备",Menu::解锁装备); addB("解锁策略",Menu::解锁策略);
    addB("解锁武器",Menu::解锁武器); addB("解锁其他",Menu::解锁其他); addB("喷射背包",Menu::喷射背包);
    addB("喷气背包",Menu::喷气背包); addB("无限护罩",Menu::无限护罩); addB("轨道炮台",Menu::轨道炮台);
    addB("无需蓄力",Menu::无需蓄力); addB("星体蓄力",Menu::星体蓄力); addB("榴弹手枪",Menu::榴弹手枪);
    addB("无限增援",Menu::无限增援); addB("策略秒到",Menu::策略秒到);
    addB("策略固定",Menu::策略固定); addB("策略移位",Menu::策略移位); addB("炮台无敌",Menu::炮台无敌);
    addB("炮台常在",Menu::炮台常在); addB("无限机炮",Menu::无限机炮); addB("防弹盾牌",Menu::防弹盾牌);
    addB("破解地堡",Menu::破解地堡); addB("天气变好",Menu::天气变好);
    addB("无需策略",Menu::无需策略); addB("无限强化",Menu::无限强化); addB("减少仇恨",Menu::减少仇恨);
    addB("敌人感知",Menu::敌人感知); addB("箭头正确",Menu::箭头正确); addB("无限电锯",Menu::无限电锯);
    addB("无限G50",Menu::无限G50);   addB("无限时间",Menu::无限时间); addB("哨站任务",Menu::哨站任务);
    addB("显示哨站",Menu::显示哨站); addB("地图边界",Menu::地图边界);
    addB("降落悬浮",Menu::降落悬浮); addB("手动悬浮",Menu::手动悬浮); addB("清除炮台",Menu::清除炮台);
    addB("永不过热",Menu::永不过热);

    // 箭头游戏
    addB("街机连击",Menu::街机连击); addB("街机回合",Menu::街机回合); addB("街机时间",Menu::街机时间);
    addB("坐标游戏",Menu::坐标游戏); addB("迷你游戏",Menu::迷你游戏); addB("管道游戏",Menu::管道游戏);
    addB("跳过代码",Menu::跳过代码);


    SaveEditorINI("SavedCheatConfig.ini", 0, 0, fields);
    g_游戏功能IniCache.clear();
    LoadEditorINI("SavedCheatConfig.ini", g_游戏功能IniCache);
    g_游戏功能CacheValid = true;
}

static void Apply游戏作弊Config()
{
    std::map<std::string, std::string> ini;
    if (g_游戏功能CacheValid)
        ini = g_游戏功能IniCache;
    else
    {
        if (!LoadEditorINI("SavedCheatConfig.ini", ini)) return;
    }

    auto getB = [&](const char* k) -> bool    { return ini.count(k) && ini[k]=="1"; };
    auto getI = [&](const char* k) -> int32_t { return ini.count(k)?(int32_t)strtol(ini[k].c_str(),nullptr,10):0; };
    auto getF = [&](const char* k) -> float   { return ini.count(k)?strtof(ini[k].c_str(),nullptr):0.0f; };

#define APPLY_SW(name) if(ini.count(#name) && getB(#name)!=Menu::name){ Menu::name=getB(#name); name(Menu::name); }

    // 人物作弊
    APPLY_SW(超级无敌) APPLY_SW(无限手雷) APPLY_SW(无限耐力) APPLY_SW(无限子弹)
    APPLY_SW(无限针管) APPLY_SW(无限兴奋) APPLY_SW(无限背包) APPLY_SW(无限弹夹)
    APPLY_SW(无限补给) APPLY_SW(武器无后) APPLY_SW(准星不晃) APPLY_SW(无需换弹)
    APPLY_SW(两枪秒杀) APPLY_SW(怪物跟随) APPLY_SW(超级霸体) APPLY_SW(消除伤害)
    APPLY_SW(移除减速) APPLY_SW(坠落无伤)
    if (ini.count("背包CD")) Menu::背包CD = getB("背包CD");
    APPLY_SW(移动射击) APPLY_SW(无视干扰) APPLY_SW(单人开门) APPLY_SW(护甲穿透)
    APPLY_SW(武器舒适) APPLY_SW(无限刺激) APPLY_SW(单人载具)
    if (ini.count("地图资源") && getB("地图资源")!=Menu::地图资源){ Menu::地图资源=getB("地图资源"); 地图资源(Menu::地图资源); }

    // 策略作弊
    APPLY_SW(无限策略) APPLY_SW(无次数限制) APPLY_SW(指令球无碰撞) APPLY_SW(解锁装备) APPLY_SW(解锁策略) APPLY_SW(解锁武器)
    APPLY_SW(解锁其他) APPLY_SW(喷射背包) APPLY_SW(喷气背包) APPLY_SW(无限护罩)
    APPLY_SW(轨道炮台) APPLY_SW(无需蓄力) APPLY_SW(星体蓄力) APPLY_SW(榴弹手枪)
    APPLY_SW(无限增援) APPLY_SW(策略秒到) APPLY_SW(策略固定) APPLY_SW(策略移位)
    APPLY_SW(炮台无敌) APPLY_SW(炮台常在) APPLY_SW(地雷编辑) APPLY_SW(无限机炮) APPLY_SW(防弹盾牌)
    APPLY_SW(破解地堡) APPLY_SW(天气变好) APPLY_SW(无需策略)
    APPLY_SW(无限强化) APPLY_SW(减少仇恨) APPLY_SW(敌人感知) APPLY_SW(箭头正确)
    APPLY_SW(无限电锯) APPLY_SW(无限G50)  APPLY_SW(无限时间) APPLY_SW(哨站任务)
    APPLY_SW(显示哨站) APPLY_SW(地图边界) APPLY_SW(降落悬浮)
    APPLY_SW(手动悬浮) APPLY_SW(清除炮台) APPLY_SW(永不过热)

    // 箭头游戏
    APPLY_SW(街机连击) APPLY_SW(街机回合) APPLY_SW(街机时间) APPLY_SW(坐标游戏)
    APPLY_SW(迷你游戏) APPLY_SW(管道游戏)
    if (ini.count("跳过代码")) Menu::跳过代码 = getB("跳过代码");

    // 数值修改 - 开关
    APPLY_SW(FOV设置) APPLY_SW(策略数量) APPLY_SW(加强难度) APPLY_SW(强化怪物)
    APPLY_SW(击杀任务) APPLY_SW(入侵模式) APPLY_SW(连杀奖励) APPLY_SW(撤离模组)
    APPLY_SW(高价值资产) APPLY_SW(策略呼叫时间) APPLY_SW(提取时间) APPLY_SW(近战攻速)
    APPLY_SW(快速卧倒) APPLY_SW(跳跃背包时间) APPLY_SW(跳跃背包无限) APPLY_SW(传送包距离)
    APPLY_SW(无限传送) APPLY_SW(地狱炸弹时间) APPLY_SW(瞬间引爆) APPLY_SW(护罩冷却时间)
    APPLY_SW(护盾能量) APPLY_SW(耐力设置) APPLY_SW(修改子弹)
#undef APPLY_SW

    // 数值修改 - 数值
    { float v=getF("FOV值"); if(g_fov_value) memcpy((void*)g_fov_value,&v,4); }
    { int32_t v=getI("策略数量值"); if(g_策略数量数据) memcpy((void*)g_策略数量数据,&v,4); }
    { int32_t v=getI("加强难度值"); if(g_加强难度数据) memcpy((void*)g_加强难度数据,&v,4); }
    { int32_t v=getI("强化怪物值"); if(g_强化怪物数据) memcpy((void*)g_强化怪物数据,&v,4); }
    { int32_t v=getI("入侵模式值"); if(g_入侵模式数据) memcpy((void*)g_入侵模式数据,&v,4); }
    { int32_t v=getI("连杀奖励值"); if(g_连杀奖励数据) memcpy((void*)g_连杀奖励数据,&v,4); }
    { int32_t v=getI("撤离模组值"); if(g_撤离模组数据) memcpy((void*)g_撤离模组数据,&v,4); }
    { float v=getF("高价值资产值"); if(g_高价值资产数据) memcpy((void*)g_高价值资产数据,&v,4); }
    { float v=getF("策略呼叫时间值"); if(g_策略呼叫时间数据) memcpy((void*)g_策略呼叫时间数据,&v,4); }
    { float v=getF("提取时间值"); if(g_提取时间数据) memcpy((void*)g_提取时间数据,&v,4); }
    { float v=getF("近战攻速值"); if(g_近战攻速数据) memcpy((void*)g_近战攻速数据,&v,4); }
    { float v=getF("快速卧倒值"); if(g_快速卧倒数据) memcpy((void*)g_快速卧倒数据,&v,4); }
    { float v=getF("背包冷却值"); if(g_跳跃背包时间数据) memcpy((void*)g_跳跃背包时间数据,&v,4); }
    { float v=getF("传送包距离值"); if(g_传送包距离数据) memcpy((void*)g_传送包距离数据,&v,4); }
    { float v=getF("炸弹时间值"); if(g_地狱炸弹指针&&*(uintptr_t*)g_地狱炸弹指针) memcpy((void*)*(uintptr_t*)g_地狱炸弹指针,&v,4); }
    { float v=getF("护罩冷却值"); if(g_护罩冷却时间数据) memcpy((void*)g_护罩冷却时间数据,&v,4); }
    { float v=getF("护盾能量值"); if(g_护盾能量数据) memcpy((void*)g_护盾能量数据,&v,4); }
    { float v=getF("耐力最小值"); if(g_耐力设置数据) memcpy((void*)(g_耐力设置数据+8),&v,4); }
    { float v=getF("耐力阈值");   if(g_耐力设置数据) memcpy((void*)(g_耐力设置数据+12),&v,4); }
    { uint32_t v=(uint32_t)getI("修改子弹值"); if(g_修改子弹数据) memcpy((void*)(g_修改子弹数据+4),&v,4); }
    { float v=getF("击杀任务值"); if(g_击杀任务地址指针){uintptr_t p=*(uintptr_t*)g_击杀任务地址指针; if(p) memcpy((void*)p,&v,4);} }
    { BYTE v=(BYTE)getI("无限尸潮值"); if(g_击杀任务开关地址) *(BYTE*)g_击杀任务开关地址=v; }
}

// ===== 游戏作弊页: 配置保存/应用工具栏 =====
static void Render游戏作弊配置栏()
{
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    static float s_cheatSaveTimer = 0.0f;
    static float s_cheatApplyTimer = 0.0f;
    if (ImGui::Button(T("保存配置##CheatCfg", "Save Config##CheatCfg")))
    {
        Save游戏作弊Config();
        s_cheatSaveTimer = 2.0f;
    }
    ImGui::SameLine();
    if (ImGui::Button(T("应用配置##CheatCfg", "Apply Config##CheatCfg")))
    {
        Apply游戏作弊Config();
        s_cheatApplyTimer = 2.0f;
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("自动应用##CheatCfg", "Auto Apply##CheatCfg"), &g_游戏功能AutoApply);
    if (s_cheatSaveTimer > 0.0f)
    {
        s_cheatSaveTimer -= ImGui::GetIO().DeltaTime;
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.2f, 1.0f), T("已保存", "Saved"));
    }
    if (s_cheatApplyTimer > 0.0f)
    {
        s_cheatApplyTimer -= ImGui::GetIO().DeltaTime;
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.2f, 0.8f, 1.0f, 1.0f), T("已应用", "Applied"));
    }
    // 自动应用: 仅在勾选那一刻应用一次 (之后不每帧重写, 用户可自由修改不被覆盖)
    static bool s_cheatAutoPrev = false;
    if (g_游戏功能AutoApply && !s_cheatAutoPrev)   // false→true 跳变那一帧
    {
        if (!g_游戏功能CacheValid)
        {
            g_游戏功能IniCache.clear();
            if (LoadEditorINI("SavedCheatConfig.ini", g_游戏功能IniCache))
                g_游戏功能CacheValid = true;
        }
        if (g_游戏功能CacheValid) Apply游戏作弊Config();
    }
    s_cheatAutoPrev = g_游戏功能AutoApply;
}

static void SaveMountConfig()
{
    uintptr_t entry = g_mount.dataTable + (uintptr_t)g_mount.currentId * g_mount.entryStride;
    if (!entry) return;
    std::vector<std::pair<std::string, std::string>> fields;
    for (int s = 0; s < 5; s++)
    {
        MountSlot* ps = (MountSlot*)(entry + s * sizeof(MountSlot));
        std::string pfx = "Slot" + std::to_string(s) + "_";
        char buf[32]; snprintf(buf, sizeof(buf), "%llu", (unsigned long long)ps->itemHash);
        fields.push_back({ pfx + "ItemHash", buf });
        fields.push_back({ pfx + "AttachNode", std::to_string(ps->attachNode) });
        fields.push_back({ pfx + "MountSide", std::to_string(ps->mountSide) });
    }
    SaveEditorINI("SavedMountEditor.ini", g_mount.currentId, g_mount.currentHash, fields);
    // Cache for auto-apply
    g_mountIniCache.clear();
    LoadEditorINI("SavedMountEditor.ini", g_mountIniCache);
    g_mountCacheValid = true;
}
static void ApplyMountConfig()
{
    std::map<std::string, std::string> ini;
    if (!LoadEditorINI("SavedMountEditor.ini", ini)) return;
    if (ini.count("ID")) g_mount.currentId = (uint32_t)strtoul(ini["ID"].c_str(), nullptr, 10);
    if (ini.count("Hash")) g_mount.currentHash = strtoull(ini["Hash"].c_str(), nullptr, 10);
    uintptr_t entry = g_mount.dataTable + (uintptr_t)g_mount.currentId * g_mount.entryStride;
    if (!entry) return;
    for (int s = 0; s < 5; s++)
    {
        MountSlot* ps = (MountSlot*)(entry + s * sizeof(MountSlot));
        std::string pfx = "Slot" + std::to_string(s) + "_";
        if (ini.count(pfx + "ItemHash")) { uint64_t v = strtoull(ini[pfx + "ItemHash"].c_str(), nullptr, 10); WriteGameMemory(&ps->itemHash, &v, sizeof(v)); }
        if (ini.count(pfx + "AttachNode")) { uint32_t v = (uint32_t)strtoul(ini[pfx + "AttachNode"].c_str(), nullptr, 10); WriteGameMemory(&ps->attachNode, &v, sizeof(v)); }
        if (ini.count(pfx + "MountSide")) { uint32_t v = (uint32_t)strtoul(ini[pfx + "MountSide"].c_str(), nullptr, 10); WriteGameMemory(&ps->mountSide, &v, sizeof(v)); }
    }
}
static void SaveInventoryConfig()
{
    uintptr_t entry = g_inventory.dataTable + (uintptr_t)g_inventory.currentId * g_inventory.entryStride;
    if (!entry) return;
    std::vector<std::pair<std::string, std::string>> fields;
    const char* eq[] = { "Primary","Secondary","Support","Throwable","Backpack","Melee" };
    for (int i = 0; i < 6; i++) { char b[32]; snprintf(b, sizeof(b), "%llu", (unsigned long long) * (uint64_t*)(entry + i * 8)); fields.push_back({ eq[i],b }); }
    fields.push_back({ "StimStart", std::to_string(*(uint32_t*)(entry + 48)) });
    fields.push_back({ "StimRefill", std::to_string(*(uint32_t*)(entry + 52)) });
    fields.push_back({ "StimMax", std::to_string(*(uint32_t*)(entry + 56)) });
    fields.push_back({ "CanDrop", std::to_string(*(uint8_t*)(entry + 60)) });
    SaveEditorINI("SavedInventoryEditor.ini", g_inventory.currentId, g_inventory.currentHash, fields);
    g_inventoryIniCache.clear();
    LoadEditorINI("SavedInventoryEditor.ini", g_inventoryIniCache);
    g_inventoryCacheValid = true;
}
static void ApplyInventoryConfig()
{
    std::map<std::string, std::string> ini;
    if (!LoadEditorINI("SavedInventoryEditor.ini", ini)) return;
    if (ini.count("ID")) g_inventory.currentId = (uint32_t)strtoul(ini["ID"].c_str(), nullptr, 10);
    if (ini.count("Hash")) g_inventory.currentHash = strtoull(ini["Hash"].c_str(), nullptr, 10);
    uintptr_t entry = g_inventory.dataTable + (uintptr_t)g_inventory.currentId * g_inventory.entryStride;
    if (!entry) return;
    const char* eq[] = { "Primary","Secondary","Support","Throwable","Backpack","Melee" };
    for (int i = 0; i < 6; i++) { if (ini.count(eq[i])) { uint64_t v = strtoull(ini[eq[i]].c_str(), nullptr, 10); WriteGameMemory((void*)(entry + i * 8), &v, sizeof(v)); } }
    if (ini.count("StimStart")) { uint32_t v = strtoul(ini["StimStart"].c_str(), nullptr, 10);  WriteGameMemory((void*)(entry + 48), &v, 4); }
    if (ini.count("StimRefill")) { uint32_t v = strtoul(ini["StimRefill"].c_str(), nullptr, 10); WriteGameMemory((void*)(entry + 52), &v, 4); }
    if (ini.count("StimMax")) { uint32_t v = strtoul(ini["StimMax"].c_str(), nullptr, 10);    WriteGameMemory((void*)(entry + 56), &v, 4); }
    if (ini.count("CanDrop")) { uint8_t v = (uint8_t)strtoul(ini["CanDrop"].c_str(), nullptr, 10); WriteGameMemory((void*)(entry + 60), &v, 1); }
}
static void Render挂载配置工具栏();   // 定义在 保存配置.h
static void RenderMountEditor()
{
    EnsureHashFilesLoaded();

    if (g_mount.initFailed)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s", g_mount.statusMsg);
        if (ImGui::Button(T("重试初始化##Mount", "Retry Init##Mount"))) { g_mount.initFailed = false; g_mount.initialized = false; InitMountEditor(); }
        return;
    }
    if (!g_mount.initialized) { ImGui::TextColored(ImVec4(1, 1, 0, 1), T("正在初始化...", "Initializing...")); InitMountEditor(); return; }

    ImGui::TextColored(ImVec4(0, 1, 0, 1), T("最大坐骑 ID: %u", "Max Mount ID: %u"), g_mount.maxId);

    // Mount ID
    ImGui::Columns(2, "##mc_id", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text(T("坐骑 ID:", "Mount ID:")); ImGui::NextColumn();
    int id = (int)g_mount.currentId;
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputInt("##MountID", &id, 1, 10))
    {
        if (id < 0) id = 0; if (id > (int)g_mount.maxId) id = (int)g_mount.maxId; g_mount.currentId = (uint32_t)id;
    }
    ImGui::Columns(1);

    uintptr_t entryAddr = GetMountEntryAddr();

    // Sync hash from mapping table (matches original)
    g_mount.currentHash = g_mount.LookupHashById();

    ImGui::Columns(2, "##mc_hash", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text(T("坐骑哈希值:", "Mount Hash:")); ImGui::NextColumn();
    if (HashCombo("##MountHash", &g_mount.currentHash, DSS轰炸, &g_mountHashDropdown))
    {
        uint32_t newId;
        if (g_mount.LookupIdByHash(g_mount.currentHash, newId))
            g_mount.currentId = newId;
    }
    ImGui::Columns(1);

    ImGui::Spacing(); ImGui::Separator();

    for (int slot = 0; slot < 5; slot++)
    {
        char label[32]; snprintf(label, sizeof(label), T("槽位 #%d", "Slot #%d"), slot + 1);
        ImGui::PushID(slot);
        if (ImGui::CollapsingHeader(label, ImGuiTreeNodeFlags_DefaultOpen))
        {
            MountSlot* ps = GetMountSlot(entryAddr, slot);

            // Item Hash (combo from Editors_ItemHash.txt)
            ImGui::Columns(2, "##msc_ih", false); ImGui::SetColumnWidth(0, 140);
            ImGui::Text(T("物品哈希值:", "Item Hash:")); ImGui::NextColumn();
            uint64_t ih = ps ? ps->itemHash : 0;
            if (HashCombo("##IH", &ih, 空投物品ID, &g_mountSlotDropdown[slot]))
            {
                if (ps && ih != ps->itemHash)
                    WriteGameMemory(&ps->itemHash, &ih, sizeof(ih));
            }
            ImGui::Columns(1);

            // Attach Node (combo from MountAttachNodes.txt, same style as Item Hash)
            ImGui::Columns(2, "##msc_an", false); ImGui::SetColumnWidth(0, 140);
            ImGui::Text(T("附加节点:", "Attach Node:")); ImGui::NextColumn();
            {
                uint64_t anVal = ps ? (uint64_t)ps->attachNode : 0;
                if (HashCombo("##AN", &anVal, 附加节点ID, &g_mountAttachDropdown[slot]))
                {
                    if (ps)
                    {
                        uint32_t v = (uint32_t)anVal;
                        WriteGameMemory(&ps->attachNode, &v, sizeof(v));
                    }
                }
            }
            ImGui::Columns(1);

            // Mount Side
            ImGui::Columns(2, "##msc_ms", false); ImGui::SetColumnWidth(0, 140);
            ImGui::Text(T("安装侧:", "Mount Side:")); ImGui::NextColumn(); ImGui::SetNextItemWidth(-1);
            int si = ps ? (int)ps->mountSide : 0;
            if (si >= g_MountSideCount) si = 0;
            if (ImGui::Combo("##MS", &si, g_MountSideNames, g_MountSideCount))
            {
                uint32_t v = (uint32_t)si; if (ps) WriteGameMemory(&ps->mountSide, &v, sizeof(v));
            }
            ImGui::Columns(1);
        }
        ImGui::PopID();
    }

    // Status text (matches original)
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    if (entryAddr)
        ImGui::TextColored(ImVec4(0, 1, 0, 1), T("数据加载成功。", "Data loaded successfully."));
    else
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无效的 ID/Hash 或未找到数据。", "Invalid ID/Hash or Data not found."));

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render挂载配置工具栏();
}
static void InitInventoryEditor()
{
    if (g_inventory.initialized || g_inventory.initFailed) return;

    if (g_inventory.sigFound)
    {
        if (!ResolveTable(g_inventory.sigMatch, g_gameBasePtr, g_inventory, "Inventory", false, true))
        {
            snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "Waiting: Inventory table ptr null (retrying...)"); return;
        }
        g_inventory.initialized = true;
        snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "OK: Table=0x%llX Max=%u Stride=0x%X", g_inventory.dataTable, g_inventory.maxId, g_inventory.entryStride);
        Log("[Inventory] %s", g_inventory.statusMsg);
        return;
    }

    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "Failed: Cannot get game module"); g_inventory.initFailed = true; return;
    }

    if (!EnsureGameBase(mod.base, mod.size))
    {
        snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "Failed: Game base sig not found"); g_inventory.initFailed = true; return;
    }

    uintptr_t match = PatternScan(mod.base, mod.size, SIG_INVENTORY_TABLE);
    if (!match)
    {
        snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "Failed: Inventory sig not found"); g_inventory.initFailed = true; return;
    }
    Log("[Inventory] Sig at 0x%llX", match);

    g_inventory.sigMatch = match;
    g_inventory.sigFound = true;
    if (!ResolveTable(match, g_gameBasePtr, g_inventory, "Inventory"))
    {
        snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "Waiting: Inventory table ptr null (retrying...)");
        return;
    }

    g_inventory.initialized = true;
    snprintf(g_inventory.statusMsg, sizeof(g_inventory.statusMsg), "OK: Table=0x%llX Max=%u Stride=0x%X",
        g_inventory.dataTable, g_inventory.maxId, g_inventory.entryStride);
    Log("[Inventory] %s", g_inventory.statusMsg);
}
static uintptr_t GetInventoryEntryAddr()
{
    if (!g_inventory.initialized || !g_inventory.dataTable) return 0;
    return g_inventory.dataTable + (uintptr_t)g_inventory.currentId * g_inventory.entryStride;
}
static void RenderEquipmentField(const char* label, uintptr_t entryAddr, size_t offset, bool* dropdown)
{
    ImGui::Columns(2, "##inv_eq", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text("%s:", label); ImGui::NextColumn();

    char comboId[32];
    snprintf(comboId, sizeof(comboId), "##inv_%s", label);

    if (entryAddr)
    {
        uint64_t* pVal = (uint64_t*)(entryAddr + offset);
        uint64_t val = *pVal;
        if (HashCombo(comboId, &val, 空投物品ID, dropdown))
        {
            if (val != *pVal)
                WriteGameMemory(pVal, &val, sizeof(val));
        }
    }
    else
    {
        uint64_t dummy = 0;
        HashCombo(comboId, &dummy, 空投物品ID, dropdown);
    }
    ImGui::Columns(1);
}
static void RenderUint32Field(const char* label, uintptr_t entryAddr, size_t offset, const char* idSuffix)
{
    ImGui::Columns(2, "##inv_u32", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text("%s:", label); ImGui::NextColumn(); ImGui::SetNextItemWidth(-1);

    char fid[32];
    snprintf(fid, sizeof(fid), "##%s", idSuffix);

    if (entryAddr)
    {
        uint32_t* pVal = (uint32_t*)(entryAddr + offset);
        char buf[16]; snprintf(buf, sizeof(buf), "%u", *pVal);
        if (ImGui::InputText(fid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
        {
            uint32_t nv = (uint32_t)strtoul(buf, nullptr, 10);
            WriteGameMemory(pVal, &nv, sizeof(nv));
        }
    }
    else
    {
        char buf[16] = "0";
        ImGui::InputText(fid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal);
    }
    ImGui::Columns(1);
}
static void Render装备配置工具栏();   // 定义在 保存配置.h
static void RenderInventoryEditor()
{
    EnsureHashFilesLoaded();

    if (g_inventory.initFailed)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s", g_inventory.statusMsg);
        if (ImGui::Button(T("重试初始化##Inv", "Retry Init##Inv"))) { g_inventory.initFailed = false; g_inventory.initialized = false; InitInventoryEditor(); }
        return;
    }
    if (!g_inventory.initialized) { ImGui::TextColored(ImVec4(1, 1, 0, 1), T("正在初始化...", "Initializing...")); InitInventoryEditor(); return; }

    ImGui::TextColored(ImVec4(0, 1, 0, 1), T("最大库存 ID: %u", "Max Inventory ID: %u"), g_inventory.maxId);

    // Inventory ID
    ImGui::Columns(2, "##inv_id", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text(T("库存 ID:", "Inventory ID:")); ImGui::NextColumn();
    int id = (int)g_inventory.currentId;
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputInt("##InvID", &id, 1, 10))
    {
        if (id < 0) id = 0; if (id > (int)g_inventory.maxId) id = (int)g_inventory.maxId; g_inventory.currentId = (uint32_t)id;
    }
    ImGui::Columns(1);

    uintptr_t entryAddr = GetInventoryEntryAddr();

    g_inventory.currentHash = g_inventory.LookupHashById();

    ImGui::Columns(2, "##inv_hash", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text(T("库存哈希值:", "Inventory Hash:")); ImGui::NextColumn();
    if (HashCombo("##InvHash", &g_inventory.currentHash, 库存哈希值, &g_invHashDropdown))
    {
        uint32_t newId;
        if (g_inventory.LookupIdByHash(g_inventory.currentHash, newId))
            g_inventory.currentId = newId;
    }
    ImGui::Columns(1);

    ImGui::Spacing(); ImGui::Separator();

    // Equipment fields (uint64 item hashes)
    RenderEquipmentField(T("主武器", "Primary"), entryAddr, 0, &g_invEquipDropdown[0]);
    RenderEquipmentField(T("副武器", "Secondary"), entryAddr, 8, &g_invEquipDropdown[1]);
    RenderEquipmentField(T("支援武器", "Support"), entryAddr, 16, &g_invEquipDropdown[2]);
    RenderEquipmentField(T("投掷物", "Throwable"), entryAddr, 24, &g_invEquipDropdown[3]);
    RenderEquipmentField(T("背包", "Backpack"), entryAddr, 32, &g_invEquipDropdown[4]);
    RenderEquipmentField(T("近战", "Melee"), entryAddr, 40, &g_invEquipDropdown[5]);

    ImGui::Spacing(); ImGui::Separator();

    // Stim fields (uint32)
    RenderUint32Field(T("治疗针起始", "Stim Start"), entryAddr, 48, "StimStart");
    RenderUint32Field(T("治疗针补充", "Stim Refill"), entryAddr, 52, "StimRefill");
    RenderUint32Field(T("治疗针上限", "Stim Max"), entryAddr, 56, "StimMax");

    // Can Drop Equipment (bool)
    ImGui::Columns(2, "##inv_drop", false); ImGui::SetColumnWidth(0, 140);
    ImGui::Text(T("可丢弃装备:", "Can Drop Equipment:")); ImGui::NextColumn();
    if (entryAddr)
    {
        uint8_t* pVal = (uint8_t*)(entryAddr + 60);
        bool val = (*pVal != 0);
        if (ImGui::Checkbox("##CanDrop", &val))
        {
            uint8_t nv = val ? 1 : 0;
            WriteGameMemory(pVal, &nv, sizeof(nv));
        }
    }
    else
    {
        bool dummy = false;
        ImGui::Checkbox("##CanDrop", &dummy);
    }
    ImGui::Columns(1);

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    if (entryAddr)
        ImGui::TextColored(ImVec4(0, 1, 0, 1), T("数据加载成功。", "Data loaded successfully."));
    else
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无效的 ID/Hash 或未找到数据。", "Invalid ID/Hash or Data not found."));

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render装备配置工具栏();
}
static uintptr_t ReadRipRel(uintptr_t instrAddr, int dispOff, int instrLen)
{
    int32_t disp = *(int32_t*)(instrAddr + dispOff);
    return instrAddr + instrLen + disp;
}
static uintptr_t FindGameStructPtrRef(uintptr_t addr, int maxBack = 128)
{
    for (int i = 0; i < maxBack; i++) {
        uint8_t* p = (uint8_t*)(addr - i);
        if (p[0] == 0x48 && p[1] == 0x8B && (p[2] == 0x05 || p[2] == 0x0D)) {
            __try {
                uintptr_t target = ReadRipRel((uintptr_t)p, 3, 7);
                uintptr_t val = *(uintptr_t*)target;
                if (val > 0x10000 && val < 0x00007FFFFFFFFFFF)
                    return (uintptr_t)p;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {}
        }
    }
    return 0;
}
static uint32_t FindCallerStride(uintptr_t gameBase, size_t gameSize, uintptr_t funcStart)
{
    uintptr_t lo = (funcStart > gameBase + 0x40000) ? funcStart - 0x40000 : gameBase;
    uintptr_t hi = funcStart + 0x40000;
    if (hi > gameBase + gameSize) hi = gameBase + gameSize;
    __try {
        for (uintptr_t a = lo; a + 5 < hi; a++) {
            if (*(uint8_t*)a == 0xE8) {
                int32_t disp = *(int32_t*)(a + 1);
                if ((uintptr_t)((int64_t)a + 5 + disp) == funcStart) {
                    for (int j = 1; j < 48; j++) {
                        if (*(uint8_t*)(a - j) == 0xBA) {
                            uint32_t val = *(uint32_t*)(a - j + 1);
                            if (val > 0 && val < 0x1000) return val;
                        }
                    }
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
    return 0;
}
struct ResolvedTable {
    uintptr_t gameStructPtr;
    uint32_t  structOffset;
    uint32_t  dataOffset;
    uint32_t  stride;
    uintptr_t dataBase;
};
// 解析哈希表查询函数体，取出根指针/表偏移/桶数/间距/数据区。
// 与外部读取器 main.cpp 的 parseTableParams 一比一对应：
//   F+0x05  48 8B 05 <disp32>                  -> 根指针
//   F+0x0F  4C 8B 90 <disp32>                  -> 表偏移
//   0x30..  41 81 F9 <imm32> / 41 83 F9 <imm8> -> 桶数
//   0x60..  48 69 C1 <imm32>                   -> 间距(直接乘)
//           48 8D 04 <sib> + 48 C1 E0 <imm8>   -> 间距(移位乘)
//   紧随    48 05 <imm32>                      -> 数据区偏移
static bool ParseFeatureResolver(uintptr_t fn, ResolvedTable& out, uint32_t* bucketsOut)
{
    __try {
        const uint8_t* c = (const uint8_t*)fn;
        if (!(c[0x05] == 0x48 && c[0x06] == 0x8B && c[0x07] == 0x05)) return false;
        out.gameStructPtr = ReadRipRel(fn + 0x05, 3, 7);
        if (!(c[0x0F] == 0x4C && c[0x10] == 0x8B && c[0x11] == 0x90)) return false;
        out.structOffset = *(uint32_t*)(c + 0x12);

        uint32_t buckets = 0;
        for (int i = 0x30; i < 0x90; i++) {
            if (c[i] == 0x41 && c[i + 1] == 0x81 && c[i + 2] == 0xF9) { buckets = *(uint32_t*)(c + i + 3); break; }
            if (c[i] == 0x41 && c[i + 1] == 0x83 && c[i + 2] == 0xF9) { buckets = c[i + 3]; break; }
        }
        if (!buckets) return false;

        uint32_t stride = 0, dataOff = 0, preAdd = 0;
        for (int i = 0x60; i < 0xC0; i++) {
            if (c[i] == 0x48 && c[i + 1] == 0x83 && c[i + 2] == 0xC1) { preAdd = c[i + 3]; continue; }
            if (c[i] == 0x48 && c[i + 1] == 0x69 && c[i + 2] == 0xC1) {
                stride = *(uint32_t*)(c + i + 3);
                if (c[i + 7] == 0x48 && c[i + 8] == 0x05) dataOff = *(uint32_t*)(c + i + 9);
                break;
            }
            if (c[i] == 0x48 && c[i + 1] == 0x8D && c[i + 2] == 0x04) {
                uint8_t sib = c[i + 3];
                uint32_t mult = 1u + (1u << ((sib >> 6) & 3));
                if (c[i + 4] == 0x48 && c[i + 5] == 0xC1 && c[i + 6] == 0xE0) {
                    stride = mult * (1u << c[i + 7]);
                    if (c[i + 8] == 0x48 && c[i + 9] == 0x05) dataOff = *(uint32_t*)(c + i + 10);
                    else if (preAdd) dataOff = preAdd * stride;
                }
                break;
            }
        }
        if (!stride) return false;
        if (!dataOff) dataOff = buckets * 16;

        out.stride = stride;
        out.dataOffset = dataOff;
        if (bucketsOut) *bucketsOut = buckets;
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ── 武器子表 (后坐力 / 武器装填): 与 main.cpp 的 recoil / reload 表同一套解析 ──
// 这两张表按 "哈希 % 桶数 + 线性探测" 查询, 而不是像轨道/飞鹰那样用序号索引,
// 所以单独一个结构, 不复用 FeatureTable。
struct WeaponSubTable {
    uintptr_t rootPtr = 0;      // 全局根指针地址
    uint32_t  tabOff = 0;       // 根对象内的表偏移
    uint32_t  buckets = 0;
    uint32_t  stride = 0;
    uint32_t  dataOff = 0;
    uint32_t  extra = 0;        // 结构内额外偏移 (main.cpp 的 extra, 弹夹用 0x88)
    uintptr_t fnAddr = 0;
    bool      ok = false;
    bool      done = false;

    // 表基址每次现取: 进出关卡会重新分配, 不能缓存。
    uintptr_t TabBase() const {
        if (!ok || !rootPtr) return 0;
        uintptr_t root = 安全读指针(rootPtr);
        return root ? 安全读指针(root + tabOff) : 0;
    }
};

// dispLoc 用这个值表示: 特征码直接命中函数起点, 不需要跟随 call。同 main.cpp 的 DIRECT_HIT。
static const uint32_t SIG_DIRECT_HIT = 0xFFFFFFFFu;

// 命中调用点 -> 跟随 E8 -> 解析函数体。dispLoc/addTotal 同 main.cpp。
static bool ResolveWeaponSubTable(uintptr_t base, size_t size, const char* sig,
    uint32_t dispLoc, uint32_t addTotal, uint32_t extra, WeaponSubTable& out)
{
    uintptr_t hit = PatternScan(base, size, sig);
    if (!hit) return false;
    uintptr_t fn;
    if (dispLoc == SIG_DIRECT_HIT) {
        fn = hit;                       // 特征码本身就在函数起点
    }
    else {
        int32_t disp = 0;
        if (!安全读内存(&disp, hit + dispLoc, sizeof(disp))) return false;
        fn = (uintptr_t)((intptr_t)hit + (intptr_t)addTotal + disp);
    }
    if (fn < base || fn + 0xC0 >= base + size) return false;

    ResolvedTable rt = {};
    uint32_t buckets = 0;
    if (!ParseFeatureResolver(fn, rt, &buckets)) return false;

    out.fnAddr = fn;
    out.rootPtr = rt.gameStructPtr;
    out.tabOff = rt.structOffset;
    out.buckets = buckets;
    out.stride = rt.stride;
    out.dataOff = rt.dataOffset;
    out.extra = extra;
    out.ok = true;
    return true;
}

// 哈希查询: slot = hash % 桶数, 线性探测; 桶 16 字节 {u64 key, u32 idx}。
// 与 main.cpp 的 queryHash 一致。
static uintptr_t LookupWeaponSubEntry(const WeaponSubTable& t, uint64_t hash)
{
    if (!t.ok || !t.buckets) return 0;
    uintptr_t tab = t.TabBase();
    if (!tab) return 0;
    uint32_t slot = (uint32_t)(hash % t.buckets);
    for (uint32_t k = 0; k < t.buckets; k++) {
        uintptr_t bucket = tab + 16ULL * slot;
        uint64_t key = 0;
        if (!安全读内存(&key, bucket, sizeof(key))) return 0;
        if (key == hash) {
            uint32_t idx = 0;
            if (!安全读内存(&idx, bucket + 8, sizeof(idx))) return 0;
            // idx 是桶里存的条目序号。桶内容是游戏数据, 哈希不存在时读到的
            // 可能是垃圾值 —— 不设上限的话 stride*idx 会算出一个野地址,
            // 后面按结构体指针直接解引用就会闪退。条目数不会超过桶数。
            if (idx >= t.buckets) return 0;
            return tab + t.dataOff + (uintptr_t)t.stride * idx + t.extra;
        }
        if (key == 0) return 0;     // 空桶 = 链结束
        slot = (slot + 1) % t.buckets;
    }
    return 0;
}

static WeaponSubTable g_tblRecoil;
static WeaponSubTable g_tblReload;
// 弹头/弹夹: 原来走 DataManager + 硬编码表偏移 + 猜 DataStart(510/0x188 那套),
// 2026 版已经对不上。改成和后坐力/装填同一条路: 调用点特征码 -> E8 -> 解析函数序言,
// 桶数/间距/数据区全部现算。弹夹表 extra=0x88 (弹夹结构在武器对象 +0x88)。
static WeaponSubTable g_tblProj;
static WeaponSubTable g_tblMag;

static void InitWeaponSubTables()
{
    if (g_tblRecoil.done) return;
    g_tblRecoil.done = g_tblReload.done = true;
    g_tblProj.done = g_tblMag.done = true;
    ModuleInfo mod = GetGameModule();
    if (!mod.base) return;

    if (ResolveWeaponSubTable(mod.base, mod.size, SIG_PROJ_CALLSITE, 0x9, 0xD, 0, g_tblProj))
        Log("[Weapon] Proj fn=+0x%llX tabOff=0x%X buckets=%u stride=0x%X dataOff=0x%X",
            (unsigned long long)(g_tblProj.fnAddr - mod.base), g_tblProj.tabOff,
            g_tblProj.buckets, g_tblProj.stride, g_tblProj.dataOff);
    else Log("[Weapon] Proj resolve failed");

    if (ResolveWeaponSubTable(mod.base, mod.size, SIG_MAG_CALLSITE, 0x4, 0x8, 0x88, g_tblMag))
        Log("[Weapon] Mag fn=+0x%llX tabOff=0x%X buckets=%u stride=0x%X dataOff=0x%X extra=0x88",
            (unsigned long long)(g_tblMag.fnAddr - mod.base), g_tblMag.tabOff,
            g_tblMag.buckets, g_tblMag.stride, g_tblMag.dataOff);
    else Log("[Weapon] Mag resolve failed");

    if (ResolveWeaponSubTable(mod.base, mod.size, SIG_RECOIL_CALLSITE, 0x9, 0xD, 0, g_tblRecoil))
        Log("[Weapon] Recoil fn=+0x%llX tabOff=0x%X buckets=%u stride=0x%X dataOff=0x%X",
            (unsigned long long)(g_tblRecoil.fnAddr - mod.base), g_tblRecoil.tabOff,
            g_tblRecoil.buckets, g_tblRecoil.stride, g_tblRecoil.dataOff);
    else Log("[Weapon] Recoil resolve failed");

    if (ResolveWeaponSubTable(mod.base, mod.size, SIG_RELOAD_CALLSITE, 0x8, 0xC, 0, g_tblReload))
        Log("[Weapon] Reload fn=+0x%llX tabOff=0x%X buckets=%u stride=0x%X dataOff=0x%X",
            (unsigned long long)(g_tblReload.fnAddr - mod.base), g_tblReload.tabOff,
            g_tblReload.buckets, g_tblReload.stride, g_tblReload.dataOff);
    else Log("[Weapon] Reload resolve failed");
}


// ============================================================
// 阵营编辑: 与 overlay (hd_dump.dll FactionsFunMenuRender) 一致。
//   AOB: E8 ?? ?? ?? ?? F3 43 0F 10 4C 2C ?? 0F 2F 48
//   Query 是 16 字节 {u64 hash, u32 extra=0, u32 pad=0}, rcx=&Query
//   返回 84 字节 entry (不加偏移)。写之前 NtProtect/VirtualProtect 84 字节为 PAGE_READWRITE。
// ============================================================
typedef uintptr_t(__fastcall* FindFactionsFunc)(void* param);
static FindFactionsFunc g_findFactions = nullptr;

#pragma pack(push, 1)
struct FactionQuery {
    uint64_t hash;    // +0
    uint32_t extra;   // +8  overlay DWORD2 = 0
    uint32_t pad;     // +12
};
#pragma pack(pop)
static_assert(sizeof(FactionQuery) == 16, "FactionQuery must be 16 bytes like overlay __int128");

static bool FactionEntryReadable(uintptr_t a)
{
    if (!a || a < 0x10000) return false;
    uint32_t probe = 0;
    return 安全读内存(&probe, a, sizeof(probe)) != 0;
}

// overlay: NtProtectVirtualMemory(entry, 84, PAGE_READWRITE=4), 不还原。
static void FactionEnsureWritable(uintptr_t a)
{
    if (!a) return;
    DWORD oldProtect = 0;
    VirtualProtect((void*)a, 0x54, PAGE_READWRITE, &oldProtect);
}

static uintptr_t CallFindFactionsQuery(uint64_t hash)
{
    if (!g_findFactions || !hash) return 0;
    FactionQuery q{};
    q.hash = hash;
    q.extra = 0;
    q.pad = 0;
    uintptr_t a = 0;
    __try { a = g_findFactions(&q); }
    __except (EXCEPTION_EXECUTE_HANDLER) { a = 0; }
    if (!FactionEntryReadable(a)) return 0;
    FactionEnsureWritable(a);
    return a;
}

static uintptr_t ScanFindFactions(uintptr_t base, size_t size)
{
    // 0 = overlay 正主; 1 = 旧 movups 拷贝点, 仅当正主没命中时用
    static const char* kSigs[] = {
        SIG_FACTION_TABLE,
        SIG_FACTION_TABLE_LOOSE,
    };
    for (int i = 0; i < 2; i++) {
        uintptr_t hit = PatternScan(base, size, kSigs[i]);
        if (!hit) continue;
        if (*(uint8_t*)hit != 0xE8) continue;
        int32_t rel = 0;
        if (!安全读内存(&rel, hit + 1, sizeof(rel))) continue;
        uintptr_t fn = hit + 5 + (intptr_t)rel;
        if (fn < base || fn >= base + size) continue;
        uint8_t pro[16] = {};
        安全读内存(pro, fn, sizeof(pro));
        Log("[Faction] callsite=0x%llX FindFactions=0x%llX (sig %d) pro=%02X %02X %02X %02X %02X %02X %02X %02X",
            (unsigned long long)hit, (unsigned long long)fn, i,
            pro[0], pro[1], pro[2], pro[3], pro[4], pro[5], pro[6], pro[7]);
        return fn;
    }
    return 0;
}

static uintptr_t FindFactionDataByHash(uint64_t hash)
{
    // 只走游戏函数, 和 overlay 一样。自己解析哈希表会命中别的表:
    // 部分 hash 碰巧可读 (距离还都一样), 武器/背包等不在阵营表里的就显示未找到。
    return CallFindFactionsQuery(hash);
}

static void InitFactionEditor()
{
    if (g_faction.initialized || g_faction.initFailed) return;

    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        snprintf(g_faction.statusMsg, sizeof(g_faction.statusMsg), "Failed: Cannot get game module");
        g_faction.initFailed = true;
        return;
    }

    uintptr_t fn = ScanFindFactions(mod.base, mod.size);
    if (!fn)
    {
        snprintf(g_faction.statusMsg, sizeof(g_faction.statusMsg), "Failed: FindFactions sig not found");
        g_faction.initFailed = true;
        Log("[Faction] %s", g_faction.statusMsg);
        return;
    }

    g_findFactions = (FindFactionsFunc)fn;
    g_faction.initialized = true;
    if (g_faction.currentHash == 0) {
        for (const auto& e : 派系哈希值) {
            if (e.hash) { g_faction.currentHash = e.hash; break; }
        }
    }
    snprintf(g_faction.statusMsg, sizeof(g_faction.statusMsg), "OK: FindFactions=0x%llX", (unsigned long long)fn);
    Log("[Faction] %s hash=%llu", g_faction.statusMsg, (unsigned long long)g_faction.currentHash);
}
static uintptr_t GetFactionEntryAddr()
{
    if (!g_faction.initialized) return 0;
    return FindFactionDataByHash(g_faction.currentHash);
}
static void RenderUint64Field(const char* label, uintptr_t entryAddr, size_t offset, const char* idSuffix)
{
    ImGui::Columns(2, "##fac_u64", false); ImGui::SetColumnWidth(0, 180);
    ImGui::Text("%s:", label); ImGui::NextColumn(); ImGui::SetNextItemWidth(-1);

    char fid[32];
    snprintf(fid, sizeof(fid), "##%s", idSuffix);

    // 读之前必须先探一次: entryAddr 是按哈希算出来的, 哈希不对时它可能指向
    // 未映射的页, 直接 *pVal 会闪退。安全读失败就当没有数据。
    uint64_t cur = 0;
    if (entryAddr && 安全读内存(&cur, entryAddr + offset, sizeof(cur)))
    {
        char buf[32];
        snprintf(buf, sizeof(buf), "%llu", (unsigned long long)cur);
        if (ImGui::InputText(fid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
        {
            uint64_t nv = strtoull(buf, nullptr, 10);
            if (nv != cur)
                WriteGameMemory((void*)(entryAddr + offset), &nv, sizeof(nv));
        }
    }
    else
    {
        char buf[32] = "0";
        ImGui::InputText(fid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal);
    }
    ImGui::Columns(1);
}
static void RenderFloatField(const char* label, uintptr_t entryAddr, size_t offset, const char* idSuffix)
{
    ImGui::Columns(2, "##fac_flt", false); ImGui::SetColumnWidth(0, 180);
    ImGui::Text("%s:", label); ImGui::NextColumn(); ImGui::SetNextItemWidth(-1);

    char fid[32];
    snprintf(fid, sizeof(fid), "##%s", idSuffix);

    float val = 0.0f;
    if (entryAddr && SafeReadFloat(entryAddr + offset, val))
    {
        if (ImGui::InputFloat(fid, &val, 0.1f, 1.0f, "%.3f"))
        {
            WriteGameMemory((void*)(entryAddr + offset), &val, sizeof(val));
        }
    }
    else
    {
        float dummy = 0.0f;
        ImGui::InputFloat(fid, &dummy, 0.1f, 1.0f, "%.3f");
    }
    ImGui::Columns(1);
}
static void RenderFactionUint32Field(const char* label, uintptr_t entryAddr, size_t offset, const char* idSuffix)
{
    ImGui::Columns(2, "##fac_u32", false); ImGui::SetColumnWidth(0, 180);
    ImGui::Text("%s:", label); ImGui::NextColumn(); ImGui::SetNextItemWidth(-1);

    char fid[32];
    snprintf(fid, sizeof(fid), "##%s", idSuffix);

    uint32_t cur = 0;
    if (entryAddr && 安全读内存(&cur, entryAddr + offset, sizeof(cur)))
    {
        char buf[16]; snprintf(buf, sizeof(buf), "%u", cur);
        if (ImGui::InputText(fid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
        {
            uint32_t nv = (uint32_t)strtoul(buf, nullptr, 10);
            WriteGameMemory((void*)(entryAddr + offset), &nv, sizeof(nv));
        }
    }
    else
    {
        int dummy = 0;
        ImGui::InputInt(fid, &dummy);
    }
    ImGui::Columns(1);
}
static void Render阵营配置工具栏();   // 定义在 保存配置.h
static void Render敌人配置工具栏();
static void Render生命配置工具栏();
static void RenderFactionEditor()
{
    EnsureHashFilesLoaded();

    if (g_faction.initFailed)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s", g_faction.statusMsg);
        if (ImGui::Button(T("重试初始化##Fac", "Retry Init##Fac"))) { g_faction.initFailed = false; g_faction.initialized = false; InitFactionEditor(); }
        return;
    }
    if (!g_faction.initialized) { ImGui::TextColored(ImVec4(1, 1, 0, 1), T("正在初始化...", "Initializing...")); InitFactionEditor(); return; }

    // 哈希下拉是唯一导航方式(游戏更新后按 ID 索引的映射表已不可用, 改用游戏函数按哈希取址)
    ImGui::Columns(2, "##fac_hash", false); ImGui::SetColumnWidth(0, 180);
    ImGui::Text(T("阵营哈希值:", "Faction Hash:")); ImGui::NextColumn();
    ImGui::SetNextItemWidth(-1);
    HashCombo("##FacHash", &g_faction.currentHash, 派系哈希值, &g_facHashDropdown);
    ImGui::Columns(1);

    uintptr_t entryAddr = GetFactionEntryAddr();

    // 阵营 ID: 从 entry 读出 id1 只读显示(不再支持按 ID 导航)
    ImGui::Columns(2, "##fac_id", false); ImGui::SetColumnWidth(0, 180);
    ImGui::Text(T("阵营 ID:", "Faction ID:")); ImGui::NextColumn();
    uint32_t facId = 0;
    bool entryOk = (entryAddr != 0) && 安全读内存(&facId, entryAddr, sizeof(facId));
    if (entryOk)
        ImGui::Text("%u", facId);
    else
        ImGui::TextDisabled("--");
    ImGui::Columns(1);

    ImGui::Spacing(); ImGui::Separator();

    // 阵营ID 1/2/3 (main.cpp 的 F_FACTION: 0x00/0x04/0x08)
    RenderFactionUint32Field(T("阵营ID", "Faction ID"), entryAddr, 0, "FacType1");
    RenderFactionUint32Field(T("阵营ID2", "Faction ID2"), entryAddr, 4, "FacType2");
    RenderFactionUint32Field(T("阵营ID3", "Faction ID3"), entryAddr, 8, "FacType3");

    // Targeting Node (combo from 附加节点ID.h, same as Mount Editor)
    ImGui::Columns(2, "##fac_targ", false); ImGui::SetColumnWidth(0, 180);
    ImGui::Text(T("目标节点:", "Targeting Node:")); ImGui::NextColumn();
    {
        uint32_t tnRaw = 0;
        bool tnOk = (entryAddr != 0) && 安全读内存(&tnRaw, entryAddr + 12, sizeof(tnRaw));
        uint64_t tnVal = tnOk ? (uint64_t)tnRaw : 0;
        if (HashCombo("##FacTarg", &tnVal, 附加节点ID, &g_facTargDropdown))
        {
            if (tnOk)
            {
                uint32_t v = (uint32_t)tnVal;
                WriteGameMemory((void*)(entryAddr + 12), &v, sizeof(v));
            }
        }
    }
    ImGui::Columns(1);

    ImGui::Spacing(); ImGui::Separator();

    // Ignore fields (uint64)
    RenderUint64Field(T("忽略 #1", "Ignore #1"), entryAddr, 16, "Ign1");
    RenderUint64Field(T("忽略 #2", "Ignore #2"), entryAddr, 24, "Ign2");
    RenderUint64Field(T("忽略 #3", "Ignore #3"), entryAddr, 32, "Ign3");
    RenderUint64Field(T("忽略 #4", "Ignore #4"), entryAddr, 40, "Ign4");

    ImGui::Spacing(); ImGui::Separator();

    // Float fields (偏移按外部读取器 main.cpp 的 F_FACTION: 0x40 起始, 旧代码写的 0x30 差 0x10)
    RenderFloatField(T("侧面攻击距离", "Side Attack Distance"), entryAddr, 0x40, "SideAtkDist");
    RenderFloatField(T("正后攻击距离", "Rear Attack Distance"), entryAddr, 0x44, "FBkAtkDist");
    RenderFloatField(T("优先权重", "Priority Weight"), entryAddr, 0x48, "Priority");
    RenderFloatField(T("生成影响半径", "Spawn Influence Radius"), entryAddr, 0x4C, "SpawnInfRad");
    RenderFloatField(T("生成影响", "Spawn Influence"), entryAddr, 0x50, "SpawnInf");

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    if (entryOk)
        ImGui::TextColored(ImVec4(0, 1, 0, 1), T("数据加载成功。", "Data loaded successfully."));
    else
    {
        const char* nm = "";
        for (const auto& e : 派系哈希值) {
            if (e.hash == g_faction.currentHash) { nm = e.nameZh.c_str(); break; }
        }
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("未找到数据  %s  hash=%llu\n武器/背包/哨戒炮通常不在阵营表里, 请选虫族/机器人/光能/载具等单位",
              "Data not found  %s  hash=%llu\nWeapons/backpacks/sentries usually have no faction entry; pick a unit"),
            nm && nm[0] ? nm : "?",
            (unsigned long long)g_faction.currentHash);
    }

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render阵营配置工具栏();
}
static bool ScanBombardmentTable(uintptr_t base, size_t size, ResolvedTable& out)
{
    // 按外部读取器 main.cpp 的做法：先命中调用点，跟随 E8 找到查询函数，
    // 再从函数体解析参数。直接匹配函数体会撞上 game.dll 里一整族同形解析器
    // (0x438 步长至少有两个)，那是之前取到错误数据的原因。
    // hd_dump 1.007 短锚点 E8 DA FB FF FF; 旧版 CA; 宽松调用点逐个校验解析器。
    static const char* kSigs[] = {
        SIG_BOMBARDMENT_CALLSITE,
        SIG_BOMBARDMENT_CALLSITE_OLD,
        SIG_BOMBARDMENT_CALLSITE_LOOSE,
    };
    for (int s = 0; s < 3; s++) {
        for (int idx = 0; idx < 12; idx++) {
            uintptr_t hit = PatternScan(base, size, kSigs[s], idx);
            if (!hit) break;
            uintptr_t fn = 0;
            __try {
                int32_t disp = *(int32_t*)(hit + 4);
                fn = (uintptr_t)((intptr_t)hit + 8 + disp);
            }
            __except (EXCEPTION_EXECUTE_HANDLER) { fn = 0; }
            if (fn < base || fn + 0xC0 >= base + size) continue;
            uint32_t buckets = 0;
            ResolvedTable cand = {};
            if (!ParseFeatureResolver(fn, cand, &buckets)) continue;
            __try {
                uintptr_t gs = *(uintptr_t*)cand.gameStructPtr;
                if (!gs) continue;
                uintptr_t tbl = *(uintptr_t*)(gs + cand.structOffset);
                if (!tbl) continue;
                cand.dataBase = tbl + cand.dataOffset;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) { continue; }
            out = cand;
            Log("[Feature] Bombardment fn=+0x%llX root=+0x%llX tabOff=0x%X buckets=%u stride=0x%X dataOff=0x%X",
                (unsigned long long)(fn - base), (unsigned long long)(out.gameStructPtr - base),
                out.structOffset, buckets, out.stride, out.dataOffset);
            return true;
        }
    }
    return false;
}

static bool ScanEagleTable(uintptr_t base, size_t size, ResolvedTable& out)
{
    // 与外部读取器 main.cpp 的 "飞鹰" 表一致: 命中调用点, 跟随 E8 找查询函数,
    // 再从函数体解析根指针/表偏移/桶数/间距/数据区, 而不是写死 0x98/0x140。
    // 旧做法把 DataManager+0xF11A38 和步长写死在代码里, 版本一更新就失效;
    // 而同 0x98 步长的解析器有四个, 只按步长匹配会取到别的表。
    // 主特征码: 49 8B D8 48 8B CA E8 <disp32> 0F 10 00  (dispLoc=0x7, addTotal=0xB)
    // 备用特征码: 旧的函数体锚点, 直接给出已知的表偏移。
    uintptr_t fn = 0;
    uintptr_t hit = PatternScan(base, size, SIG_EAGLE_CALLSITE);
    if (hit) {
        __try {
            int32_t disp = *(int32_t*)(hit + 7);
            fn = (uintptr_t)((intptr_t)hit + 0xB + disp);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) { fn = 0; }
        if (fn < base || fn + 0xC0 >= base + size) fn = 0;
    }

    uint32_t buckets = 0;
    if (fn && ParseFeatureResolver(fn, out, &buckets)) {
        Log("[Feature] Eagle fn=+0x%llX root=+0x%llX tabOff=0x%X buckets=%u stride=0x%X dataOff=0x%X",
            (unsigned long long)(fn - base), (unsigned long long)(out.gameStructPtr - base),
            out.structOffset, buckets, out.stride, out.dataOffset);
    }
    else {
        // 回退: 旧的函数体特征码 (20 个哈希槽, 条目数据紧随槽区 +0x140)
        const char* pat = "48 85 C9 74 ?? 48 8B 05 ?? ?? ?? ?? 44 8B C1 "
            "4C 8B 90 38 1A F1 00 48 B8 CD CC CC CC CC CC CC CC";
        uintptr_t match = PatternScan(base, size, pat);
        if (!match) return false;
        out.stride = 0x98;
        out.dataOffset = 0x140;
        out.gameStructPtr = ReadRipRel(match + 5, 3, 7);
        out.structOffset = *(uint32_t*)(match + 18);
        Log("[Feature] Eagle 回退到函数体特征码 tabOff=0x%X", out.structOffset);
    }

    __try {
        uintptr_t gs = *(uintptr_t*)out.gameStructPtr;
        if (!gs) return false;
        uintptr_t tbl = *(uintptr_t*)(gs + out.structOffset);
        if (!tbl) return false;
        out.dataBase = tbl + out.dataOffset;
        float flybyDistance = *(float*)(out.dataBase + 0x08);
        float flybyCooldown = *(float*)(out.dataBase + 0x0C);
        if (flybyDistance <= 0.0f || flybyDistance > 10000.0f) return false;
        if (flybyCooldown < 0.0f || flybyCooldown > 3600.0f) return false;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    return true;
}

// 从一个命中点推导表参数。无 STL 对象, 可以安全用 __try。
// 间距和数据区偏移直接从命中的指令立即数里读, 不再硬编码 ——
// 旧版是 lea r9,[r11+0x260] / imul rax,rcx,0x38, 新版变成 +0x160 / 0x1C,
// 写死会跟着版本一起失效。
static bool DSS轰炸_解析命中(uintptr_t match, ResolvedTable& out)
{
    out.stride = 0; out.dataOffset = 0;
    out.structOffset = 0;
    __try {
        // 4D 8D 8B <imm32>  lea r9,[r11+imm32]
        out.dataOffset = *(uint32_t*)(match + 3);
        // 紧随其后: 48 6B C1 <imm8>  imul rax,rcx,imm8
        //       或: 48 69 C1 <imm32> imul rax,rcx,imm32
        uint8_t* im = (uint8_t*)(match + 7);
        if (im[0] == 0x48 && im[1] == 0x6B && im[2] == 0xC1)
            out.stride = im[3];
        else if (im[0] == 0x48 && im[1] == 0x69 && im[2] == 0xC1)
            out.stride = *(uint32_t*)(im + 3);
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    if (!out.stride || out.stride > 0x1000) return false;
    if (!out.dataOffset || out.dataOffset > 0x100000) return false;

    __try {
        for (int i = 0; i < 256; i++) {
            uint8_t* p = (uint8_t*)(match - i);
            if (p[0] == 0x4C && p[1] == 0x8B && (p[2] & 0xC0) == 0x80)
            {
                out.structOffset = *(uint32_t*)(p + 3); break;
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    if (!out.structOffset) return false;

    uintptr_t ref = FindGameStructPtrRef(match, 256);
    if (!ref) return false;
    out.gameStructPtr = ReadRipRel(ref, 3, 7);
    __try {
        uintptr_t gs = *(uintptr_t*)out.gameStructPtr;
        if (!gs) return false;
        uintptr_t tbl = *(uintptr_t*)(gs + out.structOffset);
        if (!tbl) return false;
        out.dataBase = tbl + out.dataOffset;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    return true;
}

// 条目长 0x38: +00..+0C 生成计时 (秒), +10 生成实体 hash。用来从同形 0x38 表里挑 DSS 轰炸。
static bool DSS轰炸_像条目(uintptr_t e)
{
    __try {
        float mn = *(float*)e;
        float mx = *(float*)(e + 8);
        uint64_t h = *(uint64_t*)(e + 0x10);
        if (!(mn >= 0.f && mn <= 3600.f)) return false;
        if (!(mx >= 0.f && mx <= 3600.f)) return false;
        if (h < 0x10000ull) return false;
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool ScanDSSBombTable(uintptr_t base, size_t size, ResolvedTable& out)
{
    for (uintptr_t match : PatternScanAllMatches(base, size, SIG_DSS_BOMB_TABLE, 16)) {
        ResolvedTable cand = {};
        if (!DSS轰炸_解析命中(match, cand)) continue;
        if (cand.stride != 0x38) continue;
        if (!DSS轰炸_像条目(cand.dataBase) && !DSS轰炸_像条目(cand.dataBase + cand.stride))
            continue;
        out = cand;
        Log("[Feature] DSS Bomb match=+0x%llX dataOff=0x%X stride=0x%X",
            (unsigned long long)(match - base), out.dataOffset, out.stride);
        return true;
    }
    return false;
}

// 校验一个候选函数头是否为 DSS飞鹰表访问器, 是则填充 out。
// 独立成函: 内部用 __try 且不含需析构的 C++ 对象 (std::vector 等), 避免 C2712。
// match 需指向序言: test rcx,rcx / jz / mov rax,[DataManager] / mov r8d,ecx。
static bool 尝试解析飞鹰头(uintptr_t match, ResolvedTable& out)
{
    __try {
        const uint8_t* p = (const uint8_t*)match;
        if (!(p[0] == 0x48 && p[1] == 0x85 && p[2] == 0xC9 && p[3] == 0x74
              && p[5] == 0x48 && p[6] == 0x8B && p[7] == 0x05
              && p[12] == 0x44 && p[13] == 0x8B && p[14] == 0xC1))
            return false;
        // 同序言的访问器全模块 50 个, 只有函数尾 resolver 不同。飞鹰专属: 头+0x59 处
        // mov eax,[rax+8]; lea rax,[rax+rax*2]; lea rax,[rax+4]; lea rax,[r10+rax*8]; ret
        // (= r10+0x20+id*0x18)。不校验这个会误收 +4F3810 (disp 0xF124A8, stride 0x60) 等别的表。
        static const uint8_t kTail[] = { 0x8B,0x40,0x08, 0x48,0x8D,0x04,0x40, 0x48,0x8D,0x40,0x04,
                                         0x49,0x8D,0x04,0xC2, 0xC3 };
        if (memcmp(p + 0x59, kTail, sizeof(kTail)) != 0) return false;

        out.stride = 0x18;
        out.dataOffset = 0x20;
        out.gameStructPtr = ReadRipRel(match + 5, 3, 7);   // mov rax,[DataManager]
        out.structOffset = *(uint32_t*)(match + 25);        // mov r10,[rax+disp32] 的 disp32

        uintptr_t gs = *(uintptr_t*)out.gameStructPtr;
        if (!gs) return false;
        uintptr_t tbl = *(uintptr_t*)(gs + out.structOffset);
        if (!tbl) return false;
        out.dataBase = tbl + out.dataOffset;
        // 尾部 resolver SIG 全模块唯一 (stride=0x18, 2 槽)。船上条目可能是 0.5/未填类型,
        // 不能再用 lifetime 5~500 + type 1~200 卡死, 否则整页 AOB 失败。
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// DSS飞鹰专用: 每次用前从 [[DataManager]+structOffset] 现取表地址。
// 这张表进出任务/回船会重新分配, 扫描时缓存的 dataBase 会指向旧内存 → Hash 和字段全错。
// IDA 核对访问器 game.dll+50A750: r10=[[DataManager]+0xF12C10], 2 槽 {u64 hash,u32 id} @r10,
// 条目 @r10+0x20+id*0x18, 与 FeatureTable 的算法一致, 只是地址会变。
// 只给 DSS飞鹰 用, 不动其他三张表。
static void DSS飞鹰_刷新基址()
{
    FeatureTable& t = g_tblDSSEagle;
    if (!t.valid || !t.gameStructPtr) return;
    uintptr_t gs = 安全读指针(t.gameStructPtr);
    uintptr_t tbl = gs ? 安全读指针(gs + t.structOffset) : 0;
    if (tbl) t.dataBase = tbl + t.dataOffset;
}

static bool ScanDSSEagleTable(uintptr_t base, size_t size, ResolvedTable& out)
{
    // SIG_DSS_EAGLE_FUNC 是通用哈希查找序言 (test rcx / mov rax,[DataManager] / and r8d,1 ...),
    // 全模块 50+ 命中 —— 每张数据表一个几乎相同的访问器, 只有 mov r10,[rax+disp32] 的
    // disp32 不同, 且 disp32 每版都变、无法写死。老代码盲取第一个命中必然不是飞鹰表,
    // 于是 校验失败报 "DSS Eagle scan failed"。(CE 能搜到, 是人工在 50 条结果里挑对了那条。)
    //
    // 正解: 用唯一的尾部 resolver SIG_DSS_EAGLE_TABLE (全模块仅 1 命中) 当锚点向上回溯到
    // 函数头再解析; 兜底再遍历全部 FUNC 命中逐个校验。参见 [[sig_anchor_backtrack]]。

    // 主路径: 唯一尾部锚点 + 向上回溯函数头 (实测头在锚点上方约 0x4B 处)
    uintptr_t tail = PatternScan(base, size, SIG_DSS_EAGLE_TABLE);
    if (tail)
        for (int i = 8; i < 256; i++)
            if (尝试解析飞鹰头(tail - i, out)) return true;

    // 兜底: 遍历全部通用序言命中, 谁的数据像飞鹰表就用谁
    for (uintptr_t m : PatternScanAllMatches(base, size, SIG_DSS_EAGLE_FUNC, 64))
        if (尝试解析飞鹰头(m, out)) return true;

    return false;
}



// Init all feature tables (called once)
static void InitFeatureTables()
{
    if (g_tblBombardment.scanDone) return;
    g_tblBombardment.scanDone = true;
    g_tblEagle.scanDone = true;
    g_tblDSSBomb.scanDone = true;
    g_tblDSSEagle.scanDone = true;

    ModuleInfo mod = GetGameModule();
    if (!mod.base) { Log("[Feature] game module not found"); return; }

    auto fillTable = [](FeatureTable& ft, const ResolvedTable& rt) {
        ft.dataBase = rt.dataBase;
        ft.stride = rt.stride;
        ft.dataOffset = rt.dataOffset;
        ft.gameStructPtr = rt.gameStructPtr;
        ft.structOffset = rt.structOffset;
        ft.valid = true;
        };

    ResolvedTable rt = {};
    if (ScanBombardmentTable(mod.base, mod.size, rt)) {
        fillTable(g_tblBombardment, rt);
        Log("[Feature] Bombardment OK base=0x%llX stride=0x%X", g_tblBombardment.dataBase, g_tblBombardment.stride);
    }
    else Log("[Feature] Bombardment scan failed");

    rt = {};
    if (ScanEagleTable(mod.base, mod.size, rt)) {
        fillTable(g_tblEagle, rt);
        Log("[Feature] Eagle OK base=0x%llX stride=0x%X", g_tblEagle.dataBase, g_tblEagle.stride);
    }
    else Log("[Feature] Eagle scan failed");

    rt = {};
    if (ScanDSSBombTable(mod.base, mod.size, rt)) {
        fillTable(g_tblDSSBomb, rt);
        Log("[Feature] DSS Bomb OK base=0x%llX stride=0x%X", g_tblDSSBomb.dataBase, g_tblDSSBomb.stride);
    }
    else Log("[Feature] DSS Bomb scan failed");

    rt = {};
    if (ScanDSSEagleTable(mod.base, mod.size, rt)) {
        fillTable(g_tblDSSEagle, rt);
        Log("[Feature] DSS Eagle OK base=0x%llX stride=%d structOff=0x%X", g_tblDSSEagle.dataBase, g_tblDSSEagle.stride, g_tblDSSEagle.structOffset);
    }
    else Log("[Feature] DSS Eagle scan failed");
}

// Helper: find max ID by scanning hash table (entry format: [+0] uint64 hash, [+8] uint32 id)
// An entry is valid if (hash | id) != 0. Max ID = max(id) across all valid entries.
static int GetFeatureMaxEntries(FeatureTable& tbl)
{
    if (!tbl.valid || !tbl.dataOffset) return 0;
    if (tbl.maxEntries > 0) return tbl.maxEntries; // cached

    uintptr_t hb = tbl.HashBase();
    if (!hb) return 0;
    int slots = tbl.TotalSlots();
    int maxId = 0;
    __try {
        for (int i = 0; i < slots; i++) {
            uintptr_t ea = hb + (uintptr_t)i * 16;
            uint64_t key = *(uint64_t*)(ea);
            uint32_t id = *(uint32_t*)(ea + 8);
            if ((key | (uint64_t)id) == 0) continue; // empty slot
            if ((int)id > maxId) maxId = (int)id;
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
    tbl.maxEntries = maxId;
    Log("[Feature] MaxID=%d (slots=%d)", maxId, slots);
    return maxId;
}

// Helper: find hash for a given ID by linear search in hash table (isolated SEH)
static uint64_t SafeReadFeatureHash(const FeatureTable& tbl, int targetId)
{
    uintptr_t hb = tbl.HashBase();
    if (!hb) return 0;
    int slots = tbl.TotalSlots();
    uint64_t hash = 0;
    __try {
        for (int i = 0; i < slots; i++) {
            uintptr_t ea = hb + (uintptr_t)i * 16;
            uint64_t h = *(uint64_t*)(ea);
            if (h == 0) continue; // skip empty slot
            uint32_t id = *(uint32_t*)(ea + 8);
            if ((int)id == targetId) {
                hash = h;
                break;
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
    return hash;
}

// Helper: write hash for a given ID by linear search in hash table (isolated SEH)
static bool SafeWriteFeatureHash(const FeatureTable& tbl, int targetId, uint64_t hash)
{
    uintptr_t hb = tbl.HashBase();
    if (!hb) return false;
    int slots = tbl.TotalSlots();
    __try {
        for (int i = 0; i < slots; i++) {
            uintptr_t ea = hb + (uintptr_t)i * 16;
            uint64_t h = *(uint64_t*)(ea);
            if (h == 0) continue; // skip empty slot
            uint32_t id = *(uint32_t*)(ea + 8);
            if ((int)id == targetId) {
                return WriteGameMemory((void*)ea, &hash, sizeof(hash));
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
    return false;
}



struct BombHashName { uint64_t hash; const char* nameZh; const char* nameEn; };
static const BombHashName g_KnownBombNames[] = {
    { 3397257356679758881ULL,  u8"加特林弹幕",       "Gatling Barrage" },
    { 4400483397467331392ULL,  u8"照明弹",           "Illumination Flare" },
    { 14663462306863854060ULL, u8"徐进弹幕",         "Walking Barrage" },
    { 6193421986545774326ULL,  u8"静电场导体",       "Static Field Condutors" },
    { 428906543397164902ULL,   u8"毒气打击",         "Gas Strike" },
    { 12399142748360190921ULL, u8"磁轨炮",           "Railcannon" },
    { 15741945895218221769ULL, u8"烟雾打击",         "Smoke Strike" },
    { 8480614394778878677ULL,  u8"空爆打击",         "Airburst Strike" },
    { 11631307996670093680ULL, u8"凝固汽油弹幕",     "Napalm Barrage" },
    { 17020640004553544635ULL, u8"轨道激光",         "Orbital Laser" },
    { 14454233564159978284ULL, u8"精确打击",         "Presicion Strike" },
    { 17250673437555536342ULL, u8"380毫米高爆弹幕",  "380MM HE Barrage" },
    { 4606494443340836610ULL,  u8"核弹",             "Nuke" },
    { 3259427501513118129ULL,  u8"120毫米高爆弹幕",  "120MM HE Barrage" },
    { 15741945895218221759ULL, u8"轨道烟雾",         "Orbital Smoke" },
    { 10375802719390920449ULL, u8"未知轨道轰炸",     "Unknown Orbital Bombarding" },
    { 14177525508982049922ULL, u8"DSS轨道轰炸",      "DSS Orbital Bombarding" },
    { 4822214108367178297ULL,  u8"敌方轨道轰炸",     "Enemy Orbital Bombarding" },
    { 12523933911409224779ULL, u8"DSS轨道轰炸 MK2",  "DSS Orbital Bombarding MK2" },
    { 15543627206611261570ULL, u8"沙尘暴",           "Sand Storm" },
    { 3312206059057944298ULL,  u8"火焰龙卷风",       "Fire Tornado" },
    { 14005216303325302728ULL, u8"火焰龙卷风 MK2",   "Fire Tornado MK2" },
};
static const int g_KnownBombNameCount = sizeof(g_KnownBombNames) / sizeof(g_KnownBombNames[0]);

static const char* FindBombName(uint64_t hash) {
    for (int i = 0; i < g_KnownBombNameCount; i++)
        if (g_KnownBombNames[i].hash == hash) return T(g_KnownBombNames[i].nameZh, g_KnownBombNames[i].nameEn);
    return nullptr;
}

// Known DSS Eagle type names (from reference DLL table off_1801EE890)
struct EagleTypeName { int32_t id; const char* nameZh; const char* nameEn; };
static const EagleTypeName g_KnownEagleTypes[] = {
    { 3,   u8"500KG 炸弹",       "500KG BOMB" },
    { 17,  u8"空袭",             "AIRSTRIKE" },
    { 28,  u8"扫射",             "STRAFING RUNS" },
    { 33,  u8"DSS 扫射",         "DSS STRAFING RUNS" },
    { 36,  u8"烟雾空袭",         "AIRSTRIKE SMOKE" },
    { 61,  u8"集束炸弹",         "CLUSTERBOMBS" },
    { 122, u8"凝固汽油空袭",     "NAPALM AIRSTRIKE" },
    { 128, u8"110mm 火箭巢",     "110mm ROCKET PODS" },
    { 134, u8"空对空导弹",       "AIR-TO-AIR MISSILES" },
};
static const int g_KnownEagleTypeCount = sizeof(g_KnownEagleTypes) / sizeof(g_KnownEagleTypes[0]);

// SEH helpers for hash dropdown (cannot use __try in functions with C++ objects)
struct HashSlotInfo { uint64_t hash; uint32_t id; };
static int SafeCollectHashSlots(uintptr_t hb, int slots, HashSlotInfo* out, int maxOut)
{
    int count = 0;
    __try {
        for (int s = 0; s < slots && count < maxOut; s++) {
            uintptr_t ea = hb + (uintptr_t)s * 16;
            uint64_t h = *(uint64_t*)ea;
            if (h == 0) continue;
            out[count].hash = h;
            out[count].id = *(uint32_t*)(ea + 8);
            count++;
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
    return count;
}

/* ============================================================
 *  Generic Feature Table Editor (ImGui)
 *  Renders all fields from a FieldDesc array for one entry
 * ============================================================ */

static void RenderFeatureEditor(const char* titleZh, const char* titleEn,
    FeatureTable& tbl, const FieldDesc* fields, int fieldCount,
    const char* cfgFile, bool* autoApply, std::map<std::string, std::string>* iniCache, bool* cacheValid,
    bool simpleMode = false)
{
    InitFeatureTables();

    if (!tbl.valid) {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("AOB扫描失败", "AOB Scan Failed"));
        if (ImGui::Button(T("重试扫描", "Retry Scan"))) {
            tbl.scanDone = false;
            g_tblBombardment.scanDone = false; // force rescan all
            InitFeatureTables();
        }
        return;
    }

    int maxEntries = GetFeatureMaxEntries(tbl);
    // DSS飞鹰: 游戏查不到 hash 时回落到 [tbl+0x38] = ID1 默认条目 (调用方 +575E06 / +9A65D4),
    // 哈希槽里只登记了 ID0, 按槽算 MaxID=0 会把真正在用的 ID1 藏掉。
    if (&tbl == &g_tblDSSEagle && maxEntries < 1) maxEntries = 1;
    ImGui::TextColored(ImVec4(0, 1, 0, 1), T("最大ID: %d", "Max ID: %d"), maxEntries);

    // Index selector (only for tables with stride > 0 and multiple entries)
    if (tbl.stride > 0 && maxEntries > 0) {
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt(T("ID##feat", "ID##feat"), &tbl.selected, 1, 5);
        if (tbl.selected < 0) tbl.selected = 0;
        if (maxEntries > 0 && tbl.selected > maxEntries) tbl.selected = maxEntries;
    }

    // Hash display and input - 仿弹体ID的 编辑框/下拉框 双模式
    if (tbl.dataOffset > 0) {
        uint64_t curHash = SafeReadFeatureHash(tbl, tbl.selected);
        snprintf(tbl.hashBuf, sizeof(tbl.hashBuf), "%llu", (unsigned long long)curHash);
        static bool bombHashDropdown = false;

        ImGui::Columns(2, "##hash_cols", false); ImGui::SetColumnWidth(0, 140);
        ImGui::Text(T("当前 Hash:", "Hash:")); ImGui::NextColumn();

        float reserveWidth = 80.0f;
        float itemWidth = ImGui::GetContentRegionAvail().x - reserveWidth;
        if (itemWidth < 100.0f) itemWidth = 100.0f;

        if (bombHashDropdown) {
            // 下拉框模式: 取 资源ID/DSS轰炸.h 的名字表。
            // 轨道轰炸/飞鹰轰炸/DSS轰炸/DSS飞鹰 四个页面共用这一份。
            int currentIdx = -1;
            for (int j = 0; j < (int)DSS轰炸.size(); j++) {
                if (DSS轰炸[j].hash == curHash) { currentIdx = j; break; }
            }
            ImGui::SetNextItemWidth(itemWidth);
            if (ImGui::Combo(T("##BombHash", "##BombHash"), &currentIdx,
                HashComboGetter, (void*)&DSS轰炸, (int)DSS轰炸.size(), 20))
            {
                if (currentIdx >= 0 && currentIdx < (int)DSS轰炸.size()) {
                    uint64_t newHash = DSS轰炸[currentIdx].hash;
                    SafeWriteFeatureHash(tbl, tbl.selected, newHash);
                    Log("[Feature] Hash[%d] = %llu", tbl.selected, (unsigned long long)newHash);
                }
            }
        }
        else {
            // 编辑框模式
            ImGui::SetNextItemWidth(itemWidth);
            if (ImGui::InputText(T("##HashInput", "##HashInput"),
                tbl.hashBuf, sizeof(tbl.hashBuf),
                ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_EnterReturnsTrue))
            {
                uint64_t newHash = (uint64_t)strtoull(tbl.hashBuf, nullptr, 10);
                if (newHash != 0) {
                    SafeWriteFeatureHash(tbl, tbl.selected, newHash);
                    Log("[Feature] Hash[%d] = %llu", tbl.selected, (unsigned long long)newHash);
                }
            }
        }

        ImGui::SameLine();
        ImGui::Checkbox(T("下拉框##bh", "Dropdown##bh"), &bombHashDropdown);

        ImGui::Columns(1);
    }

    uintptr_t entry = tbl.Entry();
    if (!entry) {
        ImGui::TextColored(ImVec4(1, 1, 0, 1), T("无效条目", "Invalid entry"));
        return;
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    for (int i = 0; i < fieldCount; i++) {
        const FieldDesc& fd = fields[i];
        const char* label = g_bLangCN ? fd.nameZh : fd.nameEn;
        char uid[64]; snprintf(uid, sizeof(uid), "##feat_%d", i);

        ImGui::Columns(2, "##feat_cols", false); ImGui::SetColumnWidth(0, 200);
        ImGui::Text("%s:", label); ImGui::NextColumn(); ImGui::SetNextItemWidth(-1);

        uintptr_t addr = entry + fd.offset;
        switch (fd.type) {
        case FT_FLOAT: {
            float val = *(float*)addr;
            if (ImGui::InputFloat(uid, &val, 0.1f, 1.0f, "%.3f"))
                WriteGameMemory((void*)addr, &val, sizeof(val));
            break;
        }
        case FT_INT32: {
            // 特殊处理 DSS 飞鹰的鹰击类型字段 - 双模式编辑框/下拉框
            if (strcmp(fields[i].nameEn, "EagleType") == 0) {
                int32_t* pv = (int32_t*)addr;
                int32_t curVal = *pv;
                static bool eagleTypeDropdown = false;

                float reserveWidth = 80.0f;
                float itemWidth = ImGui::GetContentRegionAvail().x - reserveWidth;
                if (itemWidth < 100.0f) itemWidth = 100.0f;

                if (eagleTypeDropdown) {
                    // 下拉框模式，使用 DSS飞鹰 数据
                    int currentIdx = -1;
                    for (int j = 0; j < (int)DSS飞鹰.size(); j++) {
                        if ((int32_t)DSS飞鹰[j].hash == curVal) {
                            currentIdx = j;
                            break;
                        }
                    }
                    ImGui::SetNextItemWidth(itemWidth);
                    if (ImGui::Combo(uid, &currentIdx, HashComboGetter, (void*)&DSS飞鹰, (int)DSS飞鹰.size())) {
                        if (currentIdx >= 0 && currentIdx < (int)DSS飞鹰.size()) {
                            int32_t nv = (int32_t)DSS飞鹰[currentIdx].hash;
                            WriteGameMemory(pv, &nv, sizeof(nv));
                        }
                    }
                }
                else {
                    // 编辑框模式
                    ImGui::SetNextItemWidth(itemWidth);
                    int32_t val = curVal;
                    if (ImGui::InputInt(uid, &val))
                        WriteGameMemory((void*)addr, &val, sizeof(val));
                }
                ImGui::SameLine();
                ImGui::Checkbox(T("下拉框##et", "Dropdown##et"), &eagleTypeDropdown);
            }
            else {
                // 普通 int32 输入
                int32_t val = *(int32_t*)addr;
                if (ImGui::InputInt(uid, &val))
                    WriteGameMemory((void*)addr, &val, sizeof(val));
            }
            break;
        }
        case FT_UINT32: {
            uint32_t* pv = (uint32_t*)addr;
            char buf[16]; snprintf(buf, sizeof(buf), "%u", *pv);
            if (ImGui::InputText(uid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal)) {
                uint32_t nv = (uint32_t)strtoul(buf, nullptr, 10);
                WriteGameMemory(pv, &nv, sizeof(nv));
            }
            break;
        }
        case FT_BOOL: {
            uint8_t* pv = (uint8_t*)addr;
            bool val = (*pv != 0);
            if (ImGui::Checkbox(uid, &val)) {
                uint8_t nv = val ? 1 : 0;
                WriteGameMemory(pv, &nv, sizeof(nv));
            }
            break;
        }
        case FT_UINT64: {
            // 特殊处理 DSS 轰炸的生成实体(hash)字段 - 双模式编辑框/下拉框
            if (strcmp(fields[i].nameEn, "SpawnEntity(hash)") == 0) {
                uint64_t* pv = (uint64_t*)addr;
                uint64_t curVal = *pv;
                static bool spawnEntityDropdown = false;

                float reserveWidth = 80.0f;
                float itemWidth = ImGui::GetContentRegionAvail().x - reserveWidth;
                if (itemWidth < 100.0f) itemWidth = 100.0f;

                if (spawnEntityDropdown) {
                    // 下拉框模式，使用 DSS轰炸 数据
                    int currentIdx = -1;
                    for (int j = 0; j < (int)DSS轰炸.size(); j++) {
                        if (DSS轰炸[j].hash == curVal) {
                            currentIdx = j;
                            break;
                        }
                    }
                    ImGui::SetNextItemWidth(itemWidth);
                    if (ImGui::Combo(uid, &currentIdx, HashComboGetter, (void*)&DSS轰炸, (int)DSS轰炸.size())) {
                        if (currentIdx >= 0 && currentIdx < (int)DSS轰炸.size()) {
                            uint64_t nv = DSS轰炸[currentIdx].hash;
                            WriteGameMemory(pv, &nv, sizeof(nv));
                        }
                    }
                }
                else {
                    // 编辑框模式
                    char buf[32]; snprintf(buf, sizeof(buf), "%llu", (unsigned long long)curVal);
                    ImGui::SetNextItemWidth(itemWidth);
                    if (ImGui::InputText(uid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal)) {
                        uint64_t nv = strtoull(buf, nullptr, 10);
                        WriteGameMemory(pv, &nv, sizeof(nv));
                    }
                }
                ImGui::SameLine();
                ImGui::Checkbox(T("下拉框##se", "Dropdown##se"), &spawnEntityDropdown);
            }
            else {
                // 普通 uint64 编辑框
                uint64_t* pv = (uint64_t*)addr;
                char buf[32]; snprintf(buf, sizeof(buf), "%llu", (unsigned long long) * pv);
                if (ImGui::InputText(uid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal)) {
                    uint64_t nv = strtoull(buf, nullptr, 10);
                    WriteGameMemory(pv, &nv, sizeof(nv));
                }
            }
            break;
        }
        case FT_BALLISTIC: {
            // 弹体ID下拉框 (uint32_t 类型，使用弹道ID.h 数据)
            uint32_t* pv = (uint32_t*)addr;
            uint32_t curVal = *pv;
            bool useCombo = g_bombBallisticDropdown[i];

            // 确定下拉框索引 (-1 表示未找到匹配)
            int currentIdx = -1;
            if (useCombo) {
                for (int j = 0; j < (int)弹道ID.size(); j++) {
                    if ((uint32_t)弹道ID[j].hash == curVal) {
                        currentIdx = j;
                        break;
                    }
                }
            }

            float reserveWidth = 80.0f;
            float itemWidth = ImGui::GetContentRegionAvail().x - reserveWidth;
            if (itemWidth < 100.0f) itemWidth = 100.0f;

            if (useCombo) {
                ImGui::SetNextItemWidth(itemWidth);
                if (ImGui::Combo(uid, &currentIdx, HashComboGetter, (void*)&弹道ID, (int)弹道ID.size())) {
                    if (currentIdx >= 0 && currentIdx < (int)弹道ID.size()) {
                        uint32_t nv = (uint32_t)弹道ID[currentIdx].hash;
                        WriteGameMemory(pv, &nv, sizeof(nv));
                    }
                }
            }
            else {
                char buf[16]; snprintf(buf, sizeof(buf), "%u", curVal);
                ImGui::SetNextItemWidth(itemWidth);
                if (ImGui::InputText(uid, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal)) {
                    uint32_t nv = (uint32_t)strtoul(buf, nullptr, 10);
                    WriteGameMemory(pv, &nv, sizeof(nv));
                }
            }

            // 下拉框复选框
            ImGui::SameLine();
            char cbLabel[64];
            snprintf(cbLabel, sizeof(cbLabel), T("下拉框##bd%d", "Dropdown##bd%d"), i);
            ImGui::Checkbox(cbLabel, &g_bombBallisticDropdown[i]);
            break;
        }
        }
        ImGui::Columns(1);
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // 配置工具栏由各 Tab 在主菜单里单独调用 (4个feature各自独立, 互不干扰)
}
/* ============================================================
 *  Enemy Swapper Renderer (ImGui)
 * ============================================================ */

static const char* FindEnemySwapName(uint64_t hash)
{
    if (hash == 0) return nullptr;
    for (size_t i = 0; i < 敌人交换.size(); i++) {
        if (敌人交换[i].hash == hash) {
            if (g_bLangCN && !敌人交换[i].nameZh.empty())
                return 敌人交换[i].nameZh.c_str();
            return 敌人交换[i].name.c_str();
        }
    }
    return nullptr;
}

static void RenderEnemySwapper()
{
    if (ImGui::Checkbox(T("启用敌人替换", "Enable Enemy Swap"), &Menu::敌人替换))
        敌人替换(Menu::敌人替换);

    ImGui::TextDisabled("%s", T(
        "1:) 只能选择敌人类型的实体进行替换(只限房主使用)",
        "1:) Only enemy-type entities can be swapped (host only)"));

    if (!Menu::敌人替换) {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s",
            T("未启用 (勾选后才会在生成时替换 ID)", "Disabled (enable to remap IDs on spawn)"));
        Render敌人配置工具栏();
        return;
    }

    // ── 一键替换全部: 选中目标即把所有怪物都替换成它(无需按钮) ──
    // (搜索框输不了中文时的主力入口)
    static int s_一键目标idx = 0;
    ImGui::Text("%s", T("全部替换为:", "Replace all with:"));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-90.0f);
    if (ImGui::Combo("##enemyAllTarget", &s_一键目标idx, HashComboGetter, (void*)&敌人交换,
                     (int)敌人交换.size(), 20))
    {
        if (s_一键目标idx > 0 && s_一键目标idx < (int)敌人交换.size())
            全部替换为(敌人交换, 敌人交换[s_一键目标idx].hash);   // 选中即替换
        else
            清空敌人替换();                                       // 选回[无] = 清空
    }
    ImGui::SameLine();
    if (ImGui::Button(T("清空全部", "Clear All"), ImVec2(80, 0)))
    {
        清空敌人替换();
        s_一键目标idx = 0;
    }

    ImGui::Separator();

    // ── 列表式: 每行一个怪物, 右侧下拉直接选替换目标, 选中即生效 ──
    // 搜索框过滤(按名字), 避免 100+ 行铺满整个面板。
    static char s_过滤[128] = { 0 };
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##enemyFilter", T("搜索怪物名(可留空)...", "Search enemy name (optional)..."), s_过滤, sizeof(s_过滤));

    // 大小写不敏感子串匹配(中英名都查)
    auto 匹配 = [](const HashEntry& e, const char* 关键字) -> bool {
        if (!关键字 || !关键字[0]) return true;
        auto 含 = [](const std::string& s, const char* k) -> bool {
            if (s.empty()) return false;
            std::string a = s, b = k;
            for (auto& c : a) c = (char)tolower((unsigned char)c);
            for (auto& c : b) c = (char)tolower((unsigned char)c);
            return a.find(b) != std::string::npos;
        };
        return 含(e.name, 关键字) || 含(e.nameZh, 关键字);
    };

    ImGui::Separator();

    // 列表区: 固定高度可滚动, 两列(怪物名 | 替换目标下拉)
    if (ImGui::BeginChild("##enemySwapList", ImVec2(0, 360.0f), true))
    {
        for (int i = 1; i < (int)敌人交换.size(); i++)   // 跳过第0项 [None]
        {
            const HashEntry& 怪物 = 敌人交换[i];
            if (!匹配(怪物, s_过滤)) continue;

            ImGui::PushID(i);

            // 左: 怪物名(占约 55% 宽)
            const char* 显示名 = g_bLangCN && 怪物.HasNameZh() ? 怪物.NameZh() : 怪物.Name();
            float avail = ImGui::GetContentRegionAvail().x;
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(显示名);

            // 右: 替换目标下拉(纯 Combo, 不要切换框)。当前值取自替换表(无映射=第0项[无])
            ImGui::SameLine(avail * 0.55f);
            uint64_t 当前目标 = 查找敌人替换ID(怪物.hash);   // 0 表示未替换
            int 目标idx = 0;
            for (int j = 0; j < (int)敌人交换.size(); j++)
                if (敌人交换[j].hash == 当前目标) { 目标idx = j; break; }

            ImGui::SetNextItemWidth(avail * 0.45f - 46.0f);   // 留出末尾清空按钮的宽度
            if (ImGui::Combo("##target", &目标idx, HashComboGetter, (void*)&敌人交换,
                             (int)敌人交换.size(), 20))
            {
                uint64_t 新目标 = (目标idx >= 0 && 目标idx < (int)敌人交换.size())
                                    ? 敌人交换[目标idx].hash : 0;
                if (新目标 == 0 || 新目标 == 怪物.hash)
                    删除敌人替换按原ID(怪物.hash);       // 选"无"或选自己 = 取消替换
                else
                    添加敌人替换(怪物.hash, 新目标);     // 覆盖式写入
            }

            // 行末: 清空本行映射(仅在已有映射时可点)
            ImGui::SameLine();
            if (当前目标 == 0) ImGui::BeginDisabled();
            if (ImGui::SmallButton(T("清空", "Clr")))
                删除敌人替换按原ID(怪物.hash);
            if (当前目标 == 0) ImGui::EndDisabled();

            ImGui::PopID();
        }
    }
    ImGui::EndChild();

    Render敌人配置工具栏();
}

/* ============================================================
 *  Mission Editor Renderer (ImGui)
 * ============================================================ */

static void InitMissionEditor()
{
    if (g_missionInitDone) return;
    g_missionInitDone = true;

    HMODULE hGame = GetModuleHandleA("game.dll");
    if (!hGame) {
        Log("[Mission] game.dll not found");
        return;
    }
    uintptr_t gameBase = (uintptr_t)hGame;

    auto missionValidAt = [](uintptr_t base) -> bool {
        uint32_t name = 0, faction = 0;
        if (!安全读内存(&name, base + MISSION_NAME_OFF, 4)) return false;
        if (name != MISSION_VALIDATION) return false;
        if (!安全读内存(&faction, base + 0x08, 4)) return false;
        return faction == 2 || faction == 3 || faction == 4;
    };

    uintptr_t arrayBase = gameBase + MISSION_OFFSET;
    if (!missionValidAt(arrayBase))
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            for (int i = 0; i < 8; i++)
            {
                uintptr_t hit = PatternScan(mod.base, mod.size, "AA D7 54 A9", i);
                if (!hit || hit < MISSION_NAME_OFF) break;
                uintptr_t cand = hit - MISSION_NAME_OFF;
                if (missionValidAt(cand))
                {
                    arrayBase = cand;
                    MISSION_OFFSET = cand - gameBase;
                    Log("[Mission] Scanned array RVA 0x%llX", (unsigned long long)MISSION_OFFSET);
                    break;
                }
            }
        }
    }

    if (!missionValidAt(arrayBase)) {
        Log("[Mission] Validation failed at 0x%llX", (unsigned long long)arrayBase);
        g_pMissions = nullptr;
        return;
    }

    g_pMissions = reinterpret_cast<Mission*>(arrayBase);
    Log("[Mission] Array at 0x%llX (offset=0x%llX)",
        (unsigned long long)arrayBase,
        (unsigned long long)MISSION_OFFSET);

    // Backup all missions
    memcpy(g_missionBackup, g_pMissions, sizeof(g_missionBackup));
    g_missionValid = true;
    Log("[Mission] Init OK, %d missions backed up", MISSION_COUNT);
}

static void RenderMissionEditor(bool simpleMode = false)
{
    InitMissionEditor();

    if (!g_missionValid) {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("任务表未找到或校验失败", "Mission table not found or validation failed"));
        if (ImGui::Button(T("重试##mission", "Retry##mission"))) {
            g_missionInitDone = false;
            InitMissionEditor();
        }
        return;
    }

    // 致谢
    {
        const char* thanks = T("感谢群友 S. 提供本页的功能开发与测试, 致谢!", "Thanks to group member S. for feature development & testing!");
        float winW = ImGui::GetContentRegionAvail().x;
        float textW = ImGui::CalcTextSize(thanks).x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (winW - textW) * 0.5f);
        ImGui::TextColored(ImVec4(1, 1, 0, 1), "%s", thanks);
    }

    if (!simpleMode) {
        ImGui::TextColored(ImVec4(0, 1, 0, 1), T("任务数组: 0x%llX  共 %d 条",
            "Mission Array: 0x%llX  Total: %d"), (unsigned long long)(uintptr_t)g_pMissions, MISSION_COUNT);
    }
    else {
        ImGui::TextColored(ImVec4(0, 1, 0, 1), T("最大ID: %d", "Max ID: %d"), MISSION_COUNT);
    }

    // Mission ID selector (纯下拉框模式)
    if (simpleMode) {
        ImGui::SetNextItemWidth(300);
        int currentIdx = -1;
        for (int j = 0; j < (int)任务ID.size(); j++) {
            if ((int)任务ID[j].hash == g_missionSelected) {
                currentIdx = j;
                break;
            }
        }
        const char* displayText = "";
        if (currentIdx >= 0) {
            displayText = 任务ID[currentIdx].nameZh.empty() ? 任务ID[currentIdx].name.c_str() : 任务ID[currentIdx].nameZh.c_str();
        }
        if (ImGui::BeginCombo(T("任务编号##msn", "Mission ID##msn"), displayText))
        {
            for (int i = 0; i < (int)任务ID.size(); i++) {
                bool isSelected = ((int)任务ID[i].hash == g_missionSelected);
                const char* label = 任务ID[i].nameZh.empty() ? 任务ID[i].name.c_str() : 任务ID[i].nameZh.c_str();
                if (ImGui::Selectable(label, isSelected)) {
                    g_missionSelected = (int)任务ID[i].hash;
                }
                if (isSelected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    }
    else {
        // 非简化模式
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt(T("任务编号##mid", "Mission ID##mid"), &g_missionSelected, 1, 10);
    }

    if (g_missionSelected < 0) g_missionSelected = 0;
    if (g_missionSelected >= (int)MISSION_COUNT) g_missionSelected = MISSION_COUNT - 1;

    Mission& m = g_pMissions[g_missionSelected];

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // Mission overview
    ImGui::Text(T("阵营: %u (%s)", "Faction: %u (%s)"), m.Faction, FactionName(m.Faction));
    ImGui::Text(T("难度范围: %u ~ %u", "Difficulty: %u ~ %u"), m.MinLvl, m.MaxLvl);
    ImGui::Text(T("任务类型: %u (%s)", "Quest Type: %u (%s)"), m.questType[0], QuestTypeName(m.questType[0]));
    ImGui::Text(T("行动中生成: %s", "Generate In Op: %s"), m.generateInOperation ? "Yes" : "No");
    ImGui::Text(T("名称ID: 0x%08X", "Name ID: 0x%08X"), m.MissionName);
    ImGui::Text(T("简述ID: 0x%08X", "Short Desc ID: 0x%08X"), m.MissionShortDesc);
    ImGui::Text(T("描述ID: 0x%08X", "Desc ID: 0x%08X"), m.MissionDesc);

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // Editable fields
    if (ImGui::CollapsingHeader(T("编辑任务字段", "Edit Mission Fields"), ImGuiTreeNodeFlags_DefaultOpen)) {
        // 阵营: 下拉框 (CT: FactionComboBox)
        {
            int fi = -1;
            for (int i = 0; i < (int)_countof(g_MsnFactionVals); i++)
                if (g_MsnFactionVals[i] == m.Faction) { fi = i; break; }
            ImGui::SetNextItemWidth(200);
            if (ImGui::Combo(T("阵营##fac", "Faction##fac"), &fi,
                g_bLangCN ? g_MsnFactionItemsZh : g_MsnFactionItems, (int)_countof(g_MsnFactionVals)))
            {
                if (fi >= 0) m.Faction = g_MsnFactionVals[fi];
            }
        }

        int minLvl = (int)m.MinLvl;
        if (ImGui::InputInt(T("最低难度##minlvl", "Min Lvl##minlvl"), &minLvl, 1, 1))
            m.MinLvl = (uint32_t)minLvl;

        int maxLvl = (int)m.MaxLvl;
        if (ImGui::InputInt(T("最高难度##maxlvl", "Max Lvl##maxlvl"), &maxLvl, 1, 1))
            m.MaxLvl = (uint32_t)maxLvl;

        // 任务类型: 下拉框 (CT: TypeComboBox, 只写 questType[0])
        {
            int qi = -1;
            for (int i = 0; i < (int)_countof(g_MsnQuestVals); i++)
                if (g_MsnQuestVals[i] == m.questType[0]) { qi = i; break; }
            ImGui::SetNextItemWidth(260);
            if (ImGui::Combo(T("任务类型##qt", "Quest Type##qt"), &qi,
                g_bLangCN ? g_MsnQuestItemsZh : g_MsnQuestItems, (int)_countof(g_MsnQuestVals)))
            {
                if (qi >= 0) m.questType[0] = g_MsnQuestVals[qi];
            }
        }

        bool genOp = m.generateInOperation != 0;
        if (ImGui::Checkbox(T("行动中生成##genop", "Generate In Operation##genop"), &genOp))
            m.generateInOperation = genOp ? 1 : 0;

        char hexBuf[16];
        snprintf(hexBuf, sizeof(hexBuf), "%08X", m.MissionName);
        if (ImGui::InputText(T("名称ID(hex)##mname", "Name ID(hex)##mname"), hexBuf, sizeof(hexBuf),
            ImGuiInputTextFlags_CharsHexadecimal))
            m.MissionName = (uint32_t)strtoul(hexBuf, nullptr, 16);

        snprintf(hexBuf, sizeof(hexBuf), "%08X", m.MissionShortDesc);
        if (ImGui::InputText(T("简述ID(hex)##msdesc", "Short Desc(hex)##msdesc"), hexBuf, sizeof(hexBuf),
            ImGuiInputTextFlags_CharsHexadecimal))
            m.MissionShortDesc = (uint32_t)strtoul(hexBuf, nullptr, 16);

        snprintf(hexBuf, sizeof(hexBuf), "%08X", m.MissionDesc);
        if (ImGui::InputText(T("描述ID(hex)##mdesc", "Desc ID(hex)##mdesc"), hexBuf, sizeof(hexBuf),
            ImGuiInputTextFlags_CharsHexadecimal))
            m.MissionDesc = (uint32_t)strtoul(hexBuf, nullptr, 16);
    }

    // 未知字段 (CT v1.0.4.0 暴露的 Unk0~Unk8; Unk7 CT 标注"很危险"故只读)
    if (ImGui::CollapsingHeader(T("未知字段 (Unk)", "Unknown Fields (Unk)"))) {
        char b[32];

        snprintf(b, sizeof(b), "%08X", m.Unk0);
        if (ImGui::InputText("Unk0 (hex)##munk0", b, sizeof(b), ImGuiInputTextFlags_CharsHexadecimal))
            m.Unk0 = (uint32_t)strtoul(b, nullptr, 16);

        int u1 = (int)m.Unk1;
        if (ImGui::InputInt("Unk1##munk1", &u1, 1, 1)) m.Unk1 = (uint32_t)u1;

        snprintf(b, sizeof(b), "%016llX", (unsigned long long)m.Unk2);
        if (ImGui::InputText("Unk2 (hex)##munk2", b, sizeof(b), ImGuiInputTextFlags_CharsHexadecimal))
            m.Unk2 = (uint64_t)_strtoui64(b, nullptr, 16);

        snprintf(b, sizeof(b), "%08X", m.Unk3);
        if (ImGui::InputText("Unk3 (hex)##munk3", b, sizeof(b), ImGuiInputTextFlags_CharsHexadecimal))
            m.Unk3 = (uint32_t)strtoul(b, nullptr, 16);

        // CT 只给 Unk4 前两字节各一个输入框
        for (int i = 0; i < 2; i++) {
            int v = (int)m.Unk4[i];
            char lbl[24]; snprintf(lbl, sizeof(lbl), "Unk4[%d]##munk4_%d", i, i);
            ImGui::SetNextItemWidth(100);
            if (ImGui::InputInt(lbl, &v, 1, 1)) m.Unk4[i] = (uint8_t)v;
            if (i == 0) ImGui::SameLine();
        }

        snprintf(b, sizeof(b), "%016llX", (unsigned long long)m.Unk5);
        if (ImGui::InputText("Unk5 (hex)##munk5", b, sizeof(b), ImGuiInputTextFlags_CharsHexadecimal))
            m.Unk5 = (uint64_t)_strtoui64(b, nullptr, 16);

        snprintf(b, sizeof(b), "%016llX", (unsigned long long)m.Unk6);
        if (ImGui::InputText("Unk6 (hex)##munk6", b, sizeof(b), ImGuiInputTextFlags_CharsHexadecimal))
            m.Unk6 = (uint64_t)_strtoui64(b, nullptr, 16);

        ImGui::TextDisabled("Unk7 = 0x%016llX  %s", (unsigned long long)m.Unk7,
            T("(指针, 改动会崩游戏, 故只读)", "(pointer, editing crashes the game - read only)"));

        int u8 = (int)m.Unk8;
        if (ImGui::InputInt("Unk8##munk8", &u8, 1, 1)) m.Unk8 = (uint32_t)u8;

        snprintf(b, sizeof(b), "%016llX", (unsigned long long)m.Unk9);
        if (ImGui::InputText("Unk9 (hex)##munk9", b, sizeof(b), ImGuiInputTextFlags_CharsHexadecimal))
            m.Unk9 = (uint64_t)_strtoui64(b, nullptr, 16);
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // Objectives editor
    if (ImGui::CollapsingHeader(T("目标编辑", "Objectives Editor"))) {
        if (g_objSelected < 0) g_objSelected = 0;
        if (g_objSelected >= (int)OBJECTIVE_COUNT) g_objSelected = OBJECTIVE_COUNT - 1;

        // 目标槽位下拉框 (CT: ObjectiveComboBox, 空槽显示 Empty)
        {
            char cur[64];
            {
                const auto& co = m.Objectives[g_objSelected];
                if (co.ID1 == 0 && co.ID2 == 0)
                    snprintf(cur, sizeof(cur), "%d: %s", g_objSelected, T("空", "Empty"));
                else
                    snprintf(cur, sizeof(cur), "%d: 0x%08X 0x%08X", g_objSelected, co.ID1, co.ID2);
            }
            ImGui::SetNextItemWidth(300);
            if (ImGui::BeginCombo(T("目标槽位##oidx", "Objective Slot##oidx"), cur)) {
                for (uint32_t i = 0; i < OBJECTIVE_COUNT; i++) {
                    const auto& oi = m.Objectives[i];
                    char lbl[64];
                    if (oi.ID1 == 0 && oi.ID2 == 0)
                        snprintf(lbl, sizeof(lbl), "%u: %s", i, T("空", "Empty"));
                    else
                        snprintf(lbl, sizeof(lbl), "%u: 0x%08X 0x%08X", i, oi.ID1, oi.ID2);
                    bool sel = ((int)i == g_objSelected);
                    if (ImGui::Selectable(lbl, sel)) g_objSelected = (int)i;
                    if (sel) ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
        }

        MissionObjective& o = m.Objectives[g_objSelected];
        ImGui::Text(T("ID1=0x%08X  ID2=0x%08X  类型=%u(%s)  生成=%u~%u",
            "ID1=0x%08X  ID2=0x%08X  Type=%u(%s)  Gen=%u~%u"),
            o.ID1, o.ID2, o.objectiveType, ObjectiveTypeName(o.objectiveType),
            o.MinGenerate, o.MaxGenerate);

        ImGui::AlignTextToFramePadding();
        ImGui::Text(T("ID1(hex):", "ID1(hex):"));
        ImGui::SameLine();
        float avail = ImGui::GetContentRegionAvail().x - 110.0f;
        if (avail < 100.0f) avail = 100.0f;
        if (g_objId1Dropdown)
        {
            // 下拉框模式 - 从微调任务任务ID中选取
            uint64_t curHash = (uint64_t)o.ID1;
            int ci = -1;
            for (int i = 0; i < (int)微调任务任务ID.size(); i++)
                if (微调任务任务ID[i].hash == curHash) { ci = i; break; }
            ImGui::SetNextItemWidth(avail);
            if (ImGui::Combo("##oid1_combo", &ci, HashComboGetter, (void*)&微调任务任务ID, (int)微调任务任务ID.size()))
            {
                if (ci >= 0 && ci < (int)微调任务任务ID.size())
                    o.ID1 = (uint32_t)微调任务任务ID[ci].hash;
            }
        }
        else
        {
            // 编辑框模式
            char h1[16]; snprintf(h1, sizeof(h1), "%08X", o.ID1);
            ImGui::SetNextItemWidth(avail);
            if (ImGui::InputText("##oid1_edit", h1, sizeof(h1), ImGuiInputTextFlags_CharsHexadecimal))
                o.ID1 = (uint32_t)strtoul(h1, nullptr, 16);
        }
        ImGui::SameLine();
        ImGui::Checkbox(T("下拉框##oid1_dd", "Dropdown##oid1_dd"), &g_objId1Dropdown);

        // ID2 用 hex: CT 按原始 dword 处理, 常见值 0x3F800000 (float 1.0)
        char h2[16];
        snprintf(h2, sizeof(h2), "%08X", o.ID2);
        if (ImGui::InputText("ID2 (hex)##oid2", h2, sizeof(h2), ImGuiInputTextFlags_CharsHexadecimal))
            o.ID2 = (uint32_t)strtoul(h2, nullptr, 16);

        // 目标类型: 下拉框 (CT: ObjectiveTypeComboBox)
        {
            int ti = -1;
            for (int i = 0; i < (int)_countof(g_MsnObjVals); i++)
                if (g_MsnObjVals[i] == o.objectiveType) { ti = i; break; }
            ImGui::SetNextItemWidth(300);
            if (ImGui::Combo(T("类型##otype", "Type##otype"), &ti,
                g_bLangCN ? g_MsnObjItemsZh : g_MsnObjItems, (int)_countof(g_MsnObjVals)))
            {
                if (ti >= 0) o.objectiveType = g_MsnObjVals[ti];
            }
        }

        int ming = (int)o.MinGenerate;
        if (ImGui::InputInt(T("最小生成##ming", "Min Gen##ming"), &ming, 1, 1))
            o.MinGenerate = (uint32_t)ming;

        int maxg = (int)o.MaxGenerate;
        if (ImGui::InputInt(T("最大生成##maxg", "Max Gen##maxg"), &maxg, 1, 1))
            o.MaxGenerate = (uint32_t)maxg;

        // CT: emptyObjective / emptyObjectivesFromI
        if (ImGui::Button(T("清空本槽位##oclr", "Clear Slot##oclr"))) {
            o.ID1 = 0; o.ID2 = 0; o.objectiveType = 0;
            o.MinGenerate = 0; o.MaxGenerate = 0;
        }
        ImGui::SameLine();
        if (ImGui::Button(T("清空本槽位及之后##oclrall", "Clear From Here##oclrall"))) {
            for (uint32_t i = (uint32_t)g_objSelected; i < OBJECTIVE_COUNT; i++) {
                auto& oi = m.Objectives[i];
                oi.ID1 = 0; oi.ID2 = 0; oi.objectiveType = 0;
                oi.MinGenerate = 0; oi.MaxGenerate = 0;
            }
        }

        ImGui::Spacing();
        // Show all objectives in scrollable list
        if (ImGui::TreeNode(T("所有目标列表", "All Objectives"))) {
            ImGui::BeginChild("##obj_list", ImVec2(0, 200), true);
            for (uint32_t i = 0; i < OBJECTIVE_COUNT; i++) {
                const auto& obj = m.Objectives[i];
                if (obj.ID1 == 0 && obj.ID2 == 0) {
                    ImGui::TextDisabled("[%02d] 空", i);
                }
                else {
                    ImGui::Text("[%02d] ID1=0x%08X ID2=0x%08X %s %u~%u",
                        i, obj.ID1, obj.ID2, ObjectiveTypeName(obj.objectiveType),
                        obj.MinGenerate, obj.MaxGenerate);
                }
            }
            ImGui::EndChild();
            ImGui::TreePop();
        }
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // Backup / Restore
    if (ImGui::Button(T("备份当前任务##mbak", "Backup##mbak"))) {
        memcpy(&g_missionBackup[g_missionSelected], &g_pMissions[g_missionSelected], sizeof(Mission));
        Log("[Mission] Backed up mission %d", g_missionSelected);
    }
    ImGui::SameLine();
    if (ImGui::Button(T("还原当前任务##mres", "Restore##mres"))) {
        memcpy(&g_pMissions[g_missionSelected], &g_missionBackup[g_missionSelected], sizeof(Mission));
        Log("[Mission] Restored mission %d", g_missionSelected);
    }
    ImGui::SameLine();
    if (ImGui::Button(T("还原全部任务##mresall", "Restore All##mresall"))) {
        memcpy(g_pMissions, g_missionBackup, sizeof(g_missionBackup));
        Log("[Mission] All missions restored");
    }

    ImGui::Spacing();

    // Mission list
    /*if (ImGui::CollapsingHeader(T("任务列表", "Mission List"))) {
        ImGui::BeginChild("##mission_list", ImVec2(0, 250), true);
        for (uint32_t i = 0; i < MISSION_COUNT; i++) {
            const Mission& mi = g_pMissions[i];
            if (mi.MissionName == 0 && mi.Faction == 0) continue;
            char lbl[128];
            snprintf(lbl, sizeof(lbl), "[%03d] %s Lv%u~%u T%u Name=0x%08X",
                i, FactionName(mi.Faction), mi.MinLvl, mi.MaxLvl,
                mi.questType[0], mi.MissionName);
            bool sel = ((int)i == g_missionSelected);
            if (ImGui::Selectable(lbl, sel))
                g_missionSelected = (int)i;
        }
        ImGui::EndChild();
    }*/
}

static int g_currentTab = 0;
static int g_mountTab = 0;

// 子弹编辑系列配置工具栏 (定义在 保存配置.h)
static void Render伤害配置工具栏();
static void Render状态配置工具栏();
static void Render弹道配置工具栏();
static void Render爆炸配置工具栏();
static void Render弧光配置工具栏();
static void Render激光配置工具栏();

static void RenderLaserEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("请选择要修改的激光ID获取数据", "Select a laser ID to modify and view data"));
        return;
    }

    float labelW = 130.0f;
    ImGui::Text(T("激光ID:", "Laser ID:"));
    ImGui::SameLine(labelW);

    uint64_t curHash = (uint64_t)g_laserEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_laserIdDropdown)
    {
        int ci = -1;
        for (int i = 0; i < (int)激光ID.size(); i++)
            if (激光ID[i].hash == curHash) { ci = i; break; }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##LaserIDCombo", &ci, HashComboGetter, (void*)&激光ID, (int)激光ID.size()))
        {
            if (ci >= 0 && ci < (int)激光ID.size()) { g_laserEditId = (int)激光ID[ci].hash; g_laserEditHash = 激光ID[ci].hash; }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tmp = g_laserEditId;
        if (ImGui::InputInt("##LaserIDInput", &tmp, 1, 10))
        {
            if (tmp < 0) tmp = 0; g_laserEditId = tmp; g_laserEditHash = (uint64_t)tmp;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##LID", "Dropdown##LID"), &g_laserIdDropdown);

    uintptr_t tableEntry = mod.base + 偏移_激光修改地址 + (uintptr_t)g_laserEditId * 8;
    uintptr_t entryAddr = 0;
    __try { entryAddr = *(uintptr_t*)tableEntry; }
    __except (EXCEPTION_EXECUTE_HANDLER) { entryAddr = 0; }

    if (!entryAddr)
    {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取指针失败", "Failed to read pointer"));
        Render激光配置工具栏();
        return;
    }
    ImGui::Separator();

    __try
    {
        // 对方 BeamInfo 结构 (72 字节, 表项 *entry):
        // +00 u32 ID / +04 float 半径 / +08 float 长度 / +0C u32 伤害ID
        // +24 float 肩宽焦距 / +28 float 贴图大小 / +2C u32 撞击类型
        // +30 u64 光束效果类型 / +38 u64 光束消散类型 / +40 u64 光束单位哈希
        {
            uint32_t id = *(uint32_t*)entryAddr;
            ImGui::Text("%s %u", T("激光ID:", "Laser ID:"), id);
        }

        { float* p = (float*)(entryAddr + 0x4); float v = *p; ImGui::Text("%s", T("半径:", "Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##LaserRadius", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        { float* p = (float*)(entryAddr + 0x8); float v = *p; ImGui::Text("%s", T("长度:", "Length:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##LaserLength", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xC); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("伤害ID:", "Damage ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##LaserUseDmg", &dv, 伤害ID, &g_laserUseDmgIdDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        { float* p = (float*)(entryAddr + 0x24); float v = *p; ImGui::Text("%s", T("肩宽焦距:", "Shoulder Focal:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##LaserShoulder", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        { float* p = (float*)(entryAddr + 0x28); float v = *p; ImGui::Text("%s", T("贴图大小:", "Decal Size:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##LaserDecal", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x2C); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("撞击类型:", "Impact Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##LaserSurfImp", &dv, 表面碰撞类型ID, &g_laserSurfaceImpactTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        {
            uint64_t* p = (uint64_t*)(entryAddr + 0x30); uint64_t v = *p;
            static const uint64_t s1 = 1, s10 = 10;
            ImGui::Text("%s", T("光束效果类型:", "Beam Effect Type:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputScalar("##LaserBeamFx", ImGuiDataType_U64, &v, &s1, &s10)) WriteGameMemory(p, &v, sizeof(v));
        }

        {
            uint64_t* p = (uint64_t*)(entryAddr + 0x38); uint64_t v = *p;
            static const uint64_t s1 = 1, s10 = 10;
            ImGui::Text("%s", T("光束消散类型:", "Beam Fade Type:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputScalar("##LaserBeamFade", ImGuiDataType_U64, &v, &s1, &s10)) WriteGameMemory(p, &v, sizeof(v));
        }

        {
            uint64_t* p = (uint64_t*)(entryAddr + 0x40); uint64_t v = *p;
            static const uint64_t s1 = 1, s10 = 10;
            ImGui::Text("%s", T("光束单位哈希:", "Beam Unit Hash:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputScalar("##LaserBeamHash", ImGuiDataType_U64, &v, &s1, &s10)) WriteGameMemory(p, &v, sizeof(v));
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败", "Failed to read address"));
    }
    Render激光配置工具栏();
}

static void RenderMinefieldEditor()
{
    ImGui::Checkbox(T("启用地雷编辑", "Enable Minefield Edit"), &Menu::地雷编辑);
    ImGui::Separator();

    if (!Menu::地雷编辑) return;

    // 从 shellcode 的 label 槽读取地雷参数表指针
    if (g_地雷补丁地址)
        g_地雷参数表 = 读<uintptr_t>(g_地雷补丁地址 + 0x29);

    if (!g_地雷参数表)
    {
        ImGui::TextColored(ImVec4(1, 0.85f, 0.2f, 1),
            T("等待游戏调用地雷函数... (进入任务放置地雷)", "Waiting for minefield function call... (place a mine in mission)"));
        return;
    }

    uintptr_t entry = g_地雷参数表;
    float lw = 170.0f;
    ImGui::Separator();

    __try
    {
        // +0: On Mine Triggered Sound Event (4B)
        { uint32_t v = *(uint32_t*)(entry + 0); static const uint32_t s1=1, s10=10; ImGui::Text("%s", T("触发音效:", "On Mine Triggered Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputScalar("##MF_Sound", ImGuiDataType_U32, &v, &s1, &s10)) WriteGameMemory((void*)(entry + 0), &v, sizeof(v)); }

        // +4: Trigger Time (Float)
        { float v = *(float*)(entry + 4); ImGui::Text("%s", T("触发时间:", "Trigger Time:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##MF_TrigTime", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory((void*)(entry + 4), &v, sizeof(v)); }

        // +8: Chain Reaction Size (Float)
        { float v = *(float*)(entry + 8); ImGui::Text("%s", T("连锁反应半径:", "Chain Reaction Size:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##MF_ChainSize", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory((void*)(entry + 8), &v, sizeof(v)); }

        // +C: Arm Time (Float)
        { float v = *(float*)(entry + 0xC); ImGui::Text("%s", T("装填时间:", "Arm Time:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##MF_ArmTime", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory((void*)(entry + 0xC), &v, sizeof(v)); }

        // +10: Trigger Actor (4B)
        { uint32_t v = *(uint32_t*)(entry + 0x10); static const uint32_t sa1=1, sa10=10; ImGui::Text("%s", T("触发者:", "Trigger Actor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputScalar("##MF_TrigActor", ImGuiDataType_U32, &v, &sa1, &sa10)) WriteGameMemory((void*)(entry + 0x10), &v, sizeof(v)); }

        // +14: Explosion Type ID (4B) → 爆炸ID.h
        {
            uint64_t dv = (uint64_t)(*(uint32_t*)(entry + 0x14));
            static bool dd = false;
            ImGui::Text("%s", T("爆炸类型ID:", "Explosion Type ID:")); ImGui::SameLine(lw);
            if (HashCombo("##MF_ExpType", &dv, 爆炸ID, &dd)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(entry + 0x14), &nv, sizeof(nv)); }
        }

        // +18: AI Avoidance Radius (Float)
        { float v = *(float*)(entry + 0x18); ImGui::Text("%s", T("AI避让半径:", "AI Avoidance Radius:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##MF_AIAvoid", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory((void*)(entry + 0x18), &v, sizeof(v)); }

        // +1C: Agent Type (4B)
        { uint32_t v = *(uint32_t*)(entry + 0x1C); static const uint32_t sb1=1, sb10=10; ImGui::Text("%s", T("Agent类型:", "Agent Type:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputScalar("##MF_Agent", ImGuiDataType_U32, &v, &sb1, &sb10)) WriteGameMemory((void*)(entry + 0x1C), &v, sizeof(v)); }

        // +20: Step Detection Min Unit Size (4B) → 火焰模版ID.h
        {
            uint64_t dv = (uint64_t)(*(uint32_t*)(entry + 0x20));
            static bool dd2 = false;
            ImGui::Text("%s", T("步距检测最小单位:", "Step Detection Min Unit:")); ImGui::SameLine(lw);
            if (HashCombo("##MF_StepDet", &dv, 火焰模版ID, &dd2)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(entry + 0x20), &nv, sizeof(nv)); }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败", "Failed to read address"));
    }
}

// ID捕捉子菜单: 各捕捉项用自身特征码直接 hook, 进入Tab无需预定位
static void RenderIDCapture()
{
    // 策略哈希捕捉: 开关 + 编辑框同一行, 显示捕捉到的8字节哈希值
    {
        bool on = g_策略哈希捕捉开关;
        if (ImGui::Checkbox(T("捕捉策略哈希值", "Capture Strategem Hash"), &on))
            策略哈希捕捉(on);
        ImGui::SameLine();

        uint64_t hash = 0;
        if (g_策略哈希存值地址)
        {
            __try { hash = *(uint64_t*)g_策略哈希存值地址; }
            __except (EXCEPTION_EXECUTE_HANDLER) { hash = 0; }
        }
        char buf[32];
        snprintf(buf, sizeof(buf), "%llu", (unsigned long long)hash);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputText("##StratHashCapture", buf, sizeof(buf), ImGuiInputTextFlags_ReadOnly);
    }

    // 武器哈希捕捉: 开关 + 编辑框同一行, 显示捕捉到的8字节哈希值
    {
        bool on = g_武器哈希捕捉开关;
        if (ImGui::Checkbox(T("捕捉武器哈希值", "Capture Weapon Hash"), &on))
            武器哈希捕捉(on);
        ImGui::SameLine();

        uint64_t hash = 0;
        if (g_武器哈希存值地址)
        {
            __try { hash = *(uint64_t*)g_武器哈希存值地址; }
            __except (EXCEPTION_EXECUTE_HANDLER) { hash = 0; }
        }
        char buf[32];
        snprintf(buf, sizeof(buf), "%llu", (unsigned long long)hash);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputText("##WeaponHashCapture", buf, sizeof(buf), ImGuiInputTextFlags_ReadOnly);
    }

    // 伤害ID捕捉: 开关 + 编辑框同一行, 显示捕捉到的4字节伤害ID
    {
        bool on = g_伤害ID捕捉开关;
        if (ImGui::Checkbox(T("捕捉伤害ID", "Capture Damage ID"), &on))
            伤害ID捕捉(on);
        ImGui::SameLine();

        uint32_t id = 0;
        if (g_伤害ID存值地址)
        {
            __try { id = *(uint32_t*)g_伤害ID存值地址; }
            __except (EXCEPTION_EXECUTE_HANDLER) { id = 0; }
        }
        char buf[32];
        snprintf(buf, sizeof(buf), "%u", (unsigned)id);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputText("##DamageIDCapture", buf, sizeof(buf), ImGuiInputTextFlags_ReadOnly);
    }

    // 爆炸ID捕捉: 开关 + 编辑框同一行, 显示捕捉到的4字节爆炸ID
    {
        bool on = g_爆炸ID捕捉开关;
        if (ImGui::Checkbox(T("捕捉爆炸ID", "Capture Explosion ID"), &on))
            爆炸ID捕捉(on);
        ImGui::SameLine();

        uint32_t id = 0;
        if (g_爆炸ID存值地址)
        {
            __try { id = *(uint32_t*)g_爆炸ID存值地址; }
            __except (EXCEPTION_EXECUTE_HANDLER) { id = 0; }
        }
        char buf[32];
        snprintf(buf, sizeof(buf), "%u", (unsigned)id);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputText("##ExplosionIDCapture", buf, sizeof(buf), ImGuiInputTextFlags_ReadOnly);
    }
    // 弹道ID捕捉: 开关 + 编辑框同一行, 显示捕捉到的4字节弹道ID
    {
        bool on = g_弹道ID捕捉开关;
        if (ImGui::Checkbox(T("捕捉弹道ID", "Capture Ballistic ID"), &on))
            弹道ID捕捉(on);
        ImGui::SameLine();

        uint32_t id = 0;
        if (g_弹道ID存值地址)
        {
            __try { id = *(uint32_t*)g_弹道ID存值地址; }
            __except (EXCEPTION_EXECUTE_HANDLER) { id = 0; }
        }
        char buf[32];
        snprintf(buf, sizeof(buf), "%u", (unsigned)id);
        ImGui::SetNextItemWidth(-1);
        ImGui::InputText("##BallisticIDCapture", buf, sizeof(buf), ImGuiInputTextFlags_ReadOnly);
    }
}

// 离开ID捕捉子菜单时调用: 关闭所有捕捉hook
static void IDCapture离开()
{
    if (g_策略哈希捕捉开关) 策略哈希捕捉(false);
    if (g_武器哈希捕捉开关) 武器哈希捕捉(false);
    if (g_伤害ID捕捉开关) 伤害ID捕捉(false);
    if (g_爆炸ID捕捉开关) 爆炸ID捕捉(false);
    if (g_弹道ID捕捉开关) 弹道ID捕捉(false);
    Log("[ID捕捉] 离开, 关闭所有捕捉");
}

// SIG_地址 在模块内有约 10 个命中, 每个对应一张不同的 "ID -> 指针" 表。
// 弧光用的是哪一个会随游戏更新变化, 这里把全部候选列出来供人工筛选:
// 对每个候选算出表基址, 用当前弧光ID 取出条目指针, 再预览条目 +0x4/+0x8 两个 float
// (速度 / 最大距离)。选到正确的那个时这两个值应该是合理的正数, 且 非空条目数 明显 > 0。
static void RenderArcEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
        return;
    }

    float labelW = 130.0f;
    ImGui::Text(T("弧光ID:", "Arc ID:"));
    ImGui::SameLine(labelW);

    uint64_t curHash = (uint64_t)g_arcEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_arcIdDropdown)
    {
        int ci = -1;
        for (int i = 0; i < (int)弧光ID.size(); i++)
            if (弧光ID[i].hash == curHash) { ci = i; break; }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##ArcIDCombo", &ci, HashComboGetter, (void*)&弧光ID, (int)弧光ID.size()))
        {
            if (ci >= 0 && ci < (int)弧光ID.size()) { g_arcEditId = (int)弧光ID[ci].hash; g_arcEditHash = 弧光ID[ci].hash; }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tmp = g_arcEditId;
        if (ImGui::InputInt("##ArcIDInput", &tmp, 1, 10))
        {
            if (tmp < 0) tmp = 0; g_arcEditId = tmp; g_arcEditHash = (uint64_t)tmp;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##AID", "Dropdown##AID"), &g_arcIdDropdown);

    uintptr_t tableEntry = mod.base + 偏移_弧光修改地址 + (uintptr_t)g_arcEditId * 8;
    uintptr_t entryAddr = 0;
    __try { entryAddr = *(uintptr_t*)tableEntry; }
    __except (EXCEPTION_EXECUTE_HANDLER) { entryAddr = 0; }

    if (!entryAddr)
    {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("请选择要修改的弧光ID获取数据", "Please select an arc ID to modify and retrieve its data"));
        Render弧光配置工具栏();
        return;
    }
    ImGui::Separator();

    __try
    {
        // Speed +4 Float
        { float* p = (float*)(entryAddr + 0x4); float v = *p; ImGui::Text("%s", T("速度:", "Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ArcSpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Max Distance +8 Float
        { float* p = (float*)(entryAddr + 0x8); float v = *p; ImGui::Text("%s", T("最大距离:", "Max Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ArcMaxDist", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Max Angle Spread Distance +C Float
        { float* p = (float*)(entryAddr + 0xC); float v = *p; ImGui::Text("%s", T("角度扩散距离:", "Angle Spread Dist:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ArcAngSprDist", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // First Shot Max Angle Spread Distance +10 Float
        { float* p = (float*)(entryAddr + 0x10); float v = *p; ImGui::Text("%s", T("首发角度扩散距离:", "First Shot Spr Dist:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ArcFirstSprDist", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Max Angle Spread +14 Float
        { float* p = (float*)(entryAddr + 0x14); float v = *p; ImGui::Text("%s", T("最大角度扩散:", "Max Angle Spread:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ArcMaxAngSpr", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // First Shot Max Angle Spread +18 Float
        { float* p = (float*)(entryAddr + 0x18); float v = *p; ImGui::Text("%s", T("首发最大角度扩散:", "First Shot Max Spr:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ArcFirstMaxSpr", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Max Chain Length +1C 4B
        { uint32_t* p = (uint32_t*)(entryAddr + 0x1C); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("最大链长度:", "Max Chain Length:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ArcChainLen", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // Max Chain Split +20 4B
        { uint32_t* p = (uint32_t*)(entryAddr + 0x20); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("最大链分裂:", "Max Chain Split:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ArcChainSplit", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // Use Damage ID +24 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x24); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("使用伤害ID:", "Use Damage ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##ArcUseDmg", &dv, 伤害ID, &g_arcUseDmgIdDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Hit Effect Damage Type +48 4B
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x48); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("命中效果伤害类型:", "Hit Effect Dmg Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##ArcHitEff", &dv, 效果伤害类型ID, &g_arcHitEffectDmgTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Bolt Path +50 8B - uint64 hash
        {
            uint64_t* p = (uint64_t*)(entryAddr + 0x50); uint64_t dv = *p; bool ch = false;
            ImGui::Text("%s", T("闪电路径:", "Bolt Path:")); ImGui::SameLine(labelW);
            if (HashCombo("##ArcBoltPath", &dv, 弧光ID, nullptr)) ch = true;
            if (ch) { WriteGameMemory(p, &dv, sizeof(dv)); }
        }

        // Demolition Strength +58 4B
        { uint32_t* p = (uint32_t*)(entryAddr + 0x58); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("破坏力:", "Demolition Strength:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ArcDemo", &tv, 1, 100)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败", "Failed to read address"));
    }
    Render弧光配置工具栏();
}

static void RenderExplosionEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
        return;
    }

    float labelW = 130.0f;
    ImGui::Text(T("爆炸ID:", "Explosion ID:"));
    ImGui::SameLine(labelW);

    uint64_t curHash = (uint64_t)g_explosionEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_explosionIdDropdown)
    {
        int ci = -1;
        for (int i = 0; i < (int)爆炸ID.size(); i++)
            if (爆炸ID[i].hash == curHash) { ci = i; break; }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##ExpIDCombo", &ci, HashComboGetter, (void*)&爆炸ID, (int)爆炸ID.size()))
        {
            if (ci >= 0 && ci < (int)爆炸ID.size())
            {
                g_explosionEditId = (int)爆炸ID[ci].hash;
                g_explosionEditHash = 爆炸ID[ci].hash;
            }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tmp = g_explosionEditId;
        if (ImGui::InputInt("##ExpIDInput", &tmp, 1, 10))
        {
            if (tmp < 0) tmp = 0;
            g_explosionEditId = tmp;
            g_explosionEditHash = (uint64_t)tmp;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##EID", "Dropdown##EID"), &g_explosionIdDropdown);

    uintptr_t tableEntry = mod.base + 偏移_爆炸修改地址 + (uintptr_t)g_explosionEditId * 8;
    uintptr_t entryAddr = 0;
    __try { entryAddr = *(uintptr_t*)tableEntry; }
    __except (EXCEPTION_EXECUTE_HANDLER) { entryAddr = 0; }

    if (!entryAddr)
    {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("请选择要修改的爆炸ID获取数据", "Please select an explosion ID to modify and retrieve its data"));
        Render爆炸配置工具栏();
        return;
    }
    ImGui::Separator();

    __try
    {
        // Use Damage ID +4
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x4); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("使用伤害ID:", "Use Damage ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##ExpUseDmg", &dv, 伤害ID, &g_explosionUseDmgIdDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Inner Radius +10 Float
        { float* p = (float*)(entryAddr + 0x10); float v = *p; ImGui::Text("%s", T("内径:", "Inner Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ExpInnerR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Outer Radius +14 Float
        { float* p = (float*)(entryAddr + 0x14); float v = *p; ImGui::Text("%s", T("外径:", "Outer Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ExpOuterR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Stagger Radius +18 Float
        { float* p = (float*)(entryAddr + 0x18); float v = *p; ImGui::Text("%s", T("硬直半径:", "Stagger Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ExpStagR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Cone Angle +1C Float
        { float* p = (float*)(entryAddr + 0x1C); float v = *p; ImGui::Text("%s", T("锥角:", "Cone Angle:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ExpConeA", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Camera Shake Radius +20 Float
        { float* p = (float*)(entryAddr + 0x20); float v = *p; ImGui::Text("%s", T("镜头震动半径:", "Camera Shake Radius:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ExpCamShake", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // Crater Type +44 4B - 编辑框/下拉框
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x44); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("弹坑类型:", "Crater Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##ExpCrater", &dv, 弹坑类型ID, &g_explosionCraterTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Surface Impact Type +48 4B - 编辑框/下拉框
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x48); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("表面碰撞类型:", "Surface Impact Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##ExpSurfImp", &dv, 表面碰撞类型ID, &g_explosionSurfaceImpactTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Hit Effect Damage Type +4C - 编辑框/下拉框
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x4C); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("命中效果伤害类型:", "Hit Effect Dmg Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##ExpHitEff", &dv, 效果伤害类型ID, &g_explosionHitEffectDamageTypeDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Shrapnel Amount +50 4B
        { uint32_t* p = (uint32_t*)(entryAddr + 0x50); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("破片数量:", "Shrapnel Amount:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ExpShrapAmt", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // Shrapnel Projectile ID +54 - 编辑框/下拉框
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x54); uint64_t dv = (uint64_t)(*p); bool ch = false;
            ImGui::Text("%s", T("破片弹道ID:", "Shrapnel Projectile ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##ExpShrapProj", &dv, 弹道ID, &g_explosionShrapnelProjectileIdDropdown)) ch = true;
            if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Do Knockback? +74 Bit0
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x74); uint32_t v = *p; bool b = (v & 1) != 0;
            ImGui::Text("%s", T("击退?:", "Do Knockback?:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##ExpKnockback", &b)) { uint32_t nv = b ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Disable Default Surface Impact +74 Bit1
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x74); uint32_t v = *p; bool b = (v & 2) != 0;
            ImGui::Text("%s", T("禁用默认表面碰撞:", "Disable Default Surface:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##ExpDisSurf", &b)) { uint32_t nv = b ? (v | 2) : (v & ~2); WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Is Huge Explosion? +74 Bit2
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x74); uint32_t v = *p; bool b = (v & 4) != 0;
            ImGui::Text("%s", T("巨型爆炸?:", "Is Huge Explosion?:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##ExpHuge", &b)) { uint32_t nv = b ? (v | 4) : (v & ~4); WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Look For Audio Source Hijack +74 Bit3
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x74); uint32_t v = *p; bool b = (v & 8) != 0;
            ImGui::Text("%s", T("音频劫持:", "Audio Source Hijack:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##ExpAudioHijack", &b)) { uint32_t nv = b ? (v | 8) : (v & ~8); WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // Requires Raycast Confirmation +74 Bit4
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x74); uint32_t v = *p; bool b = (v & 16) != 0;
            ImGui::Text("%s", T("需要射线确认:", "Requires Raycast Conf:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##ExpRaycast", &b)) { uint32_t nv = b ? (v | 16) : (v & ~16); WriteGameMemory(p, &nv, sizeof(nv)); }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败", "Failed to read address"));
    }
    Render爆炸配置工具栏();
}

static void RenderBCoinEditor()
{
    // 收益计数器(线程安全)，由实时日志推送线程解析 amount= 后更新
    static std::atomic<int> s_total_earned{ 0 };

    // --- 查看状态 (保留) ---
    if (ImGui::CollapsingHeader(T("查看状态", "View Status"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        bool active = hd2::g_bc_active.load();
        bool curl_ok = hd2::g_curl.ready();
        bool crypt_ok = hd2::g_crypto_healthy;
        ImGui::BulletText(T("蓝币系统: %s", "BlueCoin: %s"), active ? u8"已启动" : u8"未启动");
        ImGui::BulletText(T("Hook已安装: %s", "Hook Installed: %s"), active ? "true" : "false");
        ImGui::BulletText(T("Curl就绪: %s", "Curl Ready: %s"), curl_ok ? "true" : "false");
        ImGui::BulletText(T("加密健康: %s", "Crypto Healthy: %s"), crypt_ok ? "true" : "false");
        auto acct = hd2::get_account_id();
        ImGui::BulletText(T("账号ID: %s", "Account ID: %s"), acct.empty() ? "(none)" : acct.c_str());
        {
            auto auth = hd2::get_auth_token();
            std::string session_prefix;
            if (auth.size() > 20) session_prefix = auth.substr(0, 20) + "...";
            else session_prefix = auth;
            ImGui::BulletText(T("会话前缀: %s", "Session: %s"), session_prefix.empty() ? "(none)" : session_prefix.c_str());
        }
        ImGui::BulletText(T("发送/成功/失败: %u / %u / %u", "Sent/OK/Fail: %u / %u / %u"),
            hd2::g_send_count.load(), hd2::g_send_ok.load(), hd2::g_send_fail.load());
        const auto& offs = hd2::offsets::g_resolved;
        ImGui::BulletText(T("偏移(加密/认证/gmi/扫描): %d/%d/%d/%d",
            "Offsets(crypto/auth/gmi/scan): %d/%d/%d/%d"),
            offs.crypto_ok, offs.auth_ok, offs.gmi_ok, offs.scan_ok);
        ImGui::BulletText(T("缓存(加密/认证/gmi/扫描): %d/%d/%d/%d",
            "Cache(crypto/auth/gmi/scan): %d/%d/%d/%d"),
            offs.crypto_from_cache, offs.auth_from_cache, offs.gmi_from_cache, offs.scan_from_cache);
        {
            auto parts = hd2::get_participants();
            std::string parts_str;
            for (size_t i = 0; i < parts.size(); ++i) {
                if (i) parts_str += ", ";
                parts_str += parts[i];
            }
            ImGui::BulletText(T("当前参与者(%zu): %s", "Participants(%zu): %s"),
                parts.size(), parts_str.empty() ? "(none)" : parts_str.c_str());
        }
    }
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // --- 隔空发布 (包含查询好友码 和 查询自身 在顶部) ---
    if (ImGui::CollapsingHeader(T("隔空发币", "Shoot BlueCoin"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        // --- 红色提示 (在查询自身上面) ---
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s",
            T("使用此功能，必须先查询自身好友码，否则无效，查询到结果，输入目标好友代码，"
                "打钩目标是好友码，次数任意设置",
                "Must query self friend code first. Then enter target code, check 'is friend code', set count."));
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s",
            T("无需组队给好友刷币，查询过自身，输入好友的代码即可，队友不在线也可以刷",
                "No team needed. Query your code, then enter friend's code. Works even if offline."));
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s",
            T("挂机就输入无限个9，点击致电布拉施将军即可！",
                "For AFK, enter many 9's and click 'Call General Blasch'!"));
        ImGui::Spacing();

        // --- 自身好友码查询 (在目标栏上面) ---
        {
            static char s_self_code[128] = "";
            static std::string s_self_result_id;
            static std::string s_self_result_name;

            ImGui::Text(T("查询自身", "Self Query:"));
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120);
            ImGui::InputText("##selflookup", s_self_code, sizeof(s_self_code));
            ImGui::SameLine();
            ImGui::TextDisabled("[%s]", T("八位数字", "8 digits"));
            ImGui::SameLine();
            if (ImGui::Button(T("查询自身##selflookup_btn", "Lookup Self##selflookup_btn")))
            {
                std::string code(s_self_code);
                s_self_result_id.clear();
                s_self_result_name.clear();
                if (!code.empty())
                {
                    auto lr = hd2::lookup_sync(code);
                    if (lr.ok && !lr.account_id.empty())
                    {
                        hd2::g_self_platform_id = lr.account_id;
                        s_self_result_id = lr.account_id;
                        s_self_result_name = lr.name;
                    }
                    else
                    {
                        s_self_result_id = T("查询失败", "Lookup failed");
                        s_self_result_name = lr.error;
                    }
                }
            }
            if (!s_self_result_id.empty())
            {
                ImGui::SameLine();
                ImGui::Text("  %s%s  |  %s%s",
                    T("账号ID:", "Account ID:"), s_self_result_id.c_str(),
                    T("名称:", "Name:"), s_self_result_name.c_str());
            }

        }

        ImGui::Spacing();

        // --- 查询好友码 (在目标栏上面, 自身下面) ---
        {
            static char s_lookup_code[128] = "";
            static std::string s_lookup_account_id;
            static std::string s_lookup_name;

            ImGui::Text(T("查询好友码", "Friend Code Query:"));
            ImGui::SameLine();
            ImGui::SetNextItemWidth(120);
            ImGui::InputText("##lookup", s_lookup_code, sizeof(s_lookup_code));
            ImGui::SameLine();
            ImGui::TextDisabled("[%s]", T("八位数字", "8 digits"));
            ImGui::SameLine();
            if (ImGui::Button(T("查询##lookup_btn", "Lookup##lookup_btn")))
            {
                std::string code(s_lookup_code);
                s_lookup_account_id.clear();
                s_lookup_name.clear();
                if (!code.empty())
                {
                    auto lr = hd2::lookup_sync(code);
                    if (lr.ok)
                    {
                        s_lookup_account_id = lr.account_id;
                        s_lookup_name = lr.name;
                    }
                    else
                    {
                        s_lookup_account_id = T("查询失败", "Lookup failed");
                        s_lookup_name = lr.error;
                    }
                }
            }
            if (!s_lookup_account_id.empty())
            {
                ImGui::SameLine();
                ImGui::Text("  %s%s  |  %s%s",
                    T("账号ID:", "Account ID:"), s_lookup_account_id.c_str(),
                    T("名称:", "Name:"), s_lookup_name.c_str());
            }
        }

        // --- 刷取蓝币变量 ---
        static char s_targets[256] = "";
        static long long s_count = 1;
        static int  s_interval = 5650;
        static int  s_timeout = 30000;
        static bool s_is_friend_code = true;
        static bool s_shooting = false;
        static std::string s_shoot_result;

        ImGui::Separator();

        // 目标设置 — 宽度填满, 与下方实时日志的滚动窗口对齐
        ImGui::Text("%s", T("目标 好友码 (逗号分隔)", "Target(s)"));
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputText("##shoot", s_targets, sizeof(s_targets));

        // 次数 + 间隔 + 超时 + 目标是好友码 (同一行, 加减号即时生效)
        ImGui::SetNextItemWidth(200);
        long long step1 = 1, step10 = 10;
        ImGui::InputScalar(T("次数##cnt", "Count##cnt"), ImGuiDataType_S64, &s_count, &step1, &step10);
        if (s_count < 1) s_count = 1;
        ImGui::SameLine(0, 12);
        ImGui::SetNextItemWidth(110);
        ImGui::InputInt(T("间隔##itv", "Interval##itv"), &s_interval, 100, 1000);
        if (s_interval < 100) s_interval = 100;
        if (s_interval > 60000) s_interval = 60000;
        ImGui::SameLine(0, 12);
        ImGui::SetNextItemWidth(110);
        ImGui::InputInt(T("超时##timeout", "Timeout##timeout"), &s_timeout, 1000, 5000);
        if (s_timeout < 5000) s_timeout = 5000;
        if (s_timeout > 120000) s_timeout = 120000;
        ImGui::SameLine(0, 12);
        ImGui::Checkbox(T("目标是好友码##fc", "Target is friend code##fc"), &s_is_friend_code);

        bool can_shoot = hd2::g_bc_active.load() && !s_shooting && strlen(s_targets) > 0;
        if (!can_shoot) ImGui::BeginDisabled();
        if (ImGui::Button(T("致电布拉施将军##shoot_btn", "Start Shoot##shoot_btn"), ImVec2(200, 30)))
        {
            s_shooting = true;
            s_shoot_result = T("布拉施将军发货中...", "Shooting...");
            s_total_earned.store(0); // 重置收益
            struct ShootArgs { char targets[256]; long long count; int interval; int timeout; bool is_fc; };
            auto* args = new ShootArgs{};
            strncpy(args->targets, s_targets, 255);
            args->count = s_count; args->interval = s_interval;
            args->timeout = s_timeout; args->is_fc = s_is_friend_code;
            CreateThread(nullptr, 0, [](LPVOID p) -> DWORD {
                auto* a = static_cast<ShootArgs*>(p);
                std::string self_id = hd2::fetch_self_platform_id();
                if (self_id.empty()) {
                    s_shoot_result = u8"错误: 无法获取自身账号ID，请先查询自身好友码";
                    s_shooting = false; delete a; return 0;
                }
                std::vector<std::string> tlist;
                {
                    std::string s(a->targets); std::string cur;
                    for (char c : s) {
                        if (c == ',') {
                            std::string t; for (char x : cur) if (x != ' ') t += x;
                            if (!t.empty()) tlist.push_back(t); cur.clear();
                        }
                        else cur += c;
                    }
                    std::string t; for (char x : cur) if (x != ' ') t += x;
                    if (!t.empty()) tlist.push_back(t);
                }
                std::string body = "{";
                body += "\"is_friend_code\":"; body += a->is_fc ? "true" : "false";
                body += ",\"self_id\":\"" + hd2::json_escape(self_id) + "\"";
                body += ",\"count\":" + std::to_string(a->count);
                body += ",\"interval_ms\":" + std::to_string(a->interval);
                body += ",\"timeout_ms\":" + std::to_string(a->timeout);
                if (tlist.size() == 1) body += ",\"target\":\"" + hd2::json_escape(tlist[0]) + "\"";
                else { body += ",\"targets\":["; for (size_t i = 0;i < tlist.size();++i) { if (i) body += ","; body += "\"" + hd2::json_escape(tlist[i]) + "\""; } body += "]"; }
                body += "}";

                hd2::HttpRequest req; req.method = "POST"; req.path = "/api/shoot"; req.body = body;
                std::string resp = hd2::handle_api_shoot(req);

                auto hdr_end = resp.find("\r\n\r\n");
                std::string rbody = (hdr_end != std::string::npos) ? resp.substr(hdr_end + 4) : resp;
                // 构建结果日志(用于显示，收益从实时日志行解析)
                std::string msg;
                msg += u8"任务ID    : " + hd2::json_get_str(rbody, "job_id") + "\n";
                msg += u8"总次数    : " + hd2::json_get_str(rbody, "count") + "\n";
                msg += u8"成功次数  : " + hd2::json_get_str(rbody, "ok_count") + "\n";
                msg += u8"失败次数  : " + hd2::json_get_str(rbody, "fail_count") + "\n";
                // 解析每发结果
                size_t sp = rbody.find("\"shots\":[");
                if (sp != std::string::npos) {
                    sp += 9;
                    size_t se = rbody.find(']', sp);
                    std::string shots = (se == std::string::npos) ? "" : rbody.substr(sp, se - sp);
                    size_t si = 0; int shown = 0;
                    while (si < shots.size() && shown < 50) {
                        size_t sa = shots.find('{', si);
                        if (sa == std::string::npos) break;
                        size_t sb = shots.find('}', sa);
                        if (sb == std::string::npos) break;
                        std::string one = shots.substr(sa, sb - sa + 1);
                        std::string idx = hd2::json_get_str(one, "i");
                        std::string ok = hd2::json_get_str(one, "ok");
                        std::string http = hd2::json_get_str(one, "http_code");
                        std::string acct = hd2::json_get_str(one, "account_id");
                        std::string amt = hd2::json_get_str(one, "amount");
                        std::string emsg = hd2::json_get_str(one, "message");
                        msg += "  #" + idx + u8" 结果=" + ok + " HTTP=" + http;
                        if (!acct.empty()) msg += u8" 账号=" + acct;
                        if (!amt.empty()) msg += u8" 数量=" + amt;
                        if (!emsg.empty()) msg += u8" 信息=" + emsg;
                        msg += "\n";
                        si = sb + 1; ++shown;
                    }
                }
                s_shoot_result = msg;
                s_shooting = false;
                delete a;
                return 0;
                }, args, 0, nullptr);
        }
        if (!can_shoot) ImGui::EndDisabled();

        // --- 保持游戏活跃: 每 2 分钟在游戏窗口客户区中央发一次左键点击 ---
        static std::atomic<bool> s_keep_alive{ false };
        static bool s_keep_alive_started = false;
        ImGui::SameLine(0, 30);
        bool ka = s_keep_alive.load();
        if (ImGui::Checkbox(T("保持游戏活跃", "Keep Game Active"), &ka))
            s_keep_alive.store(ka);
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip(T("勾选后每 2 分钟在游戏窗口内点击一次鼠标", "Click once in the game window every 2 minutes"));
        if (!s_keep_alive_started)
        {
            s_keep_alive_started = true;
            CreateThread(nullptr, 0, [](LPVOID) -> DWORD {
                const DWORD 间隔毫秒 = 120000; // 2 分钟
                const DWORD 步进 = 200;
                DWORD 累计 = 0;
                while (!hd2::g_unloading.load())
                {
                    Sleep(步进);
                    if (!s_keep_alive.load()) { 累计 = 0; continue; }
                    累计 += 步进;
                    if (累计 < 间隔毫秒) continue;
                    累计 = 0;
                    HWND hw = FindWindowW(nullptr, L"HELLDIVERS™ 2");
                    if (!hw) continue;
                    RECT rc{}; GetClientRect(hw, &rc);
                    LPARAM pos = MAKELPARAM((rc.right - rc.left) / 2, (rc.bottom - rc.top) / 2);
                    PostMessageW(hw, WM_LBUTTONDOWN, MK_LBUTTON, pos);
                    Sleep(40);
                    PostMessageW(hw, WM_LBUTTONUP, 0, pos);
                }
                return 0;
            }, nullptr, 0, nullptr);
        }

        ImGui::SameLine(0, 30);
        ImGui::Text("%s", T("本次收益: ", "Earnings: "));
        ImGui::SameLine(0, 0);
        ImGui::TextColored(ImVec4(1, 0.2f, 0.2f, 1), "%d", s_total_earned.load());
        ImGui::SameLine(0, 4);
        ImGui::Text("%s", T("蓝币", " BC"));
    }
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // --- 实时日志 ---
    if (ImGui::CollapsingHeader(T("实时日志", "Live Log"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        static std::vector<std::string> s_log_lines;
        static std::mutex s_log_mu;
        static bool s_log_connected = false;
        static bool s_log_started = false;
        static bool s_auto_scroll = true;

        if (!s_log_started) {
            s_log_started = true;
            CreateThread(nullptr, 0, [](LPVOID) -> DWORD {
                WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
                while (!hd2::g_unloading.load()) {
                    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
                    if (s == INVALID_SOCKET) { Sleep(1000); continue; }
                    sockaddr_in addr{}; addr.sin_family = AF_INET;
                    addr.sin_port = htons(hd2::LOG_PORT);
                    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
                    if (connect(s, (sockaddr*)&addr, sizeof(addr)) != 0) {
                        closesocket(s); Sleep(1500); continue;
                    }
                    s_log_connected = true;
                    std::string acc; char buf[2048];
                    while (!hd2::g_unloading.load()) {
                        int n = recv(s, buf, sizeof(buf), 0);
                        if (n <= 0) break;
                        acc.append(buf, n);
                        size_t pos;
                        while ((pos = acc.find('\n')) != std::string::npos) {
                            std::string line = acc.substr(0, pos);
                            if (!line.empty() && line.back() == '\r') line.pop_back();
                            // 从日志行解析 amount= 并累加收益
                            {
                                std::string kw = "amount=";
                                auto apos = line.find(kw);
                                if (apos != std::string::npos)
                                {
                                    apos += kw.size();
                                    // 从 apos 取到行尾或空格
                                    size_t aend = apos;
                                    while (aend < line.size() && line[aend] != ' ' && line[aend] != '\t')
                                        ++aend;
                                    std::string numStr = line.substr(apos, aend - apos);
                                    if (!numStr.empty())
                                    {
                                        s_total_earned.fetch_add(atoi(numStr.c_str()));
                                    }
                                }
                            }
                            {
                                std::lock_guard<std::mutex> lk(s_log_mu);
                                s_log_lines.push_back(line);
                                if (s_log_lines.size() > 500) s_log_lines.erase(s_log_lines.begin());
                            }
                            acc.erase(0, pos + 1);
                        }
                    }
                    s_log_connected = false;
                    closesocket(s); Sleep(1500);
                }
                return 0;
                }, nullptr, 0, nullptr);
        }

        ImGui::Checkbox(T("自动滚动##autoscroll", "Auto Scroll##autoscroll"), &s_auto_scroll);
        ImGui::SameLine();
        if (ImGui::Button(T("清空##clearlog", "Clear##clearlog"))) {
            std::lock_guard<std::mutex> lk(s_log_mu);
            s_log_lines.clear();
        }
        ImGui::SameLine();
        ImGui::TextDisabled(s_log_connected ? T("[已连接]", "[Connected]") : T("[未连接]", "[Disconnected]"));

        ImGui::BeginChild("##logscroll", ImVec2(0, 200), true, ImGuiWindowFlags_HorizontalScrollbar);
        {
            std::lock_guard<std::mutex> lk(s_log_mu);
            for (auto& l : s_log_lines)
                ImGui::TextUnformatted(l.c_str());
        }
        if (s_auto_scroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 10)
            ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();
    }
}

static void Save预加载Config()
{
    std::vector<std::pair<std::string, std::string>> fields;
    auto addB = [&](const char* k, bool v) { fields.push_back({ k, v ? "1" : "0" }); };
    addB("加载全部资源", g_preloadAll);
    addB("虫族", g_preloadTerminid);
    addB("机械", g_preloadAutomaton);
    addB("光能", g_preloadIlluminate);
    addB("通用敌人", g_preloadEnemy);
    addB("策略", g_preloadStratagem);
    addB("冻结资源", g_preloadFreeze);
    addB("自动加载", g_preloadAutoLoadOnStart);
    SaveEditorINI("Preload.ini", 0, 0, fields);
}

static void Load预加载Config()
{
    std::map<std::string, std::string> ini;
    if (!LoadEditorINI("Preload.ini", ini)) return;
    auto getB = [&](const char* k, bool& v) { auto it = ini.find(k); if (it != ini.end()) v = (it->second == "1"); };
    getB("加载全部资源", g_preloadAll);
    getB("虫族", g_preloadTerminid);
    getB("机械", g_preloadAutomaton);
    getB("光能", g_preloadIlluminate);
    getB("通用敌人", g_preloadEnemy);
    getB("策略", g_preloadStratagem);
    getB("冻结资源", g_preloadFreeze);
    getB("自动加载", g_preloadAutoLoadOnStart);
}

static int Apply预加载()
{
    int total = 0;
    if (g_preloadAll) {
        total += 预加载_LoadList(预加载_虫族包);
        total += 预加载_LoadList(预加载_机械包);
        total += 预加载_LoadList(预加载_光能包);
        total += 预加载_LoadList(预加载_通用敌人包);
        total += 预加载_LoadList(预加载_策略包);
        total += 预加载_LoadList(预加载_其他包);
    } else {
        if (g_preloadTerminid) total += 预加载_LoadList(预加载_虫族包);
        if (g_preloadAutomaton) total += 预加载_LoadList(预加载_机械包);
        if (g_preloadIlluminate) total += 预加载_LoadList(预加载_光能包);
        if (g_preloadEnemy) total += 预加载_LoadList(预加载_通用敌人包);
        if (g_preloadStratagem) total += 预加载_LoadList(预加载_策略包);
    }
    预加载_Freeze(g_preloadFreeze);
    return total;
}

// 通用: 勾选框 + 紧跟其后的数量, cell 整体宽度固定 (用 ImGui::Group 框住)
static void PreloadCell(const char* label, bool* state, int* cnt, const std::vector<int64_t>& ids, float cellW)
{
    ImGui::BeginGroup();
    bool prev = *state;
    ImGui::Checkbox(label, state);
    if (*state && !prev) {
        *cnt = 预加载_LoadList(ids);
        预加载_Freeze(g_preloadFreeze);
    }
    ImGui::SameLine();
    if (*cnt > 0)
        ImGui::TextColored(ImVec4(1, 1, 0.3f, 1), "[%d]", *cnt);
    else
        ImGui::TextDisabled("[0]");
    ImGui::EndGroup();
    // 把整个 cell 撑到固定宽度, 下一个 cell 用 SameLine 紧贴
    float pad = cellW - ImGui::GetItemRectSize().x;
    if (pad < 0.0f) pad = 0.0f;
    ImGui::SameLine(0.0f, pad);
}

static void RenderAutoPreload()
{
    ImGui::TextColored(ImVec4(0.7f, 0.9f, 1, 1), T("预加载游戏资源", "Preload Game Packages"));
    ImGui::Spacing();

    // 启动时自动加载保存的配置 (只触发一次)。
    // 注意: 实际的 Apply预加载() 自动加载已移到注入后的后台线程 (见 预加载_自动加载线程),
    // 这里只读配置供 UI 显示, 不再同步 Apply, 避免点开菜单卡 2-3 秒。
    static bool s_autoTried = false;
    if (!s_autoTried) {
        s_autoTried = true;
        Load预加载Config();
    }

    // ===== 加载全部资源 =====
    {
        bool prev = g_preloadAll;
        ImGui::Checkbox(T("加载全部资源", "Load All Packages"), &g_preloadAll);
        ImGui::SameLine();
        if (g_preloadCnt_All > 0)
            ImGui::TextColored(ImVec4(0.4f, 1, 0.4f, 1), T("[已加载 %d 个包]", "[Loaded %d]"), g_preloadCnt_All);
        else
            ImGui::TextDisabled("[0]");
        if (g_preloadAll && !prev) {
            g_preloadCnt_All = Apply预加载();
        }
    }
    ImGui::TextDisabled(T("勾选后忽略下方分类, 一次性加载所有包",
        "When checked, all packages are loaded regardless of category checkboxes below"));
    ImGui::Spacing();

    // ===== 分类加载 (一行排列) =====
    ImGui::BeginDisabled(g_preloadAll);
    ImGui::Text(T("分类加载:", "Categories:"));
    const float cellW = 170.0f;  // 每个 cell 固定宽度, 留出数量显示空间
    PreloadCell(T("虫族包",     "Terminid"),   &g_preloadTerminid,   &g_preloadCnt_Terminid,   预加载_虫族包,     cellW);
    PreloadCell(T("机械包",     "Automaton"),  &g_preloadAutomaton,  &g_preloadCnt_Automaton,  预加载_机械包,     cellW);
    PreloadCell(T("光能包",     "Illuminate"), &g_preloadIlluminate, &g_preloadCnt_Illuminate, 预加载_光能包,     cellW);
    PreloadCell(T("通用敌人包", "Enemy"),      &g_preloadEnemy,      &g_preloadCnt_Enemy,      预加载_通用敌人包, cellW);
    PreloadCell(T("策略包",     "Stratagem"),  &g_preloadStratagem,  &g_preloadCnt_Stratagem,  预加载_策略包,     cellW);
    ImGui::NewLine();
    ImGui::EndDisabled();

    ImGui::Spacing();
    {
        bool prev = g_preloadFreeze;
        ImGui::Checkbox(T("冻结资源 (防止卸载)", "Freeze Packages (prevent unload)"), &g_preloadFreeze);
        if (g_preloadFreeze != prev) 预加载_Freeze(g_preloadFreeze);
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    static float s_saveTimer = 0.0f;
    static float s_loadTimer = 0.0f;

    if (ImGui::Button(T("保存配置##Preload", "Save Config##Preload"))) {
        Save预加载Config();
        s_saveTimer = 2.0f;
    }
    ImGui::SameLine();
    if (ImGui::Button(T("读取配置##Preload", "Load Config##Preload"))) {
        Load预加载Config();
        s_loadTimer = 2.0f;
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("启动时自动加载##Preload", "Auto Load On Start##Preload"), &g_preloadAutoLoadOnStart);

    if (s_saveTimer > 0.0f) { s_saveTimer -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f, 1, 0.2f, 1), T("已保存", "Saved")); }
    if (s_loadTimer > 0.0f) { s_loadTimer -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f, 0.8f, 1, 1), T("已读取", "Loaded")); }

    // ===== ID 捕获 (开发者工具: 抓取游戏运行时所有 load_package 调用, 用于补全 ID 列表) =====
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    ImGui::TextColored(ImVec4(1, 0.7f, 0.4f, 1), T("ID 捕获 (开发者)", "ID Capture (Dev Tool)"));
    ImGui::TextDisabled(T("玩游戏前选场景标签 → 切换场景前先改标签 → 玩完导出, 自动按场景分段并标新发现",
        "Pick a scene tag → switch tag before changing scene → export auto-groups by scene & marks new IDs"));

    // 场景下拉
    ImGui::Text(T("当前场景:", "Scene:")); ImGui::SameLine();
    ImGui::SetNextItemWidth(180);
    if (ImGui::BeginCombo("##pkgScene", T(g_pkgSceneNamesZh[g_pkgCurrentScene], g_pkgSceneNames[g_pkgCurrentScene]))) {
        for (int s = 0; s < g_pkgSceneCount; s++) {
            bool sel = (g_pkgCurrentScene == s);
            if (ImGui::Selectable(T(g_pkgSceneNamesZh[s], g_pkgSceneNames[s]), sel))
                g_pkgCurrentScene = s;
            if (sel) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button(T("清空记录", "Clear"))) {
        if (g_pkgCaptureBuf) *(uint64_t*)g_pkgCaptureBuf = 0;
    }

    // 捕获开关
    bool capState = g_pkgCaptureActive;
    if (ImGui::Checkbox(T("开始捕获", "Capture"), &capState)) {
        if (capState) 预加载_StartCapture();
        else 预加载_StopCapture();
    }
    ImGui::SameLine();
    uint64_t capCnt = 预加载_CaptureCount();
    if (capCnt > 0)
        ImGui::TextColored(ImVec4(1, 1, 0.3f, 1), T("[已记录 %llu 次]", "[Recorded %llu]"), (unsigned long long)capCnt);
    else
        ImGui::TextDisabled("[0]");

    ImGui::SameLine();
    static float s_dumpTimer = 0.0f;
    if (ImGui::Button(T("导出到 TXT", "Export TXT"))) {
        std::string path = GetConfigDir() + "preload_capture.txt";
        if (预加载_DumpCapture(path)) s_dumpTimer = 3.0f;
    }
    if (s_dumpTimer > 0.0f) {
        s_dumpTimer -= ImGui::GetIO().DeltaTime;
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.2f, 1, 0.2f, 1), T("已导出到 CheatMenuConfigs/preload_capture.txt",
            "Exported to CheatMenuConfigs/preload_capture.txt"));
    }
}

static void RenderProjectileEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
        return;
    }

    float labelW = 120.0f;
    ImGui::Text(T("弹道ID:", "Projectile ID:"));
    ImGui::SameLine(labelW);

    uint64_t currentHash = (uint64_t)g_projectileEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_projectileIdDropdown)
    {
        int ci = -1;
        for (int i = 0; i < (int)弹道ID.size(); i++)
        {
            if (弹道ID[i].hash == currentHash) { ci = i; break; }
        }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##ProjIDCombo", &ci, HashComboGetter, (void*)&弹道ID, (int)弹道ID.size()))
        {
            if (ci >= 0 && ci < (int)弹道ID.size())
            {
                g_projectileEditId = (int)弹道ID[ci].hash;
                g_projectileEditHash = 弹道ID[ci].hash;
            }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tmp = g_projectileEditId;
        if (ImGui::InputInt("##ProjIDInput", &tmp, 1, 10))
        {
            if (tmp < 0) tmp = 0;
            g_projectileEditId = tmp;
            g_projectileEditHash = (uint64_t)tmp;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##PID", "Dropdown##PID"), &g_projectileIdDropdown);

    // --- 计算基址 ---
    uintptr_t tableRva = 偏移_弹道修改地址;
    if (!tableRva)
    {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("弹道表未找到 (进一局开一枪后再打开本页)", "Projectile table not found (fire a shot in-mission, then reopen)"));
        Render弹道配置工具栏();
        return;
    }
    uintptr_t tableEntry = mod.base + tableRva + (uintptr_t)g_projectileEditId * 8;
    uintptr_t entryAddr = 0;
    __try { entryAddr = *(uintptr_t*)tableEntry; }
    __except (EXCEPTION_EXECUTE_HANDLER) { entryAddr = 0; }

    if (!entryAddr)
    {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("该弹道ID无数据", "No data for this projectile ID"));
        Render弹道配置工具栏();
        return;
    }
    ImGui::Separator();

    __try
    {
        // --- Calibre +18 Float ---
        { float* p = (float*)(entryAddr + 0x18); float v = *p; ImGui::Text("%s", T("口径:", "Calibre:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjCalibre", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Number of Projectile +1C 4B ---
        { uint32_t* p = (uint32_t*)(entryAddr + 0x1C); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("弹丸数量:", "Projectile Count:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ProjCount", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // --- Mass +24 Float ---
        { float* p = (float*)(entryAddr + 0x24); float v = *p; ImGui::Text("%s", T("质量:", "Mass:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjMass", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Speed +20 Float ---
        { float* p = (float*)(entryAddr + 0x20); float v = *p; ImGui::Text("%s", T("速度:", "Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjSpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Drag +28 Float ---
        { float* p = (float*)(entryAddr + 0x28); float v = *p; ImGui::Text("%s", T("阻力:", "Drag:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjDrag", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Gravity Multiplier +2C Float ---
        { float* p = (float*)(entryAddr + 0x2C); float v = *p; ImGui::Text("%s", T("重力倍率:", "Gravity:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjGrav", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Simulation Steps +30 4B ---
        { uint32_t* p = (uint32_t*)(entryAddr + 0x30); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("模拟步数:", "Sim Steps:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ProjSimStep", &tv, 1, 100)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // --- Life Time +34 Float ---
        { float* p = (float*)(entryAddr + 0x34); float v = *p; ImGui::Text("%s", T("寿命:", "Life Time:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjLife", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Life Time Randomness +38 Float ---
        { float* p = (float*)(entryAddr + 0x38); float v = *p; ImGui::Text("%s", T("寿命随机性:", "Life Random:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjLifeRand", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Use Damage ID +3C 4B ---
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x3C); uint64_t dv = (uint64_t)(*p); bool changed = false;
            ImGui::Text("%s", T("使用伤害ID:", "Use Damage ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##ProjUseDmgID", &dv, 伤害ID, &g_projectileUseDmgIdDropdown)) changed = true;
            if (changed) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // --- Penetration Slowdown +40 Float ---
        { float* p = (float*)(entryAddr + 0x40); float v = *p; ImGui::Text("%s", T("穿透减速:", "Pen Slowdown:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjPenSlow", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Explosion Threshold Angle +88 Float ---
        { float* p = (float*)(entryAddr + 0x88); float v = *p; ImGui::Text("%s", T("爆炸阈值角度:", "Explosion Threshold:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjExpThr", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Can Expire after Impact? +8C Bit0 ---
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x8C); uint32_t v = *p; bool b = (v & 1) != 0;
            ImGui::Text("%s", T("撞击后可消失:", "Can Expire After Impact:")); ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##ProjCanExpire", &b)) { uint32_t nv = b ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // --- Explosion ID On Impact +90 4B - 编辑框/下拉框共存 ---
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x90); uint64_t dv = (uint64_t)(*p); bool changed = false;
            ImGui::Text("%s", T("碰撞爆炸ID:", "Explosion ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##ProjExpID", &dv, 爆炸ID, &g_projectileExplosionIdDropdown)) changed = true;
            if (changed) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // --- Explosion Proximity +94 Float ---
        { float* p = (float*)(entryAddr + 0x94); float v = *p; ImGui::Text("%s", T("爆炸接近度:", "Explosion Proximity:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjExpProx", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Explosion Delay +98 Float ---
        { float* p = (float*)(entryAddr + 0x98); float v = *p; ImGui::Text("%s", T("爆炸延迟:", "Explosion Delay:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjExpDelay", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Explosion ID On Expired +9C 4B - 编辑框/下拉框共存 ---
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0x9C); uint64_t dv = (uint64_t)(*p); bool changed = false;
            ImGui::Text("%s", T("过期爆炸ID:", "Expired Explosion ID:")); ImGui::SameLine(labelW);
            if (HashCombo("##ProjExpExpID", &dv, 爆炸ID, &g_projectileExpiredExplosionIdDropdown)) changed = true;
            if (changed) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // --- Arming Distance +A0 Float ---
        { float* p = (float*)(entryAddr + 0xA0); float v = *p; ImGui::Text("%s", T("解除保险距离:", "Arming Distance:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjArmDist", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Surface Impact Type +A8 4B ---
        { uint32_t* p = (uint32_t*)(entryAddr + 0xA8); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("表面碰撞类型:", "Surface Impact:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ProjSurfImp", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // --- Ricochet Impact Type +AC 4B ---
        { uint32_t* p = (uint32_t*)(entryAddr + 0xAC); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("跳弹碰撞类型:", "Ricochet Impact:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ProjRicImp", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // --- Max Ricochets +B0 4B ---
        { uint32_t* p = (uint32_t*)(entryAddr + 0xB0); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("最大跳弹数:", "Max Ricochets:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ProjMaxRic", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }

        // --- Ricochet Threshold Angle +B4 Float ---
        { float* p = (float*)(entryAddr + 0xB4); float v = *p; ImGui::Text("%s", T("跳弹阈值角度:", "Ricochet Threshold Angle:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjRicThrA", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Ricochet Threshold Speed +B8 Float ---
        { float* p = (float*)(entryAddr + 0xB8); float v = *p; ImGui::Text("%s", T("跳弹阈值速度:", "Ricochet Threshold Speed:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjRicThrS", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Ricochet Angle Loss +BC Float ---
        { float* p = (float*)(entryAddr + 0xBC); float v = *p; ImGui::Text("%s", T("跳弹角度损失:", "Ricochet Angle Loss:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjRicAL", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Ricochet Spread Vertical +C0 Float ---
        { float* p = (float*)(entryAddr + 0xC0); float v = *p; ImGui::Text("%s", T("跳弹垂直散布:", "Ricochet Spread V:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjRicSV", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Ricochet Spread Horizontal +C4 Float ---
        { float* p = (float*)(entryAddr + 0xC4); float v = *p; ImGui::Text("%s", T("跳弹水平散布:", "Ricochet Spread H:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjRicSH", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // --- Effect Damage Type +E8 4B - 编辑框/下拉框共存 ---
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xE8); uint64_t dv = (uint64_t)(*p); bool changed = false;
            ImGui::Text("%s", T("效果伤害类型:", "Effect Damage Type:")); ImGui::SameLine(labelW);
            if (HashCombo("##ProjEffDmgT", &dv, 效果伤害类型ID, &g_projectileEffectDamageTypeDropdown)) changed = true;
            if (changed) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // --- Fire Template +EC 4B - 编辑框/下拉框共存 ---
        {
            uint32_t* p = (uint32_t*)(entryAddr + 0xEC); uint64_t dv = (uint64_t)(*p); bool changed = false;
            ImGui::Text("%s", T("火焰模板:", "Fire Template:")); ImGui::SameLine(labelW);
            if (HashCombo("##ProjFireT", &dv, 火焰模版ID, &g_projectileFireTemplateDropdown)) changed = true;
            if (changed) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); }
        }

        // --- Projectile Hash +80 8B - 编辑框/下拉框共存 ---
        {
            uint64_t* p = (uint64_t*)(entryAddr + 0x80); uint64_t dv = *p; bool changed = false;
            ImGui::Text("%s", T("抛射物哈希值:", "Projectile Hash:")); ImGui::SameLine(labelW);
            if (HashCombo("##ProjHash", &dv, 空投物品ID, &g_projectileHashDropdown)) changed = true;
            if (changed) { WriteGameMemory(p, &dv, sizeof(dv)); }
        }

        // --- X/Y/Z Axis +100/104/108 Float ---
        { float* px = (float*)(entryAddr + 0x100); float vx = *px; ImGui::Text("%s", T("X 轴:", "X-Axis:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjAxisX", &vx, 0.1f, 1.0f, "%.4f")) WriteGameMemory(px, &vx, sizeof(vx)); }
        { float* py = (float*)(entryAddr + 0x104); float vy = *py; ImGui::Text("%s", T("Y 轴:", "Y-Axis:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjAxisY", &vy, 0.1f, 1.0f, "%.4f")) WriteGameMemory(py, &vy, sizeof(vy)); }
        { float* pz = (float*)(entryAddr + 0x108); float vz = *pz; ImGui::Text("%s", T("Z 轴:", "Z-Axis:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ProjAxisZ", &vz, 0.1f, 1.0f, "%.4f")) WriteGameMemory(pz, &vz, sizeof(vz)); }

        // --- Projectile Flags +F0 位域 + ApplyStim/AutoAttach +FC (一行5个)---
        {
            uint32_t* pFlags = (uint32_t*)(entryAddr + 0xF0); uint32_t fv = *pFlags;
            uint32_t* pStim = (uint32_t*)(entryAddr + 0xFC); uint32_t sv = *pStim;
            struct { const char* zh; const char* en; uint32_t* addr; int bit; } items[] = {
                {"继承速度","Inherit Velocity",pFlags,0},{"无视终速","Ignore Terminal V",pFlags,1},
                {"移除推进效果","Remove Thruster",pFlags,2},{"移除拖尾效果","Remove Trail",pFlags,3},
                {"弹丸自动移除","Proj Auto Remove",pFlags,4},{"爆炸继承速度","Exp Inherit Vel",pFlags,5},
                {"投射贴花","Project Decal",pFlags,6},{"全局音频","Global Audio",pFlags,7},
                {"应用兴奋剂","Apply Stim",pStim,0},{"自动附着","Auto Attach",pStim,1},
            };
            for (int fi = 0; fi < 10; fi++)
            {
                uint32_t cur = *(items[fi].addr);
                bool b = (cur & (1 << items[fi].bit)) != 0;
                ImGui::Text("%s", T(items[fi].zh, items[fi].en)); ImGui::SameLine();
                char flbl[32]; snprintf(flbl, sizeof(flbl), "##ProjFlag%d", fi);
                if (ImGui::Checkbox(flbl, &b))
                {
                    uint32_t nv = b ? (cur | (1 << items[fi].bit)) : (cur & ~(1 << items[fi].bit));
                    WriteGameMemory(items[fi].addr, &nv, sizeof(nv));
                }
                if (fi != 4 && fi != 9) ImGui::SameLine();
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败", "Failed to read address"));
    }
    Render弹道配置工具栏();
}

static void RenderStatusEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
        return;
    }

    // --- 状态ID选择器（编辑框/下拉框共存） ---
    float labelW = 120.0f;
    ImGui::Text(T("状态ID:", "Status ID:"));
    ImGui::SameLine(labelW);

    uint64_t currentHash = (uint64_t)g_statusEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_statusIdDropdown)
    {
        int currentIdx = -1;
        for (int i = 0; i < (int)状态效果类型ID.size(); i++)
        {
            if (状态效果类型ID[i].hash == currentHash) { currentIdx = i; break; }
        }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##StatusIDCombo", &currentIdx, HashComboGetter, (void*)&状态效果类型ID, (int)状态效果类型ID.size()))
        {
            if (currentIdx >= 0 && currentIdx < (int)状态效果类型ID.size())
            {
                g_statusEditId = (int)状态效果类型ID[currentIdx].hash;
                g_statusEditHash = 状态效果类型ID[currentIdx].hash;
            }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tempId = g_statusEditId;
        if (ImGui::InputInt("##StatusIDInput", &tempId, 1, 10))
        {
            // 夹到 1..71。槽 0 恒为 NULL, >=72 就出表了 —— 越界会读到后面那张
            // 步长 0x28 的表, 字段全错位。
            if (tempId < 状态ID最小) tempId = 状态ID最小;
            if (tempId >= 状态ID上限) tempId = 状态ID上限 - 1;
            g_statusEditId = tempId;
            g_statusEditHash = (uint64_t)tempId;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##STID", "Dropdown##STID"), &g_statusIdDropdown);

    // --- 计算基址：指针表 table[id]*8, 或内联数组 table+id*0x330 ---
    // 偏移为 0 = 特征码没命中, 此时 tableBase 会落在 game.dll 头部, 读出来的是
    // PE 头里的常量, 非 0 但完全不是条目指针, 继续往下读就是野指针访问。
    uintptr_t 状态表偏移 = 偏移_状态修改地址;
    uintptr_t entryAddr = 0;
    if (状态表偏移 && g_statusEditId >= 状态ID最小 && g_statusEditId < 状态ID上限)
    {
        uintptr_t tableBase = mod.base + 状态表偏移;
        if (g_状态表步长 == 8)
            entryAddr = 安全读指针(tableBase + (uintptr_t)g_statusEditId * 8);
        else
            entryAddr = tableBase + (uintptr_t)g_statusEditId * g_状态表步长;
    }
    if (!合理数据指针(entryAddr)) entryAddr = 0;

    // 一次性把整条记录读进本地缓冲。ImGui 绘制期间不再碰游戏内存,
    // 这样 SEH 不会在组合框/弹出窗口打开时跳出、把 ImGui 的窗口栈留在不配平状态。
    unsigned char 记录[状态记录大小] = {};
    if (entryAddr && !安全读内存(记录, entryAddr, sizeof(记录))) entryAddr = 0;

    if (!entryAddr)
    {
        ImGui::Separator();
        if (!状态表偏移)
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("状态表特征码未命中 (游戏更新后需重新定位)",
                  "Status table signature not found (needs re-scan after game update)"));
        else
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("读取指针失败 (可能未进入游戏或该ID无数据)",
                  "Failed to read pointer (not in game, or no data for this ID)"));
        Render状态配置工具栏();
        return;
    }

    ImGui::Separator();

    auto 读f = [&](uint32_t o) -> float    { float v;    memcpy(&v, 记录 + o, 4); return v; };
    auto 读u = [&](uint32_t o) -> uint32_t { uint32_t v; memcpy(&v, 记录 + o, 4); return v; };

    {
        // --- 状态ID (+0) int32, 只读 ---
        // 这里不是名字字符串。加载器靠 table[*(int*)entry] = entry 回填整张表,
        // 改这 4 字节等于改表的索引, 下次重载会把条目挂到错误的槽位上, 所以只显示。
        // 显示出来还有个用处: 它必须等于左边选的 ID, 不等就说明表解析错了。
        {
            int32_t 条目id = 0;
            memcpy(&条目id, 记录, 4);
            ImGui::Text("%s", T("状态ID(条目内):", "Status ID (in entry):"));
            ImGui::SameLine(labelW);
            if (条目id == g_statusEditId)
                ImGui::Text("%d", 条目id);
            else
                ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "%d  %s", 条目id,
                    T("(与所选ID不符, 表可能解析错误)", "(mismatch, table may be misresolved)"));
        }

        // --- Strength (+24) Float ---
        {
            float val = 读f(0x24);
            ImGui::Text("%s", T("强度:", "Strength:"));
            ImGui::SameLine(labelW);
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##StatusStrength", &val, 0.1f, 1.0f, "%.4f"))
            {
                WriteGameMemory((void*)(entryAddr + 0x24), &val, sizeof(val));
            }
        }

        // --- Duration (+28) Float ---
        {
            float val = 读f(0x28);
            ImGui::Text("%s", T("持续时间:", "Duration:"));
            ImGui::SameLine(labelW);
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##StatusDuration", &val, 0.1f, 1.0f, "%.4f"))
            {
                WriteGameMemory((void*)(entryAddr + 0x28), &val, sizeof(val));
            }
        }

        // --- Use Damage ID (+2C) 4 Bytes - 编辑框/下拉框共存 ---
        {
            uint64_t dmgVal = (uint64_t)读u(0x2C);

            ImGui::Text("%s", T("使用伤害ID:", "Use Damage ID:"));
            ImGui::SameLine(labelW);

            if (HashCombo("##StatusUseDmgID", &dmgVal, 伤害ID, &g_statusUseDamageIdDropdown))
            {
                uint32_t nv = (uint32_t)dmgVal;
                WriteGameMemory((void*)(entryAddr + 0x2C), &nv, sizeof(nv));
            }
        }

        // --- Damage Ignore Avatar Armor (+30) Bit 0 ---
        {
            uint32_t val = 读u(0x30);
            bool bit = (val & 1) != 0;
            ImGui::Text("%s", T("伤害无视护甲:", "Ignore Avatar Armor:"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##StatusIgnoreArmor", &bit))
            {
                uint32_t newVal = bit ? (val | 1) : (val & ~1u);
                WriteGameMemory((void*)(entryAddr + 0x30), &newVal, sizeof(newVal));
            }
        }

        // --- 音效/特效 ID (+50, +54) ---
        // sub_7FFB186584D0 读 +0x50, sub_7FFB18658600 读 +0x54, 两者流程完全相同:
        // 非 0 就拿去 sub_7FFB192156E0 转换后触发一次播放。所以是两个资源 ID。
        {
            uint32_t val = 读u(0x50);
            ImGui::Text("%s", T("效果ID A(+50):", "Effect ID A (+50):"));
            ImGui::SameLine(labelW);
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputScalar("##StatusEffectA", ImGuiDataType_U32, &val))
                WriteGameMemory((void*)(entryAddr + 0x50), &val, sizeof(val));
        }
        {
            uint32_t val = 读u(0x54);
            ImGui::Text("%s", T("效果ID B(+54):", "Effect ID B (+54):"));
            ImGui::SameLine(labelW);
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputScalar("##StatusEffectB", ImGuiDataType_U32, &val))
                WriteGameMemory((void*)(entryAddr + 0x54), &val, sizeof(val));
        }

        // --- 叠加速率 (+60) Float ---
        // sub_7FFB1877B360 拿它跟当前值做 fmaxf, 取所有激活状态里的最大值。
        {
            float val = 读f(0x60);
            ImGui::Text("%s", T("速率(+60):", "Rate (+60):"));
            ImGui::SameLine(labelW);
            ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##StatusRate60", &val, 0.1f, 1.0f, "%.4f"))
                WriteGameMemory((void*)(entryAddr + 0x60), &val, sizeof(val));
        }

        // --- 位字段 (+64) ---
        // 旧代码把这块标在 +0x68, 差 4 字节。实际 IDA 里多处都是 +0x64:
        //   sub_7FFB18658440 / sub_7FFB1877B410 测 bit1, sub_7FFB1877B2E0 测 bit3。
        // bit1 = 参与持续伤害结算(两处都是 bit1 成立才走 sub_7FFB18659E40 施加伤害)。
        {
            uintptr_t fieldAddr = entryAddr + 0x64;
            uint32_t bits = 读u(0x64);

            bool bUnique = (bits & 1) != 0;
            bool bNoSuscept = (bits & 2) != 0;
            bool bAudioMaster = (bits & 4) != 0;
            bool bBlockSprint = (bits & 8) != 0;

            ImGui::Text("%s", T("位0(未知):", "Bit0 (unknown):"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##StatusUnique", &bUnique))
            {
                uint32_t nv = bUnique ? (bits | 1) : (bits & ~1u);
                WriteGameMemory((void*)fieldAddr, &nv, sizeof(nv));
                bits = nv;
            }

            ImGui::Text("%s", T("位1 持续伤害:", "Bit1 Damage Tick:"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##StatusNoSuscept", &bNoSuscept))
            {
                uint32_t nv = bNoSuscept ? (bits | 2) : (bits & ~2u);
                WriteGameMemory((void*)fieldAddr, &nv, sizeof(nv));
                bits = nv;
            }

            ImGui::Text("%s", T("位2(未知):", "Bit2 (unknown):"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##StatusAudioOnly", &bAudioMaster))
            {
                uint32_t nv = bAudioMaster ? (bits | 4) : (bits & ~4u);
                WriteGameMemory((void*)fieldAddr, &nv, sizeof(nv));
                bits = nv;
            }

            ImGui::Text("%s", T("位3 移动限制:", "Bit3 Move Restrict:"));
            ImGui::SameLine(labelW);
            if (ImGui::Checkbox("##StatusBlockSprint", &bBlockSprint))
            {
                uint32_t nv = bBlockSprint ? (bits | 8) : (bits & ~8u);
                WriteGameMemory((void*)fieldAddr, &nv, sizeof(nv));
                bits = nv;
            }
        }
    }
    Render状态配置工具栏();
}


struct DamageFieldInfo {
    const char* nameZh;
    const char* nameEn;
    uint32_t    offset;
    bool        isFloat;  // true=float, false=int32
    bool        isSigned; // only for int32
};
static const DamageFieldInfo g_DamageFieldInfos[] = {
    { "伤害",             "Damage",                0x04, false, true  },
    { "装甲伤害",         "Armor Damage",          0x08, false, true  },
    { "穿透 25度",        "Penetration 25",        0x0C, false, false },
    { "穿透 60度",        "Penetration 60",        0x10, false, false },
    { "穿透 80度",        "Penetration 80",        0x14, false, false },
    { "穿透 90度",        "Penetration 90",        0x18, false, false },
    { "破坏力",           "Demolition",            0x1C, false, false },
    { "力度强度",         "Force Strength",        0x20, false, false },
    { "力度冲量",         "Force Impulse",         0x24, false, false },
    { "元素类型",         "Element Type",          0x28, false, false },
    { "状态效果类型 1",   "Status Effects Type 1", 0x2C, false, false },
    { "状态效果系数 1",   "Status Effect Factor 1", 0x30, true,  false },
    { "状态效果类型 2",   "Status Effects Type 2", 0x34, false, false },
    { "状态效果系数 2",   "Status Effect Factor 2", 0x38, true,  false },
    { "状态效果类型 3",   "Status Effects Type 3", 0x3C, false, false },
    { "状态效果系数 3",   "Status Effect Factor 3", 0x40, true,  false },
    { "状态效果类型 4",   "Status Effects Type 4", 0x44, false, false },
    { "状态效果系数 4",   "Status Effect Factor 4", 0x48, true,  false },
};
static const int g_DamageFieldInfoCount = _countof(g_DamageFieldInfos);

static void RenderDamageEditor()
{
    ModuleInfo mod = GetGameModule();
    if (!mod.base) {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
        return;
    }

    // --- 伤害ID选择器（编辑框/下拉框共存） ---
    float labelW = 120.0f;
    ImGui::Text(T("伤害ID:", "Damage ID:"));
    ImGui::SameLine(labelW);

    uint64_t currentHash = (uint64_t)g_damageEditId;
    float reserveW = 100.0f;
    float itemW = ImGui::GetContentRegionAvail().x - reserveW;
    if (itemW < 100.0f) itemW = 100.0f;

    if (g_damageIdDropdown)
    {
        int currentIdx = -1;
        for (int i = 0; i < (int)伤害ID.size(); i++)
        {
            if (伤害ID[i].hash == currentHash) { currentIdx = i; break; }
        }
        ImGui::SetNextItemWidth(itemW);
        if (ImGui::Combo("##DamageIDCombo", &currentIdx, HashComboGetter, (void*)&伤害ID, (int)伤害ID.size()))
        {
            if (currentIdx >= 0 && currentIdx < (int)伤害ID.size())
            {
                g_damageEditId = (int)伤害ID[currentIdx].hash;
                g_damageEditHash = 伤害ID[currentIdx].hash;
            }
        }
    }
    else
    {
        ImGui::SetNextItemWidth(itemW);
        int tempId = g_damageEditId;
        if (ImGui::InputInt("##DamageIDInput", &tempId, 1, 10))
        {
            if (tempId < 0) tempId = 0;
            g_damageEditId = tempId;
            g_damageEditHash = (uint64_t)tempId;
        }
    }
    ImGui::SameLine();
    ImGui::Checkbox(T("下拉框##DMG", "Dropdown##DMG"), &g_damageIdDropdown);

    // --- 计算基址：从指针表中读取指针 ---
    uintptr_t tableEntry = mod.base + 偏移_伤害修改地址 + (uintptr_t)g_damageEditId * 8;
    uintptr_t entryAddr = 0;

    __try {
        entryAddr = *(uintptr_t*)tableEntry;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        entryAddr = 0;
    }

    if (!entryAddr) {
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请选择要修改的伤害ID获取数据", "Please select a damage ID to modify and retrieve its data"));
        Render伤害配置工具栏();
        return;
    }

    ImGui::Separator();

    // 绘制字段，带 SEH 保护
    __try {
        for (int i = 0; i < g_DamageFieldInfoCount; i++)
        {
            const DamageFieldInfo& fi = g_DamageFieldInfos[i];
            uintptr_t fieldAddr = entryAddr + fi.offset;

            // 标签：跟随语言切换
            ImGui::Text("%s", T(fi.nameZh, fi.nameEn));
            ImGui::SameLine(labelW);

            char label[64];
            snprintf(label, sizeof(label), "##dmged_%d", i);

            // 状态效果类型字段 -> 编辑框/下拉框共存
            bool isStatusType = (i == 10 || i == 12 || i == 14 || i == 16);
            if (isStatusType)
            {
                int stIdx = (i - 10) / 2; // 0,1,2,3
                uint64_t rawVal = *(uint32_t*)fieldAddr;
                uint64_t stVal = rawVal;
                float rsvW = 100.0f;
                float itmW = ImGui::GetContentRegionAvail().x - rsvW;
                if (itmW < 100.0f) itmW = 100.0f;

                if (g_statusTypeDropdown[stIdx])
                {
                    int ci = -1;
                    for (int j = 0; j < (int)状态效果类型ID.size(); j++)
                    {
                        if (状态效果类型ID[j].hash == stVal) { ci = j; break; }
                    }
                    ImGui::SetNextItemWidth(itmW);
                    if (ImGui::Combo(label, &ci, HashComboGetter, (void*)&状态效果类型ID, (int)状态效果类型ID.size()))
                    {
                        if (ci >= 0 && ci < (int)状态效果类型ID.size())
                        {
                            uint32_t nv = (uint32_t)状态效果类型ID[ci].hash;
                            WriteGameMemory((void*)fieldAddr, &nv, sizeof(nv));
                        }
                    }
                }
                else
                {
                    ImGui::SetNextItemWidth(itmW);
                    int tmpV = (int)rawVal;
                    if (ImGui::InputInt(label, &tmpV, 1, 10))
                    {
                        if (tmpV < 0) tmpV = 0;
                        uint32_t nv = (uint32_t)tmpV;
                        WriteGameMemory((void*)fieldAddr, &nv, sizeof(nv));
                    }
                }
                ImGui::SameLine();
                char cbLbl[64];
                snprintf(cbLbl, sizeof(cbLbl), T("下拉框##ST%d", "Dropdown##ST%d"), stIdx);
                ImGui::Checkbox(cbLbl, &g_statusTypeDropdown[stIdx]);
            }
            else if (fi.isFloat)
            {
                float val = *(float*)fieldAddr;
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat(label, &val, 0.1f, 1.0f, "%.4f"))
                {
                    WriteGameMemory((void*)fieldAddr, &val, sizeof(val));
                }
            }
            else if (fi.isSigned)
            {
                int val = *(int32_t*)fieldAddr;
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputInt(label, &val, 1, 100))
                {
                    WriteGameMemory((void*)fieldAddr, &val, sizeof(val));
                }
            }
            else
            {
                uint32_t val = *(uint32_t*)fieldAddr;
                int tmpVal = (int)val;
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputInt(label, &tmpVal, 1, 100))
                {
                    if (tmpVal < 0) tmpVal = 0;
                    uint32_t newVal = (uint32_t)tmpVal;
                    WriteGameMemory((void*)fieldAddr, &newVal, sizeof(newVal));
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败 (可能未进入游戏)", "Failed to read address (may not be in game)"));
    }
    Render伤害配置工具栏();
}

// ========== 人物投掷编辑器 ==========
// throwVal 偏移结构：
struct ThrowFieldInfo {
    const char* nameZh;
    const char* nameEn;
    uint32_t    offset;
    uint8_t     type;  // 0=float, 1=int32, 2=uint32, 3=bool(byte bit0)
};
static const ThrowFieldInfo g_ThrowFieldInfos[] = {
    { "投掷距离最小",     "Throwing Distance Min",          0x00, 0 },
    { "投掷距离最大",     "Throwing Distance Max",          0x04, 0 },
    { "使用角速度",       "Use Angular Velocity",           0x08, 3 },
    { "角速度运动空间",   "Angular Velocity In Motion Space", 0x09, 3 },
    { "自定义角速度最小 X", "Custom Angular Velocity Min-X", 0x0C, 0 },
    { "自定义角速度最小 Y", "Custom Angular Velocity Min-Y", 0x10, 0 },
    { "自定义角速度最小 Z", "Custom Angular Velocity Min-Z", 0x14, 0 },
    { "自定义角速度最大 X", "Custom Angular Velocity Max-X", 0x18, 0 },
    { "自定义角速度最大 Y", "Custom Angular Velocity Max-Y", 0x1C, 0 },
    { "自定义角速度最大 Z", "Custom Angular Velocity Max-Z", 0x20, 0 },
    { "投掷者速度加成",   "Thrower Velocity Addition",      0x38, 0 },
    { "投掷者速度减成",   "Thrower Velocity Subtraction",   0x3C, 0 },
    { "投掷者速度死区",   "Thrower Velocity Deadzone",     0x40, 0 },
    { "粘性?",            "Sticky",                         0x44, 3 },
    { "未知",             "Unknown",                        0x48, 2 },
    { "粘性延迟",         "Sticky Delay",                   0x4C, 0 },
    { "固定粘性角度",     "Fixed Sticky Angle",             0x50, 3 },
    { "调整粘性位置",     "Adjust Stick Position",          0x51, 3 },
    { "是碰撞触发?",      "Is Impact Trigger",              0x52, 3 },
    { "忽略投掷者碰撞触发", "Ignore Thrower Impact Trigger", 0x53, 3 },
    { "交互延迟",         "Interaction Delay",              0x54, 0 },
    { "初始/最大容量",    "Start/Max Capacity",             0x58, 2 },
    { "补充容量上限",     "Refill Amount Cap",              0x5C, 2 },
    { "补充量",           "Refill Amount",                  0x60, 2 },
    { "最大生成数量",     "Max Spawned Amount",             0xA0, 1 },
};
static const int g_ThrowFieldInfoCount = _countof(g_ThrowFieldInfos);

static void RenderPlayerThrow()
{
    ImGui::Checkbox(T("启用投掷编辑", "Enable Player Throw"), &Menu::投掷编辑);
    ImGui::Separator();
    if (!g_玩家投掷指针)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内扔出一个投掷物", "Please throw a throwable item in the game"));
        return;
    }

    uintptr_t throwVal = g_玩家投掷指针;
    if (!throwVal)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("玩家投掷指针为空 (请先进入游戏并启用投掷编辑)", "Pointer is null (enter game and enable first)"));
        return;
    }

    float labelW = 200.0f;
    ImGui::Separator();

    __try
    {
        for (int i = 0; i < g_ThrowFieldInfoCount; i++)
        {
            const ThrowFieldInfo& fi = g_ThrowFieldInfos[i];
            uintptr_t fieldAddr = throwVal + fi.offset;

            ImGui::Text("%s", T(fi.nameZh, fi.nameEn));
            ImGui::SameLine(labelW);

            char label[64];
            snprintf(label, sizeof(label), "##thr_%d", i);

            if (fi.type == 0) // Float
            {
                float val = *(float*)fieldAddr;
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputFloat(label, &val, 0.1f, 1.0f, "%.4f"))
                {
                    WriteGameMemory((void*)fieldAddr, &val, sizeof(val));
                }
            }
            else if (fi.type == 1) // int32 (signed)
            {
                int val = *(int32_t*)fieldAddr;
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputInt(label, &val, 1, 100))
                {
                    WriteGameMemory((void*)fieldAddr, &val, sizeof(val));
                }
            }
            else if (fi.type == 2) // uint32
            {
                uint32_t val = *(uint32_t*)fieldAddr;
                int tmpVal = (int)val;
                ImGui::SetNextItemWidth(-1);
                if (ImGui::InputInt(label, &tmpVal, 1, 10))
                {
                    if (tmpVal < 0) tmpVal = 0;
                    uint32_t newVal = (uint32_t)tmpVal;
                    WriteGameMemory((void*)fieldAddr, &newVal, sizeof(newVal));
                }
            }
            else if (fi.type == 3) // bool/bit0
            {
                uint8_t val = *(uint8_t*)fieldAddr;
                bool b = (val & 1) != 0;
                if (ImGui::Checkbox(label, &b))
                {
                    uint8_t newVal = b ? (val | 1) : (val & ~1);
                    WriteGameMemory((void*)fieldAddr, &newVal, sizeof(newVal));
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败 (可能未进入游戏)", "Failed to read address (may not be in game)"));
    }
}


// ========== 武器属性编辑器 ==========
static void RenderWeaponAttribute()
{
    ImGui::Checkbox(T("修改武器", "Modify Weapon"), &Menu::武器属性);

    if (!Menu::武器属性)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选\"修改武器\"以启用", "Check \"Modify Weapon\" to enable"));
        return;
    }

    uintptr_t p = g_武器属性指针;
    if (!p)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请打开武器仓库,点击武器进行修改", "Please open the weapon depot and click on a weapon to modify it)"));
        return;
    }

    float labelW = 160.0f;
    __try
    {
        // ===== 射速（同一行显示两个编辑框） =====
        // 武器射速() 现为 hook 版, 命中时把源指针写进 g_武器射速指针, 射速在 +8。
        if (g_武器射速指针)
        {
            {
                float* addr = (float*)(g_武器射速指针 + 8);
                float v = *addr;
                ImGui::Text("  %s", T("射速:", "Fire Rate:"));
                ImGui::SameLine(160.0f);
                ImGui::SetNextItemWidth(200.0f);
                if (ImGui::InputFloat("##WeaponFireRate", &v, 0.1f, 1.0f, "%.2f"))
                    WriteGameMemory(addr, &v, sizeof(v));
            }
            ImGui::SameLine();
            if (g_三叉射速指针)
            {
                uintptr_t r15 = *(uintptr_t*)g_三叉射速指针;
                if (r15)
                {
                    int32_t* addr = (int32_t*)(r15 + 0x74);
                    int32_t v = *addr;
                    ImGui::Text("  %s", T("三叉戟射速:", "Trident Rate:"));
                    ImGui::SameLine();
                    ImGui::SetNextItemWidth(200.0f);
                    if (ImGui::InputInt("##WeaponTridentRate", &v, 1, 10))
                        WriteGameMemory(addr, &v, sizeof(v));

                    // 三叉戟模式: r15 + 0x70 写 int32, 默认值是 1 (未勾选), 勾选写 0, 取消写 1
                    ImGui::SameLine();
                    int32_t* mode = (int32_t*)(r15 + 0x70);
                    bool 模式开 = (*mode == 0);
                    if (ImGui::Checkbox(T("三叉戟模式", "Trident Mode"), &模式开))
                    {
                        int32_t mv = 模式开 ? 0 : 1;
                        WriteGameMemory(mode, &mv, sizeof(mv));
                    }
                }
            }
            ImGui::Separator();
        }

        // Damage ID - 使用 HashCombo 支持编辑框/下拉框切换 (读取 g_武器射速指针 + 0)
        if (g_武器射速指针)
        {
            uint32_t* addr = (uint32_t*)(g_武器射速指针 + 0);
            uint64_t dmgVal = (uint64_t)(*addr);
            static bool g_damageIdDropdownLocal = false;
            ImGui::Text("%s", T("伤害ID:", "Damage ID:"));
            ImGui::SameLine(labelW);
            if (HashCombo("##WeaponAttr_DamageID", &dmgVal, 弹道ID, &g_damageIdDropdownLocal))
            {
                uint32_t nv = (uint32_t)dmgVal;
                WriteGameMemory(addr, &nv, sizeof(nv));
            }
        }

        // 发射实体 - 读取 g_武器射速指针 + 0x28 (8字节), 使用空投物品ID下拉
        if (g_武器射速指针)
        {
            uint64_t* addr = (uint64_t*)(g_武器射速指针 + 0x28);
            uint64_t v = *addr;
            static bool g_projectileEntityDropdown = false;
            ImGui::Text("%s", T("发射实体:", "Projectile Entity:"));
            ImGui::SameLine(labelW);
            if (HashCombo("##WeaponAttr_ProjectileEntity", &v, 空投物品ID, &g_projectileEntityDropdown))
            {
                WriteGameMemory(addr, &v, sizeof(v));
            }
        }

        // Damage
        {
            int32_t* addr = (int32_t*)(p + 0x4); int32_t v = *addr;
            ImGui::Text("%s", T("伤害:", "Damage:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Damage", &v, 1, 10)) { WriteGameMemory(addr, &v, sizeof(v)); }
        }

        // Armor Damage
        {
            int32_t* addr = (int32_t*)(p + 0x8); int32_t v = *addr;
            ImGui::Text("%s", T("护甲伤害:", "Armor Damage:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_ArmorDamage", &v, 1, 10)) { WriteGameMemory(addr, &v, sizeof(v)); }
        }

        // Penetration 25°
        {
            uint32_t* addr = (uint32_t*)(p + 0xC); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("穿透 25°:", "Penetration 25°:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Pen25", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        // Penetration 60°
        {
            uint32_t* addr = (uint32_t*)(p + 0x10); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("穿透 60°:", "Penetration 60°:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Pen60", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        // Penetration 80°
        {
            uint32_t* addr = (uint32_t*)(p + 0x14); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("穿透 80°:", "Penetration 80°:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Pen80", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        // Penetration 90°
        {
            uint32_t* addr = (uint32_t*)(p + 0x18); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("穿透 90°:", "Penetration 90°:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Pen90", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        // Demolition
        {
            uint32_t* addr = (uint32_t*)(p + 0x1C); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("爆破:", "Demolition:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Demolition", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        // Force Strength (Stagger)
        {
            uint32_t* addr = (uint32_t*)(p + 0x20); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("硬直力:", "Stagger:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_Stagger", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        // Force Impulse
        {
            uint32_t* addr = (uint32_t*)(p + 0x24); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("冲击力:", "Force Impulse:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##WeaponAttr_ForceImpulse", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        ImGui::Separator();

        // Element Type
        {
            uint32_t* addr = (uint32_t*)(p + 0x28); uint32_t v = *addr; int tv = (int)v;
            ImGui::Text("%s", T("元素类型:", "Element Type:"));
            ImGui::SameLine(labelW);
            static const char* elemItems[] = { "None","Fire","Electricity","Acid","Bleed","Gas" };
            static const char* elemItemsZh[] = { "无","火焰","电击","酸液","流血","毒气" };
            const char** items = g_bLangCN ? elemItemsZh : elemItems;
            ImGui::SetNextItemWidth(-1);
            if (ImGui::Combo("##WeaponAttr_Element", &tv, items, 6)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
        }

        ImGui::Separator();

        // Status Effect pairs (4 pairs)
        for (int i = 0; i < 4; i++)
        {
            uint32_t offsetType = 0x2C + i * 8;
            uint32_t offsetFactor = 0x30 + i * 8;
            char seTitle[64]; snprintf(seTitle, sizeof(seTitle), "Status Effect %d", i + 1);
            char seTitleZh[64]; snprintf(seTitleZh, sizeof(seTitleZh), "状态效果 %d", i + 1);

            if (ImGui::CollapsingHeader(T(seTitleZh, seTitle), ImGuiTreeNodeFlags_DefaultOpen))
            {
                // Status Effect Type - 使用 HashCombo 支持编辑框/下拉框切换
                {
                    uint32_t* addr = (uint32_t*)(p + offsetType); uint64_t dmgVal = (uint64_t)(*addr);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##WeaponAttr_SE_Type_%d", i);
                    ImGui::Text("  %s", T("类型:", "Type:")); ImGui::SameLine(labelW);
                    if (HashCombo(lbl, &dmgVal, 状态效果类型ID, &g_statusTypeDropdown[i]))
                    {
                        uint32_t nv = (uint32_t)dmgVal; WriteGameMemory(addr, &nv, sizeof(nv));
                    }
                }

                // Status Effect Factor
                {
                    float* addr = (float*)(p + offsetFactor); float v = *addr;
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##WeaponAttr_SE_Factor_%d", i);
                    ImGui::Text("  %s", T("系数:", "Factor:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                    if (ImGui::InputFloat(lbl, &v, 0.1f, 1.0f, "%.4f")) { WriteGameMemory(addr, &v, sizeof(v)); }
                }
            }
        }

        ImGui::Separator();

        // ===== 射击模式（可折叠） =====
        if (ImGui::CollapsingHeader(T("射击模式", "Fire Modes"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            uintptr_t w = g_射击模式指针;
            if (w)
            {
                {
                    uint32_t* addr = (uint32_t*)(w + 0x8C); uint32_t v = *addr; int tv = (int)v;
                    ImGui::Text("%s", T("连发数:", "Burst Rounds:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1);
                    if (ImGui::InputInt("##WeaponFireMode_Burst", &tv, 1, 10)) { if (tv < 0) tv = 0; uint32_t nv = (uint32_t)tv; WriteGameMemory(addr, &nv, sizeof(nv)); }
                }

                auto fireModeField = [&](const char* zh, const char* en, uintptr_t off, const char* uid) {
                    int32_t tv = 0; SafeReadInt(w + off, tv);
                    ImGui::Text("%s", T(zh, en));
                    ImGui::SameLine(labelW);
                    ImGui::SetNextItemWidth(-1);
                    if (DrawFireModeCombo(uid, &tv))
                        WriteGameMemory((void*)(w + off), &tv, sizeof(tv));
                };
                fireModeField("主射击模式:", "Primary Firemode:", 0x90, "##WeaponFireMode_Primary");
                fireModeField("副射击模式:", "Secondary Firemode:", 0x94, "##WeaponFireMode_Secondary");
                fireModeField("第三射击模式:", "Tertiary Firemode:", 0x98, "##WeaponFireMode_Tertiary");
                fireModeField("第四射击模式:", "Quaternary Firemode:", 0x9C, "##WeaponFireMode_Quaternary");

                // Infinite Ammo? +0x32C (bit 0)
                {
                    uint32_t* addr = (uint32_t*)(w + 0x32C); uint32_t v = *addr; bool b = (v & 1) != 0;
                    ImGui::Text("%s", T("无限弹药?:", "Infinite Ammo?:"));
                    ImGui::SameLine(labelW);
                    if (ImGui::Checkbox("##WeaponFireMode_InfAmmo", &b))
                    {
                        uint32_t nv = b ? (v | 1) : (v & ~1); WriteGameMemory(addr, &nv, sizeof(nv));
                    }
                }
            }
            else
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("射击模式指针为空 (需要修改武器Hook生效)", "Fire mode ptr null (need Modify Weapon hook active)"));
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}


// ========== 武器交换编辑器 ==========
static void RenderBulletSwapper()
{
    if (ImGui::Checkbox(T("启用实体交换", "Enable Entity Swap"), &Menu::实体交换))
        实体交换(Menu::实体交换);

    ImGui::Separator();
    __try
    {
        ImGui::Text("%s", T("状态:", "Status:"));
        ImGui::SameLine();
        if (Menu::实体交换)
        {
            ImGui::TextColored(ImVec4(0, 1, 0, 1), "%s", T("已启用", "Enabled"));
            ImGui::Spacing();

            if (g_捕获实体)
            {
                uintptr_t 实体 = g_捕获实体;
                uint64_t v = 0;
                __try { v = *(volatile uint64_t*)(实体 + 捕获武器偏移); }
                __except (EXCEPTION_EXECUTE_HANDLER) { v = 0; }

                ImGui::Text("%s", T("当前武器:", "Current Weapon:"));
                ImGui::SameLine(110.0f);
                if (HashCombo("##CurWeapon", &v, 空投物品ID, &g_捕获武器下拉))
                    写入武器(实体, v);   // 写回并记录"已修改", 原值已在 hook 首次捕获时备份

                if (ImGui::Button(T("还原当前", "Restore")))
                    还原武器(实体);
                ImGui::SameLine();
                if (ImGui::Button(T("还原全部", "Restore All")))
                    还原全部武器();
            }
            else
            {
                ImGui::TextDisabled("%s", T("等待捕获... (打开仓库/装备界面)", "Waiting for capture... (open inventory)"));
            }
        }
        else
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "%s",
                T("未启用 (请在游戏作弊中勾选\"实体交换\")", "Disabled (enable Entity Swap in Player Func)"));
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败", "Failed to read address"));
    }
}

// ========== 护盾编辑 ==========
static void RenderShieldEdit()
{
    ImGui::Checkbox(T("启用护盾修改", "Enable Shield Edit"), &Menu::护盾修改);
    ImGui::Separator();

    if (!Menu::护盾修改)
        return;

    if (!g_护盾修改存值)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("护盾指针为空 (进入游戏后关闭并重新勾选)", "Ptr is null (re-toggle after entering game)"));
        return;
    }

    uintptr_t bv = g_护盾修改存值;
    float lw = 200.0f;
    __try
    {
        // ---- 定向护盾 (Directional Shield) 0x000 ----
        if (ImGui::CollapsingHeader(T("定向护盾", "Directional Shield"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            uintptr_t d = bv + 0x000;
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("球体半径:", "Sphere Radius:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_radius", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0x04); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("护盾节点:", "Shield Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ds_node", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x4C); float v = *p; ImGui::Text("%s", T("充能容量:", "Charge Capacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_cap", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x58); float v = *p; ImGui::Text("%s", T("重新充能延迟:", "Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_rchgD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x5C); float v = *p; ImGui::Text("%s", T("破碎后充能延迟:", "Broken Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_brokD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x60); float v = *p; ImGui::Text("%s", T("充能速率:", "Recharge Rate:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_rchgR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x64); float v = *p; ImGui::Text("%s", T("初始充能持续时间:", "Starter Charge Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_stDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t* p = (uint64_t*)(d + 0x78); ImGui::Text("%s", T("视觉球体Hash:", "Visual Sphere Hash:")); ImGui::SameLine(lw); static bool _ds_vis = false; HashCombo("##ds_vis", p, 空投物品ID, &_ds_vis); }
            { uint64_t* p = (uint64_t*)(d + 0x80); ImGui::Text("%s", T("破碎粒子Hash:", "Break Particles Hash:")); ImGui::SameLine(lw); static bool _ds_brk = false; HashCombo("##ds_brk", p, 空投物品ID, &_ds_brk); }
            { uint32_t* p = (uint32_t*)(d + 0x88); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("破碎音效:", "Break Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ds_brkSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x8C); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("在线音效:", "Online Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ds_onlSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("离线启动:", "Start Offline:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_offline", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0xC8); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("上线节点:", "Coming Online Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ds_onNode", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xD4)); ImGui::Text("%s", T("受击反馈类型:", "Hit Effect Type:")); ImGui::SameLine(lw); static bool _ds_hit = false; if (HashCombo("##ds_hit", &dv, 受击反馈类型ID, &_ds_hit)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xD4), &nv, sizeof(nv)); } }
            { uint8_t* p = (uint8_t*)(d + 0xD8); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("造成痛苦:", "Is Inflict Pain?")); ImGui::SameLine(lw); if (ImGui::Checkbox("##ds_pain", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xDC)); ImGui::Text("%s", T("格挡近战类型:", "Block Melee Type:")); ImGui::SameLine(lw); static bool _ds_block = false; if (HashCombo("##ds_block", &dv, 格挡近战ID, &_ds_block)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xDC), &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("护盾透明度:", "Shield Opacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ds_opacity", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xE4)); ImGui::Text("%s", T("护盾颜色阵营:", "Shield Color Faction:")); ImGui::SameLine(lw); static bool _ds_color = false; if (HashCombo("##ds_color", &dv, 颜色ID, &_ds_color)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xE4), &nv, sizeof(nv)); } }
        }

        // ---- 三脚架护盾 (Tripod Shield) 0x148 ----
        if (ImGui::CollapsingHeader(T("三脚架护盾", "Tripod Shield"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            uintptr_t d = bv + 0x148;
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("球体半径:", "Sphere Radius:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_radius", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0x04); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("护盾节点:", "Shield Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ts_node", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x4C); float v = *p; ImGui::Text("%s", T("充能容量:", "Charge Capacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_cap", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x58); float v = *p; ImGui::Text("%s", T("重新充能延迟:", "Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_rchgD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x5C); float v = *p; ImGui::Text("%s", T("破碎后充能延迟:", "Broken Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_brokD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x60); float v = *p; ImGui::Text("%s", T("充能速率:", "Recharge Rate:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_rchgR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x64); float v = *p; ImGui::Text("%s", T("初始充能持续时间:", "Starter Charge Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_stDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t* p = (uint64_t*)(d + 0x78); ImGui::Text("%s", T("视觉球体Hash:", "Visual Sphere Hash:")); ImGui::SameLine(lw); static bool _ts_vis = false; HashCombo("##ts_vis", p, 空投物品ID, &_ts_vis); }
            { uint64_t* p = (uint64_t*)(d + 0x80); ImGui::Text("%s", T("破碎粒子Hash:", "Break Particles Hash:")); ImGui::SameLine(lw); static bool _ts_brk = false; HashCombo("##ts_brk", p, 空投物品ID, &_ts_brk); }
            { uint32_t* p = (uint32_t*)(d + 0x88); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("破碎音效:", "Break Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ts_brkSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x8C); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("在线音效:", "Online Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ts_onlSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("离线启动:", "Start Offline:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_offline", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0xC8); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("上线节点:", "Coming Online Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##ts_onNode", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xD4)); ImGui::Text("%s", T("受击反馈类型:", "Hit Effect Type:")); ImGui::SameLine(lw); static bool _ts_hit = false; if (HashCombo("##ts_hit", &dv, 受击反馈类型ID, &_ts_hit)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xD4), &nv, sizeof(nv)); } }
            { uint8_t* p = (uint8_t*)(d + 0xD8); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("造成痛苦:", "Is Inflict Pain?")); ImGui::SameLine(lw); if (ImGui::Checkbox("##ts_pain", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xDC)); ImGui::Text("%s", T("格挡近战类型:", "Block Melee Type:")); ImGui::SameLine(lw); static bool _ts_block = false; if (HashCombo("##ts_block", &dv, 格挡近战ID, &_ts_block)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xDC), &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("护盾透明度:", "Shield Opacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##ts_opacity", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xE4)); ImGui::Text("%s", T("护盾颜色阵营:", "Shield Color Faction:")); ImGui::SameLine(lw); static bool _ts_color = false; if (HashCombo("##ts_color", &dv, 颜色ID, &_ts_color)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xE4), &nv, sizeof(nv)); } }
        }

        // ---- 护盾生成背包 (Shield Generator Pack) 0x3D8 ----
        if (ImGui::CollapsingHeader(T("护盾生成背包", "Shield Generator Pack"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            uintptr_t d = bv + 0x3D8;
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("球体半径:", "Sphere Radius:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_radius", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0x04); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("护盾节点:", "Shield Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gp_node", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x4C); float v = *p; ImGui::Text("%s", T("充能容量:", "Charge Capacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_cap", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x58); float v = *p; ImGui::Text("%s", T("重新充能延迟:", "Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_rchgD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x5C); float v = *p; ImGui::Text("%s", T("破碎后充能延迟:", "Broken Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_brokD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x60); float v = *p; ImGui::Text("%s", T("充能速率:", "Recharge Rate:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_rchgR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x64); float v = *p; ImGui::Text("%s", T("初始充能持续时间:", "Starter Charge Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_stDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t* p = (uint64_t*)(d + 0x78); ImGui::Text("%s", T("视觉球体Hash:", "Visual Sphere Hash:")); ImGui::SameLine(lw); static bool _gp_vis = false; HashCombo("##gp_vis", p, 空投物品ID, &_gp_vis); }
            { uint64_t* p = (uint64_t*)(d + 0x80); ImGui::Text("%s", T("破碎粒子Hash:", "Break Particles Hash:")); ImGui::SameLine(lw); static bool _gp_brk = false; HashCombo("##gp_brk", p, 空投物品ID, &_gp_brk); }
            { uint32_t* p = (uint32_t*)(d + 0x88); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("破碎音效:", "Break Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gp_brkSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x8C); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("在线音效:", "Online Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gp_onlSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("离线启动:", "Start Offline:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_offline", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0xC8); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("上线节点:", "Coming Online Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gp_onNode", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xD4)); ImGui::Text("%s", T("受击反馈类型:", "Hit Effect Type:")); ImGui::SameLine(lw); static bool _gp_hit = false; if (HashCombo("##gp_hit", &dv, 受击反馈类型ID, &_gp_hit)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xD4), &nv, sizeof(nv)); } }
            { uint8_t* p = (uint8_t*)(d + 0xD8); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("造成痛苦:", "Is Inflict Pain?")); ImGui::SameLine(lw); if (ImGui::Checkbox("##gp_pain", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xDC)); ImGui::Text("%s", T("格挡近战类型:", "Block Melee Type:")); ImGui::SameLine(lw); static bool _gp_block = false; if (HashCombo("##gp_block", &dv, 格挡近战ID, &_gp_block)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xDC), &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("护盾透明度:", "Shield Opacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gp_opacity", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xE4)); ImGui::Text("%s", T("护盾颜色阵营:", "Shield Color Faction:")); ImGui::SameLine(lw); static bool _gp_color = false; if (HashCombo("##gp_color", &dv, 颜色ID, &_gp_color)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xE4), &nv, sizeof(nv)); } }
        }

        // ---- 护盾生成中继器 (Shield Generator Relay) 0x520 ----
        if (ImGui::CollapsingHeader(T("护盾生成中继器", "Shield Generator Relay"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            uintptr_t d = bv + 0x520;
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("球体半径:", "Sphere Radius:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_radius", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0x04); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("护盾节点:", "Shield Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gr_node", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x4C); float v = *p; ImGui::Text("%s", T("充能容量:", "Charge Capacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_cap", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x58); float v = *p; ImGui::Text("%s", T("重新充能延迟:", "Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_rchgD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x5C); float v = *p; ImGui::Text("%s", T("破碎后充能延迟:", "Broken Recharge Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_brokD", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x60); float v = *p; ImGui::Text("%s", T("充能速率:", "Recharge Rate:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_rchgR", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x64); float v = *p; ImGui::Text("%s", T("初始充能持续时间:", "Starter Charge Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_stDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t* p = (uint64_t*)(d + 0x78); ImGui::Text("%s", T("视觉球体Hash:", "Visual Sphere Hash:")); ImGui::SameLine(lw); static bool _gr_vis = false; HashCombo("##gr_vis", p, 空投物品ID, &_gr_vis); }
            { uint64_t* p = (uint64_t*)(d + 0x80); ImGui::Text("%s", T("破碎粒子Hash:", "Break Particles Hash:")); ImGui::SameLine(lw); static bool _gr_brk = false; HashCombo("##gr_brk", p, 空投物品ID, &_gr_brk); }
            { uint32_t* p = (uint32_t*)(d + 0x88); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("破碎音效:", "Break Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gr_brkSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x8C); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("在线音效:", "Online Sound:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gr_onlSnd", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("离线启动:", "Start Offline:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_offline", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0xC8); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("上线节点:", "Coming Online Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##gr_onNode", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xD4)); ImGui::Text("%s", T("受击反馈类型:", "Hit Effect Type:")); ImGui::SameLine(lw); static bool _gr_hit = false; if (HashCombo("##gr_hit", &dv, 受击反馈类型ID, &_gr_hit)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xD4), &nv, sizeof(nv)); } }
            { uint8_t* p = (uint8_t*)(d + 0xD8); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("造成痛苦:", "Is Inflict Pain?")); ImGui::SameLine(lw); if (ImGui::Checkbox("##gr_pain", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xDC)); ImGui::Text("%s", T("格挡近战类型:", "Block Melee Type:")); ImGui::SameLine(lw); static bool _gr_block = false; if (HashCombo("##gr_block", &dv, 格挡近战ID, &_gr_block)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xDC), &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("护盾透明度:", "Shield Opacity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gr_opacity", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint64_t dv = (uint64_t)(*(uint32_t*)(d + 0xE4)); ImGui::Text("%s", T("护盾颜色阵营:", "Shield Color Faction:")); ImGui::SameLine(lw); static bool _gr_color = false; if (HashCombo("##gr_color", &dv, 颜色ID, &_gr_color)) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(d + 0xE4), &nv, sizeof(nv)); } }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}

// ========== 人物状态编辑器 ==========
// climbValue = g_人物状态存值
struct PlayerStatField {
    const char* nameZh;
    const char* nameEn;
    uint32_t    offset;
};

// ---- Speed (0x00 ~ 0x30, 13 fields) ----
static const PlayerStatField g_StatSpeedFields[] = {
    { "卧倒长按时间",      "Hold Stance Button Time For Prone", 0x000 },
    { "后退速度",          "Reversing",                        0x004 },
    { "瞄准移动速度",      "While Aiming",                     0x008 },
    { "行走速度",          "Walk",                             0x00C },
    { "慢跑速度",          "Jog",                              0x010 },
    { "冲刺速度",          "Sprint",                           0x014 },
    { "全力冲刺速度",      "Exerted Sprint",                   0x018 },
    { "蹲姿瞄准速度",      "Crouch Aim",                       0x01C },
    { "蹲姿行走速度",      "Crouch Walk",                      0x020 },
    { "蹲姿慢跑速度",      "Crouch Jog",                       0x024 },
    { "蹲姿冲刺速度",      "Crouch Sprint",                    0x028 },
    { "匍匐速度",          "Prone",                            0x02C },
    { "游泳速度",          "Swim",                             0x030 },
};
#define STAT_SPEED_COUNT _countof(g_StatSpeedFields)

// ---- Stamina (0x34 ~ 0x5C) ----
static const PlayerStatField g_StaminaFields[] = {
    { "冲刺耐力消耗时长",  "Sprint Stamina Decay Duration",    0x034 },
    { "慢跑耐力消耗时长",  "Jog Stamina Decay Duration",       0x038 },
    { "站立耐力回复时间",  "Stamina Recover Time (Stand)",     0x03C },
    { "蹲姿耐力回复时间",  "Stamina Recover Time (Crouch)",    0x040 },
    { "匍匐耐力回复时间",  "Stamina Recover Time (Prone)",     0x044 },
    { "耐力回复延迟",      "Stamina Recover Delay",            0x048 },
    { "跳跃体力消耗",      "Stamina Cost Jump",                0x04C },
    { "闪避体力消耗",      "Stamina Cost Dodge",               0x050 },
    { "滑铲体力消耗",      "Stamina Cost Slide",               0x05C },
};
#define STAMINA_COUNT _countof(g_StaminaFields)

// ---- Turn Speed (0x7C ~ 0x90) ----
static const PlayerStatField g_TurnSpeedFields[] = {
    { "蹲姿转身速度",      "Crouch Turn Speed",                0x07C },
    { "匍匐转身速度",      "Prone Turn Speed",                 0x080 },
    { "慢跑转身速度",      "Jog Turn Speed",                   0x084 },
    { "冲刺转身速度",      "Sprint Turn Speed",                0x088 },
    { "倒地转身速度",      "Downed Turn Speed",                0x08C },
    { "游泳转身速度",      "Swim Turn Speed",                  0x090 },
};
#define TURNSPEED_COUNT _countof(g_TurnSpeedFields)

// ---- Detection / Stealth (0x60~0x70, 0x94, 0x134~0x13C) ----
static const PlayerStatField g_DetectionFields[] = {
    { "跳跃可见度",        "Jump Visibility",                  0x060 },
    { "闪避可见度",        "Dodge Visibility",                 0x064 },
    { "翻越可见度",        "Vault Visibility",                 0x068 },
    { "攀爬可见度",        "Climb Visibility",                 0x06C },
    { "滑铲可见度",        "Slide Visibility",                 0x070 },
    { "冲刺噪音范围",      "Sprint Noise Radius",              0x094 },
    { "站立隐蔽度",        "Stealth (Standing)",               0x134 },
    { "蹲姿隐蔽度",        "Stealth (Crouching)",              0x138 },
    { "匍匐隐蔽度",        "Stealth (Prone)",                  0x13C },
};
#define DETECTION_COUNT _countof(g_DetectionFields)

// ---- Slide (0x98 ~ 0xE4) ----
static const PlayerStatField g_SlideFields[] = {
    { "滑铲进入角度",      "Slide Enter Angle",                0x098 },
    { "滑铲最小进入时长",  "Slide Minimum Enter Duration",     0x09C },
    { "滑铲速度",          "Slide Speed",                      0x0A0 },
    { "滑铲重力",          "Slide Gravity",                    0x0A4 },
    { "滑铲最短时间",      "Slide Minimum Duration",           0x0A8 },
    { "滑铲退出角度",      "Slide Exit Angle",                 0x0AC },
    { "退出所需时长",      "Slide Duration to Exit",           0x0B0 },
    { "上行最小角度",      "Slowed Movement Min Angle (Uphill)",    0x0B4 },
    { "上行最大角度",      "Slowed Movement Max Angle (Uphill)",    0x0B8 },
    { "上行速度倍率",      "Speed Multiplier (Uphill)",             0x0BC },
    { "下行最小角度",      "Slowed Movement Min Angle (Downhill)",  0x0C0 },
    { "下行最大角度",      "Slowed Movement Max Angle (Downhill)",  0x0C4 },
    { "下行速度倍率",      "Speed Multiplier (Downhill)",           0x0C8 },
    { "斜坡角度检测",      "Slope Angle Check",                0x0CC },
    { "平地滑行时长",      "Slide Flat Duration",              0x0D0 },
    { "平地滑行速度",      "Slide Flat Speed",                 0x0D4 },
    { "上行滑行时长",      "Slide Uphill Duration",            0x0D8 },
    { "上行滑行速度",      "Slide Uphill Speed",               0x0DC },
    { "下行滑行时长",      "Slide Downhill Duration",          0x0E0 },
    { "下行滑行速度",      "Slide Downhill Speed",             0x0E4 },
};
#define SLIDE_COUNT _countof(g_SlideFields)

// ---- Climb (0x100 ~ 0x120) ----
static const PlayerStatField g_ClimbFields[] = {
    { "最小掉落高度",      "Min Height Falling",               0x100 },
    { "攀爬高度 X",        "Climb Height X",                   0x104 },
    { "攀爬高度 Y",        "Climb Height Y",                   0x108 },
    { "攀爬前进 X",        "Climb Forward X",                  0x10C },
    { "攀爬前进 Y",        "Climb Forward Y",                  0x110 },
    { "自动跨步高度",      "Auto Step Height",                 0x118 },
    { "自动跨步冷却",      "Auto Step Cooldown",               0x11C },
    { "攀爬速度",          "Climb Speed",                      0x120 },
};
#define CLIMB_COUNT _countof(g_ClimbFields)

// ---- Throw (0x124 ~ 0x130) ----
static const PlayerStatField g_ThrowFields[] = {
    { "短投角度",          "Short Throw Angle",                0x124 },
    { "短投力度",          "Short Throw Power",                0x128 },
    { "长投角度",          "Long Throw Angle",                 0x12C },
    { "长投力度",          "Long Throw Power",                 0x130 },
};
#define THROW_COUNT _countof(g_ThrowFields)

// ---- Slow Modifiers / Dirt (0x140 ~ 0x150) ----
static const PlayerStatField g_SlowModFields[] = {
    { "减速移速门槛",      "Move Speed Requirement",           0x140 },
    { "站立减速倍率",      "Slow Mod (Standing)",              0x144 },
    { "蹲姿减速倍率",      "Slow Mod (Crouching)",             0x148 },
    { "匍匐减速倍率",      "Slow Mod (Prone)",                 0x14C },
    { "滑铲减速倍率",      "Slow Mod (Slide)",                 0x150 },
};
#define SLOWMOD_COUNT _countof(g_SlowModFields)

// ---- Player State sections: stride 0x34, 8 entries (id 1..7 + 致命出血) ----
// 2026-09 活体 dump (g_人物状态存值): 每档 0x34
//   +00 qword  效果/哈希 (正常/轻伤为 0, 后面几档是非 float)
//   +08 int32  档位编号 1..7
//   +0C float  门槛
//   +10/+14/+18  第一人称 / 开镜 / 第三人称 切换倍率 (随伤势 1.0..1.6)
//   +1C/+20/+24  第一人称 / 开镜 / 第三人称 后坐力倍率 (默认 1.0)
//   +28 float  准星摆动
//   +2C qword  附加引用 (前三档为 0)
// 旧 UI 从 +00 起连续读 8 个 float, 门槛/开镜切换读到哈希, 开镜后坐力读到切换倍率。
struct PStateSection {
    const char* nameZh;
    const char* nameEn;
    uint32_t    baseOffset;
};
static const PStateSection g_PStateSections[] = {
    { "正常",       "Normal",                  0x180 },
    { "轻伤(不慎)", "Inconsiderable Injury",   0x1B4 },
    { "低伤",       "Low Injury",              0x1E8 },
    { "中伤",       "Medium Injury",           0x21C },
    { "高伤",       "High Injury",             0x250 },
    { "受伤",       "Injured",                 0x284 },
    { "大出血",     "Hemorrhage",              0x2B8 },
    { "致命出血",   "Critical Hemorrhage",     0x2EC },
};
#define PSTATE_SECTION_COUNT _countof(g_PStateSections)
static const PlayerStatField g_PStateFields[] = {
    { "门槛",               "Threshold",                        0x0C },
    { "第一人称切换倍率",   "Swap Multiplier (First Person)",   0x10 },
    { "开镜切换倍率",       "Swap Multiplier (Scoped)",         0x14 },
    { "第三人称切换倍率",   "Swap Multiplier (Third Person)",   0x18 },
    { "第一人称后坐力倍率", "Recoil Multiplier (First Person)", 0x1C },
    { "开镜后坐力倍率",     "Recoil Multiplier (Scoped)",       0x20 },
    { "第三人称后坐力倍率", "Recoil Multiplier (Third Person)", 0x24 },
    { "准星摆动速度",       "Sway Interp Speed",                0x28 },
};
#define PSTATE_FIELD_COUNT _countof(g_PStateFields)

// ---- Self Heal (0x338 ~ 0x344) ----
static const PlayerStatField g_SelfHealFields[] = {
    { "自愈持续时间",       "Self Heal Duration",              0x338 },
    { "自愈衰减等待时间",   "Self Heal Decay Wait Time",       0x33C },
    { "自愈衰减速率",       "Self Heal Decay Rate",            0x340 },
    { "自愈取消伤害",       "Self Heal Cancel Damage",         0x344 },
};
#define SELFHEAL_COUNT _countof(g_SelfHealFields)

// ---- Ragdoll & Misc (0x348 ~ 0x368) ----
static const PlayerStatField g_RagdollFields[] = {
    { "布娃娃伤害速度下限", "Ragdoll Damage Velocity Lower",   0x348 },
    { "布娃娃伤害速度上限", "Ragdoll Damage Velocity Upper",   0x34C },
    { "布娃娃最低伤害",     "Ragdoll Damage Min",              0x350 },
    { "布娃娃最高伤害",     "Ragdoll Damage Max",              0x354 },
    { "布娃娃雪地伤害修正", "Ragdoll Damage Snow Modifier",   0x358 },
    { "最小瞄准时间",       "Min Aim Duration",                0x35C },
    { "最大瞄准时间",       "Max Aim Duration",                0x360 },
    { "最小开火准备时间",   "Min Fire Ready Duration",         0x364 },
    { "最大开火准备时间",   "Max Fire Ready Duration",         0x368 },
};
#define RAGDOLL_COUNT _countof(g_RagdollFields)

// ---- Stim (使用同一基址 climbValue, 偏移 +0x30 ~ +0x38) ----
static const PlayerStatField g_StimFields[] = {
    { "携带上限",     "Start Capacity",   0x30 },
    { "补给装填量",   "Refill Amount",    0x34 },
    { "最大携带量",   "Max Capacity",     0x38 },
};
#define STIM_COUNT _countof(g_StimFields)

// ---- 通用渲染辅助（headerLabel 已通过 T() 提前翻译）----
static void RenderStatSection(const char* headerLabel, uintptr_t baseAddr,
    const PlayerStatField* fields, int count, float quarterW)
{
    if (!ImGui::CollapsingHeader(headerLabel, ImGuiTreeNodeFlags_DefaultOpen))
        return;
    for (int i = 0; i < count; i++)
    {
        const PlayerStatField& fi = fields[i];
        uintptr_t addr = baseAddr + fi.offset;
        char label[32];
        snprintf(label, sizeof(label), "##pst_%s_%d", headerLabel, i);

        float val = *(float*)addr;
        ImGui::Text("%s", T(fi.nameZh, fi.nameEn));
        ImGui::SameLine(220.0f);
        ImGui::SetNextItemWidth(quarterW);
        if (ImGui::InputFloat(label, &val, 0.1f, 1.0f, "%.4f"))
            WriteGameMemory((void*)addr, &val, sizeof(val));
    }
}

static void RenderPlayerStats()
{
    ImGui::Checkbox(T("启用人物状态", "Enable Player Stats"), &Menu::人物状态);
    ImGui::Separator();
    if (!g_人物状态存值)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请移动人物获取数据", "Move the character to acquire data"));
        return;
    }

    uintptr_t climbValue = g_人物状态存值;
    uintptr_t stimValue = g_人物状态存值;  // Stim独立基址默认同climbValue（后续可单独Hook赋值）
    float quarterW = ImGui::GetContentRegionAvail().x * 0.25f;
    ImGui::Separator();

    __try
    {
        // ---- 按用户顺序：Speed / Climb / Stamina / Turn Speed / Detection/Stealth / Throw / Slow Modifiers / Slide / Player State 8种 / Self Heal / Ragdoll & Misc / Stim ----
        RenderStatSection(T("速度", "Speed"), climbValue, g_StatSpeedFields, STAT_SPEED_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("攀爬", "Climb"), climbValue, g_ClimbFields, CLIMB_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("耐力", "Stamina"), climbValue, g_StaminaFields, STAMINA_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("转身速度", "Turn Speed"), climbValue, g_TurnSpeedFields, TURNSPEED_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("侦测/隐蔽", "Detection/Stealth"), climbValue, g_DetectionFields, DETECTION_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("投掷", "Throw"), climbValue, g_ThrowFields, THROW_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("减速(泥地)", "Slow Modifiers (Dirt)"), climbValue, g_SlowModFields, SLOWMOD_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("滑铲", "Slide"), climbValue, g_SlideFields, SLIDE_COUNT, quarterW);
        ImGui::Spacing();

        // ---- Player State: 每个状态单独折叠框（无父级嵌套）----
        for (int s = 0; s < PSTATE_SECTION_COUNT; s++)
        {
            const PStateSection& sec = g_PStateSections[s];
            if (ImGui::CollapsingHeader(T(sec.nameZh, sec.nameEn), ImGuiTreeNodeFlags_DefaultOpen))
            {
                for (int f = 0; f < PSTATE_FIELD_COUNT; f++)
                {
                    const PlayerStatField& fi = g_PStateFields[f];
                    uintptr_t addr = climbValue + sec.baseOffset + fi.offset;
                    char label[32];
                    snprintf(label, sizeof(label), "##psf_%d_%d", s, f);

                    float val = *(float*)addr;
                    ImGui::Text("  %s", T(fi.nameZh, fi.nameEn));
                    ImGui::SameLine(220.0f);
                    ImGui::SetNextItemWidth(quarterW);
                    if (ImGui::InputFloat(label, &val, 0.1f, 1.0f, "%.4f"))
                        WriteGameMemory((void*)addr, &val, sizeof(val));
                }
            }
        }
        ImGui::Spacing();

        RenderStatSection(T("自愈", "Self Heal"), climbValue, g_SelfHealFields, SELFHEAL_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("布娃娃/杂项", "Ragdoll & Misc"), climbValue, g_RagdollFields, RAGDOLL_COUNT, quarterW);
        ImGui::Spacing();

        RenderStatSection(T("刺激剂", "Stim"), stimValue, g_StimFields, STIM_COUNT, quarterW);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败 (可能未进入游戏)", "Failed to read address (may not be in game)"));
    }
}


// ========== 生命恢复编辑器 ==========
static void RenderHpRegen()
{
    bool en = Menu::生命恢复;
    if (ImGui::Checkbox(T("启用生命恢复", "Enable HP Regen"), &en))
    {
        Menu::生命恢复 = en;
        生命恢复(en);
    }
    if (!en) ImGui::BeginDisabled();

    uintptr_t base = g_生命恢复指针;

    // base+0x00 存的是玩家HP结构的指针，需再解一层才能读当前HP
    // base+0x08 = 恢复阈值 (直接int32)
    // base+0x0C = 恢复速率 (直接int32)
    // base+0x14 = 最大HP   (直接int32)
    int32_t curHp = 0, thresh = 1, rate = 1, maxHp = 150;
    uintptr_t hpPtr = 0;
    if (base)
    {
        memcpy(&hpPtr,  (void*)(base + 0x00), sizeof(uintptr_t));
        if (hpPtr) memcpy(&curHp, (void*)(hpPtr + 0x00), 4);
        memcpy(&thresh, (void*)(base + 0x08), 4);
        memcpy(&rate,   (void*)(base + 0x0C), 4);
        memcpy(&maxHp,  (void*)(base + 0x14), 4);
    }

    ImGui::Text(T("当前HP", "Current HP")); ImGui::SameLine(180);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputInt("##hpCur", &curHp, 1, 10) && hpPtr)
        WriteGameMemory((void*)(hpPtr + 0x00), &curHp, 4);

    ImGui::Text(T("恢复阈值", "Regen Threshold")); ImGui::SameLine(180);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputInt("##hpThresh", &thresh, 1, 10) && base)
        WriteGameMemory((void*)(base + 0x08), &thresh, 4);

    ImGui::Text(T("恢复速率", "HP Regen Rate")); ImGui::SameLine(180);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputInt("##hpRate", &rate, 1, 10) && base)
        WriteGameMemory((void*)(base + 0x0C), &rate, 4);

    ImGui::Text(T("最大HP", "Set Max Health")); ImGui::SameLine(180);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputInt("##hpMax", &maxHp, 1, 10) && base)
        WriteGameMemory((void*)(base + 0x14), &maxHp, 4);

    if (!en) ImGui::EndDisabled();
}

// ========== 装备改装 (军械/头盔/盔甲/披风) ==========
static void RenderGearEdit()
{
    // 每行: [开关] [- 编辑框 +] | [开关] [- 编辑框 +]
    // uint32 装备 ID, 输入即生效, 旁边 +/- 按钮步进 1
    auto 一行 = [](const char* lbl, bool& enFlag, void(*setter)(bool),
                   const 装备Hook状态& st, const char* idDec)
    {
        bool e = enFlag;
        if (ImGui::Checkbox(lbl, &e)) setter(e);
        ImGui::SameLine();
        uintptr_t pField = st.存值地址 ? *(uintptr_t*)st.存值地址 : 0;
        if (!pField) ImGui::BeginDisabled();
        uint32_t v = pField ? *(uint32_t*)pField : 0;
        uint32_t step = 1, stepFast = 100;
        ImGui::SetNextItemWidth(180);
        if (ImGui::InputScalar(idDec, ImGuiDataType_U32, &v,
                               &step, &stepFast, "%u"))
        {
            if (pField) WriteGameMemory((void*)pField, &v, sizeof(uint32_t));
        }
        if (!pField) ImGui::EndDisabled();
    };

    一行(T("军械修改", "Arm Edit"),    Menu::军械修改, 军械修改, g_军械Hook, "##armDec");
    ImGui::SameLine(360);
    一行(T("头盔修改", "Helmet Edit"), Menu::头盔修改, 头盔修改, g_头盔Hook, "##helmDec");

    一行(T("盔甲修改", "Armor Edit"),  Menu::盔甲修改, 盔甲修改, g_盔甲Hook, "##armorDec");
    ImGui::SameLine(360);
    一行(T("披风修改", "Cape Edit"),   Menu::披风修改, 披风修改, g_披风Hook, "##capeDec");
}

// ========== 人物速度编辑器 ==========
// spd_label 偏移：
static const FieldDesc g_SpeedFields[] = {
    { "玩家倍率",       "Player Multiplier",          0x00, FT_FLOAT },
    { "飞船上玩家倍率", "Player Multiplier On Ship",  0x04, FT_FLOAT },
    { "SEAF速度倍率",     "Exosuit Multiplier",         0x08, FT_FLOAT },
    { "外骨骼倍率",       "Enemy Multiplier",           0x0C, FT_FLOAT },
    { "平民倍率",       "Civilian Multiplier",        0x10, FT_FLOAT },
    { "敌人倍率",       "Soldier Multiplier",         0x14, FT_FLOAT },
};
static const int g_SpeedFieldCount = _countof(g_SpeedFields);

// ========== 自由行走 (按键累加式位移) ==========
static void RenderFreeWalk()
{
    ImGui::Checkbox(T("启用自由行走", "Enable Free Walk"), &g_自由行走);
    ImGui::Separator();
    if (!g_自由行走)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("自由行走未启用", "Free Walk not enabled"));
        return;
    }
    if (!g_人物存值地址)
    {
        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
            T("等待人物坐标 hook...", "Waiting for player hook..."));
    }

    // 6 个方向: 名称 / 步进指针 / 热键指针 / 录制索引
    struct Row { const char* zh; const char* en; float* step; int* key; int idx; };
    Row rows[6] = {
        { "上升", "Up",      &g_自由行走步进_上, &g_自由行走键_上, 0 },
        { "下降", "Down",    &g_自由行走步进_下, &g_自由行走键_下, 1 },
        { "前进", "Forward", &g_自由行走步进_前, &g_自由行走键_前, 2 },
        { "后退", "Back",    &g_自由行走步进_后, &g_自由行走键_后, 3 },
        { "左移", "Left",    &g_自由行走步进_左, &g_自由行走键_左, 4 },
        { "右移", "Right",   &g_自由行走步进_右, &g_自由行走键_右, 5 },
    };

    float labelW = 110.0f;
    for (int i = 0; i < 6; i++)
    {
        Row& r = rows[i];
        ImGui::PushID(r.idx);

        ImGui::Text("%s", T(r.zh, r.en));
        ImGui::SameLine(labelW);

        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputFloat("##step", r.step, 1.0f, 10.0f, "%.1f");
        ImGui::SameLine();

        char btn[48];
        if (g_自由行走录制 == r.idx)
            snprintf(btn, sizeof(btn), "%s", T("请按键...", "Press..."));
        else if (*r.key == 0)
            snprintf(btn, sizeof(btn), "%s", T("绑定", "Bind"));
        else
            snprintf(btn, sizeof(btn), T("热键:%s", "Key:%s"), MenuHotkeyName(*r.key));
        if (ImGui::Button(btn))
            g_自由行走录制 = (g_自由行走录制 == r.idx) ? -1 : r.idx;

        // 已绑定时给个清除按钮
        if (*r.key != 0 && g_自由行走录制 != r.idx)
        {
            ImGui::SameLine();
            if (ImGui::SmallButton(T("清除", "Clear"))) *r.key = 0;
        }

        ImGui::PopID();
    }

    // 瞬移到准星 (无步进, 仅热键)
    ImGui::Separator();
    ImGui::Text("%s", T("瞬移到准星", "Teleport to Crosshair"));
    ImGui::SameLine(110.0f);
    {
        char btn[48];
        if (g_自由行走录制 == 6)
            snprintf(btn, sizeof(btn), "%s", T("请按键...", "Press..."));
        else if (g_自由行走键_准星 == 0)
            snprintf(btn, sizeof(btn), "%s", T("绑定", "Bind"));
        else
            snprintf(btn, sizeof(btn), T("热键:%s", "Key:%s"), MenuHotkeyName(g_自由行走键_准星));
        if (ImGui::Button(btn))
            g_自由行走录制 = (g_自由行走录制 == 6) ? -1 : 6;
        if (g_自由行走键_准星 != 0 && g_自由行走录制 != 6)
        {
            ImGui::SameLine();
            if (ImGui::SmallButton(T("清除##cross", "Clear##cross"))) g_自由行走键_准星 = 0;
        }
    }

// 录制逻辑: 基线边沿检测, 同一按键先从其它方向解绑
    static bool 录制基线[256] = {};
    static bool 录制基线已设 = false;
    if (g_自由行走录制 < 0)
    {
        录制基线已设 = false;
    }
    else if (!录制基线已设)
    {
        for (int vk = 0; vk < 256; vk++)
            录制基线[vk] = (GetAsyncKeyState(vk) & 0x8000) != 0;
        录制基线已设 = true;
    }
    else
    {
        // 索引: 0-5方向, 6准星
        int* keys[7] = { &g_自由行走键_上, &g_自由行走键_下, &g_自由行走键_前,
                         &g_自由行走键_后, &g_自由行走键_左, &g_自由行走键_右,
                         &g_自由行走键_准星 };
        for (int vk = 0x08; vk <= 0xFE; vk++)
        {
            bool 现按 = (GetAsyncKeyState(vk) & 0x8000) != 0;
            if (!现按) { 录制基线[vk] = false; continue; }
            if (录制基线[vk]) continue;
            if (vk == VK_ESCAPE) { g_自由行走录制 = -1; break; }
            // 解绑其它功能的相同键
            for (int j = 0; j < 7; j++)
                if (keys[j] && j != g_自由行走录制 && *keys[j] == vk) *keys[j] = 0;
            if (g_自由行走录制 >= 0 && g_自由行走录制 < 7 && keys[g_自由行走录制])
                *keys[g_自由行走录制] = vk;
            g_自由行走录制 = -1;
            break;
        }
    }
}

static void RenderPlayerSpeed()
{
    ImGui::Checkbox(T("启用人物速度", "Enable Player Speed"), &Menu::人物速度);
    ImGui::Separator();
    if (!Menu::人物速度)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("人物速度功能未启用", "Player Speed not enabled"));
        return;
    }

    SpeedData* spd = &g_速度数据;
    float labelW = 180.0f;
    float fifthW = ImGui::GetContentRegionAvail().x * 0.2f;
    ImGui::Separator();

    __try
    {
        for (int i = 0; i < g_SpeedFieldCount; i++)
        {
            const FieldDesc& fd = g_SpeedFields[i];
            float* p = (float*)((uintptr_t)spd + fd.offset);

            ImGui::Text("%s", T(fd.nameZh, fd.nameEn));
            ImGui::SameLine(labelW);

            char label[32];
            snprintf(label, sizeof(label), "##spd_%d", i);

            float val = *p;
            ImGui::SetNextItemWidth(fifthW);
            if (ImGui::InputFloat(label, &val, 0.1f, 1.0f, "%.2f"))
            {
                WriteGameMemory(p, &val, sizeof(val));
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败", "Failed to read address"));
    }
}

// ========== 护甲词条(被动)编辑器 ==========
// passiveValue 偏移结构：
static const FieldDesc g_PassiveBonusFields[] = {
    { "被动加成ID",     "Passive Bonus ID",       0x00, FT_UINT32 },
    { "名称ID",         "Name ID",                0x04, FT_UINT32 },
    { "图标ID",         "Icon ID",                0x08, FT_UINT64 },
    { "修饰符集",       "Modifier Set",           0x10, FT_UINT16 },
    { "修饰符数量",     "Modifiers Amount",       0x18, FT_UINT32 },
};
static const int g_PassiveBonusFieldCount = _countof(g_PassiveBonusFields);

#define PASSIVE_MODIFIER_BASE   0x38
#define PASSIVE_MODIFIER_STRIDE 16
#define PASSIVE_MODIFIER_COUNT  14

static void RenderPassiveBonus()
{
    ImGui::Checkbox(T("启用护甲词条", "Enable Passive Bonus"), &Menu::开启修改);
    ImGui::Separator();
    if (!g_护甲词条)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在武器仓库选择要修改的武器", "Please select the weapon to modify in the weapon depot"));
        return;
    }

    uintptr_t passiveValue = g_护甲词条;
    if (!passiveValue)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("护甲词条指针为空 (请先进入游戏并启用护甲词条)", "Pointer is null (enter game and enable first)"));
        return;
    }

    float labelW = 180.0f;
    float quarterW = ImGui::GetContentRegionAvail().x * 0.25f;
    ImGui::Separator();
    ImGui::TextColored(ImVec4(0, 1, 1, 1), "%s", T("=== 基础信息 ===", "=== Basic Info ==="));

    __try
    {
        // --- 基础字段 ---
        // 被动加成ID → 词条被动加成ID 下拉框
        {
            uint64_t val = (uint64_t)(*(uint32_t*)(passiveValue + 0x00));
            bool ch = false;
            ImGui::Text("%s", T("被动加成ID:", "Passive Bonus ID:"));
            ImGui::SameLine(labelW);
            if (HashCombo("##pb_bonus", &val, 词条被动加成ID, &g_passiveBonusDropdown, quarterW))
                ch = true;
            if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(passiveValue + 0x00), &nv, sizeof(nv)); }
        }
        // 名称ID → 词条名称ID 下拉框
        {
            uint64_t val = (uint64_t)(*(uint32_t*)(passiveValue + 0x04));
            bool ch = false;
            ImGui::Text("%s", T("名称ID:", "Name ID:"));
            ImGui::SameLine(labelW);
            if (HashCombo("##pb_name", &val, 词条名称ID, &g_passiveNameDropdown, quarterW))
                ch = true;
            if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(passiveValue + 0x04), &nv, sizeof(nv)); }
        }
        // 图标ID → 词条图标ID 下拉框 (uint64)
        {
            uint64_t val = *(uint64_t*)(passiveValue + 0x08);
            bool ch = false;
            ImGui::Text("%s", T("图标ID:", "Icon ID:"));
            ImGui::SameLine(labelW);
            if (HashCombo("##pb_icon", &val, 词条图标ID, &g_passiveIconDropdown, quarterW))
                ch = true;
            if (ch) { WriteGameMemory((void*)(passiveValue + 0x08), &val, sizeof(val)); }
        }
        // 修饰符集 (2 Bytes) → 词条修饰符ID 下拉框
        {
            uint64_t val = (uint64_t)(*(uint16_t*)(passiveValue + 0x10));
            bool ch = false;
            ImGui::Text("%s", T("修饰符集:", "Modifier Set:"));
            ImGui::SameLine(labelW);
            if (HashCombo("##pb_modset", &val, 词条修饰符ID, &g_passiveTypeDropdown, quarterW))
                ch = true;
            if (ch) { uint16_t nv = (uint16_t)val; WriteGameMemory((void*)(passiveValue + 0x10), &nv, sizeof(nv)); }
        }
        // 修饰符数量
        {
            uint32_t* pAmount = (uint32_t*)(passiveValue + 0x18);
            int amount = (int)*pAmount;
            ImGui::Text("%s", T("修饰符数量:", "Modifiers Amount:"));
            ImGui::SameLine(labelW);
            ImGui::SetNextItemWidth(quarterW);
            if (ImGui::InputInt("##pb_amt", &amount, 1, 10))
            {
                if (amount < 0) amount = 0;
                if (amount > 14) amount = 14;
                uint32_t nv = (uint32_t)amount;
                WriteGameMemory((void*)pAmount, &nv, sizeof(nv));
            }
        }

        // --- 修饰符列表 (根据修饰符数量动态显示折叠框) ---
        int modAmount = (int)(*(uint32_t*)(passiveValue + 0x18));
        if (modAmount > 14) modAmount = 14;
        if (modAmount < 0) modAmount = 0;

        ImGui::Spacing();
        ImGui::Separator();

        for (int m = 0; m < modAmount; m++)
        {
            uintptr_t modBase = passiveValue + PASSIVE_MODIFIER_BASE + (uintptr_t)m * PASSIVE_MODIFIER_STRIDE;

            char secLabel[32];
            snprintf(secLabel, sizeof(secLabel), T("修饰符 %d", "Modifier %d"), m + 1);

            if (ImGui::CollapsingHeader(secLabel, ImGuiTreeNodeFlags_DefaultOpen))
            {
                // Modifier Stat ID → 词条类型ID 下拉框
                {
                    uint64_t val = (uint64_t)(*(uint32_t*)(modBase + 0x00));
                    bool ch = false;
                    ImGui::Text("%s", T("Stat ID:", "Stat ID:"));
                    ImGui::SameLine(labelW);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##pb_m%d_val", m);
                    if (HashCombo(lbl, &val, 词条类型ID, &g_passiveModValueDropdown[m], quarterW))
                        ch = true;
                    if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(modBase + 0x00), &nv, sizeof(nv)); }
                }
                // Modifier Type → 词条倍率ID 下拉框 (0=Set,1=Add,2=Multiply,3=Time)
                {
                    uint64_t val = (uint64_t)(*(uint32_t*)(modBase + 0x04));
                    bool ch = false;
                    ImGui::Text("%s", T("修饰符类型:", "Modifier Type:"));
                    ImGui::SameLine(labelW);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##pb_m%d_type", m);
                    if (HashCombo(lbl, &val, 词条倍率ID, &g_passiveModTypeDropdown[m], quarterW))
                        ch = true;
                    if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(modBase + 0x04), &nv, sizeof(nv)); }
                }
                // Multiplier (Float)
                {
                    float val = *(float*)(modBase + 0x08);
                    ImGui::Text("%s", T("被动倍率:", "Passive Multiplier:"));
                    ImGui::SameLine(labelW);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##pb_m%d_mult", m);
                    ImGui::SetNextItemWidth(quarterW);
                    if (ImGui::InputFloat(lbl, &val, 0.1f, 1.0f, "%.4f"))
                        WriteGameMemory((void*)(modBase + 0x08), &val, sizeof(val));
                }
                // Description ID → 词条描述ID 下拉框
                {
                    uint64_t val = (uint64_t)(*(uint32_t*)(modBase + 0x0C));
                    bool ch = false;
                    ImGui::Text("%s", T("描述ID:", "Description ID:"));
                    ImGui::SameLine(labelW);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##pb_m%d_desc", m);
                    if (HashCombo(lbl, &val, 词条描述ID, &g_passiveModDescDropdown[m], quarterW))
                        ch = true;
                    if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(modBase + 0x0C), &nv, sizeof(nv)); }
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败 (可能未进入游戏)", "Failed to read address (may not be in game)"));
    }
}


// ========== 武器配件编辑器 ==========
// weaponCustom_val 偏移结构：9个配件槽, 每个8字节 (Type 4B + Customization ID 4B)
struct AccessorySlot {
    const char* nameZh;
    const char* nameEn;
    uint32_t    offset;
};
static const AccessorySlot g_WeaponAccessorySlots[] = {
    { "无",           "None",             0x00 },
    { "下挂",         "Underbarrel",      0x08 },
    { "光学瞄具",     "Optics",           0x10 },
    { "涂装",         "PaintScheme",      0x18 },
    { "枪口",         "Muzzle",           0x20 },
    { "弹匣",         "Magazine",         0x28 },
    { "弹药类型",     "AmmoType",         0x30 },
    { "备用弹药",     "AmmoTypeAlternate",0x38 },
    { "内部改装",     "Internals",        0x40 },
};
#define ACCESSORY_SLOT_COUNT _countof(g_WeaponAccessorySlots)

// ========== 传感器编辑 (Sensor Eye Component Editor) ==========
// 每个传感器独立条目, 同名特征码共享扫描结果
// 结果索引映射: g_传感器表[i] 取扫描结果的第 g_传感器结果索引[i] 个
static std::vector<BatchPattern> g_传感器表 = {
    { "P-92 Warrant",                SIG_传感器_P92,   {}, {}, 0, 0, 0 },
    { "FAF-14 Spear",                SIG_传感器_矛黄蜂, {}, {}, 0, 0, 0 },
    { "StA-X3 W.A.S.P. Launcher",   SIG_传感器_矛黄蜂, {}, {}, 0, 0, 0 },
    { "AX/FLAM-75 \"Guard Dog\" Hot Dog",  SIG_传感器_无人机, {}, {}, 0, 0, 0 },
    { "AX/TX-13 \"Guard Dog\" Dog Breath", SIG_传感器_无人机, {}, {}, 0, 0, 0 },
    { "AX/AR-23 \"Guard Dog\"",            SIG_传感器_无人机, {}, {}, 0, 0, 0 },
    { "AX/LAS-5 \"Guard Dog\" Rover",      SIG_传感器_无人机, {}, {}, 0, 0, 0 },
    { "AX/ARC-3 \"Guard Dog\" K-9",        SIG_传感器_无人机, {}, {}, 0, 0, 0 },
    { "A/G-16 Gatling Sentry",          SIG_传感器_支援, {}, {}, 0, 0, 0 },
    { "A/MG-43 Machine Gun Sentry",     SIG_传感器_支援, {}, {}, 0, 0, 0 },
    { "A/AC-8 Autocannon Sentry",       SIG_传感器_机炮, {}, {}, 0, 0, 0 },
    { "A/MLS-4X Rocket Sentry",         SIG_传感器_火箭, {}, {}, 0, 0, 0 },
    { "A/FLAM-40 Flame Sentry",         SIG_传感器_火焰, {}, {}, 0, 0, 0 },
    { "A/LAS-98 Laser Sentry",          SIG_传感器_激光哨, {}, {}, 0, 0, 0 },
    { "Armed Resupply Pod (AR-23)",     SIG_传感器_补给, {}, {}, 0, 0, 0 },
    { "A/M-12 Mortar Sentry",           SIG_传感器_迫击, {}, {}, 0, 0, 0 },
    { "A/M-23 EMS Mortar Sentry",       SIG_传感器_迫击, {}, {}, 0, 0, 0 },
    { "A/ARC-3 Tesla Tower",            SIG_传感器_特斯拉, {}, {}, 0, 0, 0 },
};
// 每个条目取扫描结果的第几个 (Spear共用结果:条目1取[0],条目2取[1]; 无人机:条目3-7取[2][3][4][8][9])
static const int g_传感器结果索引[] = { 0, 0, 1, 2, 3, 4, 8, 9 };
static volatile LONG g_传感器扫描状态 = 0;  // 0=未扫, 1=扫描中, 2=完成

// 扫描后拆分共享结果 (同名特征码只扫一次, 结果分发给各条目)
static void 传感器结果拆分()
{
    // 矛黄蜂: 条目1扫到2个结果, 条目1取[0], 条目2取[1]
    if (g_传感器表.size() >= 3 && g_传感器表[1].results.size() >= 2) {
        g_传感器表[1].results = { g_传感器表[1].results[0] };
        g_传感器表[2].results = { g_传感器表[2].results[1] };
    }
    // 无人机: 条目3扫到10个结果, 分发到条目3-7
    if (g_传感器表.size() >= 8 && g_传感器表[3].results.size() >= 10) {
        auto& src = g_传感器表[3].results;
        g_传感器表[3].results = { src[2] };
        g_传感器表[4].results = { src[3] };
        g_传感器表[5].results = { src[4] };
        g_传感器表[6].results = { src[8] };
        g_传感器表[7].results = { src[9] };
    }
    // 支援: 条目8扫到6个结果, 条目8取[2], 条目9取[5]
    if (g_传感器表.size() >= 10 && g_传感器表[8].results.size() >= 6) {
        auto& src = g_传感器表[8].results;
        g_传感器表[8].results = { src[2] };
        g_传感器表[9].results = { src[5] };
    }
    // 机炮: 条目10扫到2个结果, 取[1]
    if (g_传感器表.size() >= 11 && g_传感器表[10].results.size() >= 2) {
        g_传感器表[10].results = { g_传感器表[10].results[1] };
    }
    // 迫击: 条目15扫到3个结果, 条目15取[0], 条目16取[1]
    if (g_传感器表.size() >= 17 && g_传感器表[15].results.size() >= 3) {
        auto& src = g_传感器表[15].results;
        g_传感器表[15].results = { src[0] };
        g_传感器表[16].results = { src[1] };
    }
}

// 后台扫描线程
static DWORD WINAPI 传感器扫描线程(LPVOID)
{
    // 去重扫描: 只扫唯一特征码, 同名特征码只在第一个条目扫
    std::vector<BatchPattern> 扫描表;
    const char* lastSig = "";
    for (size_t i = 0; i < g_传感器表.size(); ++i) {
        if (g_传感器表[i].pattern != lastSig) {
            扫描表.push_back(g_传感器表[i]);
            lastSig = g_传感器表[i].pattern.c_str();
        }
    }
    批量扫描全内存(扫描表);
    // 结果回填: 去重扫描的结果复制到对应条目
    size_t si = 0;
    lastSig = "";
    for (size_t i = 0; i < g_传感器表.size(); ++i) {
        if (g_传感器表[i].pattern != lastSig) {
            if (si < 扫描表.size()) g_传感器表[i].results = 扫描表[si].results;
            lastSig = g_传感器表[i].pattern.c_str();
            si++;
        }
    }
    // 第二遍: 同特征码的后续条目从第一条目复制结果
    for (size_t i = 1; i < g_传感器表.size(); ++i) {
        if (g_传感器表[i].pattern == g_传感器表[i-1].pattern)
            g_传感器表[i].results = g_传感器表[i-1].results;
    }
    传感器结果拆分();
    for (auto& s : g_传感器表) { s.result = s.results.size()>0 ? s.results[0] : 0; s.result2 = s.results.size()>1 ? s.results[1] : 0; }
    InterlockedExchange(&g_传感器扫描状态, 2);
    return 0;
}

// 画一个传感器的字段编辑器(结构统一, bv=组件基址)
// 读取全部基于本地副本 buf, 不直接解引用游戏内存; 写入走 WriteGameMemory(已 __try 兜底)
static void 画传感器字段(uintptr_t bv, const char* pfx)
{
    float lw = 170.0f;
    char id[64];

    // 先把整个结构(0x2C字节)安全拷到本地, UI 全部基于本地副本, 避免直接解引用游戏内存崩溃
    uint8_t buf[0x30] = {0};
    if (!安全拷贝内存(buf, (const void*)bv, 0x2C))
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取地址失败 (地址已失效, 请重新扫描)", "Failed to read address (stale, please rescan)"));
        return;
    }

    auto Ff = [&](uintptr_t off, const char* cn, const char* en, const char* tag) {
        float v = *(float*)(buf + off);
        ImGui::Text("%s", T(cn, en)); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
        snprintf(id, sizeof(id), "##%s_%s", pfx, tag);
        if (ImGui::InputFloat(id, &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory((void*)(bv + off), &v, sizeof(v));
    };

    Ff(0x00, "距离:", "Distance:", "dist");
    Ff(0x04, "周边距离(-1=用距离):", "Peripheral Dist (-1=Distance):", "peri");
    Ff(0x08, "背后距离(-1=用距离):", "Back Dist (-1=Distance):", "back");
    Ff(0x0C, "水平角度:", "Angle Horizontal:", "angh");
    Ff(0x10, "垂直角度:", "Angle Vertical:", "angv");
    { uint32_t v = *(uint32_t*)(buf + 0x14); ImGui::Text("%s", T("视线节点:", "Sight Node:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); snprintf(id, sizeof(id), "##%s_node", pfx); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory((void*)(bv + 0x14), &v, sizeof(v)); }
    { uint8_t bvv = buf[0x18]; bool b = (bvv != 0); ImGui::Text("%s", T("用视线节点定向:", "Use Sight Node For Dir:")); ImGui::SameLine(lw); snprintf(id, sizeof(id), "##%s_usenode", pfx); if (ImGui::Checkbox(id, &b)) { uint8_t nv = b ? 1 : 0; WriteGameMemory((void*)(bv + 0x18), &nv, sizeof(nv)); } }
    {
        // 每个折叠框独立的 dropdown 状态, 用 pfx 解析索引 (seX_Y → X*4+Y)
        static bool g_rayDD[16] = {};
        static bool g_eyeDD[16] = {};
        int ddIdx = ((pfx[2] - '0') << 2) | (pfx[4] - '0');
        if (ddIdx < 0 || ddIdx >= 16) ddIdx = 0;
        { uint64_t dv = (uint64_t)(*(uint32_t*)(buf + 0x1C)); ImGui::Text("%s", T("射线模板:", "Vision Raycast Template:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); snprintf(id, sizeof(id), "##%s_ray", pfx); if (HashCombo(id, &dv, 射线模版ID, &g_rayDD[ddIdx])) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(bv + 0x1C), &nv, sizeof(nv)); } }
        { uint64_t dv = (uint64_t)(*(uint32_t*)(buf + 0x20)); ImGui::Text("%s", T("眼睛类型:", "Eye Type:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); snprintf(id, sizeof(id), "##%s_eye", pfx); if (HashCombo(id, &dv, 眼睛类型ID, &g_eyeDD[ddIdx])) { uint32_t nv = (uint32_t)dv; WriteGameMemory((void*)(bv + 0x20), &nv, sizeof(nv)); } }
    }
    Ff(0x24, "忽略植被内距离:", "Ignore Inside Foliage Dist:", "ignf");
    Ff(0x28, "植被内距离:", "Inside Foliage Dist:", "insf");
}

// ========== 武器编辑 (移植自 HD2WeaponEditor) ==========
// 武器编辑状态定义在 保存配置.h (供配置回调访问), 此处 extern 引用
extern uint64_t g_we_当前hash;
extern 武器编辑::弹丸数据 g_we_proj;
extern 武器编辑::弹匣数据 g_we_mag;
extern bool g_we_有弹丸, g_we_有弹匣;
static void Render武器配置工具栏();   // 定义在 保存配置.h

// 渲染一张武器子表 (后坐力/装填): 按 group 断行, 即改即写。
// 表未解析或该武器在此表内没有条目时, 只显示原因, 不画输入框。
static void Render武器子表(const char* title, const WeaponSubTable& tbl,
    const WeapFieldDesc* fields, int count, uint64_t hash, float fw)
{
    if (!ImGui::CollapsingHeader(title)) return;

    ImGui::PushID(title);
    if (!tbl.ok) {
        ImGui::TextDisabled(T("(特征码未命中, 表参数未解析)", "(signature not found)"));
        ImGui::PopID();
        return;
    }
    uintptr_t entry = LookupWeaponSubEntry(tbl, hash);
    if (!entry) {
        ImGui::TextDisabled(T("(该武器在此表中无条目, 或表未分配: 需进入关卡)",
            "(no entry for this weapon, or table unallocated: enter a mission)"));
        ImGui::PopID();
        return;
    }

    auto writeAt = [&](uint16_t off, const void* data, size_t n) {
        WriteGameMemory((void*)(entry + off), data, n);
        // 当前装备的就是这把枪时, 实例是表条目的拷贝, 表改了实例不会跟着变。
        if (g_射击模式表指针 && g_射击模式表指针 == entry && g_射击模式指针)
            WriteGameMemory((void*)(g_射击模式指针 + off), data, n);
    };

    for (int i = 0; i < count; i++)
    {
        const WeapFieldDesc& fd = fields[i];
        uintptr_t a = entry + fd.off;
        ImGui::PushID(i);
        ImGui::Text("%s", T(fd.zh, fd.en));
        ImGui::SameLine(200.0f);
        ImGui::SetNextItemWidth(fw);
        if (fd.type == FT_FLOAT) {
            float v = 0.0f;
            SafeReadFloat(a, v);
            if (ImGui::InputFloat("##v", &v, 0.1f, 1.0f, "%.3f"))
                writeAt(fd.off, &v, sizeof(v));
        }
        else if (fd.type == FT_BOOL) {
            uint8_t b = 0;
            SafeReadByte(a, b);
            bool on = (b != 0);
            if (ImGui::Checkbox("##v", &on)) {
                uint8_t nb = on ? 1 : 0;
                writeAt(fd.off, &nb, sizeof(nb));
            }
        }
        else if (fd.type == FT_FIREMODE) {
            int32_t v = 0;
            SafeReadInt(a, v);
            if (DrawFireModeCombo("##v", &v))
                writeAt(fd.off, &v, sizeof(v));
        }
        else if (fd.type == FT_NOISETEMPLATE) {
            int32_t v = 0;
            SafeReadInt(a, v);
            uint64_t hv = (uint64_t)(uint32_t)v;
            static bool noiseDropdown = true;
            if (HashCombo("##v", &hv, 支援武器噪声模版ID, &noiseDropdown, fw)) {
                v = (int32_t)(uint32_t)hv;
                writeAt(fd.off, &v, sizeof(v));
            }
        }
        else {
            int32_t v = 0;
            SafeReadInt(a, v);
            if (ImGui::InputInt("##v", &v))
                writeAt(fd.off, &v, sizeof(v));
        }
        ImGui::PopID();
    }
    ImGui::PopID();
}

static void RenderWeaponEditor()
{
    static uint64_t we_选中hash = 0;       // 武器哈希值 (下拉/输入)
    static bool     we_下拉 = true;
    static bool     we_弹头ID下拉 = true, we_弹头Hash下拉 = true;

    // --- 武器哈希值: 下拉(空投物品ID) 或 手动输入 hashId ---
    ImGui::Text("%s", T("武器哈希值", "Weapon Hash"));
    ImGui::SameLine(110.0f);
    HashCombo("##WeaponEditSel", &we_选中hash, 空投物品ID, &we_下拉);

    // 选中/输入变化即自动读取
    if (we_选中hash != g_we_当前hash)
    {
        g_we_当前hash = we_选中hash;
        g_we_有弹丸 = (g_we_当前hash != 0) && 武器编辑::读弹丸(g_we_当前hash, g_we_proj);
        g_we_有弹匣 = (g_we_当前hash != 0) && 武器编辑::读弹匣(g_we_当前hash, g_we_mag);
    }

    float fw = 200.0f;

    // 哈希=0 时只显示提示, 但配置工具栏始终显示(末尾)
    if (g_we_当前hash == 0)
    {
        ImGui::TextDisabled(T("(输入/选择武器哈希值以编辑)", "(enter/select weapon hash to edit)"));
        Render武器配置工具栏();
        return;
    }

    // --- 弹丸/弹匣: 优先走特征码表, 失败才回退旧的 DataManager 路径 ---
    InitWeaponSubTables();
    uintptr_t projEntry = LookupWeaponSubEntry(g_tblProj, g_we_当前hash);
    uintptr_t magEntry  = LookupWeaponSubEntry(g_tblMag,  g_we_当前hash);

    // --- 弹丸数据 (即改即写) ---
    ImGui::Separator();
    ImGui::TextColored(ImVec4(0.6f, 0.8f, 1, 1), "%s", T("弹丸数据", "Projectile"));
    if (projEntry)
    {
        // 特征码路径: 直接按 F_PROJ 的偏移读写条目, 不经过 g_we_proj 缓存
        int32_t bulletId = 0; SafeReadInt(projEntry + 0x00, bulletId);
        float   fireRate = 0.0f; SafeReadFloat(projEntry + 0x08, fireRate);
        uint64_t entProj = 0; 安全读内存(&entProj, projEntry + 0x28, sizeof(entProj));

        ImGui::Text("%s", T("弹头ID", "Projectile ID")); ImGui::SameLine(110.0f);
        uint64_t bid = (uint64_t)(uint32_t)bulletId;
        if (HashCombo("##we_bid", &bid, 弹道ID, &we_弹头ID下拉))
        { int32_t nv = (int32_t)bid; WriteGameMemory((void*)(projEntry + 0x00), &nv, sizeof(nv)); }

        ImGui::Text("%s", T("射击速度", "Fire Rate")); ImGui::SameLine(110.0f);
        ImGui::SetNextItemWidth(fw);
        if (ImGui::InputFloat("##we_fr", &fireRate, 1.0f, 10.0f, "%.2f"))
            WriteGameMemory((void*)(projEntry + 0x08), &fireRate, sizeof(fireRate));

        // 实体弹头: main.cpp 里是 u64 (+0x28), 旧代码拆成 类型+哈希 两个字段是错的
        ImGui::Text("%s", T("实体弹头", "Entity Projectile")); ImGui::SameLine(110.0f);
        if (HashCombo("##we_ph", &entProj, 空投物品ID, &we_弹头Hash下拉))
            WriteGameMemory((void*)(projEntry + 0x28), &entProj, sizeof(entProj));
    }
    else if (g_we_有弹丸)
    {
        // 回退路径 (旧 DataManager 表): 特征码没命中时才用
        ImGui::Text("%s", T("弹道ID", "Ballistic ID")); ImGui::SameLine(110.0f);
        uint64_t bid = (uint64_t)(uint32_t)g_we_proj.bulletId;
        if (HashCombo("##we_bid", &bid, 弹道ID, &we_弹头ID下拉))
        { g_we_proj.bulletId = (int32_t)bid; 武器编辑::写弹丸(g_we_当前hash, g_we_proj); }

        ImGui::Text("%s", T("射击速度", "Fire Rate")); ImGui::SameLine(110.0f);
        ImGui::SetNextItemWidth(fw);
        if (ImGui::InputFloat("##we_fr", &g_we_proj.fireRate, 1.0f, 10.0f, "%.2f"))
            武器编辑::写弹丸(g_we_当前hash, g_we_proj);

        ImGui::Text("%s", T("实体弹头类型", "Entity Type")); ImGui::SameLine(110.0f);
        ImGui::SetNextItemWidth(fw);
        if (ImGui::InputInt("##we_et", &g_we_proj.entityType))
            武器编辑::写弹丸(g_we_当前hash, g_we_proj);

        ImGui::Text("%s", T("弹道实体哈希值", "Proj Entity Hash")); ImGui::SameLine(110.0f);
        uint64_t ph = (uint64_t)g_we_proj.hashId;
        if (HashCombo("##we_ph", &ph, 空投物品ID, &we_弹头Hash下拉))
        { g_we_proj.hashId = (int64_t)ph; 武器编辑::写弹丸(g_we_当前hash, g_we_proj); }
    }
    else ImGui::TextDisabled(T("(无弹丸数据: 该武器无条目, 或表未分配需进关卡)",
        "(no projectile data: no entry, or table unallocated)"));

    // --- 弹匣数据 (即改即写) ---
    ImGui::Separator();
    ImGui::TextColored(ImVec4(0.6f, 0.8f, 1, 1), "%s", T("弹匣数据", "Magazine"));
    if (magEntry)
    {
        // magEntry 已含 extra=0x88, 所以这里偏移从 0 起
        static const struct { const char* zh; const char* en; uint32_t off; } magF[] = {
            { "弹夹容量",     "Capacity",         0x00 },
            { "初始弹夹数量", "Initial Clips",    0x04 },
            { "补充弹夹数量", "Refill Clips",     0x08 },
            { "最大弹夹数量", "Max Clips",        0x0C },
            { "换弹阀值",     "Reload Threshold", 0x10 },
        };
        ImGui::PushID("MagSig");
        for (int i = 0; i < 5; i++)
        {
            int32_t v = 0; SafeReadInt(magEntry + magF[i].off, v);
            ImGui::SetNextItemWidth(fw);
            if (ImGui::InputInt(T(magF[i].zh, magF[i].en), &v))
                WriteGameMemory((void*)(magEntry + magF[i].off), &v, sizeof(v));
        }
        ImGui::PopID();
    }
    else if (g_we_有弹匣)
    {
        bool ch = false;
        ImGui::SetNextItemWidth(fw); ch |= ImGui::InputInt(T("弹匣容量", "Capacity"), &g_we_mag.capacity);
        ImGui::SetNextItemWidth(fw); ch |= ImGui::InputInt(T("初始弹匣数量", "Initial Clips"), &g_we_mag.initialClips);
        ImGui::SetNextItemWidth(fw); ch |= ImGui::InputInt(T("补充弹匣数量", "Refill Clips"), &g_we_mag.refillClips);
        ImGui::SetNextItemWidth(fw); ch |= ImGui::InputInt(T("最大弹匣数量", "Max Clips"), &g_we_mag.maxClips);
        ImGui::SetNextItemWidth(fw); ch |= ImGui::InputInt(T("换弹阈值", "Reload Threshold"), &g_we_mag.reloadThreshold);
        if (ch) 武器编辑::写弹匣(g_we_当前hash, g_we_mag);
    }
    else ImGui::TextDisabled(T("(无弹匣数据: 该武器无条目, 或表未分配需进关卡)",
        "(no magazine data: no entry, or table unallocated)"));

    // --- 后坐力/散布/人体工学/其他/武器装填: 各自一个折叠框 (即改即写) ---
    ImGui::Separator();
    Render武器子表(T("后坐力", "Recoil"),
        g_tblRecoil, g_Fields后坐力, _countof(g_Fields后坐力), g_we_当前hash, fw);
    Render武器子表(T("散布", "Spread"),
        g_tblRecoil, g_Fields散布, _countof(g_Fields散布), g_we_当前hash, fw);
    Render武器子表(T("人体工学", "Ergonomics"),
        g_tblRecoil, g_Fields人体工学, _countof(g_Fields人体工学), g_we_当前hash, fw);
    Render武器子表(T("武器装填", "Reload"),
        g_tblReload, g_ReloadFields, g_ReloadFieldCount, g_we_当前hash, fw);
    Render武器子表(T("其他", "Misc"),
        g_tblRecoil, g_Fields其他, _countof(g_Fields其他), g_we_当前hash, fw);

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render武器配置工具栏();
}


static void Render传感器配置工具栏();
static void RenderSensorEditor()
{
    // DLL 加载后自动开启: 进入面板即触发一次后台扫描 (无需手动勾选开关)
    if (InterlockedCompareExchange(&g_传感器扫描状态, 1, 0) == 0)
    {
        HANDLE h = CreateThread(nullptr, 0, 传感器扫描线程, nullptr, 0, nullptr);
        if (h) CloseHandle(h);
    }

    LONG st = g_传感器扫描状态;
    if (st == 1)
    {
        ImGui::TextColored(ImVec4(1, 0.85f, 0.2f, 1), T("扫描中, 请稍候...", "Scanning, please wait..."));
        return;
    }

    ImGui::TextColored(ImVec4(0.6f, 0.8f, 0.6f, 1), T("扫描完成", "Scan complete"));

    for (size_t i = 0; i < g_传感器表.size(); ++i)
    {
        BatchPattern& s = g_传感器表[i];
        if (s.results.empty())
        {
            if (ImGui::CollapsingHeader(s.name.c_str()))
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("未找到 (装备后重新扫描)", "Not found (equip & rescan)"));
            continue;
        }
        ImGui::PushID((int)i);
        if (ImGui::CollapsingHeader(s.name.c_str()))
        {
            char pfx[24]; snprintf(pfx, sizeof(pfx), "se%zu", i);
            画传感器字段(s.results[0], pfx);
        }
        ImGui::PopID();
    }

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render传感器配置工具栏();
}


// ========== 武器配件编辑器 ==========
static void RenderWeaponAccessory()
{
    ImGui::Checkbox(T("启用武器配件", "Enable Weapon Accessory"), &Menu::武器配件);
    ImGui::Separator();
    uintptr_t weaponCustom_val = g_武器配件指针;
    if (!weaponCustom_val)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("武器配件指针为空 (请先进入游戏并启用武器配件)", "Pointer is null (enter game and enable first)"));
        return;
    }

    float labelW = 180.0f;
    float quarterW = ImGui::GetContentRegionAvail().x * 0.25f;
    ImGui::Separator();

    __try
    {
        for (int i = 0; i < ACCESSORY_SLOT_COUNT; i++)
        {
            const AccessorySlot& slot = g_WeaponAccessorySlots[i];
            if (ImGui::CollapsingHeader(T(slot.nameZh, slot.nameEn), ImGuiTreeNodeFlags_DefaultOpen))
            {
                // Type → 武器配件类型ID 下拉框
                {
                    uint64_t val = (uint64_t)(*(uint32_t*)(weaponCustom_val + slot.offset + 0));
                    bool ch = false;
                    ImGui::Text("  %s", T("类型:", "Type:"));
                    ImGui::SameLine(labelW);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##wc_%d_type", i);
                    if (HashCombo(lbl, &val, 武器配件类型ID, &g_weaponTypeDropdown[i], quarterW))
                        ch = true;
                    if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(weaponCustom_val + slot.offset + 0), &nv, sizeof(nv)); }
                }
                // Customization ID → 武器配件自定义ID 下拉框
                {
                    uint64_t val = (uint64_t)(*(uint32_t*)(weaponCustom_val + slot.offset + 4));
                    bool ch = false;
                    ImGui::Text("  %s", T("自定义ID:", "Customization ID:"));
                    ImGui::SameLine(labelW);
                    char lbl[64]; snprintf(lbl, sizeof(lbl), "##wc_%d_cust", i);
                    if (HashCombo(lbl, &val, 武器配件自定义ID, &g_weaponCustDropdown[i], quarterW))
                        ch = true;
                    if (ch) { uint32_t nv = (uint32_t)val; WriteGameMemory((void*)(weaponCustom_val + slot.offset + 4), &nv, sizeof(nv)); }
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败 (可能未进入游戏)", "Failed to read address (may not be in game)"));
    }
}

// ========== 健康组件编辑器 ==========
static void RenderHealthComponent()
{
    // 自动解析查找函数地址 (无需开关; 进入菜单即确保就绪)
    if (!g_健康组件.查找函数)
    {
        Menu::健康组件 = true;
        健康组件(true);
    }

    if (!g_健康组件.查找函数)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("查找函数未就绪 (请进入游戏后重试)", "Find-func not ready (enter game and retry)"));
        return;
    }

    // 目标实体哈希: 用户选择/输入要编辑的实体
    float labelW = 160.0f;
    ImGui::Text("%s", T("目标实体哈希:", "Target Entity Hash:")); ImGui::SameLine(labelW);
    {
        static bool dropdown = false;
        HashCombo("##hp_target", &g_健康组件.目标哈希, 空投物品ID, &dropdown);
    }

    // 用目标哈希查询健康组件地址
    uintptr_t hp = 健康组件_查询(g_健康组件.目标哈希);
    g_健康组件.组件地址 = hp;
    if (!hp)
    {
        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
            T("未查到该实体 (哈希无效或实体不存在)", "Entity not found (invalid hash or not present)"));
        Render生命配置工具栏();
        return;
    }

    // 校验地址可读
    __try { volatile int32_t test = *(int32_t*)(hp + 0); (void)test; }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("指针无效", "Invalid ptr"));
        return;
    }

    __try
    {
        // ===== 基础字段 =====
        if (ImGui::CollapsingHeader(T("基础字段", "Base Fields"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            // 剩下所有字段从 hpPtr 读取（hpPtr 已 = l_entityHP+10，偏移从0开始）
            { int32_t* p = (int32_t*)(hp + 0x00); int32_t  v = *p; ImGui::Text("%s", T("生命值:", "Health:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##hp_health", &v, 1, 100)) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x04); float    v = *p; ImGui::Text("%s", T("生命变化率:", "Health Changerate:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_hc", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { bool* p = (bool*)(hp + 0x08); bool     v = *p; ImGui::Text("%s", T("生命变化率禁用:", "Health Changerate Disabled:")); ImGui::SameLine(labelW); if (ImGui::Checkbox("##hp_hcd", &v)) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x0C); float    v = *p; ImGui::Text("%s", T("生命变化率冷却:", "Health Changerate Cooldown:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_hcc", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { int32_t* p = (int32_t*)(hp + 0x10); int32_t  v = *p; ImGui::Text("%s", T("再生段数:", "Regeneration Segments:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##hp_rs", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x14); float    v = *p; ImGui::Text("%s", T("再生变化率:", "Regeneration Changerate:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_rc", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { int32_t* p = (int32_t*)(hp + 0x18); int32_t  v = *p; ImGui::Text("%s", T("体质:", "Constitution:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##hp_const", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x1C); float    v = *p; ImGui::Text("%s", T("体质变化率:", "Constitution Changerate:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_cc", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { bool* p = (bool*)(hp + 0x20); bool     v = *p; ImGui::Text("%s", T("体质变化率交互:", "Constitution Changerate Interactions:")); ImGui::SameLine(labelW); if (ImGui::Checkbox("##hp_cci", &v)) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x24); float    v = *p; ImGui::Text("%s", T("区域流血变化率:", "Zone Bleedout Changerate:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_zbc", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { int32_t* p = (int32_t*)(hp + 0x28); int32_t  v = *p; ImGui::Text("%s", T("单位大小:", "Unit Size:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##hp_us", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v)); }
            {
                float* p = (float*)(hp + 0x2C); float vf = *p;
                uint64_t uv = (uint64_t)(int32_t)vf;
                ImGui::Text("%s", T("单位质量:", "Unit Mass:")); ImGui::SameLine(labelW);
                static bool umDropdown = false;
                if (HashCombo("##hp_um", &uv, 生命组件质量ID, &umDropdown))
                {
                    vf = (float)(int32_t)uv;
                    WriteGameMemory(p, &vf, sizeof(vf));
                }
            }
            { int32_t* p = (int32_t*)(hp + 0x30); int32_t  v = *p; ImGui::Text("%s", T("击杀分数:", "Kill Score:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##hp_ks", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x34); float    v = *p; ImGui::Text("%s", T("晃动倍率:", "Sway Multiplier:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_sm", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(hp + 0x38); float    v = *p; ImGui::Text("%s", T("移动速度倍率:", "Move Speed Multiplier:")); ImGui::SameLine(labelW); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_msm", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        }

        // ===== 伤害区域 =====
        if (ImGui::CollapsingHeader(T("伤害区域", "Damage Zones")))
        {
            // ===== 元素伤害（独立 try 避免崩溃导致后续区域不显示）=====
            __try
            {
                float elw = 120.0f;
                static bool seDropdown[4] = { false };
                for (int ei = 0; ei < 4; ei++)
                {
                    uint32_t eBase = (uint32_t)HP_ELEM + ei * 8;
                    ImGui::PushID(ei);
                    {
                        uint32_t* p = (uint32_t*)(hp + eBase);
                        uint64_t uv = *p;
                        ImGui::Text(T("状态效果 #%d:", "Status Effect #%d:"), ei + 1); ImGui::SameLine(elw);
                        if (HashCombo("##setype", &uv, 状态效果类型ID, &seDropdown[ei]))
                        {
                            uint32_t nv = (uint32_t)uv;
                            WriteGameMemory(p, &nv, sizeof(nv));
                        }
                    }
                    {
                        float* p = (float*)(hp + eBase + 4);
                        float v = *p;
                        ImGui::Text(T("倍率 #%d:", "Multiplier #%d:"), ei + 1); ImGui::SameLine(elw + 30); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputFloat("##mult", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v));
                    }
                    ImGui::PopID();
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("  元素伤害读取失败 (偏移过大)", "  Status effect reads failed (offset too large)"));
            }
        }

        // ===== 所有区域 =====
        if (ImGui::CollapsingHeader(T("所有区域 (0~38)", "All Zones (0~38)")))
        {
            for (int zi = 0; zi <= HP_ZONE_MAX; zi++)
            {
                uintptr_t zptr = 生命区域基址(hp, zi);
                char zt[64];
                snprintf(zt, sizeof(zt), "%s #%d", T("区域", "Zone"), zi);
                if (ImGui::CollapsingHeader(zt))
                {
                    // 每个区域独立 try，避免一个异常导致所有区域被跳过
                    __try
                    {
                        ImGui::Indent();
                        float zlw = 220.0f;
                        {
                            uint32_t* p = (uint32_t*)(zptr + 0x00); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text("%s", T("区域名称:", "Damage Zone Name:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_name", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }

                        {
                            float* p = (float*)(zptr + 0x5C); float v = *p;
                            ImGui::Text("%s", T("伤害倍率:", "Damage Multiplier:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputFloat("##zone_dm", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            float* p = (float*)(zptr + 0x60); float v = *p;
                            ImGui::Text("%s", T("伤害倍率 DPS:", "Damage Multiplier DPS:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputFloat("##zone_dmdps", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            float* p = (float*)(zptr + 0x64); float v = *p;
                            ImGui::Text("%s", T("耐久抗性:", "Projectile Durable Resistance:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputFloat("##zone_pdr", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            int32_t* p = (int32_t*)(zptr + 0x68); int32_t v = *p;
                            ImGui::Text("%s", T("护甲:", "Armor:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_armor", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0x6C); bool v = *p;
                            ImGui::Text("%s", T("护甲角度检查:", "Armor Angle Check:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_aac", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            int32_t* p = (int32_t*)(zptr + 0x70); int32_t v = *p;
                            ImGui::Text("%s", T("最大护甲:", "Max Armor:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_ma", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0x74); bool v = *p;
                            ImGui::Text("%s", T("自身忽略护甲:", "Ignore Armor On Self:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_iaos", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            int32_t* p = (int32_t*)(zptr + 0x78); int32_t v = *p;
                            ImGui::Text("%s", T("区域生命值:", "Zone Health:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_health", &v, 1, 100)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            int32_t* p = (int32_t*)(zptr + 0x7C); int32_t v = *p;
                            ImGui::Text("%s", T("区域体质:", "Zone Constitution:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_const", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0x80); bool v = *p;
                            ImGui::Text("%s", T("不朽:", "Immortal:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_imm", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0x84); bool v = *p;
                            ImGui::Text("%s", T("击倒时倒地:", "Causes Downed On Downed:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_cdo", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0x85); bool v = *p;
                            ImGui::Text("%s", T("击倒时死亡:", "Causes Death On Downed:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_cdod", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0x86); bool v = *p;
                            ImGui::Text("%s", T("死亡时倒地:", "Causes Downed On Death:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_cdoc", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0x87); bool v = *p;
                            ImGui::Text("%s", T("死亡时死亡:", "Causes Death On Death:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_cdod2", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            float* p = (float*)(zptr + 0x88); float v = *p;
                            ImGui::Text("%s", T("影响主生命倍率:", "Affects Main Health Mult:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputFloat("##zone_amhm", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0xC0); bool v = *p;
                            ImGui::Text("%s", T("死亡时击杀子对象:", "Kill Children On Death:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_kcod", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0xC4); bool v = *p;
                            ImGui::Text("%s", T("再生启用:", "Regeneration Enabled:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_re", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0xC8); bool v = *p;
                            ImGui::Text("%s", T("流血启用:", "Bleedout Enabled:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_be", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0xCC); bool v = *p;
                            ImGui::Text("%s", T("受爆炸影响:", "Affected By Explosions:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_abe", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            float* p = (float*)(zptr + 0xD0); float v = *p;
                            ImGui::Text("%s", T("爆炸伤害倍率:", "Explosion Damage Multiplier:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputFloat("##zone_edm", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0xD4); bool v = *p;
                            ImGui::Text("%s", T("受碰撞影响:", "Affected By Collision Impact:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_aci", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }
                        {
                            bool* p = (bool*)(zptr + 0xD8); bool v = *p;
                            ImGui::Text("%s", T("死亡时禁用所有:", "On Dead Disable All Actors:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_odda", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            int32_t* p = (int32_t*)(zptr + 0xDC); int32_t v = *p;
                            ImGui::Text("%s", T("爆炸验证模式:", "Explosion Verification Mode:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_evm", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0xE0); bool v = *p;
                            ImGui::Text("%s", T("主生命受区域限制:", "Main Health Affect Capped By Zone Health:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_mhcbz", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            int32_t* p = (int32_t*)(zptr + 0xE4); int32_t v = *p;
                            ImGui::Text("%s", T("打击效果接收类型:", "Hit Effect Receiver Type:")); ImGui::SameLine(zlw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##zone_hert", &v, 1, 10)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        {
                            bool* p = (bool*)(zptr + 0xE8); bool v = *p;
                            ImGui::Text("%s", T("使用表面效果:", "Use Surface Effect:")); ImGui::SameLine(zlw); if (ImGui::Checkbox("##zone_use", &v)) WriteGameMemory(p, &v, sizeof(v));
                        }

                        ImGui::Unindent();
                    }
                    __except (EXCEPTION_EXECUTE_HANDLER)
                    {
                        ImGui::Unindent();
                        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
                            T("  (读取区域数据失败)", "  (Failed to read zone data)"));
                    }
                }
            }
        }

        // ===== 其他 =====
        if (ImGui::CollapsingHeader(T("其他", "Other")))
        {
            float labelW = 200.0f;
            { bool* p = (bool*)(hp + 0x50A8); bool v = *p; ImGui::Text("%s", T("需要爆破才能受伤:", "Does Require Demolition To Be Damaged?")); ImGui::SameLine(labelW); if (ImGui::Checkbox("##oth_demo", &v)) WriteGameMemory(p, &v, sizeof(v)); }
            { bool* p = (bool*)(hp + 0x50FC); bool v = *p; ImGui::Text("%s", T("可自然死亡:", "Can Die Naturally:")); ImGui::SameLine(labelW); if (ImGui::Checkbox("##oth_cdn", &v)) WriteGameMemory(p, &v, sizeof(v)); }
            {
                int32_t* p = (int32_t*)(hp + 0x5100); int32_t dv = *p;
                uint64_t duv = (uint64_t)dv;
                ImGui::Text("%s", T("死亡传播:", "Death Propagation:")); ImGui::SameLine(labelW);
                static bool dpDropdown = false;
                if (HashCombo("##oth_dp", &duv, 健康组件死亡传播ID, &dpDropdown))
                {
                    int32_t nv = (int32_t)duv;
                    WriteGameMemory(p, &nv, sizeof(nv));
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取地址失败", "Failed to read address"));
    }

    // 配置工具栏: 保存/应用/自动应用/导出/导入 (定义在 保存配置.h)
    Render生命配置工具栏();
}


// ========== 传送背包 (Warp Pack) ==========
static void RenderWarpPackEdit()
{
    ImGui::Checkbox(T("启用传送背包", "Enable Warp Pack"), &Menu::传送背包);
    ImGui::Separator();

    if (!Menu::传送背包) return;

    if (!g_传送背包存值)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内装备并使用一次传送背包", "Equip and use the Warp Pack once in-game"));
        return;
    }

    float lw = 150.0f;
    __try
    {
        uintptr_t bv = *(uintptr_t*)g_传送背包存值;  // 解引用 -> 传送背包属性基址
        if (!bv) return;

        // 添加伤害状态效果 (g_传送背包状态 直接读写, 无偏移; -1=不改) —— 放在哈希上面
        if (g_传送背包状态)
        {
            static bool _wp_se = true;
            uint32_t* sp = (uint32_t*)g_传送背包状态; uint64_t sv = (uint64_t)(int64_t)(int32_t)(*sp);
            ImGui::Text("%s", T("添加状态:", "Add Status:")); ImGui::SameLine(lw);
            if (HashCombo("##wp_se", &sv, 状态效果类型ID, &_wp_se, 220.0f)) { uint32_t nv = (uint32_t)sv; WriteGameMemory(sp, &nv, sizeof(nv)); }
        }

        // 背包哈希
        {
            static bool _wp_hash = true;
            uint64_t* p = (uint64_t*)(bv + 0x00); uint64_t v = *p;
            ImGui::Text("%s", T("哈希:", "Hash:")); ImGui::SameLine(lw);
            if (HashCombo("##wp_hash", &v, 空投物品ID, &_wp_hash, 220.0f)) WriteGameMemory(p, &v, sizeof(v));
        }

        { float* p = (float*)(bv + 0x30); float v = *p; ImGui::Text("%s", T("球偏移 Y:", "Orb Bias Y:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_orbY", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x34); float v = *p; ImGui::Text("%s", T("球偏移 X:", "Orb Bias X:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_orbX", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x50); float v = *p; ImGui::Text("%s", T("未知枚举 #1:", "Unknown Enum #1:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk1", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { static bool _wp_exp = true; uint32_t* p = (uint32_t*)(bv + 0x58); uint64_t v = (uint64_t)(*p); ImGui::Text("%s", T("爆炸类型ID:", "Explosion Type ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (HashCombo("##wp_expid", &v, 爆炸ID, &_wp_exp)) { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); } }
        { float* p = (float*)(bv + 0x6C); float v = *p; ImGui::Text("%s", T("传送延迟:", "Teleportation Delay:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_delay", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x70); float v = *p; ImGui::Text("%s", T("使用间隔:", "Delay Between Uses:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_between", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x74); float v = *p; ImGui::Text("%s", T("未知枚举 #2:", "Unknown Enum #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x7C); float v = *p; ImGui::Text("%s", T("未知枚举 #3:", "Unknown Enum #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x80); float v = *p; ImGui::Text("%s", T("未知枚举 #4:", "Unknown Enum #4:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk4", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x84); float v = *p; ImGui::Text("%s", T("未知枚举 #5:", "Unknown Enum #5:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk5", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x88); float v = *p; ImGui::Text("%s", T("未知枚举 #6:", "Unknown Enum #6:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk6", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x8C); float v = *p; ImGui::Text("%s", T("未知枚举 #7:", "Unknown Enum #7:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk7", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x90); float v = *p; ImGui::Text("%s", T("未知枚举 #8:", "Unknown Enum #8:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk8", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x94); float v = *p; ImGui::Text("%s", T("未知枚举 #9:", "Unknown Enum #9:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_unk9", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0x98); float v = *p; ImGui::Text("%s", T("传送距离:", "Teleportation Distance:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_dist", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { static bool _wp_bhv = true; uint32_t* p = (uint32_t*)(bv + 0x9C); uint64_t v = (uint64_t)(*p); ImGui::Text("%s", T("背包行为(?):", "Warp Pack Behavior (?):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (HashCombo("##wp_behav", &v, 传送背包行为ID, &_wp_bhv)) { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); } }
        { float* p = (float*)(bv + 0xA0); float v = *p; ImGui::Text("%s", T("向上传送偏移:", "Teleport Upward Bias:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_upbias", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0xA4); float v = *p; ImGui::Text("%s", T("向下传送偏移:", "Teleport Downward Bias:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_downbias", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { uint32_t* p = (uint32_t*)(bv + 0xA8); int v = (int)*p; ImGui::Text("%s", T("传送速度:", "Teleportation Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##wp_speed", &v, 1, 10)) { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); } }
        { float* p = (float*)(bv + 0xAC); float v = *p; ImGui::Text("%s", T("安全使用阈值:", "Safe Usage Threshold:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_safe", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0xB0); float v = *p; ImGui::Text("%s", T("爆炸阈值:", "Explosion Threshold:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_expthr", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0xB4); float v = *p; ImGui::Text("%s", T("每次过热:", "Overheat Per Use:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_overheat", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(bv + 0xB8); float v = *p; ImGui::Text("%s", T("热量衰减率:", "Heat Decay Rate:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##wp_decay", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("读取内存异常", "Memory read exception"));
    }
}

static void RenderBackpackEdit()
{
    ImGui::Checkbox(T("启用背包修改", "Enable Backpack Edit"), &Menu::背包修改);
    ImGui::Separator();

    if (!Menu::背包修改)
        return;

    if (!g_背包属性存值)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("请在游戏内扔一次要修改的背包策略", "Please throw the backpack stratagem to modify once in the game"));
        return;
    }

    uintptr_t bv = g_背包属性存值;
    float lw = 200.0f;
    __try
    {
        // bv+0 = rbx = r10+0x60 (Hover Pack float字段基址), bv+8 = r10 (背包对象指针)
        uintptr_t r10 = *(uintptr_t*)(bv + 8);
        uintptr_t fp = *(uintptr_t*)(bv + 0);  // = r10 + 0x60
        if (!r10 || !fp) return;

        // ---- Hover Pack (float base fp+0x00, Hash/ID = r10+0x50/0x58) ----
        if (ImGui::CollapsingHeader(T("悬浮背包", "Hover Pack")))
        {
            uintptr_t d = fp + 0x00;
            { uint64_t* p = (uint64_t*)(r10 + 0x50); ImGui::Text("%s", T("哈希:", "Hash:")); ImGui::SameLine(lw); static bool _hp_hash = false; HashCombo("##hp_hash", p, 空投物品ID, &_hp_hash); }
            { uint32_t* p = (uint32_t*)(r10 + 0x58); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("ID:", "ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##hp_id", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("起飞力度:", "Takeoff Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_takeoffForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x04); float v = *p; ImGui::Text("%s", T("未知枚举 #1:", "Unknown Enum #1:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk1", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x08); float v = *p; ImGui::Text("%s", T("未知枚举 #2:", "Unknown Enum #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x0C); float v = *p; ImGui::Text("%s", T("未知枚举 #3:", "Unknown Enum #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x10); float v = *p; ImGui::Text("%s", T("未知枚举 #4:", "Unknown Enum #4:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk4", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x14); float v = *p; ImGui::Text("%s", T("未知枚举 #5:", "Unknown Enum #5:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk5", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x18); float v = *p; ImGui::Text("%s", T("起飞持续时间:", "Takeoff Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_takeoffDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x1C); float v = *p; ImGui::Text("%s", T("强化起飞持续时间:", "Boosted Takeoff Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_boostedDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x20); float v = *p; ImGui::Text("%s", T("起飞前向系数:", "Takeoff Forward Factor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_forwardFactor", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x24); float v = *p; ImGui::Text("%s", T("着陆推力:", "Landing Thrust Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_landForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x28); float v = *p; ImGui::Text("%s", T("着陆推力持续时间:", "Landing Thrust Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_landDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x2C); float v = *p; ImGui::Text("%s", T("着陆推力系数:", "Landing Thrust Factor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_landFactor", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x30); float v = *p; ImGui::Text("%s", T("着陆触发延迟:", "Landing Trigger Delay Time:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_landDelay", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x34); float v = *p; ImGui::Text("%s", T("着陆触发速度:", "Landing Trigger Velocity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_landVelocity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x38); float v = *p; ImGui::Text("%s", T("着陆停止速度:", "Landing Stop Velocity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_stopVelocity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x3C); float v = *p; ImGui::Text("%s", T("空中调整速度:", "Mid-Air Adjustment Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_adjSpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint8_t* p = (uint8_t*)(d + 0x40); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("防止坠落伤害:", "Save from Fall Damage:")); ImGui::SameLine(lw); if (ImGui::Checkbox("##hp_fallDamage", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x44); uint64_t dv = (uint64_t)(*p); bool ch = false; static bool _hp_smoke = false; ImGui::Text("%s", T("地面烟雾效果:", "Ground Smoke Effect:")); ImGui::SameLine(lw); if (HashCombo("##hp_smokeEffect", &dv, 表面碰撞类型ID, &_hp_smoke)) ch = true; if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x78); float v = *p; ImGui::Text("%s", T("指示颜色 - 红:", "Indicator Color - Red:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_colorR", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x7C); float v = *p; ImGui::Text("%s", T("指示颜色 - 绿:", "Indicator Color - Green:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_colorG", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x80); float v = *p; ImGui::Text("%s", T("指示颜色 - 蓝:", "Indicator Color - Blue:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_colorB", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x84); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 红:", "Indicator Color (Charge) - Red:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_chargeR", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x88); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 绿:", "Indicator Color (Charge) - Green:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_chargeG", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x8C); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 蓝:", "Indicator Color (Charge) - Blue:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_chargeB", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x9C); float v = *p; ImGui::Text("%s", T("空中抬升持续时间:", "Air Lift Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_airLiftDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA0); float v = *p; ImGui::Text("%s", T("未知枚举 #6:", "Unknown Enum #6:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk6", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA4); float v = *p; ImGui::Text("%s", T("空中操控:", "Air Handling:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_airHandling", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA8); float v = *p; ImGui::Text("%s", T("空中抬升力度:", "Air Lifting Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_airLiftForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("空中抬升力度 #2:", "Air Lifting Force #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_airLiftForce2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB0); float v = *p; ImGui::Text("%s", T("飞行速度:", "Fly Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_flySpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB4); float v = *p; ImGui::Text("%s", T("未知枚举 #7:", "Unknown Enum #7:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk7", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB8); float v = *p; ImGui::Text("%s", T("重力:", "Gravity Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_gravity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xBC); float v = *p; ImGui::Text("%s", T("未知枚举 #8:", "Unknown Enum #8:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk8", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC0); float v = *p; ImGui::Text("%s", T("未知枚举 #9:", "Unknown Enum #9:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk9", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC4); float v = *p; ImGui::Text("%s", T("空中抬升力度 #3:", "Air Lifting Force #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_airLiftForce3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC8); float v = *p; ImGui::Text("%s", T("燃料消耗:", "Fuel Consume:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_fuelConsume", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xCC); float v = *p; ImGui::Text("%s", T("燃料消耗 #2:", "Fuel Consume #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_fuelConsume2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD0); float v = *p; ImGui::Text("%s", T("侧向冲力:", "Force Impulse (Sideway):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_impulseSide", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD4); float v = *p; ImGui::Text("%s", T("向上冲力:", "Force Impulse (Upward):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_impulseUp", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD8); float v = *p; ImGui::Text("%s", T("未知枚举 #10:", "Unknown Enum #10:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk10", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xDC); float v = *p; ImGui::Text("%s", T("未知枚举 #11:", "Unknown Enum #11:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk11", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("未知枚举 #12:", "Unknown Enum #12:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk12", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xE4); float v = *p; ImGui::Text("%s", T("未知枚举 #13:", "Unknown Enum #13:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk13", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xFC); float v = *p; ImGui::Text("%s", T("未知枚举 #14:", "Unknown Enum #14:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk14", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x100); float v = *p; ImGui::Text("%s", T("未知枚举 #15:", "Unknown Enum #15:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk15", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x104); float v = *p; ImGui::Text("%s", T("未知枚举 #16:", "Unknown Enum #16:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk16", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x108); float v = *p; ImGui::Text("%s", T("未知枚举 #17:", "Unknown Enum #17:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk17", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x10C); float v = *p; ImGui::Text("%s", T("未知枚举 #18:", "Unknown Enum #18:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk18", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x110); float v = *p; ImGui::Text("%s", T("未知枚举 #19:", "Unknown Enum #19:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk19", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x114); float v = *p; ImGui::Text("%s", T("未知枚举 #20:", "Unknown Enum #20:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##hp_unk20", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        }

        // ---- Jump Pack (float base fp+0x118, Hash/ID = r10+0x30/0x38) ----
        if (ImGui::CollapsingHeader(T("跳跃背包", "Jump Pack")))
        {
            uintptr_t d = fp + 0x118;
            { uint64_t* p = (uint64_t*)(r10 + 0x30); ImGui::Text("%s", T("哈希:", "Hash:")); ImGui::SameLine(lw); static bool _jp_hash = false; HashCombo("##jp_hash", p, 空投物品ID, &_jp_hash); }
            { uint32_t* p = (uint32_t*)(r10 + 0x38); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("ID:", "ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##jp_id", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("起飞力度:", "Takeoff Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_takeoffForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x04); float v = *p; ImGui::Text("%s", T("未知枚举 #1:", "Unknown Enum #1:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk1", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x08); float v = *p; ImGui::Text("%s", T("未知枚举 #2:", "Unknown Enum #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x0C); float v = *p; ImGui::Text("%s", T("未知枚举 #3:", "Unknown Enum #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x10); float v = *p; ImGui::Text("%s", T("未知枚举 #4:", "Unknown Enum #4:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk4", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x14); float v = *p; ImGui::Text("%s", T("未知枚举 #5:", "Unknown Enum #5:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk5", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x18); float v = *p; ImGui::Text("%s", T("起飞持续时间:", "Takeoff Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_takeoffDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x1C); float v = *p; ImGui::Text("%s", T("强化起飞持续时间:", "Boosted Takeoff Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_boostedDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x20); float v = *p; ImGui::Text("%s", T("起飞前向系数:", "Takeoff Forward Factor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_forwardFactor", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x24); float v = *p; ImGui::Text("%s", T("着陆推力:", "Landing Thrust Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_landForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x28); float v = *p; ImGui::Text("%s", T("着陆推力持续时间:", "Landing Thrust Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_landDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x2C); float v = *p; ImGui::Text("%s", T("着陆推力系数:", "Landing Thrust Factor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_landFactor", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x30); float v = *p; ImGui::Text("%s", T("着陆触发延迟:", "Landing Trigger Delay Time:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_landDelay", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x34); float v = *p; ImGui::Text("%s", T("着陆触发速度:", "Landing Trigger Velocity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_landVelocity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x38); float v = *p; ImGui::Text("%s", T("着陆停止速度:", "Landing Stop Velocity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_stopVelocity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x3C); float v = *p; ImGui::Text("%s", T("空中调整速度:", "Mid-Air Adjustment Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_adjSpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint8_t* p = (uint8_t*)(d + 0x40); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("防止坠落伤害:", "Save from Fall Damage:")); ImGui::SameLine(lw); if (ImGui::Checkbox("##jp_fallDamage", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x44); uint64_t dv = (uint64_t)(*p); bool ch = false; static bool _jp_smoke = false; ImGui::Text("%s", T("地面烟雾效果:", "Ground Smoke Effect:")); ImGui::SameLine(lw); if (HashCombo("##jp_smokeEffect", &dv, 表面碰撞类型ID, &_jp_smoke)) ch = true; if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x78); float v = *p; ImGui::Text("%s", T("指示颜色 - 红:", "Indicator Color - Red:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_colorR", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x7C); float v = *p; ImGui::Text("%s", T("指示颜色 - 绿:", "Indicator Color - Green:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_colorG", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x80); float v = *p; ImGui::Text("%s", T("指示颜色 - 蓝:", "Indicator Color - Blue:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_colorB", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x84); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 红:", "Indicator Color (Charge) - Red:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_chargeR", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x88); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 绿:", "Indicator Color (Charge) - Green:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_chargeG", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x8C); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 蓝:", "Indicator Color (Charge) - Blue:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_chargeB", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x9C); float v = *p; ImGui::Text("%s", T("空中抬升持续时间:", "Air Lift Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_airLiftDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA0); float v = *p; ImGui::Text("%s", T("未知枚举 #6:", "Unknown Enum #6:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk6", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA4); float v = *p; ImGui::Text("%s", T("空中操控:", "Air Handling:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_airHandling", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA8); float v = *p; ImGui::Text("%s", T("空中抬升力度:", "Air Lifting Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_airLiftForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("空中抬升力度 #2:", "Air Lifting Force #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_airLiftForce2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB0); float v = *p; ImGui::Text("%s", T("飞行速度:", "Fly Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_flySpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB4); float v = *p; ImGui::Text("%s", T("未知枚举 #7:", "Unknown Enum #7:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk7", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB8); float v = *p; ImGui::Text("%s", T("重力:", "Gravity Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_gravity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xBC); float v = *p; ImGui::Text("%s", T("未知枚举 #8:", "Unknown Enum #8:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk8", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC0); float v = *p; ImGui::Text("%s", T("未知枚举 #9:", "Unknown Enum #9:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk9", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC4); float v = *p; ImGui::Text("%s", T("空中抬升力度 #3:", "Air Lifting Force #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_airLiftForce3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC8); float v = *p; ImGui::Text("%s", T("燃料消耗:", "Fuel Consume:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_fuelConsume", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xCC); float v = *p; ImGui::Text("%s", T("燃料消耗 #2:", "Fuel Consume #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_fuelConsume2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD0); float v = *p; ImGui::Text("%s", T("侧向冲力:", "Force Impulse (Sideway):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_impulseSide", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD4); float v = *p; ImGui::Text("%s", T("向上冲力:", "Force Impulse (Upward):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_impulseUp", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD8); float v = *p; ImGui::Text("%s", T("未知枚举 #10:", "Unknown Enum #10:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk10", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xDC); float v = *p; ImGui::Text("%s", T("未知枚举 #11:", "Unknown Enum #11:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk11", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("未知枚举 #12:", "Unknown Enum #12:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk12", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xE4); float v = *p; ImGui::Text("%s", T("未知枚举 #13:", "Unknown Enum #13:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk13", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xFC); float v = *p; ImGui::Text("%s", T("未知枚举 #14:", "Unknown Enum #14:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk14", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x100); float v = *p; ImGui::Text("%s", T("未知枚举 #15:", "Unknown Enum #15:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk15", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x104); float v = *p; ImGui::Text("%s", T("未知枚举 #16:", "Unknown Enum #16:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk16", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x108); float v = *p; ImGui::Text("%s", T("未知枚举 #17:", "Unknown Enum #17:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk17", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x10C); float v = *p; ImGui::Text("%s", T("未知枚举 #18:", "Unknown Enum #18:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk18", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x110); float v = *p; ImGui::Text("%s", T("未知枚举 #19:", "Unknown Enum #19:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk19", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x114); float v = *p; ImGui::Text("%s", T("未知枚举 #20:", "Unknown Enum #20:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##jp_unk20", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        }

        // ---- Dark Fluid (float base fp+0x230, Hash/ID = r10+0x00/0x08) ----
        if (ImGui::CollapsingHeader(T("暗流体", "Dark Fluid")))
        {
            uintptr_t d = fp + 0x230;
            { uint64_t* p = (uint64_t*)(r10 + 0x00); ImGui::Text("%s", T("哈希:", "Hash:")); ImGui::SameLine(lw); static bool _df_hash = false; HashCombo("##df_hash", p, 空投物品ID, &_df_hash); }
            { uint32_t* p = (uint32_t*)(r10 + 0x08); uint32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("ID:", "ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputInt("##df_id", &tv, 1, 10)) { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("起飞力度:", "Takeoff Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_takeoffForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x04); float v = *p; ImGui::Text("%s", T("未知枚举 #1:", "Unknown Enum #1:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk1", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x08); float v = *p; ImGui::Text("%s", T("未知枚举 #2:", "Unknown Enum #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x0C); float v = *p; ImGui::Text("%s", T("未知枚举 #3:", "Unknown Enum #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x10); float v = *p; ImGui::Text("%s", T("未知枚举 #4:", "Unknown Enum #4:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk4", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x14); float v = *p; ImGui::Text("%s", T("未知枚举 #5:", "Unknown Enum #5:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk5", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x18); float v = *p; ImGui::Text("%s", T("起飞持续时间:", "Takeoff Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_takeoffDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x1C); float v = *p; ImGui::Text("%s", T("强化起飞持续时间:", "Boosted Takeoff Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_boostedDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x20); float v = *p; ImGui::Text("%s", T("起飞前向系数:", "Takeoff Forward Factor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_forwardFactor", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x24); float v = *p; ImGui::Text("%s", T("着陆推力:", "Landing Thrust Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_landForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x28); float v = *p; ImGui::Text("%s", T("着陆推力持续时间:", "Landing Thrust Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_landDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x2C); float v = *p; ImGui::Text("%s", T("着陆推力系数:", "Landing Thrust Factor:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_landFactor", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x30); float v = *p; ImGui::Text("%s", T("着陆触发延迟:", "Landing Trigger Delay Time:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_landDelay", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x34); float v = *p; ImGui::Text("%s", T("着陆触发速度:", "Landing Trigger Velocity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_landVelocity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x38); float v = *p; ImGui::Text("%s", T("着陆停止速度:", "Landing Stop Velocity:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_stopVelocity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x3C); float v = *p; ImGui::Text("%s", T("空中调整速度:", "Mid-Air Adjustment Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_adjSpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { uint8_t* p = (uint8_t*)(d + 0x40); uint8_t v = *p; bool bv2 = (v & 1) != 0; ImGui::Text("%s", T("防止坠落伤害:", "Save from Fall Damage:")); ImGui::SameLine(lw); if (ImGui::Checkbox("##df_fallDamage", &bv2)) { uint8_t nv = bv2 ? (v | 1) : (v & ~1); WriteGameMemory(p, &nv, sizeof(nv)); } }
            { uint32_t* p = (uint32_t*)(d + 0x44); uint64_t dv = (uint64_t)(*p); bool ch = false; static bool _df_smoke = false; ImGui::Text("%s", T("地面烟雾效果:", "Ground Smoke Effect:")); ImGui::SameLine(lw); if (HashCombo("##df_smokeEffect", &dv, 表面碰撞类型ID, &_df_smoke)) ch = true; if (ch) { uint32_t nv = (uint32_t)dv; WriteGameMemory(p, &nv, sizeof(nv)); } }
            { float* p = (float*)(d + 0x78); float v = *p; ImGui::Text("%s", T("指示颜色 - 红:", "Indicator Color - Red:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_colorR", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x7C); float v = *p; ImGui::Text("%s", T("指示颜色 - 绿:", "Indicator Color - Green:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_colorG", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x80); float v = *p; ImGui::Text("%s", T("指示颜色 - 蓝:", "Indicator Color - Blue:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_colorB", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x84); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 红:", "Indicator Color (Charge) - Red:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_chargeR", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x88); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 绿:", "Indicator Color (Charge) - Green:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_chargeG", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x8C); float v = *p; ImGui::Text("%s", T("充能指示颜色 - 蓝:", "Indicator Color (Charge) - Blue:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_chargeB", &v, 0.01f, 0.1f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x9C); float v = *p; ImGui::Text("%s", T("空中抬升持续时间:", "Air Lift Duration:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_airLiftDur", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA0); float v = *p; ImGui::Text("%s", T("未知枚举 #6:", "Unknown Enum #6:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk6", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA4); float v = *p; ImGui::Text("%s", T("空中操控:", "Air Handling:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_airHandling", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xA8); float v = *p; ImGui::Text("%s", T("空中抬升力度:", "Air Lifting Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_airLiftForce", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xAC); float v = *p; ImGui::Text("%s", T("空中抬升力度 #2:", "Air Lifting Force #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_airLiftForce2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB0); float v = *p; ImGui::Text("%s", T("飞行速度:", "Fly Speed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_flySpeed", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB4); float v = *p; ImGui::Text("%s", T("未知枚举 #7:", "Unknown Enum #7:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk7", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xB8); float v = *p; ImGui::Text("%s", T("重力:", "Gravity Force:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_gravity", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xBC); float v = *p; ImGui::Text("%s", T("未知枚举 #8:", "Unknown Enum #8:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk8", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC0); float v = *p; ImGui::Text("%s", T("未知枚举 #9:", "Unknown Enum #9:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk9", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC4); float v = *p; ImGui::Text("%s", T("空中抬升力度 #3:", "Air Lifting Force #3:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_airLiftForce3", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xC8); float v = *p; ImGui::Text("%s", T("燃料消耗:", "Fuel Consume:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_fuelConsume", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xCC); float v = *p; ImGui::Text("%s", T("燃料消耗 #2:", "Fuel Consume #2:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_fuelConsume2", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD0); float v = *p; ImGui::Text("%s", T("侧向冲力:", "Force Impulse (Sideway):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_impulseSide", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD4); float v = *p; ImGui::Text("%s", T("向上冲力:", "Force Impulse (Upward):")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_impulseUp", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xD8); float v = *p; ImGui::Text("%s", T("未知枚举 #10:", "Unknown Enum #10:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk10", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xDC); float v = *p; ImGui::Text("%s", T("未知枚举 #11:", "Unknown Enum #11:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk11", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xE0); float v = *p; ImGui::Text("%s", T("未知枚举 #12:", "Unknown Enum #12:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk12", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xE4); float v = *p; ImGui::Text("%s", T("未知枚举 #13:", "Unknown Enum #13:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk13", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0xFC); float v = *p; ImGui::Text("%s", T("未知枚举 #14:", "Unknown Enum #14:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk14", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x100); float v = *p; ImGui::Text("%s", T("未知枚举 #15:", "Unknown Enum #15:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk15", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x104); float v = *p; ImGui::Text("%s", T("未知枚举 #16:", "Unknown Enum #16:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk16", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x108); float v = *p; ImGui::Text("%s", T("未知枚举 #17:", "Unknown Enum #17:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk17", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x10C); float v = *p; ImGui::Text("%s", T("未知枚举 #18:", "Unknown Enum #18:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk18", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x110); float v = *p; ImGui::Text("%s", T("未知枚举 #19:", "Unknown Enum #19:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk19", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
            { float* p = (float*)(d + 0x114); float v = *p; ImGui::Text("%s", T("未知枚举 #20:", "Unknown Enum #20:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##df_unk20", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}

static void RenderGenerationSettings();

// 星球标签单项: HashCombo (不打钩=编辑框, 打钩=下拉框)。
// 读走 P (CE 表偏移原样), 改动写回游戏源 + 同步进 P 让界面立刻反映。
static void 渲染星球标签项(const char* idPfx, int 序号, uintptr_t P基址, uintptr_t 源基址,
                           int 索引, bool* dd)
{
    uint32_t* pP = (uint32_t*)(P基址 + (uintptr_t)索引 * 4);
    ImGui::PushID(idPfx); ImGui::PushID(序号);
    ImGui::Text("%d:", 序号); ImGui::SameLine(90.0f);
    uint64_t dv = (uint64_t)*pP;
    if (HashCombo("##d", &dv, 星球词条ID, dd))
    {
        uint32_t nv = (uint32_t)dv;
        if (源基址) WriteGameMemory((void*)(源基址 + (uintptr_t)索引 * 4), &nv, sizeof(nv));
        *pP = nv;   // P 是我们自己的缓冲, 直接写
    }
    ImGui::PopID(); ImGui::PopID();
}

// ===== 星球修饰符效果 (选中星球数据编辑, 数据来自 星球标签 超级Hook) =====
static void Render星球修饰符效果()
{
    // static 下拉状态必须在 __try 外声明 (MSVC x64 SEH 兼容)
    static bool dd修饰符[8]   = { false };
    static bool dd行动效果[24] = { false };
    static bool dd效果[3]     = { false };

    if (!ImGui::CollapsingHeader(T("星球修饰符效果", "Planet Modifiers & Effects")))
        return;

    ImGui::Checkbox(T("启用星球修饰符效果", "Enable Planet Mod/Effect"), &Menu::星球标签);
    ImGui::Separator();

    if (g_星球标签错误[0])
        ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "%s", g_星球标签错误);
    if (!Menu::星球标签)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选启用, 并在游戏内选中星球", "Enable and select a planet in-game"));
        return;
    }

    if (g_星球标签命中次数 == 0)
    {
        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
            T("Hook 还没触发: 进星系地图", "Hook not triggered yet: open the galaxy map"));
        return;
    }

    // 数据在我们自己的 P 里 (回调按 hd.dll+19EA60 填的), 表基址仅用来判断 hook 是否已抓到
    uintptr_t 表基址 = g_星球标签_表基址;
    if (!表基址)
    {
        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
            T("等待抓到星球表基址...", "Waiting for table base..."));
        return;
    }

    // 三块地址 = P + CE 表偏移, 与 hd.dll 的 CE 条目一一对应
    uintptr_t P = g_星球标签_P;
    g_星球标签_修饰符addr   = P + 星球标签_P_DSS;    // CE: Offset 30..4C
    g_星球标签_行动效果addr = P + 星球标签_P_行动;   // CE: Offset 54..B0
    g_星球标签_效果addr     = P + 星球标签_P_效果;   // CE: Offset D8..E0
    // 写回目标 = 回调存进 P 的游戏侧源指针 (19EA60 的 [P+18]/[P+20]/[P+28])
    uintptr_t DSS源  = *(uintptr_t*)(P + 星球标签_P_DSS源);
    uintptr_t 行动源 = *(uintptr_t*)(P + 星球标签_P_行动源);
    uintptr_t 效果源 = *(uintptr_t*)(P + 星球标签_P_效果源);

    // 星球ID: 行动效果按它取源地址, 改这里就能编辑别的星球。
    // DSS效果/效果 是全局的 (19EA60 里那两个 lea 不带 ID), 不随此值变。
    int 上限 = (g_星球标签_条目数 > 1 && g_星球标签_条目数 < 4096) ? (int)g_星球标签_条目数 - 1 : 300;
    ImGui::SetNextItemWidth(120.0f);
    if (ImGui::InputInt(T("星球ID", "Planet ID"), &g_星球标签_编辑ID))
    {
        if (g_星球标签_编辑ID < 0)    g_星球标签_编辑ID = 0;
        if (g_星球标签_编辑ID > 上限) g_星球标签_编辑ID = 上限;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("0 - %d", 上限);
    ImGui::Separator();

    if (ImGui::CollapsingHeader(T("DSS效果 (8)", "DSS (8)")))
        for (int i = 0; i < 8; i++) 渲染星球标签项("mod", i + 1, g_星球标签_修饰符addr, DSS源, i, &dd修饰符[i]);

    if (ImGui::CollapsingHeader(T("行动效果 (24)", "Effects (24)")))
        for (int i = 0; i < 24; i++) 渲染星球标签项("eff", i + 1, g_星球标签_行动效果addr, 行动源, i, &dd行动效果[i]);

    if (ImGui::CollapsingHeader(T("效果 (3)", "Other (3)")))
        for (int i = 0; i < 3; i++) 渲染星球标签项("oth", i + 1, g_星球标签_效果addr, 效果源, i, &dd效果[i]);
}
static void RenderPlanetMod()
{
    // ===== 星球修改 =====
    static bool g_planetDropdown = false;
    if (ImGui::CollapsingHeader(T("星球修改", "Planet Mod"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用星球修改", "Enable Planet Mod"), &Menu::星球修改);
        ImGui::Separator();

        if (!Menu::星球修改)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用星球修改\"以启用", "Check \"Enable Planet Mod\" to enable"));
        }
        else if (!g_星球修改存值)
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("Hook未生效 (进入游戏后勾选启用)", "Hook not active (enable after entering game)"));
        }
        else
        {
            __try
            {
                uint32_t planetId = *(uint32_t*)g_星球修改存值;
                uint64_t dv = (uint64_t)planetId;
                if (HashCombo(T("当前所在星球##planet", "Current Planet##planet"), &dv, 星球修改星球ID, &g_planetDropdown, 220.0f))
                {
                    uint32_t nv = (uint32_t)dv;
                    WriteGameMemory((void*)g_星球修改存值, &nv, sizeof(nv));
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("读取内存异常", "Memory read exception"));
            }
        }
    }

    // ===== 星球任务修改 =====
    if (ImGui::CollapsingHeader(T("星球任务替换", "Planet Mission Mod"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用星球任务替换", "Enable Planet Mission Mod"), &Menu::星球任务修改);
        ImGui::Separator();

        if (!Menu::星球任务修改)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用星球任务替换\"以启用", "Check \"Enable Planet Mission Mod\" to enable"));
        }
        else
        {
            __try
            {
                uint32_t curMissionId = (uint32_t)(g_星球任务存值 & 0xFFFFFFFF);
                ImGui::Text(T("当前任务ID: %u (0x%08X)", "Current Mission ID: %u (0x%08X)"), curMissionId, curMissionId);

                int32_t replaceVal = g_星球任务修改值;
                if (ImGui::InputInt(T("替换任务ID##rpid", "Replace Mission ID##rpid"), &replaceVal, 1, 100))
                {
                    if (replaceVal < 0) replaceVal = 0;
                    g_星球任务修改值 = replaceVal;
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("读取内存异常", "Memory read exception"));
            }
        }
    }

    // ===== 地图编辑 =====
    // static 变量必须在 __try 外部声明（MSVC x64 SEH 兼容性）
    static bool g_mapPlanetDropdown = false;
    static bool g_mapOwnerDropdown = false;
    static bool g_mapSectorDropdown = false;
    static bool g_mapEffectDropdown[8] = { false };
    if (ImGui::CollapsingHeader(T("地图编辑", "Map Editor"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用地图编辑", "Enable Map Editor"), &Menu::地图编辑);
        ImGui::Separator();

        if (!Menu::地图编辑)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用地图编辑\"以启用", "Check \"Enable Map Editor\" to enable"));
        }
        else if (!g_地图编辑存值)
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("Hook未生效 (进入游戏后勾选启用)", "Hook not active (enable after entering game)"));
        }
        else
        {
            __try
            {
                uintptr_t pd = *(uintptr_t*)g_地图编辑存值;  // 解引用槽 -> planetAPIData
                float lw = 160.0f;

                if (!pd)
                {
                    ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
                        T("指针未捕获, 进入星系地图后重试", "Pointer not captured, open galaxy map"));
                }
                else
                {
                // Planet (8 Bytes, planetAPIData + 8)
                {
                    uint64_t* p = (uint64_t*)(pd + 8); uint64_t v = *p;
                    ImGui::Text(T("行星:", "Planet:")); ImGui::SameLine(lw);
                    if (HashCombo("##map_planet", &v, 地图编辑器星球ID, &g_mapPlanetDropdown))
                        WriteGameMemory(p, &v, sizeof(v));
                }

                // Owner (4 Bytes, planetAPIData + 0x18)
                {
                    uint32_t* p = (uint32_t*)(pd + 0x18); uint64_t v = (uint64_t)(*p);
                    ImGui::Text(T("所有者:", "Owner:")); ImGui::SameLine(lw);
                    if (HashCombo("##map_owner", &v, 地图编辑器所有者ID, &g_mapOwnerDropdown))
                    { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); }
                }

                // Health (4 Bytes, planetAPIData + 0x1C)
                {
                    uint32_t* p = (uint32_t*)(pd + 0x1C); uint32_t v = *p; int tv = (int)v;
                    ImGui::Text(T("生命值:", "Health:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                    if (ImGui::InputInt("##map_health", &tv, 1, 100))
                    { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                }

                // Regen Per Second (Float, planetAPIData + 0x20)
                {
                    float* p = (float*)(pd + 0x20); float v = *p;
                    ImGui::Text(T("每秒恢复:", "Regen/Sec:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                    if (ImGui::InputFloat("##map_regen", &v, 0.1f, 1.0f, "%.4f"))
                        WriteGameMemory(p, &v, sizeof(v));
                }

                // Locked (4 Bytes, planetAPIData + 0x24, 0=Locked,1=Not Locked)
                {
                    uint32_t* p = (uint32_t*)(pd + 0x24); uint32_t v = *p; bool b = (v == 0);
                    ImGui::Text(T("已锁定:", "Locked:")); ImGui::SameLine(lw);
                    if (ImGui::Checkbox("##map_locked", &b))
                    { uint32_t nv = b ? 0 : 1; WriteGameMemory(p, &nv, sizeof(nv)); }
                }

                // Position X (Float, planetAPIData + 0x28)
                {
                    float* p = (float*)(pd + 0x28); float v = *p;
                    ImGui::Text(T("坐标 X:", "Pos X:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                    if (ImGui::InputFloat("##map_posX", &v, 0.1f, 1.0f, "%.4f"))
                        WriteGameMemory(p, &v, sizeof(v));
                }

                // Position Y (Float, planetAPIData + 0x2C)
                {
                    float* p = (float*)(pd + 0x2C); float v = *p;
                    ImGui::Text(T("坐标 Y:", "Pos Y:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                    if (ImGui::InputFloat("##map_posY", &v, 0.1f, 1.0f, "%.4f"))
                        WriteGameMemory(p, &v, sizeof(v));
                }

                // Sector (4 Bytes, planetAPIData + 0x30)
                {
                    uint32_t* p = (uint32_t*)(pd + 0x30); uint64_t v = (uint64_t)(*p);
                    ImGui::Text(T("星区:", "Sector:")); ImGui::SameLine(lw);
                    if (HashCombo("##map_sector", &v, 地图编辑器扇区ID, &g_mapSectorDropdown))
                    { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); }
                }

                // Modifiers (折叠框)
                if (ImGui::CollapsingHeader(T("修饰符", "Modifiers"), ImGuiTreeNodeFlags_DefaultOpen))
                {
                    // Modifiers Active (4 Bytes, planetAPIData + 0x138, 0=None,8=All)
                    {
                        uint32_t* p = (uint32_t*)(pd + 0x138); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("活跃修饰符:", "Active:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##map_modAct", &tv, 1, 1))
                        { if (tv < 0) tv = 0; if (tv > 8) tv = 8; uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }

                    // Effect 1-8
                    uint32_t offs[8] = { 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD4 };
                    for (int i = 0; i < 8; i++)
                    {
                        uint32_t* p = (uint32_t*)(pd + offs[i]); uint64_t v = (uint64_t)(*p);
                        char lbl[16]; snprintf(lbl, sizeof(lbl), "##map_ef%d", i);
                        ImGui::Text(T("效果 %d:", "Effect %d:"), i + 1); ImGui::SameLine(lw);
                        if (HashCombo(lbl, &v, 地图编辑器修饰符ID, &g_mapEffectDropdown[i]))
                        { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                }
                } // end else (pd 有效)
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("读取内存异常", "Memory read exception"));
            }

            // ===== 活动编辑 (Campaign Editor) =====
            ImGui::Separator();
            if (ImGui::TreeNodeEx(T("活动编辑 (战役编辑器)", "Campaign Editor"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::Checkbox(T("启用活动编辑", "Enable Campaign Editor"), &Menu::活动编辑);
            ImGui::Separator();

            if (!Menu::活动编辑)
            {
                ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                    T("请先勾选\"启用活动编辑\"以启用", "Check \"Enable Campaign Editor\" to enable"));
            }
            else if (!g_活动编辑存值)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("Hook未生效 (进入游戏后勾选启用)", "Hook not active (enable after entering game)"));
            }
            else
            {
                __try
                {
                    uintptr_t cp = *(uintptr_t*)g_活动编辑存值;  // campaignPTR
                    if (!cp)
                    {
                        ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
                            T("指针未捕获, 进入战役地图后重试", "Pointer not captured, open campaign map"));
                    }
                    else
                    {
                        float lw = 160.0f;

                        // Active Campaigns (4 Bytes, +0)
                        {
                            uint32_t* p = (uint32_t*)(cp + 0x0); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text(T("活跃战役数:", "Active Campaigns:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##cmp_active", &tv, 1, 10))
                            { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }
                        // Type (4 Bytes, -8)
                        {
                            uint32_t* p = (uint32_t*)(cp - 0x8); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text(T("类型:", "Type:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##cmp_type", &tv, 1, 10))
                            { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }
                        // Race (4 Bytes, -4)
                        {
                            uint32_t* p = (uint32_t*)(cp - 0x4); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text(T("种族:", "Race:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##cmp_race", &tv, 1, 10))
                            { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }
                        // Count (4 Bytes, -10)
                        {
                            uint32_t* p = (uint32_t*)(cp - 0x10); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text(T("数量:", "Count:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##cmp_count", &tv, 1, 10))
                            { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }
                        // Campaign ID (4 Bytes, -14)
                        {
                            uint32_t* p = (uint32_t*)(cp - 0x14); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text(T("战役ID:", "Campaign ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##cmp_id", &tv, 1, 10))
                            { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }
                        // Planet (4 Bytes, -C)
                        {
                            uint32_t* p = (uint32_t*)(cp - 0xC); uint32_t v = *p; int tv = (int)v;
                            ImGui::Text(T("行星:", "Planet:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                            if (ImGui::InputInt("##cmp_planet", &tv, 1, 10))
                            { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                        }
                    }
                }
                __except (EXCEPTION_EXECUTE_HANDLER)
                {
                    ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                        T("读取内存异常", "Memory read exception"));
                }
            }
            ImGui::TreePop();
        }
        } // end else (地图编辑已启用)
    }

    RenderGenerationSettings();

    // ===== 操作编辑 (Operation Editor) - 与地图生成设置平级 =====
    if (ImGui::CollapsingHeader(T("操作编辑", "Operation Editor"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用操作编辑", "Enable Operation Editor"), &Menu::操作编辑);
        ImGui::Separator();

        if (!Menu::操作编辑)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用操作编辑\"以启用", "Check \"Enable Operation Editor\" to enable"));
        }
        else if (!g_操作编辑存值)
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("Hook未生效 (进入游戏后勾选启用)", "Hook not active (enable after entering game)"));
        }
        else
        {
            __try
            {
                uintptr_t op = *(uintptr_t*)g_操作编辑存值;  // operationPTR
                if (!op)
                {
                    ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
                        T("指针未捕获, 进入操作界面后重试", "Pointer not captured, open operation menu"));
                }
                else
                {
                    float lw = 160.0f;

                    // Operation Type (4 Bytes, +0)
                    {
                        static bool s_opTypeDropdown = true;
                        uint32_t* p = (uint32_t*)(op + 0x0); uint64_t v = (uint64_t)(*p);
                        ImGui::Text(T("操作类型:", "Operation Type:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (HashCombo("##op2_type", &v, 地图编辑器操作类型ID, &s_opTypeDropdown))
                        { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Operation Seed (4 Bytes, -0x2C)
                    {
                        uint32_t* p = (uint32_t*)(op - 0x2C); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("操作种子:", "Operation Seed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##op2_seed", &tv, 1, 100))
                        { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Active Modifiers (4 Bytes, +0xC)
                    {
                        uint32_t* p = (uint32_t*)(op + 0xC); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("活跃修饰符:", "Active Modifiers:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##op2_mod", &tv, 1, 10))
                        { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }

                    // ---- 子折叠框: 操作修饰符 (12个) ----
                    ImGui::Separator();
                    if (ImGui::TreeNodeEx(T("操作修饰符 (最多12个)", "Operation Modifiers (max 12)"), ImGuiTreeNodeFlags_DefaultOpen))
                    {
                        ImGui::Checkbox(T("启用修饰符注入", "Enable Modifier Injection"), &Menu::操作修饰符);

                        if (!Menu::操作修饰符)
                        {
                            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                                T("需同时启用操作编辑", "Requires Operation Editor enabled"));
                        }
                        else if (!g_操作修饰符数据)
                        {
                            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                                T("Hook未生效", "Hook not active"));
                        }
                        else
                        {
                            static bool s_modDropdown[12] = { true,true,true,true,true,true,true,true,true,true,true,true };
                            for (int m = 0; m < 12; m++)
                            {
                                uint32_t* mp = (uint32_t*)(g_操作修饰符数据 + (uintptr_t)m * 4);
                                uint64_t mv = (uint64_t)(*mp);
                                char mlbl[24]; snprintf(mlbl, sizeof(mlbl), "##op2_m%d", m);
                                ImGui::Text(T("修饰符 #%d:", "Modifier #%d:"), m + 1); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                                if (HashCombo(mlbl, &mv, 地图编辑器修饰符ID, &s_modDropdown[m]))
                                { uint32_t nv = (uint32_t)mv; WriteGameMemory(mp, &nv, sizeof(nv)); }
                            }
                        }
                        ImGui::TreePop();
                    }
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("读取内存异常", "Memory read exception"));
            }
        }
    }
}
///////////// 地图修改////////////////////////// 地图修改////////////////////////// 地图修改////////////////////////// 地图修改/////////////

// ========== 地图生成设置 (Generation Settings) ==========
static void RenderGenerationSettings()
{
    if (!ImGui::CollapsingHeader(T("地图生成设置", "Generation Settings"), ImGuiTreeNodeFlags_DefaultOpen))
        return;

    ImGui::Checkbox(T("启用地图生成设置", "Enable Generation Settings"), &Menu::地图生成设置);
    ImGui::Separator();

    if (!Menu::地图生成设置)
    {
        ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
            T("请先勾选\"启用地图生成设置\"以启用", "Check \"Enable Generation Settings\" to enable"));
        return;
    }
    if (!g_地图生成设置)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("Hook未生效 (进入游戏后勾选启用)", "Hook not active (enable after entering game)"));
        return;
    }

    __try
    {
        uintptr_t d = g_地图生成设置;
        const float lw = 220.0f;

        // 顶层字段
        { float* p = (float*)(d + 0x00); float v = *p; ImGui::Text("%s", T("地点之间距离:", "Distance Between Locations:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gs_dist", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
        { float* p = (float*)(d + 0x04); float v = *p; ImGui::Text("%s", T("填充率:", "Fill Rate:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputFloat("##gs_fill", &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }

        // ===== Layers (4 个) =====
        if (ImGui::CollapsingHeader(T("层 (Layer)", "Layers"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            const uint32_t baseLayers[4] = { 0xB8, 0xCC, 0xE0, 0xF4 };
            const uint32_t baseDiff[4]   = { 0xC8, 0xDC, 0xF0, 0x104 };
            for (int i = 0; i < 4; i++)
            {
                char hdr[32]; snprintf(hdr, sizeof(hdr), "%s #%d", T("层", "Layer"), i + 1);
                if (!ImGui::TreeNode(hdr)) continue;

                uint32_t* pSpawn = (uint32_t*)(d + baseLayers[i] + 0x00);
                uint32_t* pMinL  = (uint32_t*)(d + baseLayers[i] + 0x04);
                uint32_t* pMaxL  = (uint32_t*)(d + baseLayers[i] + 0x08);
                uint32_t* pPri   = (uint32_t*)(d + baseLayers[i] + 0x0C);
                uint8_t*  pDiff  = (uint8_t*)(d + baseDiff[i]);

                { uint32_t v = *pSpawn; ImGui::Text("%s", T("生成层:", "Layer To Spawn:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_lspawn%d", i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(pSpawn, &v, sizeof(v)); }
                { uint32_t v = *pMinL; ImGui::Text("%s", T("最小战利品生成:", "Min Loot Spawn:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_lmin%d", i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(pMinL, &v, sizeof(v)); }
                { uint32_t v = *pMaxL; ImGui::Text("%s", T("最大战利品生成:", "Max Loot Spawn:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_lmax%d", i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(pMaxL, &v, sizeof(v)); }
                { uint32_t v = *pPri; ImGui::Text("%s", T("优先级:", "Priority:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_lpri%d", i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(pPri, &v, sizeof(v)); }
                { uint8_t b = *pDiff; int minD = b & 0x0F; int maxD = (b >> 4) & 0x0F;
                    ImGui::Text("%s", T("最小难度:", "Min Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id1[16]; snprintf(id1, sizeof(id1), "##gs_lmind%d", i);
                    if (ImGui::InputInt(id1, &minD)) { if (minD < 0) minD = 0; if (minD > 15) minD = 15; uint8_t nv = (uint8_t)((b & 0xF0) | (minD & 0x0F)); WriteGameMemory(pDiff, &nv, sizeof(nv)); }
                    ImGui::Text("%s", T("最大难度:", "Max Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id2[16]; snprintf(id2, sizeof(id2), "##gs_lmaxd%d", i);
                    if (ImGui::InputInt(id2, &maxD)) { if (maxD < 0) maxD = 0; if (maxD > 15) maxD = 15; uint8_t nv = (uint8_t)((b & 0x0F) | ((maxD & 0x0F) << 4)); WriteGameMemory(pDiff, &nv, sizeof(nv)); }
                }
                ImGui::TreePop();
            }
        }

        // ===== Spawn Limit =====
        if (ImGui::CollapsingHeader(T("生成限制", "Spawn Limit"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            { uint32_t* p = (uint32_t*)(d + 0x108); uint32_t v = *p; ImGui::Text("%s", T("地点子类别:", "Location Sub Category:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputScalar("##gs_subcat", ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
            { uint32_t* p = (uint32_t*)(d + 0x10C); uint32_t v = *p; ImGui::Text("%s", T("最大数量:", "Max Amount:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); if (ImGui::InputScalar("##gs_maxam", ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
        }

        // ===== Cache Loot Tables (5 个 ID) =====
        if (ImGui::CollapsingHeader(T("缓存战利品表", "Cache Loot Tables"), ImGuiTreeNodeFlags_DefaultOpen))
        {
            // ID 起始偏移: #1=0x110, #2=0x138, #3=0x160, #3(Currency)=0x188, #4=0x1B0, #4(Repeat)=0x1D8, #5=0x200
            const uint32_t idOffs[7] = { 0x110, 0x138, 0x160, 0x188, 0x1B0, 0x1D8, 0x200 };
            const char* idNames[7]   = { "#1", "#2", "#3", "#3 (Currency)", "#4", "#4 (Repeat)", "#5" };
            // 第 5 字段 (offset+0x10) 的命名: ID#4/#4(Repeat)/#5 处实际为 Chance Repeat 而非 Max Packages Allowed
            const char* p5_zh[7] = {
                "最大允许包数:", "最大允许包数:", "最大允许包数:", "最大允许包数:",
                "几率 (Repeat):", "几率 (Repeat 2):", "几率 (Repeat):"
            };
            const char* p5_en[7] = {
                "Max Packages Allowed:", "Max Packages Allowed:", "Max Packages Allowed:", "Max Packages Allowed:",
                "Chance (Repeat):", "Chance (Repeat 2):", "Chance (Repeat):"
            };
            for (int i = 0; i < 7; i++)
            {
                char hdr[48]; snprintf(hdr, sizeof(hdr), "ID %s", idNames[i]);
                if (!ImGui::TreeNode(hdr)) continue;
                uintptr_t b = d + idOffs[i];
                { uint32_t* p = (uint32_t*)(b + 0x00); uint32_t v = *p; ImGui::Text("%s", T("ID:", "ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_id%d", i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
                { uint32_t* p = (uint32_t*)(b + 0x04); uint32_t v = *p; ImGui::Text("%s", T("几率:", "Chance:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_ch%d", i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
                { int32_t* p = (int32_t*)(b + 0x08); int32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("最小难度:", "Min Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_imin%d", i); if (ImGui::InputInt(id, &tv)) { int32_t nv = (int32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
                { int32_t* p = (int32_t*)(b + 0x0C); int32_t v = *p; int tv = (int)v; ImGui::Text("%s", T("最大难度:", "Max Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_imax%d", i); if (ImGui::InputInt(id, &tv)) { int32_t nv = (int32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
                { int32_t* p = (int32_t*)(b + 0x10); int32_t v = *p; int tv = (int)v; ImGui::Text("%s", T(p5_zh[i], p5_en[i])); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[16]; snprintf(id, sizeof(id), "##gs_p5_%d", i); if (ImGui::InputInt(id, &tv)) { int32_t nv = (int32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); } }
                ImGui::TreePop();
            }

            // Entities 共 3 组 (Support Weapons / SC / MRS)
            struct EntityGroup { const char* zh; const char* en; uint32_t base; int count; };
            EntityGroup groups[3] = {
                { "实体 (支援武器)", "Entities (Support Weapons)", 0x228, 3 },
                { "实体 (SC)", "Entities (SC)", 0x4C8, 2 },
                { "实体 (奖章/补给/样本)", "Entities (Medals/Reqs/Samples)", 0x558, 3 },
            };
            // Entity Hash 下拉/编辑切换状态 (3 组 × 最多 3 个)
            static bool s_ehDropdown[3][3] = {
                { true, true, true }, { true, true, true }, { true, true, true }
            };
            for (int g = 0; g < 3; g++)
            {
                if (!ImGui::CollapsingHeader(T(groups[g].zh, groups[g].en))) continue;
                for (int i = 0; i < groups[g].count; i++)
                {
                    char hdr[64]; snprintf(hdr, sizeof(hdr), "%s #%d", T("实体", "Entity"), i + 1);
                    if (!ImGui::TreeNode(hdr)) continue;
                    uintptr_t eb = d + groups[g].base + (uintptr_t)i * 0x30;
                    { uint64_t* p = (uint64_t*)(eb + 0x00); uint64_t v = *p; ImGui::Text("%s", T("实体哈希:", "Entity Hash:")); ImGui::SameLine(lw); char id[24]; snprintf(id, sizeof(id), "##gs_eh%d_%d", g, i); if (HashCombo(id, &v, 空投物品ID, &s_ehDropdown[g][i])) WriteGameMemory(p, &v, sizeof(v)); }
                    { uint32_t* p = (uint32_t*)(eb + 0x08); uint32_t v = *p; ImGui::Text("%s", T("最小难度:", "Min Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[24]; snprintf(id, sizeof(id), "##gs_emin%d_%d", g, i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
                    { uint32_t* p = (uint32_t*)(eb + 0x0C); uint32_t v = *p; ImGui::Text("%s", T("最大难度:", "Max Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[24]; snprintf(id, sizeof(id), "##gs_emax%d_%d", g, i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
                    { uint32_t* p = (uint32_t*)(eb + 0x10); uint32_t v = *p; ImGui::Text("%s", T("种族类型:", "Race Type:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[24]; snprintf(id, sizeof(id), "##gs_erc%d_%d", g, i); if (ImGui::InputScalar(id, ImGuiDataType_U32, &v)) WriteGameMemory(p, &v, sizeof(v)); }
                    const char* posLbl[3] = { "Pos X", "Pos Y", "Pos Z" };
                    const char* rotLbl[3] = { "Rot X", "Rot Y", "Rot Z" };
                    for (int k = 0; k < 3; k++) { float* p = (float*)(eb + 0x14 + (uintptr_t)k * 4); float v = *p; ImGui::Text("%s %s:", T("生成偏移", "Spawn Offset"), posLbl[k]); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[24]; snprintf(id, sizeof(id), "##gs_ep%d_%d_%d", g, i, k); if (ImGui::InputFloat(id, &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
                    for (int k = 0; k < 3; k++) { float* p = (float*)(eb + 0x20 + (uintptr_t)k * 4); float v = *p; ImGui::Text("%s %s:", T("生成偏移", "Spawn Offset"), rotLbl[k]); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1); char id[24]; snprintf(id, sizeof(id), "##gs_er%d_%d_%d", g, i, k); if (ImGui::InputFloat(id, &v, 0.1f, 1.0f, "%.4f")) WriteGameMemory(p, &v, sizeof(v)); }
                    ImGui::TreePop();
                }
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
            T("读取内存异常", "Memory read exception"));
    }
}
///////////// 地图修改////////////////////////// 地图修改////////////////////////// 地图修改////////////////////////// 地图修改/////////////

// ========== 任务编辑: 结构布局 ==========
// 基址 = 任务修改 Hook 抓到的 rax 活指针(真实游戏结构)。
// 注意: CE 表的偏移是从 hd.dll 显示全局 [hd.dll+6832F0]+0x18 量起的,
// hd.dll+177FF0 把 [rax+N] 拷到 [全局+0x18+N], 故 真实偏移 = CE偏移 - 0x18。
// 字段(全部相对 rax, 括号内为 CE 偏移):
//     +0x00 派系ID(U32,CE18)  +0x04 类型ID(U32,CE1C)
//     +0x38 间隔最小A(F,CE50)  +0x3C 间隔最大A(F,CE54)
//     +0x40 间隔最小B(F,CE58)  +0x44 间隔最大B(F,CE5C)
//     +0x48 单次刷新上限(U32,CE60) +0x4C 基础数量上限(U32,CE64) +0x50 期望数量(U32,CE68)
//     +0x74 任务时间秒(F,CE8C)  +0x78 预算覆盖(F,CE90)
#define 任务条目基址 0x28
#define 任务条目步长 0x18
#define 任务条目数量 32

// 任务类型枚举 (头部 +0x18 与条目内 +0x0C 共用)
static std::vector<HashEntry> 任务类型列表 = {
    { 0, "Main",            "主线"     },
    { 1, "Branch",          "分支"     },
    { 2, "Unknown",         "未知"     },
    { 3, "Branch-Single",   "分支-单个" },
    { 4, "Branch-Multi",    "分支-多个" },
    { 5, "Extract",         "撤离"     },
    { 6, "Placeholder",     "占位"     },
};

// 每项独立的下拉框开关: [0]=头部任务类型, [1..32]=条目任务ID, [33..64]=条目任务类型
static bool g_任务编辑ID下拉[任务条目数量] = {};
static bool g_任务编辑类型下拉[任务条目数量] = {};
static bool g_任务编辑下拉初始化 = false;

// 字段渲染: 4 字节无符号
static void 任务字段U32(const char* label, uintptr_t addr, float lw)
{
    uint32_t v = *(uint32_t*)addr;
    ImGui::Text("%s", label);
    ImGui::SameLine(lw);
    ImGui::SetNextItemWidth(-1);
    uint32_t step = 1, fast = 100;
    if (ImGui::InputScalar("##u32", ImGuiDataType_U32, &v, &step, &fast, "%u"))
        WriteGameMemory((void*)addr, &v, sizeof(v));
}

// 字段渲染: Float
static void 任务字段F32(const char* label, uintptr_t addr, float lw)
{
    float v = *(float*)addr;
    ImGui::Text("%s", label);
    ImGui::SameLine(lw);
    ImGui::SetNextItemWidth(-1);
    if (ImGui::InputFloat("##f32", &v, 1.0f, 10.0f, "%.3f"))
        WriteGameMemory((void*)addr, &v, sizeof(v));
}

// ========== 任务编辑 ==========
static void Render任务编辑()
{
    // ── 折叠框1: 启用任务修改 ──
    if (ImGui::CollapsingHeader(T("启用任务修改", "Enable Mission Edit"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用##任务修改开关", "Enable##MissionEditToggle"), &Menu::任务修改);

        if (!Menu::任务修改)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用\"以启用", "Check \"Enable\" to enable"));
        }
        else
        {
            ModuleInfo mod = GetGameModule();
            if (!mod.base)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), T("无法获取game.dll模块", "Cannot get game.dll module"));
            }
            else
            {
                // 首次进入把所有下拉开关默认打开
                if (!g_任务编辑下拉初始化)
                {
                    g_任务编辑下拉初始化 = true;
                    g_任务编辑类型下拉1 = true;
                    for (int i = 0; i < 任务条目数量; i++)
                    { g_任务编辑ID下拉[i] = true; g_任务编辑类型下拉[i] = true; }
                }

                uintptr_t dataAddr = g_任务修改存值1 ? *(uintptr_t*)g_任务修改存值1 : 0;

                if (!dataAddr || dataAddr < 0x10000 || dataAddr == 0xFFFFFFFFFFFFFFFF)
                {
                    ImGui::TextColored(ImVec4(1, 0.8f, 0.3f, 1), "%s",
                        T("(等待游戏触发... 请打开任务界面)", "(waiting for game trigger... please open mission interface)"));
                }
                else
                {
                    float lw = 130.0f;

                    // ── 身份 (CE 0x18/0x1C → 真实 0x00/0x04) ──
                    ImGui::PushID("f_fac"); 任务字段U32(T("派系ID:", "Faction ID:"), dataAddr + 0x00, lw); ImGui::PopID();
                    ImGui::PushID("f_typ"); 任务字段U32(T("类型ID:", "Type ID:"),   dataAddr + 0x04, lw); ImGui::PopID();

                    ImGui::Separator();

                    // ── 数量 (CE 0x60/0x64/0x68 → 真实 0x48/0x4C/0x50) ──
                    ImGui::PushID("f_scap"); 任务字段U32(T("单次刷新上限:", "Per-Wave Cap:"), dataAddr + 0x48, lw); ImGui::PopID();
                    ImGui::PushID("f_bcap"); 任务字段U32(T("基础数量上限:", "Base Cap:"),     dataAddr + 0x4C, lw); ImGui::PopID();
                    ImGui::PushID("f_want"); 任务字段U32(T("期望数量:",     "Desired:"),      dataAddr + 0x50, lw); ImGui::PopID();

                    ImGui::Separator();

                    // ── 间隔刷新 两组区间 (CE 0x50~0x5C → 真实 0x38~0x44) ──
                    ImGui::PushID("f_minA"); 任务字段F32(T("巡逻队最小刷新:", "Patrol Min Interval:"), dataAddr + 0x38, lw); ImGui::PopID();
                    ImGui::PushID("f_maxA"); 任务字段F32(T("巡逻队最大刷新:", "Patrol Max Interval:"), dataAddr + 0x3C, lw); ImGui::PopID();
                    ImGui::PushID("f_minB"); 任务字段F32(T("拉烟最小刷新:", "Beacon Min Interval:"), dataAddr + 0x40, lw); ImGui::PopID();
                    ImGui::PushID("f_maxB"); 任务字段F32(T("拉烟最大刷新:", "Beacon Max Interval:"), dataAddr + 0x44, lw); ImGui::PopID();

                    ImGui::Separator();

                    // ── 时间 / 预算 (CE 0x8C/0x90 → 真实 0x74/0x78) ──
                    ImGui::PushID("f_time"); 任务字段F32(T("任务时间(秒):", "Mission Time(s):"), dataAddr + 0x74, lw); ImGui::PopID();
                    ImGui::PushID("f_budg"); 任务字段F32(T("预算覆盖:",     "Budget Override:"), dataAddr + 0x78, lw); ImGui::PopID();
                }
            }
        }
    }

    // ── 折叠框: 解锁星球 ──
    if (ImGui::CollapsingHeader(T("解锁星球", "Unlock Planets"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        bool upEn = Menu::解锁星球;
        if (ImGui::Checkbox(T("启用##解锁星球开关", "Enable##UnlockPlanetsToggle"), &upEn))
        {
            Menu::解锁星球 = upEn;
            解锁星球(upEn);
        }

        ImGui::SameLine();
        bool rm = Menu::解锁普通任务;
        if (ImGui::Checkbox(T("解锁普通任务##unlocknormalmission", "Unlock Normal Mission##unlocknormalmission"), &rm))
        {
            Menu::解锁普通任务 = rm;
            解锁普通任务(rm);
        }

        ImGui::SameLine();
        bool ucm = Menu::解锁城市任务;
        if (ImGui::Checkbox(T("解锁城市任务##unlockcitymission", "Unlock City Mission##unlockcitymission"), &ucm))
        {
            Menu::解锁城市任务 = ucm;
            解锁城市任务(ucm);
            // 关闭城市任务时一并关闭增加任务
            if (!ucm)
            {
                if (Menu::增加任务1) { Menu::增加任务1 = false; 增加任务1(false); }
                if (Menu::增加任务2) { Menu::增加任务2 = false; 增加任务2(false); }
            }
        }

        // 增加任务1/2 互斥单选, 依赖解锁城市任务
        ImGui::SameLine();
        if (!Menu::解锁城市任务) ImGui::BeginDisabled();
        if (ImGui::RadioButton(T("城市 N1 - N5##addmission1", "Add Mission 1##addmission1"), Menu::增加任务1))
        {
            if (Menu::增加任务1) { Menu::增加任务1 = false; 增加任务1(false); }
            else { 增加任务1(true); /* 函数内会清掉 增加任务2 */ Menu::增加任务1 = true; }
        }
        ImGui::SameLine();
        if (ImGui::RadioButton(T("城市 N6 - N10##addmission2", "Add Mission 2##addmission2"), Menu::增加任务2))
        {
            if (Menu::增加任务2) { Menu::增加任务2 = false; 增加任务2(false); }
            else { 增加任务2(true); Menu::增加任务2 = true; }
        }
        if (!Menu::解锁城市任务) ImGui::EndDisabled();

        if (!Menu::解锁星球)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用\"以启用", "Check \"Enable\" to enable"));
        }
        else if (g_解锁星球存值)
        {
            static bool s_解锁星球下拉 = true;
            uintptr_t valAddr = g_解锁星球存值 + 解锁星球选中偏移;  // 0x418, 与回调读取一致
            uint32_t curVal = *(uint32_t*)valAddr;
            uint64_t curVal64 = curVal;
            float lw = 120.0f;

            ImGui::Text("%s", T("写入值:", "Write Value:"));
            ImGui::SameLine(lw);

            bool changed = false;
            if (s_解锁星球下拉)
            {
                int ci = -1;
                for (int i = 0; i < (int)解锁星球ID列表.size(); i++)
                    if (解锁星球ID列表[i].hash == curVal64) { ci = i; break; }
                float avail = ImGui::GetContentRegionAvail().x - 100.0f;
                if (avail < 100.0f) avail = 100.0f;
                ImGui::SetNextItemWidth(avail);
                if (ImGui::Combo("##unlockPlanet_v", &ci, HashComboGetter, (void*)&解锁星球ID列表, (int)解锁星球ID列表.size()))
                {
                    if (ci >= 0 && ci < (int)解锁星球ID列表.size())
                    { curVal = (uint32_t)解锁星球ID列表[ci].hash; changed = true; }
                }
            }
            else
            {
                char buf[16]; snprintf(buf, sizeof(buf), "%u", curVal);
                float avail = ImGui::GetContentRegionAvail().x - 100.0f;
                if (avail < 100.0f) avail = 100.0f;
                ImGui::SetNextItemWidth(avail);
                if (ImGui::InputText("##unlockPlanet_v_i", buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
                { curVal = (uint32_t)strtoul(buf, nullptr, 10); changed = true; }
            }
            ImGui::SameLine();
            ImGui::Checkbox(T("下拉框##unlockPlanet", "Dropdown##unlockPlanet"), &s_解锁星球下拉);

            if (changed)
                *(uint32_t*)valAddr = curVal;
        }
    }

    // ── 折叠框: 任务操作修改 (Mission Editor) - 与启用任务修改同级 ──
    if (ImGui::CollapsingHeader(T("任务操作修改", "Mission Editor"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用任务操作修改", "Enable Mission Editor"), &Menu::任务操作修改);
        ImGui::Separator();

        if (!Menu::任务操作修改)
        {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
                T("请先勾选\"启用任务操作修改\"以启用", "Check \"Enable Mission Editor\" to enable"));
        }
        else if (!g_任务操作存值)
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("Hook未生效 (进入游戏后勾选启用)", "Hook not active (enable after entering game)"));
        }
        else
        {
            __try
            {
                uintptr_t me = *(uintptr_t*)g_任务操作存值;  // missionEditorPTR
                if (!me)
                {
                    ImGui::TextColored(ImVec4(1, 0.6f, 0.3f, 1),
                        T("指针未捕获, 进入任务界面后重试", "Pointer not captured, open mission menu"));
                }
                else
                {
                    float lw = 160.0f;

                    // Mission (8 Bytes, +8)
                    {
                        static bool s_meMissionDropdown = true;
                        uint64_t* p = (uint64_t*)(me + 0x8); uint64_t v = *p;
                        ImGui::Text(T("任务:", "Mission:")); ImGui::SameLine(lw);
                        if (HashCombo("##me_mission", &v, 任务修改任务ID, &s_meMissionDropdown))
                            WriteGameMemory(p, &v, sizeof(v));
                    }
                    // Mission Type (4 Bytes, +0)
                    {
                        static bool s_meTypeDropdown = true;
                        uint32_t* p = (uint32_t*)(me + 0x0); uint64_t v = (uint64_t)(*p);
                        ImGui::Text(T("任务类型:", "Mission Type:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (HashCombo("##me_type", &v, 任务ID, &s_meTypeDropdown))
                        { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Operation Index (4 Bytes, -8)
                    {
                        uint32_t* p = (uint32_t*)(me - 0x8); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("操作索引:", "Operation Index:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##me_opidx", &tv, 1, 10))
                        { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Mission ID (4 Bytes, -4)
                    {
                        uint32_t* p = (uint32_t*)(me - 0x4); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("任务ID:", "Mission ID:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##me_id", &tv, 1, 10))
                        { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Mission Seed (4 Bytes, +4)
                    {
                        uint32_t* p = (uint32_t*)(me + 0x4); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("任务种子:", "Mission Seed:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##me_seed", &tv, 1, 100))
                        { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Difficulty (4 Bytes, +C)
                    {
                        static bool s_meDiffDropdown = true;
                        uint32_t* p = (uint32_t*)(me + 0xC); uint64_t v = (uint64_t)(*p);
                        ImGui::Text(T("难度:", "Difficulty:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (HashCombo("##me_diff", &v, 任务难度ID, &s_meDiffDropdown))
                        { uint32_t nv = (uint32_t)v; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Mission Index (4 Bytes, +14)
                    {
                        uint32_t* p = (uint32_t*)(me + 0x14); uint32_t v = *p; int tv = (int)v;
                        ImGui::Text(T("任务索引:", "Mission Index:")); ImGui::SameLine(lw); ImGui::SetNextItemWidth(-1);
                        if (ImGui::InputInt("##me_idx", &tv, 1, 10))
                        { uint32_t nv = (uint32_t)tv; WriteGameMemory(p, &nv, sizeof(nv)); }
                    }
                    // Mission UUID (String 36, -30) 只读显示
                    {
                        char* s = (char*)(me - 0x30);
                        char buf[37] = {0}; memcpy(buf, s, 36);
                        ImGui::Text(T("任务UUID:", "Mission UUID:")); ImGui::SameLine(lw);
                        ImGui::TextUnformatted(buf);
                    }
                }
            }
            __except (EXCEPTION_EXECUTE_HANDLER)
            {
                ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                    T("读取内存异常", "Memory read exception"));
            }
        }
    }

    // ── 折叠框2: 操作修改 ──
    if (ImGui::CollapsingHeader(T("操作编辑  S. 提供脚本支持", "S. Provide script support for operation editing"), ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox(T("启用##操作修改开关", "Enable##OpEditToggle"), &Menu::操作修改);

        static bool s_opIdxDropdown = true;
        float lw = 120.0f;

        bool enabled = Menu::操作修改;
        if (!enabled) ImGui::BeginDisabled();

        uintptr_t opPtr = (enabled && g_操作修改指针) ? *(uintptr_t*)g_操作修改指针 : 0;
        bool ptrValid = opPtr > 0x10000 && opPtr != 0xFFFFFFFFFFFFFFFF;

        if (enabled && !ptrValid)
        {
            ImGui::TextColored(ImVec4(1, 0.8f, 0.3f, 1), "%s",
                T("(等待游戏触发... 请打开操作界面)", "(waiting for game trigger...)"));
        }

        // 当前索引 +0x38，每帧从游戏读取显示
        uint32_t idxVal = ptrValid ? *(uint32_t*)(opPtr + 0x38) : 0;
        uint64_t idxVal64 = idxVal;
        bool idxChanged = false;

        ImGui::Text("%s", T("操作索引:", "Op Index:"));
        ImGui::SameLine(lw);
        if (s_opIdxDropdown)
        {
            int ci = -1;
            for (int i = 0; i < (int)当前操作索引ID.size(); i++)
                if (当前操作索引ID[i].hash == idxVal64) { ci = i; break; }
            float avail = ImGui::GetContentRegionAvail().x - 100.0f;
            if (avail < 100.0f) avail = 100.0f;
            ImGui::SetNextItemWidth(avail);
            if (ImGui::Combo("##op_idx", &ci, HashComboGetter, (void*)&当前操作索引ID, (int)当前操作索引ID.size()))
            {
                if (ci >= 0 && ci < (int)当前操作索引ID.size())
                { idxVal = (uint32_t)当前操作索引ID[ci].hash; idxChanged = true; }
            }
        }
        else
        {
            char buf[16]; snprintf(buf, sizeof(buf), "%u", idxVal);
            float avail = ImGui::GetContentRegionAvail().x - 100.0f;
            if (avail < 100.0f) avail = 100.0f;
            ImGui::SetNextItemWidth(avail);
            if (ImGui::InputText("##op_idx_i", buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
            { idxVal = (uint32_t)strtoul(buf, nullptr, 10); idxChanged = true; }
        }
        ImGui::SameLine();
        ImGui::Checkbox(T("下拉框##opIdx", "Dropdown##opIdx"), &s_opIdxDropdown);
        if (idxChanged && ptrValid)
            WriteGameMemory((void*)(opPtr + 0x38), &idxVal, sizeof(idxVal));

        // 当前种子 +0x0C，每帧从游戏读取显示
        uint32_t seedVal = ptrValid ? *(uint32_t*)(opPtr + 0x0C) : 0;
        int seedInt = (int)seedVal;
        ImGui::Text("%s", T("操作种子:", "Op Seed:"));
        ImGui::SameLine(lw);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputInt("##op_seed", &seedInt, 1, 100) && ptrValid)
        {
            if (seedInt < 0) seedInt = 0;
            uint32_t nv = (uint32_t)seedInt;
            WriteGameMemory((void*)(opPtr + 0x0C), &nv, sizeof(nv));
        }

        if (!enabled) ImGui::EndDisabled();
    }

    // ── 交换所有非城市操作 ──
    ImGui::Separator();
    if (ImGui::Checkbox(T("交换所有非城市操作", "Swap All Non-City Ops"), &Menu::交换所有非城市操作))
        交换所有非城市操作(Menu::交换所有非城市操作);

    {
        static bool s_swapDropdown = true;
        bool swapEnabled = Menu::交换所有非城市操作 && g_交换非城市cave;
        if (!swapEnabled) ImGui::BeginDisabled();

        uintptr_t valAddr = swapEnabled ? (g_交换非城市cave + 0x03) : 0;
        uint32_t curType = swapEnabled ? *(uint32_t*)valAddr : 0x0B;
        uint64_t curType64 = curType;
        bool typeChanged = false;

        ImGui::Text("%s", T("操作类型:", "Op Type:"));
        ImGui::SameLine(120.0f);
        if (s_swapDropdown)
        {
            int ci = -1;
            for (int i = 0; i < (int)交换所有操作非城市索引ID.size(); i++)
                if ((uint64_t)交换所有操作非城市索引ID[i].hash == curType64) { ci = i; break; }
            float avail = ImGui::GetContentRegionAvail().x - 100.0f;
            if (avail < 100.0f) avail = 100.0f;
            ImGui::SetNextItemWidth(avail);
            if (ImGui::Combo("##swap_op_type", &ci, HashComboGetter, (void*)&交换所有操作非城市索引ID, (int)交换所有操作非城市索引ID.size()))
            {
                if (ci >= 0 && ci < (int)交换所有操作非城市索引ID.size())
                { curType = (uint32_t)交换所有操作非城市索引ID[ci].hash; typeChanged = true; }
            }
        }
        else
        {
            char buf[16]; snprintf(buf, sizeof(buf), "%u", curType);
            float avail = ImGui::GetContentRegionAvail().x - 100.0f;
            if (avail < 100.0f) avail = 100.0f;
            ImGui::SetNextItemWidth(avail);
            if (ImGui::InputText("##swap_op_type_i", buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
            { curType = (uint32_t)strtoul(buf, nullptr, 10); typeChanged = true; }
        }
        ImGui::SameLine();
        ImGui::Checkbox(T("下拉框##swapOpType", "Dropdown##swapOpType"), &s_swapDropdown);
        if (typeChanged && swapEnabled)
            WriteGameMemory((void*)valAddr, &curType, sizeof(curType));

        if (!swapEnabled) ImGui::EndDisabled();
    }

    // ── 交换所有非城市种子 ──
    ImGui::Separator();
    if (ImGui::Checkbox(T("交换所有非城市种子", "Swap All Non-City Seed"), &Menu::交换所有非城市种子))
        交换所有非城市种子(Menu::交换所有非城市种子);

    {
        bool seedEnabled = Menu::交换所有非城市种子 && g_交换非城市种子地址;
        if (!seedEnabled) ImGui::BeginDisabled();

        uintptr_t seedAddr = seedEnabled ? (g_交换非城市种子地址 + 0x03) : 0;
        uint32_t curSeed = seedEnabled ? *(uint32_t*)seedAddr : 0x12345678;

        ImGui::Text("%s", T("种子值:", "Seed:"));
        ImGui::SameLine(120.0f);
        ImGui::SetNextItemWidth(-1);
        char buf[16]; snprintf(buf, sizeof(buf), "%u", curSeed);
        if (ImGui::InputText("##swap_seed_val", buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal) && seedEnabled)
        {
            uint32_t nv = (uint32_t)strtoul(buf, nullptr, 10);
            WriteGameMemory((void*)seedAddr, &nv, sizeof(nv));
        }

        if (!seedEnabled) ImGui::EndDisabled();
    }

    // ── 交换所有城市索引 ──
    ImGui::Separator();
    if (ImGui::Checkbox(T("交换所有城市索引", "Swap All City Index"), &Menu::交换所有城市索引))
        交换所有城市索引(Menu::交换所有城市索引);

    {
        static bool s_cityDropdown = true;
        bool cityEnabled = Menu::交换所有城市索引 && g_交换城市索引cave;
        if (!cityEnabled) ImGui::BeginDisabled();

        uintptr_t valAddr = cityEnabled ? (g_交换城市索引cave + 0x03) : 0;
        uint32_t curIdx = cityEnabled ? *(uint32_t*)valAddr : 0x0B;
        uint64_t curIdx64 = curIdx;
        bool idxChanged = false;

        ImGui::Text("%s", T("城市索引:", "City Index:"));
        ImGui::SameLine(120.0f);
        if (s_cityDropdown)
        {
            int ci = -1;
            for (int i = 0; i < (int)交换所有城市索引ID.size(); i++)
                if ((uint64_t)交换所有城市索引ID[i].hash == curIdx64) { ci = i; break; }
            float avail = ImGui::GetContentRegionAvail().x - 100.0f;
            if (avail < 100.0f) avail = 100.0f;
            ImGui::SetNextItemWidth(avail);
            if (ImGui::Combo("##swap_city_idx", &ci, HashComboGetter, (void*)&交换所有城市索引ID, (int)交换所有城市索引ID.size()))
            {
                if (ci >= 0 && ci < (int)交换所有城市索引ID.size())
                { curIdx = (uint32_t)交换所有城市索引ID[ci].hash; idxChanged = true; }
            }
        }
        else
        {
            char buf[16]; snprintf(buf, sizeof(buf), "%u", curIdx);
            float avail = ImGui::GetContentRegionAvail().x - 100.0f;
            if (avail < 100.0f) avail = 100.0f;
            ImGui::SetNextItemWidth(avail);
            if (ImGui::InputText("##swap_city_idx_i", buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal))
            { curIdx = (uint32_t)strtoul(buf, nullptr, 10); idxChanged = true; }
        }
        ImGui::SameLine();
        ImGui::Checkbox(T("下拉框##swapCityIdx", "Dropdown##swapCityIdx"), &s_cityDropdown);
        if (idxChanged && cityEnabled)
            WriteGameMemory((void*)valAddr, &curIdx, sizeof(curIdx));

        if (!cityEnabled) ImGui::EndDisabled();
    }

    // ── 交换所有城市种子 ──
    ImGui::Separator();
    if (ImGui::Checkbox(T("交换所有城市种子", "Swap All City Seed"), &Menu::交换所有城市种子))
        交换所有城市种子(Menu::交换所有城市种子);

    {
        bool citySeedEnabled = Menu::交换所有城市种子 && g_交换城市种子地址;
        if (!citySeedEnabled) ImGui::BeginDisabled();

        uintptr_t seedAddr = citySeedEnabled ? (g_交换城市种子地址 + 0x03) : 0;
        uint32_t curSeed = citySeedEnabled ? *(uint32_t*)seedAddr : 0x12345678;

        ImGui::Text("%s", T("种子值:", "Seed:"));
        ImGui::SameLine(120.0f);
        ImGui::SetNextItemWidth(-1);
        char buf[16]; snprintf(buf, sizeof(buf), "%u", curSeed);
        if (ImGui::InputText("##swap_city_seed_val", buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal) && citySeedEnabled)
        {
            uint32_t nv = (uint32_t)strtoul(buf, nullptr, 10);
            WriteGameMemory((void*)seedAddr, &nv, sizeof(nv));
        }

        if (!citySeedEnabled) ImGui::EndDisabled();
    }
}

// ===== 自动呼叫战备 =====
static void Render自动战备()
{
    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1),
        T("每个槽位选一个战备并绑定热键; 游戏内按热键自动搓出召唤码。仅游戏窗口前台时生效, 不影响游戏外部。",
          "Pick a stratagem per slot and bind a key; press in-game to auto-input its code. Only works when the game is focused."));
    ImGui::Separator();

    // ---- 全局参数 ----
    ImGui::Checkbox(T("用方向键(否则WASD)", "Arrow keys (else WASD)"), &g_战备用方向键);
    ImGui::SameLine(); ImGui::SetNextItemWidth(90);
    ImGui::InputInt(T("按住ms", "Hold ms"), &g_战备按键间隔, 5, 20);
    if (g_战备按键间隔 < 5) g_战备按键间隔 = 5;
    ImGui::SameLine(); ImGui::SetNextItemWidth(90);
    ImGui::InputInt(T("间隔ms", "Gap ms"), &g_战备按键延迟, 5, 20);
    if (g_战备按键延迟 < 5) g_战备按键延迟 = 5;
    ImGui::TextColored(ImVec4(1, 0.85f, 0.2f, 1),
        T("确保游戏内战备呼叫的修饰键是 Ctrl, 移动键与上面选择的 WASD/方向键 一致。",
          "Make sure in-game stratagem modifier is Ctrl and movement keys match the WASD/Arrow choice above."));
    ImGui::Separator();

    // ---- 热键录制: 用基线法, 避免把打开录制时已按下的键误录 ----
    static bool 基线[256] = {};
    static int  基线槽 = -1;
    if (g_战备槽_录制 < 0)
        基线槽 = -1;
    else if (基线槽 != g_战备槽_录制)   // 刚进入录制: 记录当前按键基线
    {
        for (int vk = 0; vk < 256; vk++)
            基线[vk] = (GetAsyncKeyState(vk) & 0x8000) != 0;
        基线槽 = g_战备槽_录制;
    }
    else   // 录制中: 捕捉新按下的键(不在基线里的)
    {
        for (int vk = 0x08; vk <= 0xFE; vk++)
        {
            bool 现按 = (GetAsyncKeyState(vk) & 0x8000) != 0;
            if (!现按) { 基线[vk] = false; continue; }
            if (基线[vk]) continue;
            if (vk == VK_ESCAPE) { g_战备槽_录制 = -1; break; }   // Esc 取消
            for (int j = 0; j < 战备槽位数; ++j)   // 同键只归一个槽
                if (j != g_战备槽_录制 && g_战备槽_热键[j] == vk)
                    g_战备槽_热键[j] = 0;
            g_战备槽_热键[g_战备槽_录制] = vk;
            g_战备槽_录制 = -1;
            break;
        }
    }
    // ---- 14 个槽位, 每行两个 ----
    ImGui::Columns(2, "strat_cols", true);
    for (int i = 0; i < 战备槽位数; ++i)
    {
        ImGui::PushID(i);
        int idx = g_战备槽_序列索引[i];

        ImGui::Text(T("槽%d", "S%d"), i + 1);
        ImGui::SameLine();

        // 下拉框预览文本
        char preview[96];
        if (idx >= 0 && idx < (int)战备序列表.size())
            snprintf(preview, sizeof(preview), "%s", T(战备序列表[idx].cn, 战备序列表[idx].en));
        else
            snprintf(preview, sizeof(preview), "%s", T("(空)", "(empty)"));

        // 战备下拉框: 数据源=战备序列表, 选中存本地下标
        ImGui::SetNextItemWidth(ImGui::GetColumnWidth() - 115);
        if (ImGui::BeginCombo("##sel", preview))
        {
            if (ImGui::Selectable(T("(空)", "(empty)"), idx < 0))
                g_战备槽_序列索引[i] = -1;
            for (int k = 0; k < (int)战备序列表.size(); ++k)
            {
                const 战备项& e = 战备序列表[k];
                // seq 为空 = 分类标题行: 灰色不可选
                if (!e.seq || !e.seq[0])
                {
                    ImGui::TextDisabled("%s", T(e.cn, e.en));
                    continue;
                }
                char it[160];
                snprintf(it, sizeof(it), "%s##k%d", T(e.cn, e.en), k);  // 不再显示召唤码
                if (ImGui::Selectable(it, k == idx))
                    g_战备槽_序列索引[i] = k;
            }
            ImGui::EndCombo();
        }

        // 绑定按钮
        ImGui::SameLine();
        char btn[48];
        if (g_战备槽_录制 == i)
            snprintf(btn, sizeof(btn), "%s", T("按键(Esc)", "Key(Esc)"));
        else if (g_战备槽_热键[i] > 0)
            snprintf(btn, sizeof(btn), T("热键:%s", "Key:%s"), MenuHotkeyName(g_战备槽_热键[i]));
        else
            snprintf(btn, sizeof(btn), "%s", T("绑定", "Bind"));
        if (ImGui::Button(btn, ImVec2(-1, 0)))
            g_战备槽_录制 = (g_战备槽_录制 == i) ? -1 : i;

        ImGui::PopID();
        ImGui::NextColumn();
    }
    ImGui::Columns(1);
}

static void Render手动材料()
{
    if (ImGui::Checkbox(T("启用添加样本", "Enable Add Samples"), &Menu::添加样本))
        添加样本(Menu::添加样本);

    ImGui::SameLine();

    bool enabled = Menu::添加样本 && g_sample_instant;

    if (!enabled)
    {
        ImGui::BeginDisabled();
    }

    float iw = 100.0f;

    // 普通 偏移0
    ImGui::SetNextItemWidth(iw);
    {
        int32_t v = enabled ? *(int32_t*)(g_sample_instant + 0) : 0;
        if (ImGui::InputInt("##s0", &v, 1, 10) && enabled)
            WriteGameMemory((void*)(g_sample_instant + 0), &v, sizeof(v));
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(T("普通", "Common"));

    ImGui::SameLine();

    // 高级 偏移4
    ImGui::SetNextItemWidth(iw);
    {
        int32_t v = enabled ? *(int32_t*)(g_sample_instant + 4) : 0;
        if (ImGui::InputInt("##s4", &v, 1, 10) && enabled)
            WriteGameMemory((void*)(g_sample_instant + 4), &v, sizeof(v));
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(T("高级", "Rare"));

    ImGui::SameLine();

    // 稀有 偏移8
    ImGui::SetNextItemWidth(iw);
    {
        int32_t v = enabled ? *(int32_t*)(g_sample_instant + 8) : 0;
        if (ImGui::InputInt("##s8", &v, 1, 10) && enabled)
            WriteGameMemory((void*)(g_sample_instant + 8), &v, sizeof(v));
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(T("稀有", "Super"));

    if (!enabled)
        ImGui::EndDisabled();

    ImGui::SameLine();

    if (ImGui::Checkbox(T("启用样本超限", "Enable Sample Limit"), &Menu::样本限制))
        样本限制(Menu::样本限制);

    // ---- 超级结算 ----
    if (ImGui::Checkbox(T("启用超级结算", "Enable Super Reward"), &Menu::超级结算))
        超级结算(Menu::超级结算);

    ImGui::SameLine();

    bool enabled3 = Menu::超级结算 && g_reward_mults;

    if (!enabled3)
        ImGui::BeginDisabled();

    // 奖章倍数 存值+0 (float)
    ImGui::SetNextItemWidth(iw);
    {
        float v = enabled3 ? *(float*)(g_reward_mults + 0) : 1.0f;
        if (ImGui::InputFloat("##r0", &v, 0.1f, 1.0f, "%.2f") && enabled3)
            WriteGameMemory((void*)(g_reward_mults + 0), &v, sizeof(v));
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(T("奖章", "Medal"));

    ImGui::SameLine();

    // 经验倍数 存值+4 (float)
    ImGui::SetNextItemWidth(iw);
    {
        float v = enabled3 ? *(float*)(g_reward_mults + 4) : 1.0f;
        if (ImGui::InputFloat("##r4", &v, 0.1f, 1.0f, "%.2f") && enabled3)
            WriteGameMemory((void*)(g_reward_mults + 4), &v, sizeof(v));
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(T("经验", "XP"));

    if (!enabled3)
        ImGui::EndDisabled();

    ImGui::Separator();

    if (ImGui::Checkbox(T("启用修改空投", "Enable Drop Override"), &Menu::修改空投))
        修改空投(Menu::修改空投);

    ImGui::SameLine(0, 8);

    {
        ImGui::SetNextItemWidth(110);
        int sel = g_修改空投选择;
        const char* 选项中[] = { "蓝币", "勋章", "申购单" };
        const char* 选项英[] = { "Super Credits", "Medals", "Req. Slips" };
        if (!Menu::修改空投) ImGui::BeginDisabled();
        if (ImGui::BeginCombo("##drop_type", T(选项中[sel], 选项英[sel])))
        {
            for (int i = 0; i < 3; i++)
            {
                bool selected = (sel == i);
                if (ImGui::Selectable(T(选项中[i], 选项英[i]), selected))
                    g_修改空投选择 = i;
                if (selected)
                    ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        if (!Menu::修改空投) ImGui::EndDisabled();
    }

    ImGui::SameLine(0, 15);

    if (ImGui::Checkbox(T("蓝币上限", "Credit Cap"), &Menu::蓝币上限))
        蓝币上限(Menu::蓝币上限);


    ImGui::Separator();

    static bool s_主线 = false, s_支线 = false, s_飞机 = false;
    if (ImGui::Checkbox(T("主线任务##mq", "Main Quest##mq"), &s_主线))
        主线任务(s_主线);
    ImGui::SameLine(0, 15);
    if (ImGui::Checkbox(T("支线任务##sq", "Side Quest##sq"), &s_支线))
        支线任务(s_支线);
    ImGui::SameLine(0, 15);
    if (ImGui::Checkbox(T("呼叫飞机##ca", "Call Aircraft##ca"), &s_飞机))
        呼叫飞机(s_飞机);
}
static void Render策略交换()
{
    // ── 1. 策略交换前置 ──────────────────────────────────────────
    if (ImGui::CollapsingHeader(T("策略交换前置", "Stratagem Swap Prerequisite")))
    {
        ImGui::TextDisabled(T("以下所有功能均依赖此前置，请先启用", "All features below require this, enable first"));
        if (ImGui::Checkbox(T("启用##pre", "Enable##pre"), &Menu::策略交换前置))
            策略交换前置(Menu::策略交换前置);
    }

    bool pre = Menu::策略交换前置;
    if (!pre)
        ImGui::TextColored(ImVec4(1,0.4f,0.4f,1), T("请先展开「策略交换前置」并启用", "Expand 'Prerequisite' and enable it first"));
    ImGui::Spacing();

    // ── 2. 策略选择交换 ──────────────────────────────────────────
    if (ImGui::CollapsingHeader(T("策略选择交换", "Stratagem Selection Swap")))
    {
        // 如果前置未启用，禁用整个区域
        if (!pre)
        {
            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1),
                T("需先启用策略交换前置", "Enable 'Prerequisite' first"));
            ImGui::BeginDisabled();
        }

        if (ImGui::Checkbox(T("启用##stratSwap", "Enable##stratSwap"), &Menu::策略选择交换))
            策略选择交换(Menu::策略选择交换);

        bool enabled = Menu::策略选择交换;
        if (!enabled) ImGui::BeginDisabled();

        if (!g_stratEdit_Val)
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("未获取到策略数据基址（请在游戏中打开策略选择界面）",
                    "No stratagem data base (open stratagem selection in-game)"));
        }
        else
        {
            static bool s_slotDropdown[4] = { true, true, true, true };
            const int slotIdOff[4]  = { 0x00, 0x28, 0x50, 0x78 };
            const int slotUsesOff[4]= { 0x04, 0x2C, 0x54, 0x7C };
            const char* slotLabels[] = {
                T("槽位 1", "Slot 1"),
                T("槽位 2", "Slot 2"),
                T("槽位 3", "Slot 3"),
                T("槽位 4", "Slot 4"),
            };

            for (int si = 0; si < 4; si++)
            {
                ImGui::Separator();
                ImGui::Text("%s  ", slotLabels[si]);
                ImGui::SameLine();

                // --- Stratagem ID ---
                uint32_t curId = 0;
                __try { curId = *(uint32_t*)(g_stratEdit_Val + slotIdOff[si]); }
                __except (EXCEPTION_EXECUTE_HANDLER) {}

                ImGui::Text("%s", T("策略ID:", "ID:"));
                ImGui::SameLine();
                uint64_t dv = curId;
                char idLabel[32]; snprintf(idLabel, sizeof(idLabel), "##StratSlotID_%d", si);
                if (HashCombo(idLabel, &dv, 策略ID, &s_slotDropdown[si], 300.0f))
                {
                    uint32_t nv = (uint32_t)dv;
                    __try { WriteGameMemory((void*)(g_stratEdit_Val + slotIdOff[si]), &nv, sizeof(nv)); }
                    __except (EXCEPTION_EXECUTE_HANDLER) {}
                }

                // --- Uses ---
                int32_t curUses = 0;
                __try { curUses = *(int32_t*)(g_stratEdit_Val + slotUsesOff[si]); }
                __except (EXCEPTION_EXECUTE_HANDLER) {}
                ImGui::SameLine(510.0f);
                ImGui::Text("%s", T("次数:", "Uses:"));
                ImGui::SameLine();
                int32_t usesVal = curUses;
                char usesLabel[32]; snprintf(usesLabel, sizeof(usesLabel), "##StratSlotUses_%d", si);
                ImGui::SetNextItemWidth(80.0f);
                if (ImGui::InputInt(usesLabel, &usesVal, 1, 10))
                {
                    __try { WriteGameMemory((void*)(g_stratEdit_Val + slotUsesOff[si]), &usesVal, sizeof(usesVal)); }
                    __except (EXCEPTION_EXECUTE_HANDLER) {}
                }
            } // for slots
        }

        if (!enabled) ImGui::EndDisabled();
        if (!pre)    ImGui::EndDisabled();
    }
    ImGui::Spacing();

    // ── 3. 任务策略ID ────────────────────────────────────────────
    if (ImGui::CollapsingHeader(T("任务策略ID", "Mission Stratagem IDs")))
    {
        if (!pre)
        {
            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1),
                T("需先启用策略交换前置", "Enable 'Prerequisite' first"));
            ImGui::BeginDisabled();
        }

        if (ImGui::Checkbox(T("启用##mission", "Enable##mission"), &Menu::任务策略ID))
            任务策略ID(Menu::任务策略ID);

        bool enabled2 = Menu::任务策略ID;
        if (!enabled2) ImGui::BeginDisabled();

        if (!g_missionstratslots)
        {
            ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1),
                T("未获取到任务策略数据基址", "No mission stratagem data base"));
        }
        else
        {
            static bool s_missionDropdown[8] = { true, true, true, true, true, true, true, true };
            const int missionOff[8] = { 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20 };

            for (int mi = 0; mi < 8; mi++)
            {
                uint32_t curId = 0;
                __try { curId = *(uint32_t*)(g_missionstratslots + missionOff[mi]); }
                __except (EXCEPTION_EXECUTE_HANDLER) {}

                char label[32]; snprintf(label, sizeof(label), T("槽位 %d:", "Slot %d:"), mi + 1);
                ImGui::Text("%s", label);
                ImGui::SameLine();
                uint64_t dv = curId;
                char mLabel[32]; snprintf(mLabel, sizeof(mLabel), "##MissionSlot_%d", mi);
                if (HashCombo(mLabel, &dv, 策略ID, &s_missionDropdown[mi], 300.0f))
                {
                    uint32_t nv = (uint32_t)dv;
                    __try { WriteGameMemory((void*)(g_missionstratslots + missionOff[mi]), &nv, sizeof(nv)); }
                    __except (EXCEPTION_EXECUTE_HANDLER) {}
                }
            }
        }

        if (!enabled2) ImGui::EndDisabled();
        if (!pre)      ImGui::EndDisabled();
    }
    ImGui::Spacing();

    // ── 4. 任务策略交换 ──────────────────────────────────────────
    if (ImGui::CollapsingHeader(T("任务策略交换", "Mission Stratagem Swap")))
    {
        if (!pre)
        {
            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1),
                T("需先启用策略交换前置", "Enable 'Prerequisite' first"));
            ImGui::BeginDisabled();
        }

        if (ImGui::Checkbox(T("启用##missionSwap", "Enable##missionSwap"), &Menu::任务策略交换))
            任务策略交换(Menu::任务策略交换);

        bool enabled3 = Menu::任务策略交换;
        if (!enabled3) ImGui::BeginDisabled();

        {
            static bool s_swapDropdown[2] = { true, true };
            const int swapOff[2] = { 0x00, 0x08 };

            for (int si = 0; si < 2; si++)
            {
                uint32_t curHash = 0;
                if (g_missionstrat_label)
                    __try { curHash = *(uint32_t*)(g_missionstrat_label + swapOff[si]); }
                    __except (EXCEPTION_EXECUTE_HANDLER) {}

                char label[32]; snprintf(label, sizeof(label), T("哈希 #%d:", "Hash #%d:"), si + 1);
                ImGui::Text("%s", label);
                ImGui::SameLine();
                uint64_t dv = curHash;
                char sLabel[32]; snprintf(sLabel, sizeof(sLabel), "##SwapHash_%d", si);
                if (HashCombo(sLabel, &dv, 策略任务ID, &s_swapDropdown[si], 300.0f))
                {
                    if (g_missionstrat_label)
                    {
                        uint32_t nv = (uint32_t)dv;
                        __try { WriteGameMemory((void*)(g_missionstrat_label + swapOff[si]), &nv, sizeof(nv)); }
                        __except (EXCEPTION_EXECUTE_HANDLER) {}
                    }
                }
            }
        }

        if (!enabled3) ImGui::EndDisabled();
        if (!pre)      ImGui::EndDisabled();
    }
    ImGui::Spacing();

    // ── 5. 空投舱交换 ────────────────────────────────────────────
    if (ImGui::CollapsingHeader(T("空投舱交换", "Hellpod Rack Swap")))
    {
        if (!pre)
        {
            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1),
                T("需先启用策略交换前置", "Enable 'Prerequisite' first"));
            ImGui::BeginDisabled();
        }

        if (ImGui::Checkbox(T("启用##rackSwap", "Enable##rackSwap"), &Menu::空投舱交换))
            空投舱交换(Menu::空投舱交换);

        bool enabled4 = Menu::空投舱交换;
        if (!enabled4) ImGui::BeginDisabled();

        {
            uintptr_t rkData = 0;
            if (g_rackValue) __try { rkData = *(uintptr_t*)g_rackValue; } __except (EXCEPTION_EXECUTE_HANDLER) {}

            static bool s_rackDropdown[8] = { true, true, true, true, true, true, true, true };
            static bool s_rackNodeDropdown[8] = { true, true, true, true, true, true, true, true };
            static bool s_rackSideDropdown[8] = { true, true, true, true, true, true, true, true };
            const char* rackNames[]   = { "Rack 1","Rack 2","Rack 3","Rack 4","Rack 5","Rack 6","Rack 7","Rack 8" };
            const char* rackNamesZh[] = { "机架 1","机架 2","机架 3","机架 4","机架 5","机架 6","机架 7","机架 8" };

            for (int ri = 0; ri < 8; ri++)
            {
                ImGui::Separator();
                ImGui::Text("%s", g_bLangCN ? rackNamesZh[ri] : rackNames[ri]);
                ImGui::Indent(50.0f);

                uintptr_t base = rkData ? (rkData + (uintptr_t)ri * 0x40) : 0;

                uint64_t itemHash = 0;
                if (base) __try { itemHash = *(uint64_t*)base; } __except (EXCEPTION_EXECUTE_HANDLER) {}
                uint64_t ihDv = itemHash;
                char ihLabel[32]; snprintf(ihLabel, sizeof(ihLabel), "##rkHash_%d", ri);
                ImGui::Text("%s", T("物品:", "Item:"));
                ImGui::SameLine(170.0f);
                if (HashCombo(ihLabel, &ihDv, 空投物品ID, &s_rackDropdown[ri], 0.0f))
                    if (base) __try { WriteGameMemory((void*)base, &ihDv, sizeof(ihDv)); } __except (EXCEPTION_EXECUTE_HANDLER) {}

                uint64_t nodeHash = 0;
                if (base) __try { nodeHash = *(uint32_t*)(base + 0x08); } __except (EXCEPTION_EXECUTE_HANDLER) {}
                ImGui::Text("%s", T("节点:", "Node:"));
                ImGui::SameLine(170.0f);
                char ndL[32]; snprintf(ndL, sizeof(ndL), "##rkNode_%d", ri);
                if (HashCombo(ndL, &nodeHash, 空投舱节点ID, &s_rackNodeDropdown[ri], 0.0f))
                { if (base) { uint32_t nv = (uint32_t)nodeHash; __try { WriteGameMemory((void*)(base + 0x08), &nv, sizeof(nv)); } __except (EXCEPTION_EXECUTE_HANDLER) {} } }

                float ox=0,oy=0,oz=0;
                if (base) __try { ox=*(float*)(base+0x0C); oy=*(float*)(base+0x10); oz=*(float*)(base+0x14); } __except(EXCEPTION_EXECUTE_HANDLER){}
                ImGui::Text("%s", T("偏移 X:", "Offs X:"));
                ImGui::SameLine(170.0f);
                { char lbl[32]; snprintf(lbl,sizeof(lbl),"##rkOX_%d",ri); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&ox,0.1f,1.0f,"%.1f")) if(base) __try{WriteGameMemory((void*)(base+0x0C),&ox,sizeof(ox));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                ImGui::Text("%s", T("偏移 Y:", "Offs Y:"));
                ImGui::SameLine(170.0f);
                { char lbl[32]; snprintf(lbl,sizeof(lbl),"##rkOY_%d",ri); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&oy,0.1f,1.0f,"%.1f")) if(base) __try{WriteGameMemory((void*)(base+0x10),&oy,sizeof(oy));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                ImGui::Text("%s", T("偏移 Z:", "Offs Z:"));
                ImGui::SameLine(170.0f);
                { char lbl[32]; snprintf(lbl,sizeof(lbl),"##rkOZ_%d",ri); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&oz,0.1f,1.0f,"%.1f")) if(base) __try{WriteGameMemory((void*)(base+0x14),&oz,sizeof(oz));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                float rx=0,ry=0,rz=0;
                if (base) __try { rx=*(float*)(base+0x18); ry=*(float*)(base+0x1C); rz=*(float*)(base+0x20); } __except(EXCEPTION_EXECUTE_HANDLER){}
                ImGui::Text("%s", T("旋转 X:", "Rot X:"));
                ImGui::SameLine(170.0f);
                { char lbl[32]; snprintf(lbl,sizeof(lbl),"##rkRX_%d",ri); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&rx,0.1f,1.0f,"%.1f")) if(base) __try{WriteGameMemory((void*)(base+0x18),&rx,sizeof(rx));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                ImGui::Text("%s", T("旋转 Y:", "Rot Y:"));
                ImGui::SameLine(170.0f);
                { char lbl[32]; snprintf(lbl,sizeof(lbl),"##rkRY_%d",ri); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&ry,0.1f,1.0f,"%.1f")) if(base) __try{WriteGameMemory((void*)(base+0x1C),&ry,sizeof(ry));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                ImGui::Text("%s", T("旋转 Z:", "Rot Z:"));
                ImGui::SameLine(170.0f);
                { char lbl[32]; snprintf(lbl,sizeof(lbl),"##rkRZ_%d",ri); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&rz,0.1f,1.0f,"%.1f")) if(base) __try{WriteGameMemory((void*)(base+0x20),&rz,sizeof(rz));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                uint64_t sideHash = 0;
                if (base) __try { sideHash = *(uint32_t*)(base + 0x34); } __except (EXCEPTION_EXECUTE_HANDLER) {}
                ImGui::Text("%s", T("侧:", "Side:"));
                ImGui::SameLine(170.0f);
                char sdL[32]; snprintf(sdL, sizeof(sdL), "##rkSide_%d", ri);
                if (HashCombo(sdL, &sideHash, 空投舱交换侧ID, &s_rackSideDropdown[ri], 0.0f))
                { if (base) { uint32_t nv = (uint32_t)sideHash; __try { WriteGameMemory((void*)(base + 0x34), &nv, sizeof(nv)); } __except (EXCEPTION_EXECUTE_HANDLER) {} } }

                ImGui::Unindent(50.0f);
            }

            ImGui::Separator(); ImGui::Text("%s", T("全局", "Global"));
            int32_t rps=0; if(rkData) __try{rps=*(int32_t*)(rkData+0x228);}__except(EXCEPTION_EXECUTE_HANDLER){}
            ImGui::Text("%s", T("随机载荷:", "Rnd Payload:"));
            ImGui::SameLine(170.0f);
            int rpsV=rps; ImGui::SetNextItemWidth(60.0f);
            if(ImGui::InputInt("##rkRPS",&rpsV,1,10)) if(rkData){int32_t nv=(int32_t)rpsV;__try{WriteGameMemory((void*)(rkData+0x228),&nv,sizeof(nv));}__except(EXCEPTION_EXECUTE_HANDLER){}}

            int32_t sps=0; if(rkData) __try{sps=*(int32_t*)(rkData+0x22C);}__except(EXCEPTION_EXECUTE_HANDLER){}
            ImGui::Text("%s", T("生成载荷:", "Spawn Pay:"));
            ImGui::SameLine(170.0f);
            int spsV=sps; ImGui::SetNextItemWidth(60.0f);
            if(ImGui::InputInt("##rkSPS",&spsV,1,10)) if(rkData){int32_t nv=(int32_t)spsV;__try{WriteGameMemory((void*)(rkData+0x22C),&nv,sizeof(nv));}__except(EXCEPTION_EXECUTE_HANDLER){}}

            uint32_t dii=0; if(rkData) __try{dii=*(uint32_t*)(rkData+0x230);}__except(EXCEPTION_EXECUTE_HANDLER){}
            bool diiB=(dii&1)!=0;
            ImGui::Text("%s", T("禁用互动:", "Disable Int:"));
            ImGui::SameLine(170.0f);
            if(ImGui::Checkbox("##rkDII",&diiB)) if(rkData){uint32_t nv=diiB?(dii|1):(dii&~1);__try{WriteGameMemory((void*)(rkData+0x230),&nv,sizeof(nv));}__except(EXCEPTION_EXECUTE_HANDLER){}}
        }

        if (!enabled4) ImGui::EndDisabled();
        if (!pre)      ImGui::EndDisabled();
    }
    ImGui::Spacing();

    // ── 6. 空投舱高度 ────────────────────────────────────────────
    if (ImGui::CollapsingHeader(T("空投舱高度", "Hellpod Height")))
    {
        if (!pre)
        {
            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1),
                T("需先启用策略交换前置", "Enable 'Prerequisite' first"));
            ImGui::BeginDisabled();
        }

        if (ImGui::Checkbox(T("启用##podH", "Enable##podH"), &Menu::空投舱高度))
            空投舱高度(Menu::空投舱高度);

        bool enabled5 = Menu::空投舱高度;
        if (!enabled5) ImGui::BeginDisabled();

        {
            uintptr_t podData = 0;
            if (g_podHeight) __try { podData = *(uintptr_t*)g_podHeight; } __except (EXCEPTION_EXECUTE_HANDLER) {}

            const char* compNames[] = {
                T("组件 1", "Comp 1"), T("组件 2", "Comp 2"), T("组件 3", "Comp 3"),
                T("组件 4", "Comp 4"), T("组件 5", "Comp 5"), T("组件 6", "Comp 6"),
            };
            const int compOff[6] = { 0x00, 0x58, 0xB0, 0x108, 0x160, 0x1B8 };

            static bool s_podVarDropdown[6] = { true, true, true, true, true, true };

            for (int ci = 0; ci < 6; ci++)
            {
                if (ImGui::TreeNode(compNames[ci]))
                {
                    uintptr_t base = podData ? (podData + compOff[ci]) : 0;

                    uint64_t curVar = 0;
                    if (base) __try { curVar = *(uint32_t*)base; } __except (EXCEPTION_EXECUTE_HANDLER) {}
                    ImGui::Text("%s", T("变体:", "Variant:"));
                    ImGui::SameLine(170.0f);
                    char vL[32]; snprintf(vL, sizeof(vL), "##podVar_%d", ci);
                    if (HashCombo(vL, &curVar, 空投舱高度变体ID, &s_podVarDropdown[ci], 0.0f))
                    { if (base) { uint32_t nv = (uint32_t)curVar; __try { WriteGameMemory((void*)base, &nv, sizeof(nv)); } __except (EXCEPTION_EXECUTE_HANDLER) {} } }

                    float ht=0; if(base) __try{ht=*(float*)(base+0x04);}__except(EXCEPTION_EXECUTE_HANDLER){}
                    ImGui::Text("%s", T("高度:", "Height:"));
                    ImGui::SameLine(170.0f);
                    { char lbl[32]; snprintf(lbl,sizeof(lbl),"##podHt_%d",ci); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&ht,1.0f,10.0f,"%.0f")) if(base) __try{WriteGameMemory((void*)(base+0x04),&ht,sizeof(ht));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                    float iv=0; if(base) __try{iv=*(float*)(base+0x08);}__except(EXCEPTION_EXECUTE_HANDLER){}
                    ImGui::Text("%s", T("初速:", "InitV:"));
                    ImGui::SameLine(170.0f);
                    { char lbl[32]; snprintf(lbl,sizeof(lbl),"##podIV_%d",ci); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&iv,1.0f,10.0f,"%.0f")) if(base) __try{WriteGameMemory((void*)(base+0x08),&iv,sizeof(iv));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                    float bh=0; if(base) __try{bh=*(float*)(base+0x0C);}__except(EXCEPTION_EXECUTE_HANDLER){}
                    ImGui::Text("%s", T("刹车高度:", "Brk H:"));
                    ImGui::SameLine(170.0f);
                    { char lbl[32]; snprintf(lbl,sizeof(lbl),"##podBH_%d",ci); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&bh,1.0f,10.0f,"%.0f")) if(base) __try{WriteGameMemory((void*)(base+0x0C),&bh,sizeof(bh));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                    float bv=0; if(base) __try{bv=*(float*)(base+0x10);}__except(EXCEPTION_EXECUTE_HANDLER){}
                    ImGui::Text("%s", T("刹车速度:", "BrkV:"));
                    ImGui::SameLine(170.0f);
                    { char lbl[32]; snprintf(lbl,sizeof(lbl),"##podBV_%d",ci); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&bv,1.0f,10.0f,"%.0f")) if(base) __try{WriteGameMemory((void*)(base+0x10),&bv,sizeof(bv));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                    float btt=0; if(base) __try{btt=*(float*)(base+0x14);}__except(EXCEPTION_EXECUTE_HANDLER){}
                    ImGui::Text("%s", T("刹车时间:", "BrkT:"));
                    ImGui::SameLine(170.0f);
                    { char lbl[32]; snprintf(lbl,sizeof(lbl),"##podBTT_%d",ci); ImGui::SetNextItemWidth(-1); if(ImGui::InputFloat(lbl,&btt,0.1f,1.0f,"%.2f")) if(base) __try{WriteGameMemory((void*)(base+0x14),&btt,sizeof(btt));}__except(EXCEPTION_EXECUTE_HANDLER){} }

                    ImGui::TreePop();
                }
            }
        }

        if (!enabled5) ImGui::EndDisabled();
        if (!pre)      ImGui::EndDisabled();
    }
}

static void Render游戏功能()
{
    // ---- 支援射速 ----
    if (ImGui::CollapsingHeader(T("支援射速", "Fire Rate")))
    {
        // SEH 不能与会触发对象展开的函数(如 ImGui::InputFloat) 共存于同一作用域
        // 读放在独立的 SEH 辅助里; 写改用 WriteGameMemory(内部 VirtualProtect) 防止写保护页崩溃
        struct SafeMem {
            static float Read(uintptr_t p) {
                if (!p) return 0.0f;
                float v = 0.0f;
                __try { v = *(float*)p; } __except (EXCEPTION_EXECUTE_HANDLER) { v = 0.0f; }
                return v;
            }
            static void Write(uintptr_t p, float v) {
                if (!p) return;
                __try { WriteGameMemory((void*)p, &v, sizeof(v)); }
                __except (EXCEPTION_EXECUTE_HANDLER) {}
            }
            static uint64_t Read64(void* p) {
                if (!p) return 0;
                uint64_t v = 0;
                __try { v = *(uint64_t*)p; } __except (EXCEPTION_EXECUTE_HANDLER) { v = 0; }
                return v;
            }
            static void Write64(void* p, uint64_t v) {
                if (!p) return;
                __try { WriteGameMemory(p, &v, sizeof(v)); }
                __except (EXCEPTION_EXECUTE_HANDLER) {}
            }
        };

        uint8_t* base = (uint8_t*)&g_支援射速数据;

        // 开关
        if (ImGui::Checkbox(T("启用支援射速", "Enable Fire Rate"), &Menu::支援射速))
            支援射速(Menu::支援射速);

        bool en = Menu::支援射速;
        if (!en) ImGui::BeginDisabled();

        const float kColW = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x * 2.0f) / 3.0f;

        // +0x00: Extra Fire Rate Mode #1
        {
            uintptr_t p = 0; memcpy(&p, base + 0x00, sizeof(p));
            float v = SafeMem::Read(p);
            ImGui::SetNextItemWidth(kColW);
            if (ImGui::InputFloat(T("额外射速#1", "Extra FR #1"), &v, 0.1f, 1.0f, "%.3f"))
                SafeMem::Write(p, v);
        }

        // +0x08: Main Fire Rate Mode
        {
            uintptr_t p = 0; memcpy(&p, base + 0x08, sizeof(p));
            float v = SafeMem::Read(p);
            ImGui::SetNextItemWidth(kColW);
            if (ImGui::InputFloat(T("主射速", "Main FR"), &v, 0.1f, 1.0f, "%.3f"))
                SafeMem::Write(p, v);
        }

        // +0x10: Extra Fire Rate Mode #2
        {
            uintptr_t p = 0; memcpy(&p, base + 0x10, sizeof(p));
            float v = SafeMem::Read(p);
            ImGui::SetNextItemWidth(kColW);
            if (ImGui::InputFloat(T("额外射速#2", "Extra FR #2"), &v, 0.1f, 1.0f, "%.3f"))
                SafeMem::Write(p, v);
        }

        // +0x18: Select Mode
        {
            uint8_t mode = base[0x18];
            int modeIdx = (mode < 3) ? (int)mode : 0;
            const char* preview = g_bLangCN ? 支援武器射速模式ID[modeIdx].NameZh() : 支援武器射速模式ID[modeIdx].Name();
            ImGui::SetNextItemWidth(kColW * 1.5f);
            if (ImGui::BeginCombo(T("选择模式", "Select Mode"), preview))
            {
                for (int i = 0; i < (int)支援武器射速模式ID.size(); i++)
                {
                    bool sel = (mode == (uint8_t)i);
                    const char* label = g_bLangCN ? 支援武器射速模式ID[i].NameZh() : 支援武器射速模式ID[i].Name();
                    if (ImGui::Selectable(label, sel))
                    {
                        uint8_t nv = (uint8_t)i;
                        memcpy(base + 0x18, &nv, sizeof(nv));
                    }
                    if (sel) ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
        }

        // +0x19: Force Fire Rate
        {
            float forceRate = 0.0f;
            memcpy(&forceRate, base + 0x19, sizeof(float));
            ImGui::SetNextItemWidth(kColW * 1.5f);
            if (ImGui::InputFloat(T("强制射速", "Force FR"), &forceRate, 1.0f, 100.0f, "%.1f"))
                memcpy(base + 0x19, &forceRate, sizeof(float));
        }

        // 发射实体 - 先读 base 处的指针(游戏对象), 再读写 该指针+0x24
        // 宽度与"选择模式/强制射速"一致(kColW*1.5)
        {
            uintptr_t pGame = 0; memcpy(&pGame, base, sizeof(pGame)); // 读出 base 处的指针
            uintptr_t addr = pGame ? (pGame + 0x24) : 0;              // 指针 + 0x24
            uint64_t v = addr ? SafeMem::Read64((void*)addr) : 0;
            static bool g_supportProjectileEntityDropdown = false;
            if (HashCombo(T("发射实体", "Projectile Entity"), &v, 空投物品ID, &g_supportProjectileEntityDropdown, kColW * 1.5f))
                if (addr) SafeMem::Write64((void*)addr, v);
        }

        ImGui::Spacing();
        ImGui::TextDisabled(T("-- 下次调用生效 --", "-- Valid On Next Call --"));

        if (!en) ImGui::EndDisabled();
    }

    // ---- 当前弹夹 ----
    if (ImGui::CollapsingHeader(T("当前弹夹", "Current Magazine")))
    {
        if (ImGui::Checkbox(T("启用当前弹夹", "Enable Current Mag"), &Menu::当前弹夹))
            当前弹夹(Menu::当前弹夹);
        ImGui::SameLine();
        if (ImGui::Checkbox(T("移除弹夹上限", "Remove Mag Limit"), &Menu::移除弹夹上限))
            移除弹夹上限(Menu::移除弹夹上限);

        bool magEn = Menu::当前弹夹;
        uintptr_t magBase = g_当前弹夹指针;
        // 未装备武器时, 通过仓库武器指针推算弹夹地址 (武器基址 + 0x88)
        if (!magBase && g_武器属性指针)
            magBase = g_武器属性指针 + 0x88;
        if (!magEn) ImGui::BeginDisabled();

        {
            int32_t v = 0; if (magEn && magBase) memcpy(&v, (void*)(magBase + 0x00), 4);
            ImGui::Text(T("弹夹容量", "Mag Capacity")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##magCap", &v, 1, 10) && magEn && magBase)
                写字节数组(magBase + 0x00, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        {
            int32_t v = 0; if (magEn && magBase) memcpy(&v, (void*)(magBase + 0x04), 4);
            ImGui::Text(T("初始弹夹", "Start Magazine")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##magStart", &v, 1, 10) && magEn && magBase)
                写字节数组(magBase + 0x04, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        {
            int32_t v = 0; if (magEn && magBase) memcpy(&v, (void*)(magBase + 0x08), 4);
            ImGui::Text(T("弹夹补充", "Magazine Refill")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##magRefill", &v, 1, 10) && magEn && magBase)
                写字节数组(magBase + 0x08, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        {
            int32_t v = 0; if (magEn && magBase) memcpy(&v, (void*)(magBase + 0x0C), 4);
            ImGui::Text(T("最大弹夹", "Max Magazine")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##magMax", &v, 1, 10) && magEn && magBase)
                写字节数组(magBase + 0x0C, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        {
            int32_t v = 0; if (magEn && magBase) memcpy(&v, (void*)(magBase + 0x10), 4);
            ImGui::Text(T("换弹阈值", "Reload Threshold")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##magReload", &v, 1, 10) && magEn && magBase)
                写字节数组(magBase + 0x10, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        {
            uint8_t v = 0; if (magEn && magBase) memcpy(&v, (void*)(magBase + 0x14), 1);
            bool chambered = (v & 0x01) != 0;
            if (ImGui::Checkbox(T("已上膛", "Is Chambered"), &chambered) && magEn && magBase)
            {
                v = chambered ? (v | 0x01) : (v & ~0x01);
                写字节数组(magBase + 0x14, std::vector<BYTE>{ v });
            }
        }

        if (!magEn) ImGui::EndDisabled();
    }

    // ---- 当前模式换弹 ----
    if (ImGui::CollapsingHeader(T("当前模式换弹", "Current Reload Mode")))
    {
        if (ImGui::Checkbox(T("启用当前模式换弹", "Enable Current Reload"), &Menu::当前模式换弹))
            当前模式换弹(Menu::当前模式换弹);

        bool rmEn = Menu::当前模式换弹;
        uintptr_t rmBase = g_当前换弹模式指针;
        if (!rmEn) ImGui::BeginDisabled();

        // +0x00 Manual Clearing (Byte)
        {
            uint8_t v = 0; if (rmEn && rmBase) memcpy(&v, (void*)(rmBase + 0x00), 1);
            bool b = v != 0;
            if (ImGui::Checkbox(T("手动清膛", "Manual Clearing"), &b) && rmEn && rmBase)
            { v = b ? 1 : 0; 写字节数组(rmBase + 0x00, std::vector<BYTE>{ v }); }
        }
        // +0x01 Allow Reload while moving (Byte)
        {
            uint8_t v = 0; if (rmEn && rmBase) memcpy(&v, (void*)(rmBase + 0x01), 1);
            bool b = v != 0;
            if (ImGui::Checkbox(T("移动换弹", "Allow Reload While Moving"), &b) && rmEn && rmBase)
            { v = b ? 1 : 0; 写字节数组(rmBase + 0x01, std::vector<BYTE>{ v }); }
        }
        // +0x04 Ability ID (4 Bytes)
        {
            int32_t v = 0; if (rmEn && rmBase) memcpy(&v, (void*)(rmBase + 0x04), 4);
            ImGui::Text(T("技能ID", "Ability ID")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputInt("##rmAbilityID", &v, 1, 10) && rmEn && rmBase)
                写字节数组(rmBase + 0x04, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        // +0x38 Reload Duration (Float, 0=Default)
        {
            float v = 0.0f; if (rmEn && rmBase) memcpy(&v, (void*)(rmBase + 0x38), 4);
            ImGui::Text(T("换弹时长", "Reload Duration")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
            if (ImGui::InputFloat("##rmDuration", &v, 0.1f, 1.0f, "%.2f") && rmEn && rmBase)
                写字节数组(rmBase + 0x38, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
        }
        // +0x3C Has Shared Deposit (Byte)
        {
            uint8_t v = 0; if (rmEn && rmBase) memcpy(&v, (void*)(rmBase + 0x3C), 1);
            bool b = v != 0;
            if (ImGui::Checkbox(T("共享弹药库", "Has Shared Deposit"), &b) && rmEn && rmBase)
            { v = b ? 1 : 0; 写字节数组(rmBase + 0x3C, std::vector<BYTE>{ v }); }
        }

        if (!rmEn) ImGui::EndDisabled();
    }

    // ---- 充能武器属性 ----
    if (ImGui::CollapsingHeader(T("充能武器属性", "Charge Weapon Properties")))
    {
        if (ImGui::Checkbox(T("启用充能武器属性", "Enable Charge Weapon"), &Menu::充能武器属性))
            充能武器属性(Menu::充能武器属性);

        bool cwEn = Menu::充能武器属性;
        uintptr_t cwBase = g_充能武器指针;
        if (!cwEn) ImGui::BeginDisabled();

#define CW_FLOAT(label_cn, label_en, off, id) \
        { float v = 0.0f; if (cwEn && cwBase) memcpy(&v, (void*)(cwBase+(off)), 4); \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (ImGui::InputFloat("##"#id, &v, 0.1f, 1.0f, "%.4f") && cwEn && cwBase) \
              写字节数组(cwBase+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); }

#define CW_INT(label_cn, label_en, off, id) \
        { int32_t v = 0; if (cwEn && cwBase) memcpy(&v, (void*)(cwBase+(off)), 4); \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (ImGui::InputInt("##"#id, &v, 1, 10) && cwEn && cwBase) \
              写字节数组(cwBase+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); }

#define CW_BIT0(label_cn, label_en, off, id) \
        { uint8_t v = 0; if (cwEn && cwBase) memcpy(&v, (void*)(cwBase+(off)), 1); \
          bool b = (v & 0x01) != 0; \
          if (ImGui::Checkbox(T(label_cn, label_en), &b) && cwEn && cwBase) \
          { v = b?(v|0x01):(v&~0x01); 写字节数组(cwBase+(off), std::vector<BYTE>{ v }); } }

#define CW_PROJ(label_cn, label_en, off, dropArr, wIdx) \
        { int32_t v = 0; if (cwEn && cwBase) memcpy(&v, (void*)(cwBase+(off)), 4); \
          uint64_t hv = (uint64_t)(uint32_t)v; \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (HashCombo("##cw_"#off"_"#wIdx, &hv, 弹道ID, &(dropArr)[wIdx])) { \
              v = (int32_t)(uint32_t)hv; \
              if (cwEn && cwBase) 写字节数组(cwBase+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); } }

#define CW_EXPL(label_cn, label_en, off, wIdx) \
        { int32_t v = 0; if (cwEn && cwBase) memcpy(&v, (void*)(cwBase+(off)), 4); \
          uint64_t hv = (uint64_t)(uint32_t)v; \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (HashCombo("##cwex_"#off"_"#wIdx, &hv, 爆炸ID, &g_cwExplosionDropdown[wIdx])) { \
              v = (int32_t)(uint32_t)hv; \
              if (cwEn && cwBase) 写字节数组(cwBase+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); } }

#define CW_WEAPON(name_cn, name_en, base_off, prefix, wIdx) \
        if (ImGui::TreeNode(T(name_cn, name_en))) { \
            CW_FLOAT("充能时间",     "Charge Time",                  (base_off)+0x00, prefix##_ct)  \
            CW_PROJ ("弹丸",         "Projectile",                   (base_off)+0x04, g_cwProjDropdown,   wIdx) \
            CW_FLOAT("充能时间T2",   "Charge Time Tier 2",           (base_off)+0x18, prefix##_ct2) \
            CW_PROJ ("弹丸T2",       "Projectile Tier 2",            (base_off)+0x1C, g_cwProj2Dropdown,  wIdx) \
            CW_FLOAT("超充时间",     "Charge Time Overcharge",       (base_off)+0x30, prefix##_cto) \
            CW_PROJ ("超充弹丸",     "Overcharge Projectile",        (base_off)+0x34, g_cwProjOCDropdown, wIdx) \
            CW_FLOAT("速度倍率Min",  "Speed Multiplier Min",         (base_off)+0x48, prefix##_sm)  \
            CW_FLOAT("速度倍率超充", "Speed Multiplier Overcharge",  (base_off)+0x4C, prefix##_smo) \
            CW_FLOAT("伤害倍率Min",  "Damage Multiplier Min",        (base_off)+0x50, prefix##_dm)  \
            CW_FLOAT("伤害倍率超充", "Damage Multiplier Overcharge", (base_off)+0x54, prefix##_dmo) \
            CW_FLOAT("穿透倍率Min",  "Penetration Multiplier Min",   (base_off)+0x58, prefix##_pm)  \
            CW_FLOAT("穿透倍率超充", "Penetration Multiplier Overcharge",(base_off)+0x5C,prefix##_pmo) \
            CW_FLOAT("距离倍率Min",  "Distance Multiplier Min",      (base_off)+0x60, prefix##_distm) \
            CW_FLOAT("距离倍率超充", "Distance Multiplier Overcharge",(base_off)+0x64,prefix##_disto) \
            CW_FLOAT("弧分裂Min",    "Extra Arc Splits Min",         (base_off)+0x68, prefix##_as)  \
            CW_FLOAT("弧分裂超充",   "Extra Arc Splits Overcharge",  (base_off)+0x6C, prefix##_aso) \
            CW_FLOAT("弧链Min",      "Extra Arc Chains Min",         (base_off)+0x70, prefix##_ac)  \
            CW_FLOAT("弧链超充",     "Extra Arc Chains Overcharge",  (base_off)+0x74, prefix##_aco) \
            CW_BIT0 ("安全自动射击", "Auto Fire In Safety",          (base_off)+0xB8, prefix##_af)  \
            CW_EXPL ("超充爆炸ID",   "Overcharge Explosion ID",      (base_off)+0xC8, wIdx) \
            ImGui::TreePop(); }

        CW_WEAPON("偏振光", "Polaroid",    0x000, cw0, 0)
        CW_WEAPON("加速器", "Accelerator", 0x0D8, cw1, 1)
        CW_WEAPON("净化者", "Purifier",    0x288, cw2, 2)
        CW_WEAPON("效忠者", "Loyalist",    0x360, cw3, 3)
        CW_WEAPON("电弧枪", "ArcThrower",  0x438, cw4, 4)
        CW_WEAPON("纪元",   "Epoch",       0x510, cw5, 5)
        CW_WEAPON("轨道炮", "Railgun",     0x5E8, cw6, 6)

#undef CW_EXPL
#undef CW_PROJ
#undef CW_WEAPON
#undef CW_BIT0
#undef CW_INT
#undef CW_FLOAT

        if (!cwEn) ImGui::EndDisabled();
    }

    // ---- 支援武器属性 ----
    if (ImGui::CollapsingHeader(T("支援武器属性", "Support Weapon Properties")))
    {
        if (ImGui::Checkbox(T("启用支援武器属性", "Enable Support Weapon"), &Menu::支援武器属性))
            支援武器属性(Menu::支援武器属性);

        bool swEn = Menu::支援武器属性;
        uintptr_t swBase = g_支援武器指针;
        if (!swEn) ImGui::BeginDisabled();

#define SW_FLOAT(label_cn, label_en, off, id) \
        { float v = 0.0f; if (swEn && swBase) memcpy(&v, (void*)(swBase+(off)), 4); \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (ImGui::InputFloat("##sw"#id, &v, 0.1f, 1.0f, "%.4f") && swEn && swBase) \
              写字节数组(swBase+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); }

#define SW_INT(label_cn, label_en, off, id) \
        { int32_t v = 0; if (swEn && swBase) memcpy(&v, (void*)(swBase+(off)), 4); \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (ImGui::InputInt("##sw"#id, &v, 1, 10) && swEn && swBase) \
              写字节数组(swBase+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); }

#define SW_BIT0(label_cn, label_en, off, id) \
        { uint8_t v = 0; if (swEn && swBase) memcpy(&v, (void*)(swBase+(off)), 1); \
          bool b = (v & 0x01) != 0; \
          if (ImGui::Checkbox(T(label_cn, label_en), &b) && swEn && swBase) \
          { v = b?(v|0x01):(v&~0x01); 写字节数组(swBase+(off), std::vector<BYTE>{ v }); } }

        if (ImGui::TreeNode(T("漂移", "Drift"))) {
            SW_FLOAT("后坐力X",  "Recoil X",        0x00, d0)
            SW_FLOAT("后坐力Y",  "Recoil Y",        0x04, d1)
            SW_FLOAT("水平偏移", "Horizontal Bias", 0x08, d2)
            SW_FLOAT("X轴",      "X-Axis",          0x0C, d3)
            SW_FLOAT("Y轴",      "Y-Axis",          0x10, d4)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("爬升", "Climb"))) {
            SW_FLOAT("后坐力X",  "Recoil X",        0x14, c0)
            SW_FLOAT("后坐力Y",  "Recoil Y",        0x18, c1)
            SW_FLOAT("水平偏移", "Horizontal Bias", 0x1C, c2)
            SW_FLOAT("X轴",      "X-Axis",          0x20, c3)
            SW_FLOAT("Y轴",      "Y-Axis",          0x24, c4)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("后坐力修正", "Recoil Modifier"))) {
            SW_FLOAT("每发后坐力增量", "Recoil Increment Per Shot", 0x28, rm0)
            SW_FLOAT("X倍率",          "X Mult",                    0x2C, rm1)
            SW_FLOAT("Y倍率",          "Y Mult",                    0x30, rm2)
            SW_FLOAT("漂移X倍率",      "Drift X Mult",              0x34, rm3)
            SW_FLOAT("漂移Y倍率",      "Drift Y Mult",              0x38, rm4)
            SW_FLOAT("爬升X倍率",      "Climb X Mult",              0x3C, rm5)
            SW_FLOAT("爬升Y倍率",      "Climb Y Mult",              0x40, rm6)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("散布", "Spread Info"))) {
            SW_FLOAT("散布X", "Spread X", 0x44, sp0)
            SW_FLOAT("散布Y", "Spread Y", 0x48, sp1)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("散布修正", "Spread Modifiers"))) {
            SW_FLOAT("水平", "Horizontal",    0x50, spm0)
            SW_FLOAT("垂直", "Vertical",      0x54, spm1)
            SW_FLOAT("摇摆倍率", "Sway Multiplier", 0x58, spm2)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("瞄准与噪声", "Aim & Noise"))) {
            SW_FLOAT("瞄准阻断时长", "Aim Block Length",        0x5C,  an0)
            SW_BIT0 ("已消音",       "Is Suppressed",           0x60,  an1)
            SW_FLOAT("瞄准缩放X",    "Aim Zoom X-Axis",         0x64,  an2)
            SW_FLOAT("瞄准缩放Y",    "Aim Zoom Y-Axis",         0x68,  an3)
            SW_FLOAT("瞄准缩放Z",    "Aim Zoom Z-Axis",         0x6C,  an4)
            SW_FLOAT("镜头摇摆",     "Scope Sway",              0x70,  an5)
            { // 噪声模板 - HashCombo
              int32_t v = 0; if (swEn && swBase) memcpy(&v, (void*)(swBase+0x84), 4);
              uint64_t hv = (uint64_t)(uint32_t)v;
              ImGui::Text(T("噪声模板", "Noise Template")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
              if (HashCombo("##swNoise", &hv, 支援武器噪声模版ID, &g_swNoiseDropdown)) {
                  v = (int32_t)(uint32_t)hv;
                  if (swEn && swBase) 写字节数组(swBase+0x84, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); } }
            SW_FLOAT("可见度修正",   "Visibility Modifier",     0x78,  an7)
            SW_BIT0 ("始终显示准星", "Always Show Crosshair",   0xB8,  an8)
            SW_FLOAT("镜头缩放",     "Scope Zoom",              0x138, an9)
            SW_FLOAT("镜头归零",     "Scope Zeroing",           0x13C, an9b)
            SW_BIT0 ("镜头隐藏武器", "Scope Lens Hides Weapon", 0x150, an10)
            SW_FLOAT("人体工学",     "Ergonomics",              0x164, an11)
            SW_FLOAT("未知",         "Unknown",                 0x158, an11b)
            SW_BIT0 ("约束瞄准引导", "Constrained Aim Leading", 0x168, an12)
            SW_BIT0 ("允许第一人称", "Allow FPV",               0x169, an13)
            SW_BIT0 ("允许瞄准",     "Allow Aiming",            0x16A, an14)
            { // 准星类型 - HashCombo
              int32_t v = 0; if (swEn && swBase) memcpy(&v, (void*)(swBase+0x16B), 4);
              uint64_t hv = (uint64_t)(uint32_t)v;
              ImGui::Text(T("准星类型", "Crosshair Type")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
              if (HashCombo("##swCrosshair", &hv, 支援武器准星类型ID, &g_swCrosshairDropdown)) {
                  v = (int32_t)(uint32_t)hv;
                  if (swEn && swBase) 写字节数组(swBase+0x16B, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); } }
            SW_BIT0 ("武器嘶鸣",     "Should Weapon Scream",    0x16F, an16)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("射击模式", "Fire Modes"))) {
            SW_INT  ("连发子弹数",   "Burst Rounds",       0x8C,  fm0)
            { // 主/副/三/四级射击模式
              auto modeField = [&](const char* lbl_cn, const char* lbl_en, int off, const char* uid) {
                  int32_t v = 0; if (swEn && swBase) memcpy(&v, (void*)(swBase+off), 4);
                  ImGui::Text(T(lbl_cn, lbl_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
                  if (DrawFireModeCombo(uid, &v) && swEn && swBase)
                      写字节数组(swBase+off, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
              };
              modeField("主射击模式",   "Primary Firemode",     0x90, "##swFM1");
              modeField("副射击模式",   "Secondary Firemode",   0x94, "##swFM2");
              modeField("三级射击模式", "Tertiary Firemode",    0x98, "##swFM3");
              modeField("四级射击模式", "Quaternary Firemode",  0x9C, "##swFM4");
            }
            SW_BIT0 ("无限弹药",     "Infinite Ammo",      0x32C, fm4)
            ImGui::TreePop();
        }

#undef SW_BIT0
#undef SW_INT
#undef SW_FLOAT

        if (!swEn) ImGui::EndDisabled();
    }

    // ---- 当前武器属性 ----
    // 所有字段都是 currweapstat 的一级偏移 (直接 cw + offset, 不解二级指针)
    if (ImGui::CollapsingHeader(T("当前武器属性", "Current Weapon Properties")))
    {
        if (ImGui::Checkbox(T("启用当前武器属性", "Enable Current Weapon"), &Menu::当前武器属性))
            当前武器属性(Menu::当前武器属性);

        bool cwEn = Menu::当前武器属性;
        uintptr_t cw = g_当前武器指针;          // currweapstat

        if (!cwEn) ImGui::BeginDisabled();

        // 安全读内存包住, hook 还没触发或地址过期都不会崩
#define CW_FLOAT(label_cn, label_en, off, id) \
        { float v = 0.0f; bool _ok = (cwEn && cw) && 安全读内存(&v, cw+(off), 4); \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (ImGui::InputFloat("##cw"#id, &v, 0.1f, 1.0f, "%.4f") && _ok) \
              写字节数组(cw+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); }

#define CW_INT(label_cn, label_en, off, id) \
        { int32_t v = 0; bool _ok = (cwEn && cw) && 安全读内存(&v, cw+(off), 4); \
          ImGui::Text(T(label_cn, label_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1); \
          if (ImGui::InputInt("##cw"#id, &v, 1, 10) && _ok) \
              写字节数组(cw+(off), std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); }

#define CW_BIT0(label_cn, label_en, off, id) \
        { uint8_t v = 0; bool _ok = (cwEn && cw) && 安全读内存(&v, cw+(off), 1); \
          bool b = (v & 0x01) != 0; \
          if (ImGui::Checkbox(T(label_cn, label_en), &b) && _ok) \
          { v = b?(v|0x01):(v&~0x01); 写字节数组(cw+(off), std::vector<BYTE>{ v }); } }

        if (ImGui::TreeNode(T("漂移", "Drift"))) {
            CW_FLOAT("漂移后坐力 X",   "Drift Recoil X",        0x00, d0)
            CW_FLOAT("漂移后坐力 Y",   "Drift Recoil Y",        0x04, d1)
            CW_FLOAT("漂移水平偏向",   "Drift Horizontal Bias", 0x08, d2)
            CW_FLOAT("漂移水平偏向 X", "Drift Horizontal X",    0x0C, d3)
            CW_FLOAT("漂移水平偏向 Y", "Drift Horizontal Y",    0x10, d4)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("爬升", "Climb"))) {
            CW_FLOAT("爬升后坐力 X",   "Climb Recoil X",        0x14, c0)
            CW_FLOAT("爬升后坐力 Y",   "Climb Recoil Y",        0x18, c1)
            CW_FLOAT("爬升水平偏向",   "Climb Horizontal Bias", 0x1C, c2)
            CW_FLOAT("爬升水平偏向 X", "Climb Horizontal X",    0x20, c3)
            CW_FLOAT("爬升水平偏向 Y", "Climb Horizontal Y",    0x24, c4)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("后坐力修正", "Recoil Modifier"))) {
            CW_FLOAT("每发后坐力增量",     "Recoil Increment",   0x28, rm0)
            CW_FLOAT("后坐力修正 X",       "Recoil Mod X",       0x2C, rm1)
            CW_FLOAT("后坐力修正 Y",       "Recoil Mod Y",       0x30, rm2)
            CW_FLOAT("后坐力修正 漂移 X",  "Recoil Drift X",     0x34, rm3)
            CW_FLOAT("后坐力修正 漂移 Y",  "Recoil Drift Y",     0x38, rm4)
            CW_FLOAT("后坐力修正 爬升 X",  "Recoil Climb X",     0x3C, rm5)
            CW_FLOAT("后坐力修正 爬升 Y",  "Recoil Climb Y",     0x40, rm6)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("散布", "Spread"))) {
            CW_FLOAT("散布 X",     "Spread X",     0x44, s0)
            CW_FLOAT("散布 Y",     "Spread Y",     0x48, s1)
            CW_FLOAT("散布修正 X", "Spread Mod X", 0x50, s2)
            CW_FLOAT("散布修正 Y", "Spread Mod Y", 0x54, s3)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("晃动", "Sway"))) {
            CW_FLOAT("晃动倍数", "Sway Multiplier", 0x58, sw0)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("瞄准", "Aim"))) {
            CW_FLOAT("瞄准阻碍长度",         "Aim Block Length",         0x5C,  a0)
            CW_BIT0 ("是否消音",             "Is Suppressed",            0x60,  a1)
            CW_FLOAT("瞄准缩放 X",           "Aim Zoom X",               0x64,  a2)
            CW_FLOAT("瞄准缩放 Y",           "Aim Zoom Y",               0x68,  a3)
            CW_FLOAT("瞄准缩放 Z",           "Aim Zoom Z",               0x6C,  a4)
            CW_FLOAT("瞄准镜晃动",           "Scope Sway",               0x70,  a5)
            CW_FLOAT("可见度修正",           "Visibility Modifier",      0x78,  a6)
            CW_BIT0 ("始终显示准星",         "Always Show Crosshair",    0xB8,  a7)
            CW_BIT0 ("同步开火",             "Sync Fire",                0x120, a8)
            CW_BIT0 ("瞄准镜镜片隐藏武器",   "Scope Lens Hides Weapon",  0x150, a9)
            CW_FLOAT("人体工程学",           "Ergonomics",               0x164, a10)
            { // 准星类型 (4 bytes, 偏移 0x180) - HashCombo, 自带下拉框/编辑框切换
              int32_t v = 0; bool _ok = (cwEn && cw) && 安全读内存(&v, cw+0x180, 4);
              uint64_t hv = (uint64_t)(uint32_t)v;
              ImGui::Text(T("准星类型", "Crosshair Type")); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
              if (HashCombo("##cwCrosshair", &hv, 支援武器准星类型ID, &g_cwCrosshairDropdown) && _ok) {
                  v = (int32_t)(uint32_t)hv;
                  写字节数组(cw+0x180, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4)); } }
            CW_BIT0 ("武器是否应发出尖啸",   "Weapon Scream",            0x1C0, a11)
            ImGui::TreePop();
        }
        if (ImGui::TreeNode(T("开火模式", "Fire Mode"))) {
            CW_INT ("爆发射击弹数", "Burst Rounds",       0x8C,  fm0)
            { // 主/副/三/四级射击模式
              auto modeField = [&](const char* lbl_cn, const char* lbl_en, int off, const char* uid) {
                  int32_t v = 0; bool _ok = (cwEn && cw) && 安全读内存(&v, cw+off, 4);
                  ImGui::Text(T(lbl_cn, lbl_en)); ImGui::SameLine(); ImGui::SetNextItemWidth(-1);
                  if (DrawFireModeCombo(uid, &v) && _ok)
                      写字节数组(cw+off, std::vector<BYTE>((BYTE*)&v, (BYTE*)&v + 4));
              };
              modeField("主要开火模式", "Primary Firemode",     0x90, "##cwFM1");
              modeField("次要开火模式", "Secondary Firemode",   0x94, "##cwFM2");
              modeField("第三开火模式", "Tertiary Firemode",    0x98, "##cwFM3");
              modeField("四级开火模式", "Quaternary Firemode",  0x9C, "##cwFM4");
            }
            CW_BIT0 ("无限弹药", "Infinite Ammo", 0x3A0, fm4)
            ImGui::TreePop();
        }

#undef CW_BIT0
#undef CW_INT
#undef CW_FLOAT

        if (!cwEn) ImGui::EndDisabled();
    }
}

static void Render作弊数值()
{
    ImGui::Columns(2, "cheat_cols", false);

    // === 左列: FOV 设置 ===
    {
        bool fovEn = Menu::FOV设置;
        if (ImGui::Checkbox(T("FOV##fovck", "FOV##fovck"), &fovEn))
        {
            Menu::FOV设置 = fovEn;
            FOV设置(fovEn);
        }
        if (!fovEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float fov = 110.0f;
        if (g_fov_value) memcpy(&fov, (void*)g_fov_value, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##fovval", &fov, 1.0f, 10.0f, "%.1f"))
        {
            if (fov < 1.0f)   fov = 1.0f;
            if (fov > 360.0f) fov = 360.0f;
            if (g_fov_value) memcpy((void*)g_fov_value, &fov, 4);
        }
        if (!fovEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 策略数量 ===
    {
        bool stratEn = Menu::策略数量;
        if (ImGui::Checkbox(T("策略数量##stratck", "Stratagem##stratck"), &stratEn))
        {
            Menu::策略数量 = stratEn;
            策略数量(stratEn);
        }
        if (!stratEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        int32_t stratCount = 1;
        if (g_策略数量数据) memcpy(&stratCount, (void*)g_策略数量数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputInt("##stratval", &stratCount, 1, 10))
        {
            if (stratCount < 1)  stratCount = 1;
            if (stratCount > 99) stratCount = 99;
            if (g_策略数量数据) memcpy((void*)g_策略数量数据, &stratCount, 4);
        }
        if (!stratEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols2", false);

    // === 左列: 加强难度 ===
    {
        bool diffEn = Menu::加强难度;
        if (ImGui::Checkbox(T("加强难度##diffck", "Difficulty##diffck"), &diffEn))
        {
            Menu::加强难度 = diffEn;
            加强难度(diffEn);
        }
        if (!diffEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        int32_t diffVal = 6;
        if (g_加强难度数据) memcpy(&diffVal, (void*)g_加强难度数据, 4);
        uint64_t hv = (uint64_t)(uint32_t)diffVal;
        ImGui::SetNextItemWidth(-1);
        if (HashCombo("##diffval", &hv, 加强难度ID, &g_加强难度下拉))
        {
            diffVal = (int32_t)(uint32_t)hv;
            if (g_加强难度数据) memcpy((void*)g_加强难度数据, &diffVal, 4);
        }
        if (!diffEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 强化怪物 ===
    {
        bool monEn = Menu::强化怪物;
        if (ImGui::Checkbox(T("强化怪物##monck", "Elite Enemy##monck"), &monEn))
        {
            Menu::强化怪物 = monEn;
            强化怪物(monEn);
        }
        if (!monEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        int32_t monVal = 0;
        if (g_强化怪物数据) memcpy(&monVal, (void*)g_强化怪物数据, 4);
        uint64_t hv = (uint64_t)(uint32_t)monVal;
        ImGui::SetNextItemWidth(-1);
        if (HashCombo("##monval", &hv, 强化怪物ID, &g_强化怪物下拉))
        {
            monVal = (int32_t)(uint32_t)hv;
            if (g_强化怪物数据) memcpy((void*)g_强化怪物数据, &monVal, 4);
        }
        if (!monEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols3", false);

    // === 左列: 击杀任务 + Kill Count + 无限尸潮 ===
    {
        bool killEn = Menu::击杀任务;
        if (ImGui::Checkbox(T("击杀任务##killck", "Kill Mission##killck"), &killEn))
        {
            Menu::击杀任务 = killEn;
            击杀任务(killEn);
        }
        if (!killEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float killVal = 0.0f;
        if (g_击杀任务地址指针)
        {
            uintptr_t ptr = *(uintptr_t*)g_击杀任务地址指针;
            if (ptr) memcpy(&killVal, (void*)ptr, 4);
        }
        float hordeW = ImGui::CalcTextSize(T("无限尸潮", "Infinite Horde")).x + ImGui::GetStyle().FramePadding.x * 2 + ImGui::GetStyle().ItemInnerSpacing.x + 13;
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - hordeW - ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::InputFloat("##killval", &killVal, 1.0f, 10.0f, "%.0f"))
        {
            if (killVal < 0.0f) killVal = 0.0f;
            if (g_击杀任务地址指针)
            {
                uintptr_t ptr = *(uintptr_t*)g_击杀任务地址指针;
                if (ptr) memcpy((void*)ptr, &killVal, 4);
            }
        }
        ImGui::SameLine();
        bool hordEn = false;
        if (g_击杀任务开关地址) hordEn = *(BYTE*)g_击杀任务开关地址 != 0;
        if (ImGui::Checkbox(T("无限尸潮##hordeck", "Infinite Horde##hordeck"), &hordEn))
        {
            if (g_击杀任务开关地址) *(BYTE*)g_击杀任务开关地址 = hordEn ? 1 : 0;
        }
        if (!killEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 入侵模式 ===
    {
        bool invEn = Menu::入侵模式;
        if (ImGui::Checkbox(T("入侵模式##invck", "Invasion Mode##invck"), &invEn))
        {
            Menu::入侵模式 = invEn;
            入侵模式(invEn);
        }
        if (!invEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        int32_t invVal = 50;
        if (g_入侵模式数据) memcpy(&invVal, (void*)g_入侵模式数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputInt("##invval", &invVal, 1, 10))
        {
            if (invVal < 1)  invVal = 1;
            if (invVal > 99) invVal = 99;
            if (g_入侵模式数据) memcpy((void*)g_入侵模式数据, &invVal, 4);
        }
        if (!invEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols4", false);

    // === 左列: 连杀奖励 ===
    {
        bool ksEn = Menu::连杀奖励;
        if (ImGui::Checkbox(T("连杀奖励##ksck", "Kill Streak Bonus##ksck"), &ksEn))
        {
            Menu::连杀奖励 = ksEn;
            连杀奖励(ksEn);
        }
        if (!ksEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        int32_t ksVal = 5;
        if (g_连杀奖励数据) memcpy(&ksVal, (void*)g_连杀奖励数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputInt("##ksval", &ksVal, 1, 10))
        {
            if (ksVal < 0) ksVal = 0;
            if (g_连杀奖励数据) memcpy((void*)g_连杀奖励数据, &ksVal, 4);
        }
        if (!ksEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 撤离模组 ===
    {
        bool evacEn = Menu::撤离模组;
        if (ImGui::Checkbox(T("撤离模组##evacck", "Evac Modifier##evacck"), &evacEn))
        {
            Menu::撤离模组 = evacEn;
            撤离模组(evacEn);
        }
        if (!evacEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        int32_t evacVal = 1;
        if (g_撤离模组数据) memcpy(&evacVal, (void*)g_撤离模组数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputInt("##evacval", &evacVal, 1, 10))
        {
            if (evacVal < 1) evacVal = 1;
            if (g_撤离模组数据) memcpy((void*)g_撤离模组数据, &evacVal, 4);
        }
        if (!evacEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols5", false);

    // === 左列: 高价值资产 ===
    {
        bool assetEn = Menu::高价值资产;
        if (ImGui::Checkbox(T("高价值资产##assetck", "HVT Asset##assetck"), &assetEn))
        {
            Menu::高价值资产 = assetEn;
            高价值资产(assetEn);
        }
        if (!assetEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float assetVal = 1.0f;
        if (g_高价值资产数据) memcpy(&assetVal, (void*)g_高价值资产数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##assetval", &assetVal, 0.1f, 1.0f, "%.1f"))
        {
            if (assetVal < 0.0f) assetVal = 0.0f;
            if (g_高价值资产数据) memcpy((void*)g_高价值资产数据, &assetVal, 4);
        }
        if (!assetEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 策略呼叫时间 ===
    {
        bool stratEn = Menu::策略呼叫时间;
        if (ImGui::Checkbox(T("策略呼叫时间##stratck", "Strat Call Time##stratck"), &stratEn))
        {
            Menu::策略呼叫时间 = stratEn;
            策略呼叫时间(stratEn);
        }
        if (!stratEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float stratVal = 0.5f;
        if (g_策略呼叫时间数据) memcpy(&stratVal, (void*)g_策略呼叫时间数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##stratcallval", &stratVal, 0.1f, 1.0f, "%.2f"))
        {
            if (stratVal < 0.0f) stratVal = 0.0f;
            if (g_策略呼叫时间数据) memcpy((void*)g_策略呼叫时间数据, &stratVal, 4);
        }
        if (!stratEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols6", false);

    // === 左列: 提取时间 ===
    {
        bool extEn = Menu::提取时间;
        if (ImGui::Checkbox(T("提取时间##extck", "Extract Time##extck"), &extEn))
        {
            Menu::提取时间 = extEn;
            提取时间(extEn);
        }
        if (!extEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float extVal = 0.0f;
        if (g_提取时间数据) memcpy(&extVal, (void*)g_提取时间数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##extval", &extVal, 0.1f, 1.0f, "%.2f"))
        {
            if (extVal < 0.0f) extVal = 0.0f;
            if (g_提取时间数据) memcpy((void*)g_提取时间数据, &extVal, 4);
        }
        if (!extEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 近战攻速 ===
    {
        bool meleeEn = Menu::近战攻速;
        if (ImGui::Checkbox(T("近战攻速##meleeck", "Melee Speed##meleeck"), &meleeEn))
        {
            Menu::近战攻速 = meleeEn;
            近战攻速(meleeEn);
        }
        if (!meleeEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float meleeVal = 1.0f;
        if (g_近战攻速数据) memcpy(&meleeVal, (void*)g_近战攻速数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##meleeval", &meleeVal, 0.1f, 1.0f, "%.2f"))
        {
            if (meleeVal < 0.0f) meleeVal = 0.0f;
            if (g_近战攻速数据) memcpy((void*)g_近战攻速数据, &meleeVal, 4);
        }
        if (!meleeEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols7", false);

    // === 左列: 快速卧倒 ===
    {
        bool landEn = Menu::快速卧倒;
        if (ImGui::Checkbox(T("快速卧倒##landck", "Fast Prone##landck"), &landEn))
        {
            Menu::快速卧倒 = landEn;
            快速卧倒(landEn);
        }
        if (!landEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float landVal = 1.5f;
        if (g_快速卧倒数据) memcpy(&landVal, (void*)g_快速卧倒数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##landval", &landVal, 0.1f, 1.0f, "%.2f"))
        {
            if (landVal < 0.0f) landVal = 0.0f;
            if (g_快速卧倒数据) memcpy((void*)g_快速卧倒数据, &landVal, 4);
        }
        if (!landEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 背包冷却 + 无限跳跃 ===
    {
        bool jpEn = Menu::跳跃背包时间;
        if (ImGui::Checkbox(T("背包冷却##jpck", "Pack Cooldown##jpck"), &jpEn))
        {
            Menu::跳跃背包时间 = jpEn;
            跳跃背包时间(jpEn);
        }
        if (!jpEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float jpVal = 3.0f;
        if (g_跳跃背包时间数据) memcpy(&jpVal, (void*)g_跳跃背包时间数据, 4);
        float infJumpW = ImGui::CalcTextSize(T("无限跳跃", "Inf Jump")).x + ImGui::GetStyle().FramePadding.x * 2 + ImGui::GetStyle().ItemInnerSpacing.x + 13;
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - infJumpW - ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::InputFloat("##jpval", &jpVal, 0.5f, 1.0f, "%.1f"))
        {
            if (jpVal < 0.0f) jpVal = 0.0f;
            if (g_跳跃背包时间数据) memcpy((void*)g_跳跃背包时间数据, &jpVal, 4);
        }
        if (!jpEn) ImGui::EndDisabled();
        ImGui::SameLine();
        bool jpInfEn = Menu::跳跃背包无限;
        if (ImGui::Checkbox(T("无限跳跃##jpinfck", "Inf Jump##jpinfck"), &jpInfEn))
        {
            Menu::跳跃背包无限 = jpInfEn;
            跳跃背包无限(jpInfEn);
        }
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols8", false);

    // === 左列: 传送包距离 + 无限传送 ===
    {
        bool warpEn = Menu::传送包距离;
        if (ImGui::Checkbox(T("传送包距离##warpck", "Warp Range##warpck"), &warpEn))
        {
            Menu::传送包距离 = warpEn;
            传送包距离(warpEn);
        }
        if (!warpEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float warpVal = 10.0f;
        if (g_传送包距离数据) memcpy(&warpVal, (void*)g_传送包距离数据, 4);
        float infWarpW = ImGui::CalcTextSize(T("无限传送", "Inf Warp")).x + ImGui::GetStyle().FramePadding.x * 2 + ImGui::GetStyle().ItemInnerSpacing.x + 13;
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - infWarpW - ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::InputFloat("##warpval", &warpVal, 1.0f, 5.0f, "%.1f"))
        {
            if (warpVal < 0.0f) warpVal = 0.0f;
            if (g_传送包距离数据) memcpy((void*)g_传送包距离数据, &warpVal, 4);
        }
        if (!warpEn) ImGui::EndDisabled();
        ImGui::SameLine();
        bool infWarpEn = Menu::无限传送;
        if (ImGui::Checkbox(T("无限传送##infwarpck", "Inf Warp##infwarpck"), &infWarpEn))
        {
            Menu::无限传送 = infWarpEn;
            无限传送(infWarpEn);
        }
    }

    ImGui::NextColumn();

    // === 右列: 炸弹时间 + 瞬间引爆 ===
    {
        bool hellEn = Menu::地狱炸弹时间;
        if (ImGui::Checkbox(T("炸弹时间##hellck", "Bomb Timer##hellck"), &hellEn))
        {
            Menu::地狱炸弹时间 = hellEn;
            地狱炸弹时间(hellEn);
        }
        if (!hellEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float hellVal = 10.0f;
        if (g_地狱炸弹指针 && *(uintptr_t*)g_地狱炸弹指针)
            memcpy(&hellVal, (void*)*(uintptr_t*)g_地狱炸弹指针, 4);
        float instW = ImGui::CalcTextSize(T("瞬间引爆", "Instant")).x + ImGui::GetStyle().FramePadding.x * 2 + ImGui::GetStyle().ItemInnerSpacing.x + 13;
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - instW - ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::InputFloat("##hellval", &hellVal, 1.0f, 5.0f, "%.1f"))
        {
            if (hellVal < 0.0f) hellVal = 0.0f;
            if (g_地狱炸弹指针 && *(uintptr_t*)g_地狱炸弹指针)
                memcpy((void*)*(uintptr_t*)g_地狱炸弹指针, &hellVal, 4);
        }
        if (!hellEn) ImGui::EndDisabled();
        ImGui::SameLine();
        bool instEn = Menu::瞬间引爆;
        if (ImGui::Checkbox(T("瞬间引爆##instck", "Instant##instck"), &instEn))
        {
            Menu::瞬间引爆 = instEn;
            瞬间引爆(instEn);
        }
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols9", false);

    // === 左列: 护罩冷却时间 ===
    {
        bool shieldEn = Menu::护罩冷却时间;
        if (ImGui::Checkbox(T("护罩冷却##shieldck", "Shield CD##shieldck"), &shieldEn))
        {
            Menu::护罩冷却时间 = shieldEn;
            护罩冷却时间(shieldEn);
        }
        if (!shieldEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float shieldVal = 3.0f;
        if (g_护罩冷却时间数据) memcpy(&shieldVal, (void*)g_护罩冷却时间数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##shieldval", &shieldVal, 0.5f, 2.0f, "%.1f"))
        {
            if (shieldVal < 0.0f) shieldVal = 0.0f;
            if (g_护罩冷却时间数据) memcpy((void*)g_护罩冷却时间数据, &shieldVal, 4);
        }
        if (!shieldEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 护盾能量 ===
    {
        bool shpEn = Menu::护盾能量;
        if (ImGui::Checkbox(T("护盾能量##shpck", "Shield HP##shpck"), &shpEn))
        {
            Menu::护盾能量 = shpEn;
            护盾能量(shpEn);
        }
        if (!shpEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        float shpVal = 1000.0f;
        if (g_护盾能量数据) memcpy(&shpVal, (void*)g_护盾能量数据, 4);
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##shpval", &shpVal, 10.0f, 100.0f, "%.0f"))
        {
            if (shpVal < 0.0f) shpVal = 0.0f;
            if (g_护盾能量数据) memcpy((void*)g_护盾能量数据, &shpVal, 4);
        }
        if (!shpEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);

    ImGui::Columns(2, "cheat_cols_stam", false);

    // === 左列: 耐力设置 ===
    {
        bool stamEn = Menu::耐力设置;
        if (ImGui::Checkbox(T("耐力##stamck", "Stamina##stamck"), &stamEn))
        {
            Menu::耐力设置 = stamEn;
            耐力设置(stamEn);
        }
        if (!stamEn) ImGui::BeginDisabled();

        float stamCur = 0.0f;
        float stamMin = 0.15f, stamOverride = 0.25f;
        if (g_耐力设置数据)
        {
            // +10 = cave 缓存的当前耐力值，+8 = 最小阈值，+C = 覆盖值，均为直接 float，无需解引用
            memcpy(&stamCur,      (void*)(g_耐力设置数据 + 16), 4);
            memcpy(&stamMin,      (void*)(g_耐力设置数据 + 8),  4);
            memcpy(&stamOverride, (void*)(g_耐力设置数据 + 12), 4);
        }

        float sp      = ImGui::GetStyle().ItemSpacing.x;
        float curLblW = ImGui::CalcTextSize(T("当前", "Cur")).x;
        float minLblW = ImGui::CalcTextSize(T("最小", "Min")).x;
        float maxLblW = ImGui::CalcTextSize(T("阈值", "Max")).x;
        float ckW     = ImGui::CalcTextSize(T("耐力##stamck", "Stamina##stamck")).x + ImGui::GetStyle().FramePadding.x * 2 + 13;
        float totalFixed = ckW + curLblW + minLblW + maxLblW + sp * 6;
        float boxW = (ImGui::GetContentRegionAvail().x - totalFixed) / 3.0f;
        if (boxW < 30.0f) boxW = 30.0f;

        ImGui::SameLine();
        ImGui::Text(T("当前", "Cur")); ImGui::SameLine();
        ImGui::SetNextItemWidth(boxW);
        if (ImGui::InputFloat("##stamcur", &stamCur, 0.0f, 0.0f, "%.2f"))
        {
            if (stamCur < 0.0f) stamCur = 0.0f;
            if (g_耐力设置数据)
            {
                uintptr_t stamPtr = *(uintptr_t*)g_耐力设置数据;
                __try { if (stamPtr) memcpy((void*)stamPtr, &stamCur, 4); } __except(1) {}
            }
        }

        ImGui::SameLine();
        ImGui::Text(T("最小", "Min")); ImGui::SameLine();
        ImGui::SetNextItemWidth(boxW);
        if (ImGui::InputFloat("##stammin", &stamMin, 0.0f, 0.0f, "%.2f"))
        {
            if (stamMin < 0.0f) stamMin = 0.0f;
            if (g_耐力设置数据) memcpy((void*)(g_耐力设置数据 + 8), &stamMin, 4);
        }

        ImGui::SameLine();
        ImGui::Text(T("阈值", "Max")); ImGui::SameLine();
        ImGui::SetNextItemWidth(boxW);
        if (ImGui::InputFloat("##stamover", &stamOverride, 0.0f, 0.0f, "%.2f"))
        {
            if (stamOverride < 0.0f) stamOverride = 0.0f;
            if (g_耐力设置数据) memcpy((void*)(g_耐力设置数据 + 12), &stamOverride, 4);
        }

        if (!stamEn) ImGui::EndDisabled();
    }

    ImGui::NextColumn();

    // === 右列: 修改子弹 ===
    {
        bool bulletEn = Menu::修改子弹;
        if (ImGui::Checkbox(T("修改子弹##bulletck", "Mod Bullet##bulletck"), &bulletEn))
        {
            Menu::修改子弹 = bulletEn;
            修改子弹(bulletEn);
        }
        if (!bulletEn) ImGui::BeginDisabled();
        ImGui::SameLine();
        uint32_t overrideID = 0;
        if (g_修改子弹数据) memcpy(&overrideID, (void*)(g_修改子弹数据 + 4), 4);
        uint64_t hv = (uint64_t)overrideID;
        ImGui::SetNextItemWidth(-1);
        if (HashCombo("##bulletcombo", &hv, 弹道ID, &g_bulletDropdown))
        {
            overrideID = (uint32_t)hv;
            if (g_修改子弹数据) memcpy((void*)(g_修改子弹数据 + 4), &overrideID, 4);
        }
        if (!bulletEn) ImGui::EndDisabled();
    }

    ImGui::Columns(1);
}
static void Render刷怪功能()
{
    ImGui::Spacing();

    // 主开关
    bool spawnEn = Menu::刷怪启用;
    if (ImGui::Checkbox(T("启用刷怪", "Enable Spawn"), &spawnEn))
        刷怪启用(spawnEn);

    if (!Menu::刷怪启用) return;

    ImGui::Spacing();

    // 连续刷怪开关
    bool contEn = Menu::刷怪连续;
    if (ImGui::Checkbox(T("连续刷怪(无需按键)", "Continuous (No Key)"), &contEn))
        Menu::刷怪连续 = contEn;

    ImGui::SameLine();
    bool noLimit = Menu::移除怪物上限;
    if (ImGui::Checkbox(T("移除怪物上限", "Remove Monster Cap"), &noLimit))
        Menu::移除怪物上限 = noLimit;

    ImGui::SameLine();
    bool noSkillCD = Menu::移除敌人技能CD;
    if (ImGui::Checkbox(T("移除敌人技能CD", "Remove Enemy Skill CD"), &noSkillCD))
        Menu::移除敌人技能CD = noSkillCD;

    // 实时坐标读数（准星 / 人物，hook跳板已实时拷贝12字节vec3）
    {
        float crossXYZ[3] = { 0.0f, 0.0f, 0.0f };
        float playerXYZ[3] = { 0.0f, 0.0f, 0.0f };
        bool crossOK = false, playerOK = false;
        // 准星
        if (g_准星存值地址)
        {
            memcpy(crossXYZ, (void*)g_准星存值地址, sizeof(crossXYZ));
            crossOK = !(crossXYZ[0] == 0.0f && crossXYZ[1] == 0.0f && crossXYZ[2] == 0.0f);
        }
        // 人物
        if (g_人物存值地址)
        {
            memcpy(playerXYZ, (void*)g_人物存值地址, sizeof(playerXYZ));
            playerOK = !(playerXYZ[0] == 0.0f && playerXYZ[1] == 0.0f && playerXYZ[2] == 0.0f);
        }
        // 准星 + 人物 + 瞬移按钮 + XYZ 编辑框 全部同一行
        if (crossOK)
            ImGui::Text(T("准星 X:%.1f Y:%.1f Z:%.1f", "Cross X:%.1f Y:%.1f Z:%.1f"),
                        crossXYZ[0], crossXYZ[1], crossXYZ[2]);
        else
            ImGui::TextDisabled(T("准星: 等待hook", "Cross: waiting"));

        ImGui::SameLine();
        ImGui::TextUnformatted("|");
        ImGui::SameLine();

        if (playerOK)
            ImGui::Text(T("人物 X:%.1f Y:%.1f Z:%.1f", "Player X:%.1f Y:%.1f Z:%.1f"),
                        playerXYZ[0], playerXYZ[1], playerXYZ[2]);
        else
            ImGui::TextDisabled(T("人物: 等待hook", "Player: waiting"));

        ImGui::SameLine();
        if (ImGui::SmallButton(T("瞬移", "Teleport")))
        {
            // 跳板 +0x38 保存了游戏侧 rax 指针副本, 写入坐标即可瞬移
            if (g_人物存值地址)
            {
                uintptr_t pp = *(uintptr_t*)(g_人物存值地址 + 0x10);
                if (pp)
                {
                    float xyz[3] = { g_瞬移X, g_瞬移Y, g_瞬移Z };
                    WriteGameMemory((void*)pp, xyz, sizeof(xyz));
                }
            }
        }
        ImGui::SameLine();
        ImGui::TextUnformatted("X");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(60);
        ImGui::InputFloat("##TpX", &g_瞬移X, 0.0f, 0.0f, "%.1f");
        ImGui::SameLine();
        ImGui::TextUnformatted("Y");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(60);
        ImGui::InputFloat("##TpY", &g_瞬移Y, 0.0f, 0.0f, "%.1f");
        ImGui::SameLine();
        ImGui::TextUnformatted("Z");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(60);
        ImGui::InputFloat("##TpZ", &g_瞬移Z, 0.0f, 0.0f, "%.1f");
    }

    // 间隔 / 数量 / 手动刷怪 / 冷却 一行
    {
        ImGui::TextUnformatted(T("间隔(秒):", "Interval(s):")); ImGui::SameLine();
        int delay = g_刷怪延时秒;
        ImGui::SetNextItemWidth(100);
        if (ImGui::InputInt("##SpawnDelay", &delay, 1, 5))
        {
            if (delay < 0) delay = 0;
            g_刷怪延时秒 = delay;
        }

        ImGui::SameLine();
        ImGui::TextUnformatted(T("数量:", "Count:")); ImGui::SameLine();
        int count = g_刷怪数量;
        ImGui::SetNextItemWidth(100);
        if (ImGui::InputInt("##SpawnCount", &count, 1, 10))
        {
            if (count < 1) count = 1;
            if (count > 999) count = 999;
            g_刷怪数量 = count;
        }

        ImGui::SameLine();
        // VK 码 → 显示文本
        auto 热键名 = [](int vk) -> const char* {
            static char buf[32];
            if (vk >= 'A' && vk <= 'Z') { buf[0] = (char)vk; buf[1] = 0; return buf; }
            if (vk >= '0' && vk <= '9') { buf[0] = (char)vk; buf[1] = 0; return buf; }
            if (vk >= VK_F1 && vk <= VK_F24) { snprintf(buf, sizeof(buf), "F%d", vk - VK_F1 + 1); return buf; }
            switch (vk) {
            case VK_SPACE: return "Space";
            case VK_RETURN: return "Enter";
            case VK_TAB: return "Tab";
            case VK_ESCAPE: return "Esc";
            case VK_OEM_3: return "`";
            case VK_OEM_MINUS: return "-";
            case VK_OEM_PLUS: return "=";
            case VK_OEM_4: return "[";
            case VK_OEM_6: return "]";
            case VK_OEM_5: return "\\";
            case VK_OEM_1: return ";";
            case VK_OEM_7: return "'";
            case VK_OEM_COMMA: return ",";
            case VK_OEM_PERIOD: return ".";
            case VK_OEM_2: return "/";
            case VK_LBUTTON: return "MouseL";
            case VK_RBUTTON: return "MouseR";
            case VK_MBUTTON: return "MouseM";
            case VK_XBUTTON1: return "Mouse4";
            case VK_XBUTTON2: return "Mouse5";
            case VK_INSERT: return "Insert";
            case VK_DELETE: return "Delete";
            case VK_HOME: return "Home";
            case VK_END: return "End";
            case VK_PRIOR: return "PgUp";
            case VK_NEXT: return "PgDn";
            case VK_UP: return "Up";
            case VK_DOWN: return "Down";
            case VK_LEFT: return "Left";
            case VK_RIGHT: return "Right";
            default: snprintf(buf, sizeof(buf), "VK_%02X", vk); return buf;
            }
        };

        char btnLabel[64];
        snprintf(btnLabel, sizeof(btnLabel), "%s", T("手动刷怪", "Spawn"));

        if (ImGui::Button(btnLabel))
        {
            if (!g_刷怪热键录制)
                执行刷怪(g_刷怪怪物选择, g_刷怪坐标模式, g_刷怪数量);
        }
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip(T("点击触发一次刷怪", "Click to trigger spawn"));

        // 录制基线: 进入录制时拍下当前所有键的按下状态; 之后只接受"基线未按 → 现在按下"的边沿键。
        // 键松开后立刻把基线清成未按, 这样录制开始时按住的键(比如鼠标左键、修饰键)松开再按也能绑上。
        static bool 录制基线[256] = {};
        static bool 录制基线已设 = false;
        if (!g_刷怪热键录制)
        {
            录制基线已设 = false;
        }
        else if (!录制基线已设)
        {
            for (int vk = 0; vk < 256; vk++)
                录制基线[vk] = (GetAsyncKeyState(vk) & 0x8000) != 0;
            录制基线已设 = true;
        }
        else
        {
            for (int vk = 0x08; vk <= 0xFE; vk++)
            {
                bool 现按 = (GetAsyncKeyState(vk) & 0x8000) != 0;
                if (!现按) { 录制基线[vk] = false; continue; }
                if (录制基线[vk]) continue; // 录制开始时就按住的键, 等它先松开
                if (vk == VK_ESCAPE) { g_刷怪热键录制 = false; break; }
                g_刷怪热键 = vk;
                g_刷怪热键录制 = false;
                break;
            }
        }

        ImGui::SameLine();
        char recBtnLabel[64];
        if (g_刷怪热键录制)
            snprintf(recBtnLabel, sizeof(recBtnLabel), "%s", T("请输入热键", "Press a key..."));
        else if (g_刷怪热键 == 0)
            snprintf(recBtnLabel, sizeof(recBtnLabel), "%s", T("绑定热键", "Bind Hotkey"));
        else
            snprintf(recBtnLabel, sizeof(recBtnLabel), T("热键(%s)", "Hotkey(%s)"), 热键名(g_刷怪热键));
        if (ImGui::Button(recBtnLabel))
            g_刷怪热键录制 = !g_刷怪热键录制;
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip(T("点击后按下任意键以绑定 (ESC 取消)", "Click then press any key (ESC to cancel)"));

        ImGui::SameLine();
        ImGui::Text(T("冷却:%.1f/%ds", "CD:%.1f/%ds"), g_刷怪计时器, g_刷怪延时秒);
    }

    // 计时器进度条
    {
        float maxDelay = (float)(g_刷怪延时秒 > 0 ? g_刷怪延时秒 : 1);
        float progress = g_刷怪计时器 / maxDelay;
        if (progress > 1.0f) progress = 1.0f;
        ImGui::ProgressBar(progress, ImVec2(-1, 6), "");
    }

    ImGui::Spacing();
    ImGui::Separator();

    // 怪物选择 / 坐标模式+半径 — 两列布局
    ImGui::Columns(2, "spawn_cols", false);

    // === 左列: 怪物选择 ===
    {
        ImGui::TextUnformatted(T("怪物:", "Monster:"));
        ImGui::SameLine();
        uint64_t curHash = (uint64_t)(uint32_t)全种族刷怪ID[g_刷怪怪物选择].hash;
        ImGui::SetNextItemWidth(-1);
        if (HashCombo("##SpawnMonsterCombo", &curHash, 全种族刷怪ID, &g_刷怪下拉))
        {
            for (int i = 0; i < (int)全种族刷怪ID.size(); i++)
            {
                if ((uint64_t)(uint32_t)全种族刷怪ID[i].hash == curHash)
                {
                    g_刷怪怪物选择 = i;
                    break;
                }
            }
        }
    }

    ImGui::NextColumn();

    // === 右列: 坐标模式 + 半径 ===
    {
        bool aroundMode = (g_刷怪坐标模式 == 2);

        ImGui::TextUnformatted(T("坐标:", "Coord:"));
        ImGui::SameLine();
        int mode = g_刷怪坐标模式;
        const char* modeNames[] = {
            T("准星位置", "Crosshair"),
            T("人物位置", "Player"),
            T("人物周围", "Around"),
        };
        ImGui::SetNextItemWidth(110);
        if (ImGui::Combo("##SpawnCoordMode", &mode, modeNames, 3))
            g_刷怪坐标模式 = mode;

        ImGui::SameLine();
        ImGui::TextUnformatted(T("半径:", "R:"));
        ImGui::SameLine();
        if (!aroundMode) ImGui::BeginDisabled();
        float r = g_刷怪周围半径;
        ImGui::SetNextItemWidth(-1);
        if (ImGui::InputFloat("##SpawnRadius", &r, 1.0f, 5.0f, "%.1f"))
        {
            if (r < 0.5f) r = 0.5f;
            if (r > 200.0f) r = 200.0f;
            g_刷怪周围半径 = r;
        }
        if (!aroundMode) ImGui::EndDisabled();
    }

    ImGui::Columns(1);
}

// ========== 菜单外观 + 热键 (整合到预加载页底部) ==========
static void Save菜单外观Config()
{
    std::vector<std::pair<std::string, std::string>> fields;
    char b[64];
    snprintf(b, sizeof(b), "%d", g_菜单热键);     fields.push_back({ "MenuHotkey", b });
    snprintf(b, sizeof(b), "%d", g_菜单主题);     fields.push_back({ "Theme", b });
    snprintf(b, sizeof(b), "%.4f", g_菜单字体缩放); fields.push_back({ "FontScale", b });
    snprintf(b, sizeof(b), "%.4f", g_菜单背景透明度); fields.push_back({ "BgAlpha", b });
    snprintf(b, sizeof(b), "%.4f,%.4f,%.4f,%.4f",
        g_菜单自选颜色.x, g_菜单自选颜色.y, g_菜单自选颜色.z, g_菜单自选颜色.w);
    fields.push_back({ "CustomColor", b });
    snprintf(b, sizeof(b), "%.4f,%.4f,%.4f,%.4f",
        g_菜单字体颜色.x, g_菜单字体颜色.y, g_菜单字体颜色.z, g_菜单字体颜色.w);
    fields.push_back({ "TextColor", b });
    SaveEditorINI("MenuTheme.ini", 0, 0, fields);
}

static bool Load菜单外观Config()
{
    std::map<std::string, std::string> ini;
    if (!LoadEditorINI("MenuTheme.ini", ini)) return false;
    auto it = ini.find("MenuHotkey"); if (it != ini.end()) { int v = atoi(it->second.c_str()); if (v > 0 && v < 256) g_菜单热键 = v; }
    it = ini.find("Theme");           if (it != ini.end()) { int v = atoi(it->second.c_str()); if (v >= 0 && v <= 4) g_菜单主题 = v; }
    it = ini.find("FontScale");       if (it != ini.end()) { float v = (float)atof(it->second.c_str()); if (v >= 0.5f && v <= 5.0f) g_菜单字体缩放 = v; }
    it = ini.find("BgAlpha");         if (it != ini.end()) { float v = (float)atof(it->second.c_str()); if (v >= 0.05f && v <= 1.0f) g_菜单背景透明度 = v; }
    it = ini.find("CustomColor");
    if (it != ini.end()) {
        float r = 0.2f, g = 0.4f, bb = 0.8f, a = 1.0f;
        if (sscanf_s(it->second.c_str(), "%f,%f,%f,%f", &r, &g, &bb, &a) >= 3)
            g_菜单自选颜色 = ImVec4(r, g, bb, a);
    }
    it = ini.find("TextColor");
    if (it != ini.end()) {
        float r = 0.9f, g = 0.92f, bb = 0.96f, a = 1.0f;
        if (sscanf_s(it->second.c_str(), "%f,%f,%f,%f", &r, &g, &bb, &a) >= 3)
            g_菜单字体颜色 = ImVec4(r, g, bb, a);
    }
}

// 检测变更, 任何字段改动 → 立即保存 (避免每帧写盘: 用 hash 比较)
static void Auto保存菜单外观IfChanged()
{
    static int     last_hotkey = -1;
    static int     last_theme = -1;
    static float   last_font = -1.0f;
    static float   last_alpha = -1.0f;
    static ImVec4  last_color = ImVec4(-1, -1, -1, -1);
    static ImVec4  last_text  = ImVec4(-1, -1, -1, -1);
    static bool    inited = false;

    bool changed = !inited
        || last_hotkey != g_菜单热键
        || last_theme  != g_菜单主题
        || last_font   != g_菜单字体缩放
        || last_alpha  != g_菜单背景透明度
        || last_color.x != g_菜单自选颜色.x || last_color.y != g_菜单自选颜色.y
        || last_color.z != g_菜单自选颜色.z || last_color.w != g_菜单自选颜色.w
        || last_text.x != g_菜单字体颜色.x || last_text.y != g_菜单字体颜色.y
        || last_text.z != g_菜单字体颜色.z || last_text.w != g_菜单字体颜色.w;

    if (changed) {
        last_hotkey = g_菜单热键;
        last_theme  = g_菜单主题;
        last_font   = g_菜单字体缩放;
        last_alpha  = g_菜单背景透明度;
        last_color  = g_菜单自选颜色;
        last_text   = g_菜单字体颜色;
        if (inited) Save菜单外观Config();  // 第一次 inited=false 不写盘 (避免覆盖刚 Load 的数据)
        inited = true;
    }
}

static void Render菜单外观()
{
    // 配置已在 DLL 注入时(SetupImGuiContext)加载, 这里不再重复加载

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.6f, 1, 0.9f, 1), T("菜单外观", "Menu Appearance"));
    ImGui::Spacing();

    // ===== 主题 =====
    ImGui::Text(T("菜单主题:", "Theme:")); ImGui::SameLine(160);
    const char* themes[] = {
        T("自定义 (BOX)", "Custom (BOX)"),
        T("暗色", "Dark"),
        T("亮色", "Light"),
        T("经典", "Classic"),
        T("自选色板", "Color Picker"),
    };
    ImGui::SetNextItemWidth(180);
    ImGui::Combo("##menu_theme", &g_菜单主题, themes, IM_ARRAYSIZE(themes));

    // ===== 自选色板 (仅主题=4 时显示) =====
    if (g_菜单主题 == 4) {
        ImGui::Text(T("主题颜色:", "Theme Color:")); ImGui::SameLine(160);
        ImGui::SetNextItemWidth(220);
        ImGui::ColorEdit4("##menu_color", (float*)&g_菜单自选颜色,
            ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_PickerHueBar);
        ImGui::SameLine();
        ImGui::TextDisabled(T("点色块拖动选色", "Click swatch to pick"));
    }

    // ===== 字体颜色 (任何主题都生效, 只覆盖未预设颜色的文字) =====
    ImGui::Text(T("字体颜色:", "Text Color:")); ImGui::SameLine(160);
    ImGui::SetNextItemWidth(220);
    ImGui::ColorEdit4("##menu_textcolor", (float*)&g_菜单字体颜色,
        ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_PickerHueBar);
    ImGui::SameLine();
    ImGui::TextDisabled(T("仅影响普通文字 / 勾选标签 / 滑块标签",
        "Affects plain text / checkbox / slider labels"));

    // ===== 字体缩放 (1.0 ~ 5.0) =====
    ImGui::Text(T("字体大小:", "Font Size:")); ImGui::SameLine(160);
    ImGui::SetNextItemWidth(220);
    ImGui::SliderFloat("##menu_font", &g_菜单字体缩放, 0.6f, 5.0f, "%.2fx");
    ImGui::SameLine();
    if (ImGui::SmallButton("1.0x")) g_菜单字体缩放 = 1.0f;

    // ===== 背景透明度 =====
    ImGui::Text(T("背景透明度:", "Bg Alpha:")); ImGui::SameLine(160);
    ImGui::SetNextItemWidth(220);
    ImGui::SliderFloat("##menu_bgalpha", &g_菜单背景透明度, 0.05f, 1.00f, "%.2f");

    ImGui::Spacing();
    if (ImGui::Button(T("恢复默认##Theme", "Reset##Theme"))) {
        g_菜单热键 = VK_INSERT;
        g_菜单主题 = 0;
        g_菜单字体缩放 = 1.0f;
        g_菜单背景透明度 = 1.0f;
        g_菜单自选颜色 = ImVec4(0.20f, 0.40f, 0.80f, 1.0f);
        g_菜单字体颜色 = ImVec4(0.90f, 0.92f, 0.96f, 1.0f);
    }
    ImGui::SameLine();
    ImGui::TextDisabled(T("(改动自动保存到 MenuTheme.ini, 下次自动读取)",
        "(auto-saved to MenuTheme.ini, auto-loaded next time)"));

    // 任何字段变更 → 自动保存(仅"预加载"页打开时检测, 改动即写入 BOX\MenuTheme.ini)
    Auto保存菜单外观IfChanged();
}
