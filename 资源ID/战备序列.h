#pragma once
#include <string>
#include <vector>
#include <windows.h>

// ============================================================
// 战备召唤序列数据表 (纯数据, 供自动战备功能查询召唤码)
// HD2 召唤码: 按住 Ctrl, 依次输入方向键, 松开触发
// 方向: U=上 D=下 L=左 R=右  (序列用字符串表示, 如 "DDUUD")
// ============================================================

struct 战备项 {
    const char* en;       // 英文名
    const char* cn;       // 中文名
    const char* seq;      // 召唤序列, U/D/L/R
};

// 战备召唤序列表 (序列来源: helldivers.wiki.gg 官方wiki, U=上 D=下 L=左 R=右)
static std::vector<战备项> 战备序列表 = {
    // ---- 通用/任务类 ----
    // 分类标题: 三行式分割线(seq为空=不可选), 与 策略ID.h 一致
    { ":------------------------", ":------------------------", "" },
    { ": * General / Mission *",   ": • 通用 / 任务 •",         "" },
    { ":------------------------", ":------------------------", "" },
    { "Reinforce",            "增援",            "UDRLU"   },
    { "SOS Beacon",           "SOS信标",         "UDRU"    },
    { "Resupply",             "补给",            "DDUR"    },
    { "Eagle Rearm",          "飞鹰重新武装",    "UULUR"   },
    { "Hellbomb",             "地狱炸弹",        "DULDURDU"},
    { "SEAF Artillery",       "SEAF炮兵",        "RUUD"    },
    { "Super Earth Flag",     "超级地球旗帜",    "DUDU"    },
    { "Upload Data",          "上传数据",        "LRUUU"   },
    { "SSSD Delivery",        "SSSD运送",        "DDDDDUU" },
    { "Seismic Probe",        "地震探测器",      "UULRDD"  },
    { "Prospecting Drill",    "勘探钻机",        "DDLRDD"  },
    { "Dark Fluid Vessel",    "暗液容器",        "ULRDUU"  },
    { "Tectonic Drill",       "地壳钻机",        "UDUDUD"  },
    { "Hive Breaker Drill",   "破巢钻机",        "LUDRDD"  },
    { "Cargo Container",      "货柜",            "UUDDRD"  },
    { "Reinforcement Pods",   "增援舱",          "LRUUU"   },

    // ---- 轨道打击 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Orbital *",             ": • 轨道打击 •",            "" },
    { ":------------------------", ":------------------------", "" },
    { "Orbital Precision Strike","轨道精准攻击",  "RRU"     },
    { "Orbital Gatling Barrage", "轨道加特林弹幕","RDLUU"   },
    { "Orbital Gas Strike",      "轨道毒气攻击",  "RRDR"    },
    { "Orbital 120MM HE Barrage","轨道120mm弹幕", "RRDLRD"  },
    { "Orbital Airburst Strike", "轨道空爆打击",  "RRR"     },
    { "Orbital EMS Strike",      "轨道电磁打击",  "RRLD"    },
    { "Orbital Smoke Strike",    "轨道烟雾打击",  "RRDU"    },
    { "Orbital 380MM HE Barrage","轨道380mm弹幕", "RDUULDD" },
    { "Orbital Walking Barrage", "轨道步行弹幕",  "RDRDRD"  },
    { "Orbital Laser",           "轨道激光",      "RDURD"   },
    { "Orbital Napalm Barrage",  "轨道汽油弹弹幕","RRDLRU"  },
    { "Orbital Railcannon Strike","轨道磁轨炮打击","RUDDR"   },
    { "Orbital Illumination Flare","轨道照明弹",  "RRLL"    },

    // ---- 飞鹰系列 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Eagle *",               ": • 飞鹰系列 •",            "" },
    { ":------------------------", ":------------------------", "" },
    { "Eagle Strafing Run",   "飞鹰扫射",        "URR"     },
    { "Eagle Airstrike",      "飞鹰空袭",        "URDR"    },
    { "Eagle Cluster Bomb",   "飞鹰集束炸弹",    "URDDR"   },
    { "Eagle Smoke Strike",   "飞鹰烟雾打击",    "URUD"    },
    { "Eagle Napalm Airstrike","飞鹰汽油弹空袭", "URDU"    },
    { "Eagle 110MM Rocket Pods","飞鹰110mm火箭巢","URUL"   },
    { "Eagle 500KG Bomb",     "飞鹰500kg炸弹",   "URDDD"   },

    // ---- 支援武器 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Team Weapons *",        ": • 支援武器 •",            "" },
    { ":------------------------", ":------------------------", "" },
    { "MG-43 Machine Gun",    "机枪 MG-43",      "DLDUR"   },
    { "EAT-17 Expendable Anti-Tank","消耗性反坦克","DDLUR"  },
    { "M-105 Stalwart",       "M-105 坚定者",    "DLDUUL"  },
    { "APW-1 Anti-Materiel Rifle","反器材步枪",   "DLRUD"   },
    { "LAS-98 Laser Cannon",  "LAS-98 激光炮",   "DLDUL"   },
    { "GR-8 Recoilless Rifle","无后座力步枪",    "DLRRL"   },
    { "FLAM-40 Flamethrower", "FLAM-40 火焰喷射器","DLUDU"  },
    { "MG-206 Heavy Machine Gun","MG-206 重机枪", "DLUDD"   },
    { "AC-8 Autocannon",      "AC-8 自动炮",     "DLDUUR"  },
    { "ARC-3 Arc Thrower",    "ARC-3 电弧发射器", "DRDULL"  },
    { "LAS-99 Quasar Cannon", "LAS-99 类星体炮",  "DDULR"   },
    { "GL-21 Grenade Launcher","GL-21 榴弹发射器","DLULD"   },
    { "RS-422 Railgun",       "RS-422 磁轨炮",   "DRDULR"  },
    { "RL-77 Airburst Rocket Launcher","空爆火箭", "DUULR"  },
    { "MLS-4X Commando",      "MLS-4X 突击兵",   "DLUDR"   },
    { "FAF-14 Spear",         "FAF-14 矛式导弹", "DDUDD"   },
    { "StA-X3 W.A.S.P. Launcher","W.A.S.P.发射器","DDUDR"  },
    { "TX-41 Sterilizer",     "TX-41 灭菌器",    "DLUDL"   },
    { "CQC-20 Breaching Hammer","CQC-20 破门锤", "DLRLU"   },
    { "PLAS-45 Epoch",        "PLAS-45 时代步枪","DLULR"   },
    { "MGX-42 Bullet Storm",  "MGX-42 弹雨",     "DLDRUL"  },
    { "S-11 Speargun",        "S-11 鱼叉枪",     "DRDLUR"  },
    { "CQC-9 Defoliation Tool","CQC-9 落叶剂",   "DLRRD"   },
    { "EAT-700 Expendable Napalm","EAT-700 燃烧火箭","DDLUL" },
    { "EAT-411 Leveller",     "EAT-411 平整者",  "DDLUD"   },
    { "GL-52 De-Escalator",   "GL-52 降级榴弹",  "DRULR"   },
    { "GL-28 Belt-Fed Grenade Launcher","弹链榴弹","DLULUU"},
    { "B/MD C4 Pack",         "B/MD C4 背包",    "DRUURU"  },
    { "MS-11 Solo Silo",      "MS-11 独立发射井", "DURDD"   },
    { "B/FLAM-80 Cremator",   "B/FLAM-80 火葬者","DDRDUU"  },
    { "M-1000 Maxigun",       "M-1000 转管机枪", "DLRDUU"  },
    { "CQC-1 One True Flag",  "CQC-1 真旗",     "DLRRU"   },

    // ---- 哨戒炮/炮台 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Sentries *",            ": • 哨戒炮 / 炮台 •",       "" },
    { ":------------------------", ":------------------------", "" },
    { "A/MG-43 Machine Gun Sentry","机枪哨戒炮",  "DURRU"   },
    { "A/G-16 Gatling Sentry",    "加特林哨戒炮", "DURL"    },
    { "A/AC-8 Autocannon Sentry", "机炮哨戒炮",   "DURULU"  },
    { "A/M-12 Mortar Sentry",     "迫击炮哨戒炮", "DURRD"   },
    { "A/MLS-4X Rocket Sentry",   "火箭哨戒炮",   "DURRL"   },
    { "A/ARC-3 Tesla Tower",      "特斯拉塔",     "DURULR"  },
    { "A/M-23 EMS Mortar Sentry", "EMS迫击哨戒炮","DURDR"   },
    { "A/LAS-98 Laser Sentry",    "激光哨戒炮",   "DURDUR"  },
    { "A/FLAM-40 Flame Sentry",   "火焰哨戒炮",   "DURDUU"  },
    { "A/GM-17 Gas Mortar Sentry","毒气迫击哨戒炮","DURDL"   },

    // ---- 布设/雷区/防御工事 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Mines / Emplacements *",": • 雷区 / 防御工事 •",     "" },
    { ":------------------------", ":------------------------", "" },
    { "MD-6 Anti-Personnel Minefield","反步兵雷区","DLUR"    },
    { "MD-I4 Incendiary Mines",  "燃烧地雷",      "DLLD"    },
    { "MD-17 Anti-Tank Mines",   "反坦克地雷",    "DLUU"    },
    { "FX-12 Shield Generator Relay","护盾中继器", "DDLRLR"  },
    { "E/MG-101 HMG Emplacement","重机枪阵地",    "DULRRL"  },
    { "E/GL-21 Grenadier Battlement","掷弹兵掩体","DRDLR"   },
    { "MD-8 Gas Mines",          "毒气地雷",      "DLLR"    },
    { "E/AT-12 Anti-Tank Emplacement","反坦克阵地","DULRRR"  },

    // ---- 背包 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Backpacks *",           ": • 背包 •",                "" },
    { ":------------------------", ":------------------------", "" },
    { "B-1 Supply Pack",        "补给背包",       "DLDUUD"  },
    { "LIFT-850 Jump Pack",     "LIFT-850 跳跃背包","DUUDU"  },
    { "SH-20 Ballistic Shield Backpack","弹道盾背包","DLDDUL"},
    { "AX/AR-23 Guard Dog",     "AX/AR-23 护卫犬","DULURD"  },
    { "AX/LAS-5 Rover",         "AX/LAS-5 漫游者","DULURR"  },
    { "SH-32 Shield Generator Pack","护盾生成背包","DULRLR"  },
    { "SH-51 Directional Shield","定向护盾",      "DULRUU"  },
    { "AX/FLAM-75 Hot Dog",     "AX/FLAM-75 热狗","DULULL"  },
    { "B-100 Portable Hellbomb","B-100 便携地狱弹","DRUUU"   },
    { "AX/ARC-3 K-9",           "AX/ARC-3 K-9",   "DULURL"  },
    { "LIFT-860 Hover Pack",    "LIFT-860 悬浮背包","DUUDLR" },
    { "AX/TX-13 Dog Breath",    "AX/TX-13 狗息", "DULURU"  },
    { "LIFT-182 Warp Pack",     "LIFT-182 传送背包","DLRDLR" },

    // ---- 载具 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Vehicles *",            ": • 载具 •",                "" },
    { ":------------------------", ":------------------------", "" },
    { "EXO-45 Patriot Exosuit",  "EXO-45 爱国者","LDRULDD"  },
    { "EXO-49 Emancipator Exosuit","EXO-49 解放者","LDRULDU" },
    { "M-102 Fast Recon Vehicle","M-102 快速侦察车","LDRDRDU" },
    { "TD-220 Bastion MK XVI",   "TD-220 堡垒","LDRDLDUDU" },
    { "EXO-55 Breakthrough Exosuit","EXO-55 突破者","LDRLRDU" },
    { "EXO-51 Lumberer Exosuit", "EXO-51 伐木者","LDRURLU"  },


    // ---- 载具/特殊 ----
    { ":------------------------", ":------------------------", "" },
    { ": * Vehicles / Misc *",     ": • 载具 / 特殊 •",         "" },
    { ":------------------------", ":------------------------", "" },
    { "EXO-45 Patriot",       "EXO-45 爱国者机甲","LDRULDD"},
    { "EXO-49 Emancipator",   "EXO-49 解放者机甲","LDRULDR"},
    { "TD-220 Fortress Tank", "TD-220 堡垒坦克", "LDRDLR"  },
    { "LIFT-860 Hover Pack",  "悬浮背包",        "DUUUD"   },
    { "Portable Hellbomb",    "便携地狱炸弹",    "DULRLU"  },

    // ===== 以下为待补召唤码(序列留空, 进游戏验证后填入) =====
    { ":------------------------", ":------------------------", "" },
    { ": * Unverified *",          ": • 待核验(补充) •",        "" },
    { ":------------------------", ":------------------------", "" },
    // ---- 支援武器(缺) ----
    { "C4",                   "C4炸药 B/MD",         "DLRU"   },
    { "EAT-411",              "荡平者 EAT-411",      "DDLUR"  },
    { "EAT-700 Napalm",       "消耗性凝固汽油弹 EAT-700","DLRDR" },
    { "Plasma Blaster",       "PLAS-45 纪元",        "DLDRRU" },
    { "Chainsaw Greatsword",  "除叶工具 CQC-9",      "DRULDL" },
    { "Heavy Flamethrower",   "焚燃者 B/FLAM-80",    "DLDLRU" },
    { "Mini Missile Silo",    "单兵导弹发射井 MS-11","DRDULR" },
    { "Expendable MG",        "消耗性机枪 EXP",      "DLDUR"  },
    { "Sledge Hammer",        "破门锤 CQC-20",       "DRLUD"  },
    { "Minigun",              "重装机枪 M-1000",     "DLDUUR" },
    { "Harpoon Gun",          "矛枪 S-11",           "DRLDUR" },
    { "Melee Flag",           "唯一真旗 CQC-1",      "DUDU"   },
    { "Belt Fed GL",          "弹链式榴弹 GL-28",    "DLRUDR" },
    { "GL-52 Tactical",       "缓和使者 GL-52",      "DRDLUR" },

    // ---- 载具(缺) ----
    { "Combat Walker Breacher","破障者外骨骼",       "DULRDUR" },
    { "Combat Walker Lumberer","伐木者外骨骼",       "DURLDUL" },

    // ---- 哨戒炮(缺) ----
    { "Flamethrower Sentry",  "火焰喷射哨戒炮",      "DULRLR" },
    { "Laser Cannon Sentry",  "激光大炮哨戒炮",      "DURULD" },
    { "Gas Mortar Sentry",    "瓦斯迫击哨戒炮",      "DULDRR" },

    // ---- 部署(缺) ----
    { "AT Emplacement",       "反坦克炮台 E/AT-12",  "DLURLR" },
    { "AT Mine Deployer",     "反坦克地雷 MD-17",    "DLUU"   },
    { "Gas Mine Deployer",    "毒气地雷",            "DLRDL"  },

    // ---- 背包/护卫犬(缺) ----
    { "Guard Dog K-9 Stun",   "护卫犬K-9 眩晕",      "DULURR" },
    { "Displacement Pack",    "传送背包",            "DURLUD" },
    { "Guard Dog Flamethrower","护卫犬热狗 FLAM-75", "DULDRU" },
    { "Guard Dog Gas",        "护卫犬腐息 TX-13",    "DULUDR" },

    // ---- 氏族空间站(缺) ----
    { "Carpet Bombing",       "氏族 地毯式轰炸",     "RRDLRD"   },
    { "Nuke",                 "氏族 核武器",         "DULDURDU" },

    // ---- 总统奖励版(缺, 召唤码多与普通版相同) ----
    { "PR Medic Backpack",    "总统奖励 医疗背包",   "DLDUUD"  },
    { "PR Combat Walker",     "总统奖励 爱国者外骨骼","LDRULDD" },
    { "PR Rocket Sentry",     "总统奖励 火箭哨戒炮", "DURRL"   },
    { "PR Machinegun",        "总统奖励 机枪",       "DLDUR"   },
    { "PR Ammo Cache",        "总统奖励 弹药储备",   "DDUR"    },
    { "PR Jumppack",          "总统奖励 喷气背包",   "DUUDU"   },
};

