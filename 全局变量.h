#pragma once

#include <vector>

ULONG64 Game模块;
ULONG64 游戏主模块;

static HWND    g_hWnd = nullptr;
static WNDPROC g_oWndProc = nullptr;
static bool    g_bInit = false;
static bool    g_bShowMenu = true;
static bool    g_bLangCN = true; // true=中文, false=English

static uintptr_t g_gameBasePtr = 0;
static bool g_gameBaseScanDone = false;
static bool g_gameBaseScanOk = false;

// Auto-apply state for each editor
static bool g_mountAutoApply = false;
static bool g_inventoryAutoApply = false;
static bool g_factionAutoApply = false;
static bool g_游戏功能AutoApply = false;
static bool g_传感器AutoApply = false;
static std::map<std::string, std::string> g_传感器IniCache;
static bool g_传感器CacheValid = false;

// Cached INI data for auto-apply (avoid disk I/O every frame)
static std::map<std::string, std::string> g_mountIniCache;
static std::map<std::string, std::string> g_inventoryIniCache;
static std::map<std::string, std::string> g_factionIniCache;
static std::map<std::string, std::string> g_游戏功能IniCache;
static bool g_mountCacheValid = false;
static bool g_inventoryCacheValid = false;
static bool g_factionCacheValid = false;
static bool g_游戏功能CacheValid = false;


static bool g_bombAutoApply = false;
static bool g_eagleAutoApply = false;
static bool g_dssBombAutoApply = false;
static bool g_dssEagleAutoApply = false;
static std::map<std::string, std::string> g_bombIniCache, g_eagleIniCache, g_dssBombIniCache, g_dssEagleIniCache;
static bool g_bombCacheValid = false, g_eagleCacheValid = false, g_dssBombCacheValid = false, g_dssEagleCacheValid = false;

static bool g_autoPreloadActive = false;

// ==== 预加载分类勾选状态 ====
static bool g_preloadAll = false;       // 加载全部资源
static bool g_preloadTerminid = false;  // 虫族
static bool g_preloadAutomaton = false; // 机械
static bool g_preloadIlluminate = false;// 光能
static bool g_preloadEnemy = false;     // 通用敌人
static bool g_preloadStratagem = false; // 策略
static bool g_preloadFreeze = true;     // 冻结(freeze_all_packages) 默认勾选
static bool g_preloadAutoLoadOnStart = false; // 自动加载保存的配置
// 各分类已加载数量 (打钩即加载, 数量常驻显示)
static int g_preloadCnt_All = 0;
static int g_preloadCnt_Terminid = 0;
static int g_preloadCnt_Automaton = 0;
static int g_preloadCnt_Illuminate = 0;
static int g_preloadCnt_Enemy = 0;
static int g_preloadCnt_Stratagem = 0;

// ==== ID 抓取 (运行时记录所有 load_package(rcx) 调用) ====
// buffer 布局: [+0]=计数器(uint64), [+8..]=条目数组, 每条 16 字节: [scene_tag:u64][hash:u64]
static uintptr_t g_pkgCaptureBuf = 0;
static void*     g_pkgCaptureHook = nullptr;
static bool      g_pkgCaptureActive = false;
static bool      g_pkgRealCaptureActive = false; // 内部 loader (引擎直接调用) 捕获开关
static const uint64_t g_pkgCaptureMax = 8191; // 8191 * 16 = 131056 < 0x20000
static int       g_pkgCurrentScene = 0;       // 当前场景索引
static const char* g_pkgSceneNames[] = {
    "lobby",       // 0 大厅
    "terminid",    // 1 虫族任务
    "automaton",   // 2 机械任务
    "illuminate",  // 3 光能任务
    "stratagem",   // 4 策略测试
    "weapon",      // 5 武器测试
    "misc",        // 6 其他
    "unsorted",    // 7 未分类
};
static const char* g_pkgSceneNamesZh[] = {
    "大厅", "虫族任务", "机械任务", "光能任务", "策略测试", "武器测试", "其他", "未分类",
};
static const int g_pkgSceneCount = 8;
static uintptr_t g_预加载Loader = 0;    // load_package thunk 地址 (lua 调用入口)
static uintptr_t g_预加载RealLoad = 0;  // 真正的 load 函数地址 (游戏内部调用直接走这里)
static uintptr_t g_预加载Unload = 0;    // unload_package 入口地址
static std::vector<BYTE> g_预加载Unload原字节; // unload 入口原 5 字节

// Dropdown toggle states (per hash combo, matches original "Dropdown" checkbox)
static bool g_mountHashDropdown = true;
static bool g_invHashDropdown = true;
static bool g_facHashDropdown = true;
static bool g_facTargDropdown = true;