// ============================================================
// 自动战备 - 按键模拟引擎 + 低级键盘钩子
//   · 只在游戏窗口前台时生效; 触发键被钩子吞掉, 不透传给游戏, 也不影响游戏外部
//   · 用扫描码发键(HD2 移动/策略键走 RawInput, 只认扫描码)
//   · 防重入 + 结尾强制松键, 杜绝 Ctrl 卡死
// ============================================================

// ---- 可调参数(菜单可改) ----
static bool g_战备用方向键 = false;   // false=WASD, true=方向键(↑↓←→)
static int  g_战备按键间隔 = 30;       // 每个方向键 按下->抬起 保持(ms)
static int  g_战备按键延迟 = 30;       // 相邻两次操作之间的间隔(ms)

// ---- 槽位: 每槽 = 选中的战备序列表下标 + 触发热键 ----
#define 战备槽位数 14
static int g_战备槽_序列索引[战备槽位数] = { -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1 };
static int g_战备槽_热键[战备槽位数]     = { 0 };
static int g_战备槽_录制               = -1;   // 正在录制热键的槽, -1=无

// 方向字符 -> 虚拟键码 (随开关在 WASD / 方向键 之间切换)
static WORD 战备方向键码(char c)
{
    if (g_战备用方向键)
    {
        switch (c) { case 'U': return VK_UP; case 'D': return VK_DOWN;
                     case 'L': return VK_LEFT; case 'R': return VK_RIGHT; }
    }
    else
    {
        switch (c) { case 'U': return 'W'; case 'D': return 'S';
                     case 'L': return 'A'; case 'R': return 'D'; }
    }
    return 0;
}

// 发送单个键的 按下/抬起。用扫描码(KEYEVENTF_SCANCODE), 兼容游戏 RawInput 读取。
static void 战备发送按键(WORD vk, bool 按下)
{
    INPUT in = {};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = 0;                                              // 扫描码模式下必须为 0
    in.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    in.ki.dwFlags = KEYEVENTF_SCANCODE | (按下 ? 0 : KEYEVENTF_KEYUP);
    if (vk == VK_UP || vk == VK_DOWN || vk == VK_LEFT || vk == VK_RIGHT || vk == VK_RCONTROL)
        in.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;                // 扩展键需 E0 前缀
    SendInput(1, &in, sizeof(INPUT));
}

// 兜底: 强制松开搓码可能按下的所有键, 无论中途如何, 杜绝卡键导致游戏卡死。
static void 战备强制松键()
{
    WORD keys[] = { VK_CONTROL, 'W','A','S','D', VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT };
    for (WORD k : keys) 战备发送按键(k, false);
}
// 防重入: 同时只允许一个搓码在跑, 避免多线程 Ctrl 按下/抬起错位卡键
static volatile LONG g_战备正在搓码 = 0;

// 搓一个召唤码: 按住 Ctrl -> 依次输入方向 -> 松开 Ctrl
static void 战备搓码(const char* seq)
{
    战备发送按键(VK_CONTROL, true);
    Sleep(g_战备按键延迟);
    for (const char* p = seq; *p; ++p)
    {
        WORD vk = 战备方向键码(*p);
        if (!vk) continue;
        战备发送按键(vk, true);
        Sleep(g_战备按键间隔);
        战备发送按键(vk, false);
        Sleep(g_战备按键延迟);
    }
    战备发送按键(VK_CONTROL, false);
}