// Per-slot item hash dropdowns for Mount (5 slots)
static bool g_mountSlotDropdown[5] = { true,true,true,true,true };
// Per-slot attach node dropdowns for Mount (5 slots)
static bool g_mountAttachDropdown[5] = { true,true,true,true,true };
// Per-field equipment dropdowns for Inventory (6 fields)
static bool g_invEquipDropdown[6] = { true,true,true,true,true,true };
// Per-field ballistic dropdowns for Bombardment/Eagle fields (indexed by field index in table)
static bool g_bombBallisticDropdown[32] = {
    true,true,true,true,true,true,true,true,
    true,true,true,true,true,true,true,true,
    true,true,true,true,true,true,true,true,
    true,true,true,true,true,true,true,true
};
// Per-field damage ID dropdown
static bool g_damageIdDropdown = true;
// Per-field status effect type dropdowns (4 fields)
static bool g_statusTypeDropdown[4] = { true,true,true,true };

// 伤害编辑状态
static int      g_damageEditId = 0;       // 当前选中的伤害ID
static uint64_t g_damageEditHash = 0;       // 当前选中的hash值
static uintptr_t g_damageBaseAddr = 0;       // 通过偏移解析得到的基础地址

// 状态伤害编辑状态
// 表容量是硬编码的, 不是"百来项": 加载器 sub_7FFB191B0F40 用 memset(table,0,576) 清表,
// 576/8 = 72 个槽位; 消费方 sub_7FFB18650B00 的遍历也正好是 for(j=1; j<0x48; ++j)。
// 槽位 0 恒为 NULL(加载器只填数据里出现的 ID), 所以有效 ID 是 1..71。
static const int      状态ID上限   = 72;
static const int      状态ID最小   = 1;
// 条目步长 0x98: 加载器里写死 table[*(int*)e] = e 时 e 按 152*i 递进。
static const uint32_t 状态记录大小 = 0x98;
static int       g_statusEditId = 1;       // 当前选中的状态ID (0 号槽位恒空)
static uint64_t  g_statusEditHash = 0;
static bool      g_statusIdDropdown = true;
static bool      g_statusUseDamageIdDropdown = true;

// 弹道编辑状态
static int       g_projectileEditId = 0;
static uint64_t  g_projectileEditHash = 0;
static bool      g_projectileIdDropdown = true;
static bool      g_projectileUseDmgIdDropdown = true;
static bool      g_projectileExplosionIdDropdown = true;
static bool      g_projectileExpiredExplosionIdDropdown = true;
static bool      g_projectileEffectDamageTypeDropdown = true;
static bool      g_projectileFireTemplateDropdown = true;
static bool      g_projectileHashDropdown = true;

// 爆炸编辑状态
static int       g_explosionEditId = 0;
static uint64_t  g_explosionEditHash = 0;
static bool      g_explosionIdDropdown = true;
static bool      g_explosionUseDmgIdDropdown = true;
static bool      g_explosionHitEffectDamageTypeDropdown = true;
static bool      g_explosionShrapnelProjectileIdDropdown = true;
static bool      g_explosionCraterTypeDropdown = true;
static bool      g_explosionSurfaceImpactTypeDropdown = true;

// 弧光编辑状态
static int       g_arcEditId = 0;
static uint64_t  g_arcEditHash = 0;
static bool      g_arcIdDropdown = true;
static bool      g_arcUseDmgIdDropdown = true;
static bool      g_arcHitEffectDmgTypeDropdown = true;

// 激光编辑状态
static int       g_laserEditId = 0;
static uint64_t  g_laserEditHash = 0;
static bool      g_laserIdDropdown = true;
static bool      g_laserUseDmgIdDropdown = true;
static bool      g_laserSurfaceImpactTypeDropdown = true;


static int       g_stratEditId = 0;
static uint64_t  g_stratEditHash = 0;
static bool      g_stratIdDropdown = true;
static bool      g_stratCategoryDropdown = true;
static bool      g_stratOriginTypeDropdown = true;
static bool      g_stratCallInTypeDropdown = true;
static bool      g_stratObjectiveReqDropdown = true;
static bool      g_stratCooldownTypeDropdown = true;
static bool      g_stratPayloadDropdown = true;
static bool      g_stratPaySpawnDropdown = true;
static bool      g_stratPackageDropdown = true;
static bool      g_stratIconDropdown = true;
static bool      g_stratHUDDropdown = true;
static bool      g_stratDependsOnDropdown = true;
static bool      g_stratAddStratDropdown = true;
static bool      g_stratBeaconColorDropdown = true;