// 搓码线程: 结尾一定强制松键 + 释放锁
static DWORD WINAPI 战备搓码线程(LPVOID 参数)
{
    char* seq = (char*)参数;
    战备搓码(seq);
    战备强制松键();
    free(seq);
    InterlockedExchange(&g_战备正在搓码, 0);
    return 0;
}

// 异步搓码: 上一次没搓完就忽略本次(不排队不叠加)
static void 战备搓码异步(const char* seq)
{
    if (!seq || !seq[0]) return;
    if (InterlockedCompareExchange(&g_战备正在搓码, 1, 0) != 0) return;
    char* dup = _strdup(seq);
    if (!dup) { InterlockedExchange(&g_战备正在搓码, 0); return; }
    HANDLE h = CreateThread(nullptr, 0, 战备搓码线程, dup, 0, nullptr);
    if (h) CloseHandle(h);
    else { free(dup); InterlockedExchange(&g_战备正在搓码, 0); }
}

// 游戏窗口是否前台: 比较前台窗口所属进程与本进程(不依赖外部全局, 避免链接顺序问题)
static bool 战备游戏在前台()
{
    DWORD fgPid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &fgPid);
    return fgPid != 0 && fgPid == GetCurrentProcessId();
}

// vk 是否为已绑定的触发键; 是则返回槽位下标, 否则 -1
static int 战备查触发键(int vk)
{
    if (vk <= 0) return -1;
    for (int i = 0; i < 战备槽位数; ++i)
        if (g_战备槽_热键[i] == vk) return i;
    return -1;
}
// ---- 低级键盘钩子: 拦触发键, 游戏前台才吞掉并搓码; 否则放行不影响外部 ----
static HHOOK g_战备键盘钩子   = nullptr;
static DWORD g_战备钩子线程ID = 0;