// 护甲词条下拉框状态
static bool g_passiveBonusDropdown = true;
static bool g_passiveNameDropdown = true;
static bool g_passiveIconDropdown = true;
static bool g_passiveTypeDropdown = true;  // 修饰符集下拉框
static bool g_passiveDescDropdown = true;
// 护甲词条修饰符下拉框状态 (每个修饰符: Value/Type/Desc)
static bool g_passiveModValueDropdown[14] = { true,true,true,true,true,true,true,true,true,true,true,true,true,true };
static bool g_passiveModTypeDropdown[14] = { true,true,true,true,true,true,true,true,true,true,true,true,true,true };
static bool g_passiveModDescDropdown[14] = { true,true,true,true,true,true,true,true,true,true,true,true,true,true };

// 武器配件下拉框状态 (每槽 Type/CustID 各一个)
static bool g_weaponTypeDropdown[9] = { true,true,true,true,true,true,true,true,true };
static bool g_weaponCustDropdown[9] = { true,true,true,true,true,true,true,true,true };

// 充能武器属性下拉框状态 (7武器 × [弹丸/弹丸T2/超充弹丸/超充爆炸ID])
static bool g_cwProjDropdown[7]    = { true,true,true,true,true,true,true };
static bool g_cwProj2Dropdown[7]   = { true,true,true,true,true,true,true };
static bool g_cwProjOCDropdown[7]  = { true,true,true,true,true,true,true };
static bool g_cwExplosionDropdown[7] = { true,true,true,true,true,true,true };

// 支援武器属性下拉框状态
static bool g_swNoiseDropdown     = true;
static bool g_swCrosshairDropdown = true;

// 当前武器属性下拉框状态 (跟支援武器属性独立, 用户可分别切换显示模式)
static bool g_cwNoiseDropdown     = true;
static bool g_cwCrosshairDropdown = true;

// 护甲穿透钩子补丁内存地址（用于UI显示）
static uintptr_t g_护甲穿透补丁地址 = 0;

// 人物状态Hook - 存值（用于保存rsi指针到此处）
static uintptr_t g_人物状态存值 = 0;

// 护甲词条 - 全局指针存值
static uintptr_t g_护甲词条 = 0;

// 武器射速Hook补丁代码地址
static uintptr_t g_武器射速补丁地址[3] = { 0 };

// 玩家投掷 - 存储投掷物地址
static uintptr_t g_玩家投掷指针 = 0;

// 武器配件 - 存储武器配件指针
static uintptr_t g_武器配件指针 = 0;

// 武器属性 - 存储武器属性指针（用于武器属性修改）
static uintptr_t g_武器属性指针 = 0;

// 武器射速 - 存储武器射速结构指针（用于武器射速修改）
static uintptr_t g_武器射速指针 = 0;

// 三叉射速 - 存储三叉戟射速r15指针
static uintptr_t g_三叉射速指针 = 0;

// 轨道编辑 - 存储武器指针
static uintptr_t g_轨道编辑指针 = 0;

// 轨道激光 - 存储激光结构指针 (捕获 r14+0x1C8)
static uintptr_t g_轨道激光指针 = 0;
static bool      g_orbitLaserDmgIdDropdown = true;        // Damage ID 下拉
static bool      g_orbitLaserSurfaceImpactDropdown = true; // Surface Impact 下拉
static bool      g_orbitLaserProjectileDropdown = true;    // Projectile ID 下拉

// 飞鹰编辑 - 存储飞鹰指针
static uintptr_t g_飞鹰编辑指针 = 0;

// 射击模式 - 装备时从哈希表拷到实例。表指针用来跟武器编辑对上同一把枪,
// 实例指针给 UI 改当前手里那把 (改完立刻生效, 不用重新装备)。
static uintptr_t g_射击模式指针 = 0;     // 实例 (拷贝目的地)
static uintptr_t g_射击模式表指针 = 0;   // 哈希表条目 (拷贝源)

// 健康组件 - 用 FindHealthComponentByHashId 函数主动查询 (来自 HD2WeaponEditor 方式)
//   目标哈希: 用户菜单输入/选择的实体哈希
//   查找函数: 特征码扫到的 FindHealthComponentByHashId 地址
//   组件地址: 用目标哈希查询返回的健康组件地址 (字段偏移 0x00~0x38)
static struct {
    uint64_t  目标哈希;
    uintptr_t 查找函数;
    uintptr_t 组件地址;
} g_健康组件 = { 0, 0, 0 };
// 原 g_健康组件_匹配序号 已删除: 新 SIG_健康组件 在 game.dll 内唯一命中, 无需手动试序号。

// 炮台属性 - 存储炮台检测实体指针 (0:entityPtr, 8:flag)
static struct { uintptr_t entityPtr; uint8_t flag; } g_炮台检测存值 = { 0, 0 };