static LRESULT CALLBACK 战备键盘钩子回调(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION)
    {
        KBDLLHOOKSTRUCT* kb = (KBDLLHOOKSTRUCT*)lParam;
        bool 合成 = (kb->flags & LLKHF_INJECTED) != 0;   // 放行自己 SendInput 搓的键, 防自我拦截

        if (!合成 && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN))
        {
            int 槽 = 战备查触发键((int)kb->vkCode);
            if (槽 >= 0 && g_战备槽_录制 < 0 && 战备游戏在前台())
            {
                int idx = g_战备槽_序列索引[槽];
                if (idx >= 0 && idx < (int)战备序列表.size())
                    战备搓码异步(战备序列表[idx].seq);   // 只起线程, 不阻塞钩子
                return 1;   // 吞掉触发键, 游戏收不到 -> 无副作用
            }
        }
    }
    return CallNextHookEx(g_战备键盘钩子, nCode, wParam, lParam);
}

// 钩子必须跑在带消息循环的线程里
static DWORD WINAPI 战备钩子线程(LPVOID)
{
    g_战备钩子线程ID = GetCurrentThreadId();
    g_战备键盘钩子 = SetWindowsHookExW(WH_KEYBOARD_LL, 战备键盘钩子回调, GetModuleHandleW(nullptr), 0);
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessage(&msg); }
    if (g_战备键盘钩子) { UnhookWindowsHookEx(g_战备键盘钩子); g_战备键盘钩子 = nullptr; }
    return 0;
}

static void 安装战备键盘钩子()
{
    if (g_战备钩子线程ID) return;
    HANDLE h = CreateThread(nullptr, 0, 战备钩子线程, nullptr, 0, nullptr);
    if (h) CloseHandle(h);
}

static void 卸载战备键盘钩子()
{
    if (g_战备钩子线程ID) { PostThreadMessage(g_战备钩子线程ID, WM_QUIT, 0, 0); g_战备钩子线程ID = 0; }
}