// 炮台旋转 - 存储旋转数据指针 (rax from SIG_炮台旋转 hook)
static uintptr_t g_炮台旋转存值 = 0;

// 护盾修改 - 存储护盾计算结果指针
static uintptr_t g_护盾修改存值 = 0;

// 解锁星球 - 共享存值地址 (指向申请的内存中 base+0x450)
static uintptr_t g_解锁星球存值 = 0;
// 护盾修改 - 特征码地址（用于 UI 显示）
static uintptr_t g_护盾修改1地址 = 0;
static uintptr_t g_护盾修改2地址 = 0;
// 护盾修改 - 补丁代码地址（用于 UI 显示）
static uintptr_t g_护盾修改补丁地址 = 0;

// 背包修改 - 存储背包指针
static uintptr_t g_背包属性存值 = 0;

// 传送背包 - 存储传送背包属性指针
static uintptr_t g_传送背包存值 = 0;

// 传送背包添加状态 - apply_statuseffect 数据槽(存状态ID, -1=不改)
static uintptr_t g_传送背包状态 = 0;

// 星球修改 - 存储星球ID指针
static uintptr_t g_星球修改存值 = 0;

// 星球任务修改 - 存值结构: [0]当前任务ID, [4]替换ID
static uint64_t g_星球任务存值 = 0;
static int32_t g_星球任务修改值 = 0;

// ==== 星球标签 (超级Hook 还原 CT 表) ====
// CT cave: mov rcx,r13 / mov edx,ebp / call hd.dll+1727E0 → 转发到 hd.dll+19EA60。
// hd.dll 是别人的 mod, 不 call; cave 装进 rcx/rdx 的两个寄存器就是全部输入:
//   rcx = r13 = 星球表基址    rdx = ebp = 星球ID
// hd.dll+19EA60(rcx=P, rdx=表基址, r8d=ID) 做的事 = 把游戏三块数据拷进它自己的 P:
//   cmp [rcx+10],r8d / je ret            ID 没变就不刷新
//   lea r9,[rdx+00078C6C]  → P+0x30 拷 0x24 字节, 之后循环 8 次      (DSS效果)
//   imul r10d,r8d,00000130 / add r10,000460E8 / add r10,rdx
//                          → P+0x54 拷 0x84 字节, 之后循环 0x18 次   (行动效果)
//   lea rcx,[rdx+000748F8] → P+0xD8 拷 0x10 字节, 之后循环 3 次      (效果)
//   三个循环各 call hd.dll+1908D0(rcx=P+0xE8, rdx=P+0x188/0x248/0x548, r8d=hashID)
//   = 把 hash 解析成名称字符串, 步长 0x18。(P+0x590 正好是名称区末尾, 与 172800 对上)
// 所以 CE 表那三个偏移 30/54/D8 是 hd.dll 的 P 内偏移, 只是显示快照, 改它没用。
// 游戏侧真址 (要改就改这三处):
//   DSS效果   8 项: 表基址 + 0x78C6C             (全局, 不随星球变)
//   行动效果 24 项: 表基址 + ID*0x130 + 0x460E8  (每星球一份)
//   效果      3 项: 表基址 + 0x748F8             (全局, 不随星球变)
// 我们自己的 P (顶替 hd.dll 的 [hd.dll+653F50] 那块)。回调按 19EA60 往里填,
// 于是 CE 表那些 P+0x30 / P+0x54 / P+0xD8 偏移可以原样照用。
// 只需前 0xE8 (三块数据) + 0x8C8 (表基址回存), 取 0x900 富余。
static uint8_t   g_星球标签P[0x900] = {};
static uintptr_t g_星球标签_P = (uintptr_t)g_星球标签P;   // = CT 的 [hd.dll+653F50]

static uintptr_t g_星球标签_表基址 = 0;       // ctx->r13 (19EA60 的 rdx)
static uint32_t  g_星球标签_步长 = 0x130;     // 站点 imul 立即数 (19EA60 里同为 130)
static uint32_t  g_星球标签_条目数 = 0;       // 表基址+0x78D14 (cmp esi,[r13+00078D14])
static uint32_t  g_星球标签_末次ID = 0;       // 回调最后一次看到的 ebp = P+0x10
static volatile uint64_t g_星球标签命中次数 = 0; // 回调跑没跑 (Log 看不见, 画菜单上)
static char      g_星球标签错误[128] = {};    // 开启失败原因
static uintptr_t g_星球标签_修饰符addr = 0;   // P+0x30, 8 项   (CE: Offset 30..4C)
static uintptr_t g_星球标签_行动效果addr = 0; // P+0x54, 24 项  (CE: Offset 54..B0)
static uintptr_t g_星球标签_效果addr = 0;     // P+0xD8, 3 项   (CE: Offset D8..E0)
static bool g_星球标签有效 = false;
// 菜单编辑框里的星球ID: 行动效果按它算源地址, 改它就能编辑别的星球。
// -1 = 还没同步, 首次 hook 命中时取游戏当前星球(ctx->rbp), 之后由编辑框接管。
static int  g_星球标签_编辑ID = -1;
// 19EA60 里的游戏侧源偏移
static uintptr_t g_星球标签_块A偏移 = 0x78C6C; // lea r9,[rdx+00078C6C]        全局
static uintptr_t g_星球标签_块B偏移 = 0x460E8; // add r10,000460E8 + ID*步长   每星球
static uintptr_t g_星球标签_块C偏移 = 0x748F8; // lea rcx,[rdx+000748F8]       全局
static uintptr_t g_星球标签_条目计数偏移 = 0x78D14; // CT: cmp esi,[r13+00078D14]
// 19EA60 的 P 内布局 / 拷贝长度
#define 星球标签_P_ID        0x10    // mov [rcx+10],r8d
#define 星球标签_P_DSS源     0x18    // mov [rcx+18],r9
#define 星球标签_P_行动源    0x20    // mov [rcx+20],r10
#define 星球标签_P_效果源    0x28    // mov [r15+28],rcx
#define 星球标签_P_表基址    0x8C8   // mov [rcx+000008C8],rdx
#define 星球标签_P_DSS       0x30    // movups [r14],..      共 0x24 字节 (9 dword)
#define 星球标签_P_行动      0x54    // movups [rbx],..      共 0x84 字节 (33 dword)
#define 星球标签_P_效果      0xD8    // movups [rdi],..      共 0x10 字节 (4 dword)
#define 星球标签_长_DSS      0x24
#define 星球标签_长_行动     0x84
#define 星球标签_长_效果     0x10

// 任务修改 - Hook存值指针 (跳板地址+0x100/0x108/0x110, 内部偏移0=任务类型, 偏移4=任务种子)
static uintptr_t g_任务修改存值1 = 0;
static uintptr_t g_任务修改存值2 = 0;
static uintptr_t g_任务修改存值3 = 0;

// 任务编辑下拉框状态 (头部任务类型; 32项条目的开关在 菜单函数.h)
static bool g_任务编辑类型下拉1 = true;

// 地图编辑 - Hook存值
static uintptr_t g_地图编辑基址 = 0;  // +108: 偏移调整值
static uintptr_t g_地图编辑存值 = 0;  // +100: planetAPIData 指针

// 活动编辑 - campaignPTR 指针 (sc+0x30)
static uintptr_t g_活动编辑存值 = 0;

// 操作编辑 - operationPTR 指针 (sc+0x100)
static uintptr_t g_操作编辑存值 = 0;

// 操作修饰符 - 12个modifier数据区 (sc+0x64)
static uintptr_t g_操作修饰符数据 = 0;

// 任务操作修改 - missionEditorPTR 指针 (sc+0x30)
static uintptr_t g_任务操作存值 = 0;

// 添加样本 - 跳板内存存储的 sample_instant 数据地址（申请内存+0x100）
static uintptr_t g_sample_instant = 0;

// 样本限制 - 跳板内存存储的 maxsamples_l 数据地址（申请内存+0x100）
static uintptr_t g_maxsamples_l = 0;

// 超级结算 - 跳板内存存储的 RewardMultsM 数据地址（申请内存+0x100）
// +0: 奖章倍数(float)  +4: 经验倍数(float)
static uintptr_t g_reward_mults = 0;

// 主线任务 - 触发标志（热键按下时设1，hook检测到后执行写入并清0）
static volatile uint8_t g_主线任务触发 = 0;
static int g_主线任务热键 = 0;
static bool g_主线任务等待绑定 = false;
static int g_主线任务状态 = 0;  // 0=空闲 1=等待执行完毕后卸载
static uintptr_t g_主线任务地址 = 0;   // 特征码命中地址(0=没找到)
static uintptr_t g_主线任务跳板 = 0;   // 跳板地址(0=分配失败)

// 支线任务 - 触发标志
static volatile uint8_t g_支线任务触发 = 0;
static int g_支线任务热键 = 0;
static bool g_支线任务等待绑定 = false;
static int g_支线任务状态 = 0;

// 任务合并 - 种子值和任务索引（写入补丁立即数）
static uint32_t g_任务合并种子 = 0x12345678;
static int32_t  g_任务合并索引 = 0x90;       // 默认 144 (0x90)

// 任务合并 - 直接读写地址（SIG_合并任务ID / SIG_合并任务种子）
static uintptr_t g_合并任务ID地址 = 0;
static uintptr_t g_合并任务种子地址 = 0;
static bool g_合并任务ID下拉 = true;
static bool g_合并任务种子下拉 = true;

// 呼叫飞机 - 触发标志 + 浮点存值地址
static volatile uint8_t g_呼叫飞机触发 = 0;
static int g_呼叫飞机热键 = 0;
static bool g_呼叫飞机等待绑定 = false;
static int g_呼叫飞机状态 = 0;
static uintptr_t g_呼叫飞机浮点 = 0;

// 修改空投 - 要写入的货币哈希值，0=蓝币 1=勋章 2=申购单
static int g_修改空投选择 = 0;
static const uint64_t g_修改空投哈希[3] = {
    0xBD6F4DE16B9AEDCDull,  // 蓝币
    0x147BD99513726F88ull,  // 勋章
    0x6B72305013C2833Full,  // 申购单
};

// 策略选择交换 - stratEdit_Val 存储指针
static uintptr_t g_stratEdit_Val = 0;

// 操作修改 - pointer_current_operation 存储当前操作对象指针 (r14)
static uintptr_t g_操作修改指针 = 0;

// 交换所有非城市操作 - cave地址（+0x03为操作类型立即数）
static uintptr_t g_交换非城市cave = 0;

// 交换所有非城市种子 - patch地址（+0x03为种子立即数，直接读写）
static uintptr_t g_交换非城市种子地址 = 0;

// 交换所有城市索引 - cave地址（+0x03为索引立即数）
static uintptr_t g_交换城市索引cave = 0;

// 交换所有城市种子 - patch地址（+0x03为种子立即数，直接读写）
static uintptr_t g_交换城市种子地址 = 0;

// 任务策略ID - missionstratslots 存储槽位ID数据
static uintptr_t g_missionstratslots = 0;

// 任务策略交换 - missionstrat_label 存储哈希指针对
static uintptr_t g_missionstrat_label = 0;

// 策略交换前置 - calloriginstruction 解析后地址
static uintptr_t g_calloriginstruction = 0;
static uintptr_t g_HellpodRackCall = 0;

// 空投舱交换 - rackValue 存储指针
static uintptr_t g_rackValue = 0;

// 空投舱高度 - podHeight 存储指针
static uintptr_t g_podHeight = 0;

// 支援射速 - WeapFireRate_val 数据结构（对应CT脚本偏移）
#pragma pack(push, 1)
struct FireRateData {
    uintptr_t extraMode1Ptr;     // +0x00: Extra Fire Rate Mode #1 指针
    uintptr_t mainModePtr;       // +0x08: Main Fire Rate Mode 指针
    uintptr_t extraMode2Ptr;     // +0x10: Extra Fire Rate Mode #2 指针
    uint8_t   mode;              // +0x18: 0=仅玩家, 1=仅敌人, 2=全部
    float     forceRate;         // +0x19: 强制射速倍率
    uint8_t   _pad[7];           // +0x1D: 对齐填充
    uint64_t  projectileEntity;  // +0x24: 发射实体 (8字节)
};
#pragma pack(pop)
inline FireRateData g_支援射速数据 = { 0, 0, 0, 0, 9999.0f, {}, 0 };

// 当前弹夹 - currentWeap_val 数据结构
#pragma pack(push, 1)
struct MagData {
    uintptr_t ptr;           // +0x00: shellcode 写入的武器弹夹基址指针
    // 以下字段通过 ptr + 偏移 访问（不存储在此结构体）
};
#pragma pack(pop)
static uintptr_t g_当前弹夹指针 = 0;
static uintptr_t g_当前换弹模式指针 = 0;
static uintptr_t g_充能武器指针 = 0;
static uintptr_t g_支援武器指针 = 0;
static uintptr_t g_当前武器指针 = 0;  // 当前武器属性 hook 命中后存的 currweapstat 基址
static uintptr_t g_地图生成设置 = 0;  // 地图生成设置 hook 命中后存的 generation_settings 基址 (rsi+50)

// FOV设置 - fov_value 数据地址（申请内存+0x30，存 float）
static uintptr_t g_fov_value = 0;

// 策略数量 - 数据地址（申请内存+0x100，[+0]=数量int32, [+4]=计数器int32）
static uintptr_t g_策略数量数据 = 0;

// 加强难度 - 数据地址（申请内存+0x50，存 int32，范围1~12）
static uintptr_t g_加强难度数据 = 0;
static bool      g_加强难度下拉 = true;

// 强化怪物 - 数据地址（申请内存+0x50，存 int32 怪物hash，0=不替换）
static uintptr_t g_强化怪物数据 = 0;
static bool      g_强化怪物下拉 = true;
static bool      g_bulletDropdown = true;

// 击杀任务 - cave+0x30 存目标地址指针，cave+0x38 存无限尸潮开关字节
static uintptr_t g_击杀任务地址指针 = 0;  // 指向 Kill Count float 的指针地址
static uintptr_t g_击杀任务开关地址 = 0;  // Infinite Hoard Mode 字节地址

// 入侵模式 - invasionlabel 数据地址（cave+0x30，存 int32 入侵数量）
static uintptr_t g_入侵模式数据 = 0;

// 连杀奖励 - KillModValue 数据地址（cave+0x30，存 float 加成值）
static uintptr_t g_连杀奖励数据 = 0;

// 撤离模组 - EvacValue 数据地址（cave+0x30，存 int32 增量值）
static uintptr_t g_撤离模组数据 = 0;

// 高价值资产 - AssetValue 数据地址（cave+0x30，存 float 加成值）
static uintptr_t g_高价值资产数据 = 0;

// 策略呼叫时间 - stratMax 数据地址（cave+0x30，存 float 最大呼叫时间）
static uintptr_t g_策略呼叫时间数据 = 0;

// 提取时间 - ExtractTime 数据地址（cave+0x30，存 float 最大提取时间）
static uintptr_t g_提取时间数据 = 0;

// 近战攻速 - melee_speed 数据地址（cave+0x30，存 float 速度下限）
static uintptr_t g_近战攻速数据 = 0;

// 快速卧倒 - landing_label 数据地址（cave+0x30，存 float 落地速度）
static uintptr_t g_快速卧倒数据 = 0;

// 跳跃背包时间 - jumppackValue 数据地址（cave+0x30，存 float 冷却值）
static uintptr_t g_跳跃背包时间数据 = 0;

// 传送包距离 - BlinkDistance 数据地址（cave+0x30，存 float 传送距离值）
static uintptr_t g_传送包距离数据 = 0;

// 地狱炸弹时间 - pHellbomb 数据地址（cave pHellbomb 字段，存 rsi+4 指针）
static uintptr_t g_地狱炸弹指针 = 0;

// 护罩冷却时间 - shieldCD 数据地址（cave+0x40，存 float 最大冷却秒数）
static uintptr_t g_护罩冷却时间数据 = 0;

// 护盾能量 - shieldhp 数据地址（cave+0x40，存 float 护盾值）
static uintptr_t g_护盾能量数据 = 0;

// 耐力设置 - staminaSetUp 数据地址（cave+0x30），+8=最大耐力阈值(float)，+C=钳制最小值(float)
static uintptr_t g_耐力设置数据 = 0;

// 修改子弹 - cave 数据区，+0=当前eax(uint32)，+4=覆盖ID(uint32，0不覆盖)，+8=rcx指针(qword)
static uintptr_t g_修改子弹数据 = 0;

// 生命恢复 - HpRegenLabel 数据地址（申请内存+0x89，shellcode写入rax指针）
static uintptr_t g_生命恢复指针 = 0;


static int   g_刷怪怪物选择 = 1;
static int   g_刷怪坐标模式 = 0;
static int   g_刷怪数量 = 1;
static int   g_刷怪延时秒 = 0;
static float g_刷怪周围半径 = 10.0f;
static int   g_刷怪热键 = 0;             // 0=未绑定; 否则为 Windows VK 码
static bool  g_刷怪热键录制 = false;    // true=等待用户按下任意键以绑定

// ===== 刷怪 inline hook 方式 (借游戏线程执行, 避免新线程裸调崩溃) =====
// hook 7FF3D2(call 8F4CF0 前), 平时放行; 请求置位时下一次经过替换怪/数量/坐标
static volatile long   g_刷怪请求 = 0;        // 1=有一次主动刷怪请求待处理
static volatile uint32_t g_刷怪目标hash = 0;  // 要刷的怪 hash
static volatile int    g_刷怪目标数量 = 1;    // 要刷的数量
static float g_刷怪目标坐标[3] = { 0, 0, 0 }; // 要刷的位置 xyz

// ===== 策略哈希捕捉 (CT: item32bit) =====
static uintptr_t g_策略哈希存值地址 = 0; // 跳板内存, shellcode 把 [rax+04] 的8字节写到此处
static bool      g_策略哈希捕捉开关 = false; // 开关

// ===== 武器哈希捕捉 (CT: HashSlot) =====
static uintptr_t g_武器哈希存值地址 = 0; // 跳板内存, shellcode 把 rdx 的8字节写到此处
static bool      g_武器哈希捕捉开关 = false; // 开关

// ===== 伤害ID捕捉 (CT: finddamageID) =====
static uintptr_t g_伤害ID存值地址 = 0;   // 跳板内存, shellcode 把 [rcx] 的4字节写到此处
static bool      g_伤害ID捕捉开关 = false; // 开关

// ===== 爆炸ID捕捉 (CT: expfinder) =====
static uintptr_t g_爆炸ID存值地址 = 0;   // 跳板内存, shellcode 把 [r14] 的4字节写到此处
static bool      g_爆炸ID捕捉开关 = false; // 开关

// ===== 弹道ID捕捉 =====
static uintptr_t g_弹道ID存值地址 = 0;   // 跳板内存, shellcode 把 ecx(即 [rax]) 的4字节写到此处
static bool      g_弹道ID捕捉开关 = false; // 开关

// 菜单显示/隐藏热键 (默认 VK_INSERT)
static int   g_菜单热键 = VK_INSERT;
static bool  g_菜单热键录制 = false;

// ==== 菜单外观 (实时调整, 持久化到 MenuTheme.ini) ====
static float g_菜单字体缩放 = 1.0f;     // 0.5 ~ 5.0
static int   g_菜单主题 = 0;            // 0=自定义(原), 1=暗, 2=亮, 3=经典, 4=自选色板
static float g_菜单背景透明度 = 1.0f;   // 默认不透明
static ImVec4 g_菜单自选颜色 = ImVec4(0.20f, 0.40f, 0.80f, 1.0f); // 主题=4 时使用的主色
static ImVec4 g_菜单字体颜色 = ImVec4(0.90f, 0.92f, 0.96f, 1.0f); // 默认文字颜色 (覆盖 ImGuiCol_Text, 不影响 TextColored)
static bool  g_菜单主题已加载 = false;
static float g_瞬移X = 0.0f;
static float g_瞬移Y = 0.0f;
static float g_瞬移Z = 0.0f;

// ===== 自由行走 (按键累加式位移) =====
// 每按一次热键, 目标轴 += 对应步进值, 立即写入游戏坐标
static bool  g_自由行走 = false;
// 步进值: 上升(Z+) / 下降(Z-) / 前(Y+) / 后(Y-) / 左(X-) / 右(X+)
static float g_自由行走步进_上 = 10.0f;
static float g_自由行走步进_下 = 10.0f;
static float g_自由行走步进_前 = 10.0f;
static float g_自由行走步进_后 = 10.0f;
static float g_自由行走步进_左 = 10.0f;
static float g_自由行走步进_右 = 10.0f;
// 热键 VK 码 (0=未绑定)
static int   g_自由行走键_上 = 0;
static int   g_自由行走键_下 = 0;
static int   g_自由行走键_前 = 0;
static int   g_自由行走键_后 = 0;
static int   g_自由行走键_左 = 0;
static int   g_自由行走键_右 = 0;
static int   g_自由行走键_准星 = 0;   // 瞬移到准星
// 当前正在录制的方向 (-1=无, 0..5=上/下/前/后/左/右, 6=瞬移到准星)
static int   g_自由行走录制 = -1;
static bool  g_刷怪下拉 = true;
static bool  g_刷怪坐标下拉 = true;
static float g_刷怪计时器 = 0.0f;

// 准星hook - 跳板申请内存+0x28 处存 r8 指针（指向准星X/Y/Z浮点）
static uintptr_t g_准星跳板地址 = 0;
static uintptr_t g_准星存值地址 = 0;

// 人物hook - 跳板申请内存+0x28 处存 rax 指针（指向人物X/Y/Z浮点）
static uintptr_t g_人物跳板地址 = 0;
static uintptr_t g_人物存值地址 = 0;

// 准星/人物Hook 原始字节备份（用于卸载时恢复）
static uintptr_t g_准星原始地址 = 0;
static BYTE g_准星原始字节[5] = {};
static uintptr_t g_人物原始地址 = 0;
static BYTE g_人物原始字节[7] = {};

// 装备改装 hook - 跳板+0x40 处存捕获到的 r12 派生指针 (lea r8, [r12+disp])
// 4 个 hook 都按同一个模式: 原指令 41 8B 44 24 disp8
struct 装备Hook状态 {
    uintptr_t 原始地址 = 0;          // 命中并加上签名内偏移后的地址
    uintptr_t 跳板 = 0;              // 跳板内存
    uintptr_t 存值地址 = 0;          // 跳板 + 0x40
    std::vector<BYTE> 原始字节;      // 卸载时还原的 5 字节
};
static 装备Hook状态 g_军械Hook;
static 装备Hook状态 g_头盔Hook;
static 装备Hook状态 g_盔甲Hook;
static 装备Hook状态 g_披风Hook;

