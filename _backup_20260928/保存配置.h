#pragma once
#include <commdlg.h>
#include <functional>
#include <sstream>
#pragma comment(lib, "comdlg32.lib")

// ============================================================
// 通用配置模块: 保存/应用/自动应用/导出/导入 一套机制
// 每个功能创建一个 配置模块 实例, 提供:
//   文件名、收集字段回调(读游戏内存→kv)、应用字段回调(kv→写游戏内存)
// 对话框在独立线程弹出(不卡渲染), 选完路径后渲染线程下一帧执行导入/导出。
// 各模块状态完全独立, 互不干扰。
// ============================================================
struct 配置模块 {
    const char* 文件名;          // 如 "SavedSensorConfig.ini" (存到 BOX 文件夹)
    const char* 标题;            // UI 上的功能名 (区分按钮 ID)
    // 收集字段: 从游戏内存读出当前数值, 填入 fields (key=value)
    std::function<void(std::vector<std::pair<std::string, std::string>>&)> 收集;
    // 应用字段: 把 ini 里的 key=value 写回游戏内存
    std::function<void(const std::map<std::string, std::string>&)> 应用;
    // 可选: 数据是否就绪(地址已扫到), 返回 false 时自动应用会等待。默认总是就绪。
    std::function<bool()> 就绪 = nullptr;

    // ---- 多项目累积支持 (可选; 不设则单项目, 老逻辑不变) ----
    // 取当前项目的键(如伤害ID "100"); 返回空串=当前无有效项目, 不保存
    std::function<std::string()> 取当前键 = nullptr;
    // 切换到某键(应用每段前调用, 让"应用"针对该项目); 返回false=该键无效则跳过该段
    std::function<bool(const std::string&)> 切换键 = nullptr;

    // ---- 运行时状态 (每个模块独立) ----
    bool   自动应用 = false;
    float  保存提示 = 0.0f;
    float  应用提示 = 0.0f;
    volatile LONG 对话框忙 = 0;     // 0=空闲 1=对话框开着
    volatile LONG 待处理   = 0;     // 0=无 1=导出 2=导入
    char   待处理路径[MAX_PATH] = {};
    bool   自动上次 = false;
    bool   自动待应用 = false;
    float  错误提示 = 0.0f;          // 导入类型不符等错误的提示计时
};

// ---- 多项目分段文件读写 ----
// 文件格式: 首行 ConfigType=标题; 之后按 [键] 分段, 每段是该项目的 key=value。
// 单项目模式(无取当前键): 退化为只有一个 [_] 段, 与老文件兼容(老文件无段头, 读入 [_])。

// 读整个文件 → 段映射: section键 -> (key->value)。type 输出 ConfigType。
static std::map<std::string, std::map<std::string, std::string>>
配置_读分段(const std::string& 全路径, std::string& outType) {
    std::map<std::string, std::map<std::string, std::string>> 段;
    std::ifstream f(全路径);
    outType.clear();
    if (!f.is_open()) return 段;
    std::string line, cur = "_";   // 无段头的内容归入 "_" (兼容老文件)
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (line[0] == '[') {                       // 段头 [键]
            size_t r = line.find(']');
            if (r != std::string::npos) cur = line.substr(1, r - 1);
            continue;
        }
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = line.substr(0, eq), v = line.substr(eq + 1);
        if (k == "ConfigType") { outType = v; continue; }   // 类型标签不归入任何段
        段[cur][k] = v;
    }
    return 段;
}

// 把段映射写回文件 (首行 ConfigType, 之后逐段 [键] + kv)
static void 配置_写分段(const std::string& 全路径, const char* type,
                        const std::map<std::string, std::map<std::string, std::string>>& 段) {
    std::ofstream f(全路径);
    if (!f.is_open()) { Log("[配置] 写入失败: %s", 全路径.c_str()); return; }
    f << "ConfigType=" << type << "\n";
    for (auto& s : 段) {
        f << "[" << s.first << "]\n";
        for (auto& kv : s.second) f << kv.first << "=" << kv.second << "\n";
    }
}

// 当前项目的段键: 有"取当前键"用它, 否则用 "_" (单项目)
static std::string 配置_当前段键(配置模块& m) {
    if (m.取当前键) return m.取当前键();
    return "_";
}

// 应用一组段 (遍历每段, 有"切换键"则先切换再应用)
static void 配置_应用所有段(配置模块& m,
                            const std::map<std::string, std::map<std::string, std::string>>& 段) {
    // 记住当前键, 应用完恢复 (避免遍历切换后菜单选中项跳到最后一段)
    std::string 原键 = m.取当前键 ? m.取当前键() : "";
    for (auto& s : 段) {
        if (m.切换键) { if (!m.切换键(s.first)) continue; }   // 切到该项目, 无效则跳过
        m.应用(s.second);
    }
    if (m.切换键 && !原键.empty()) m.切换键(原键);   // 恢复
}

// 保存: 读旧文件所有段 → 更新/追加当前项目段 → 写回 (累积, 同键覆盖)
static void 配置_保存核心(配置模块& m, const std::string& 全路径) {
    std::string key = 配置_当前段键(m);
    if (key.empty()) { Log("[配置] %s: 当前无有效项目, 不保存", m.标题); return; }
    std::string oldType;
    auto 段 = 配置_读分段(全路径, oldType);
    // 类型不符的旧文件(别的功能的) → 丢弃重建, 防串用
    if (!oldType.empty() && oldType != m.标题) 段.clear();
    // 收集当前项目字段, 覆盖该键段
    std::vector<std::pair<std::string, std::string>> fields;
    m.收集(fields);
    std::map<std::string, std::string> seg;
    for (auto& kv : fields) seg[kv.first] = kv.second;
    段[key] = seg;
    配置_写分段(全路径, m.标题, 段);
}

// 保存到 BOX\文件名 (多项目累积)
static void 配置_保存(配置模块& m) {
    配置_保存核心(m, GetConfigDir() + m.文件名);
    m.保存提示 = 2.0f;
}

// 从 BOX\文件名 读取并应用所有项目
static void 配置_应用(配置模块& m) {
    std::string type;
    auto 段 = 配置_读分段(GetConfigDir() + m.文件名, type);
    if (段.empty()) return;
    if (!type.empty() && type != m.标题) { m.错误提示 = 3.0f; Log("[配置] %s: 类型不符, 拒绝应用", m.标题); return; }
    配置_应用所有段(m, 段);
    m.应用提示 = 2.0f;
}

// 导出到任意完整路径 (同保存: 累积当前项目到该文件)
static void 配置_导出(配置模块& m, const char* fullpath) {
    配置_保存核心(m, fullpath);
    m.保存提示 = 2.0f;
}

// 从任意完整路径导入并应用所有项目
static void 配置_导入(配置模块& m, const char* fullpath) {
    std::string type;
    auto 段 = 配置_读分段(fullpath, type);
    if (段.empty()) { Log("[配置] 导入失败或空文件: %s", fullpath); return; }
    if (!type.empty() && type != m.标题) { m.错误提示 = 3.0f; Log("[配置] %s: 导入的文件类型不符, 拒绝", m.标题); return; }
    配置_应用所有段(m, 段);
    m.应用提示 = 2.0f;
}

// 对话框线程参数 (模块指针 + 模式)
struct 配置对话框参数 { 配置模块* m; int 模式; };  // 模式: 1=导出 2=导入

static DWORD WINAPI 配置对话框线程(LPVOID p) {
    配置对话框参数* arg = (配置对话框参数*)p;
    配置模块& m = *arg->m;
    int 模式 = arg->模式;
    delete arg;

    std::string dir = GetConfigDir();
    std::string dirNoSlash = dir;
    if (!dirNoSlash.empty() && dirNoSlash.back() == '\\') dirNoSlash.pop_back();

    // 完整路径预填 lpstrFile, 强制定位到 BOX (比 lpstrInitialDir 可靠)
    char file[MAX_PATH] = {};
    std::string full = dir + (模式 == 1 ? m.文件名 : "*.ini");
    strncpy_s(file, sizeof(file), full.c_str(), _TRUNCATE);

    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hWnd;
    ofn.lpstrFilter = "INI Files\0*.ini\0All Files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = sizeof(file);
    ofn.lpstrInitialDir = dirNoSlash.c_str();
    ofn.lpstrDefExt = "ini";

    BOOL ok;
    if (模式 == 1) { ofn.Flags = OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR; ok = GetSaveFileNameA(&ofn); }
    else           { ofn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;   ok = GetOpenFileNameA(&ofn); }

    if (ok) {
        strncpy_s(m.待处理路径, sizeof(m.待处理路径), file, _TRUNCATE);
        InterlockedExchange(&m.待处理, 模式);
    }
    InterlockedExchange(&m.对话框忙, 0);
    return 0;
}

static void 配置_启动对话框(配置模块& m, int 模式) {
    if (InterlockedCompareExchange(&m.对话框忙, 1, 0) != 0) return;
    配置对话框参数* arg = new 配置对话框参数{ &m, 模式 };
    HANDLE h = CreateThread(nullptr, 0, 配置对话框线程, arg, 0, nullptr);
    if (h) CloseHandle(h);
    else { delete arg; InterlockedExchange(&m.对话框忙, 0); }
}

// ---- 全局导出/一键导入: 状态变量 + 前向声明 (函数定义在文件末尾) ----
static volatile LONG g_全局对话框忙 = 0;   // 0=空闲 1=开着
static volatile LONG g_全局待处理   = 0;   // 0=无 1=导出 2=导入
static char  g_全局待处理路径[MAX_PATH] = {};
static float g_全局导出提示 = 0.0f;
static float g_全局导入提示 = 0.0f;
static void 全局_导出(const char* fullpath);
static void 全局_导入(const char* fullpath);
static void 全局_启动对话框(int 模式);


// 通用配置工具栏: 在功能菜单结尾调用即可
static void 配置_渲染工具栏(配置模块& m) {
    // 上一帧对话框选好的路径, 在渲染线程执行 (导入导出很快, 不阻塞)
    LONG 待 = InterlockedExchange(&m.待处理, 0);
    if (待 == 1) 配置_导出(m, m.待处理路径);
    else if (待 == 2) 配置_导入(m, m.待处理路径);

    ImGui::PushID(m.标题);
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    if (ImGui::Button(T("保存配置", "Save Config")))   配置_保存(m);
    ImGui::SameLine();
    if (ImGui::Button(T("应用配置", "Apply Config")))  配置_应用(m);
    ImGui::SameLine();
    ImGui::Checkbox(T("自动应用", "Auto Apply"), &m.自动应用);
    ImGui::SameLine();
    if (ImGui::Button(T("导出配置", "Export Config")))  配置_启动对话框(m, 1);
    ImGui::SameLine();
    if (ImGui::Button(T("导入配置", "Import Config")))  配置_启动对话框(m, 2);
    ImGui::SameLine();
    if (ImGui::Button(T("全局导出", "Export All")))  全局_启动对话框(1);
    ImGui::SameLine();
    if (ImGui::Button(T("一键导入", "Import All")))  全局_启动对话框(2);
    // 全局待处理在渲染线程执行 (放这里, 任意一个工具栏被渲染时都会处理)
    {
        LONG g待 = InterlockedExchange(&g_全局待处理, 0);
        if (g待 == 1) { 全局_导出(g_全局待处理路径); g_全局导出提示 = 2.0f; }
        else if (g待 == 2) { 全局_导入(g_全局待处理路径); g_全局导入提示 = 2.0f; }
    }
    if (g_全局对话框忙) { ImGui::SameLine(); ImGui::TextColored(ImVec4(1,0.85f,0.2f,1), T("(全局对话框)", "(global dialog)")); }
    if (g_全局导出提示 > 0.0f) { g_全局导出提示 -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f,1.0f,0.2f,1.0f), T("已全部导出", "All Exported")); }
    if (g_全局导入提示 > 0.0f) { g_全局导入提示 -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f,0.8f,1.0f,1.0f), T("已全部导入", "All Imported")); }
    if (m.对话框忙) { ImGui::SameLine(); ImGui::TextColored(ImVec4(1,0.85f,0.2f,1), T("(对话框已打开)", "(dialog open)")); }
    if (m.保存提示 > 0.0f) { m.保存提示 -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f,1.0f,0.2f,1.0f), T("已保存", "Saved")); }
    if (m.应用提示 > 0.0f) { m.应用提示 -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f,0.8f,1.0f,1.0f), T("已应用", "Applied")); }
    if (m.错误提示 > 0.0f) { m.错误提示 -= ImGui::GetIO().DeltaTime; ImGui::SameLine(); ImGui::TextColored(ImVec4(1.0f,0.3f,0.3f,1.0f), T("配置类型不符!", "Wrong config type!")); }

    // 自动应用: 仅在勾选那一刻应用一次 (之后不覆盖, 用户可自由修改)
    if (m.自动应用 && !m.自动上次) m.自动待应用 = true;
    if (!m.自动应用) m.自动待应用 = false;
    m.自动上次 = m.自动应用;
    if (m.自动待应用 && (!m.就绪 || m.就绪())) {
        配置_应用(m);
        m.自动待应用 = false;
    }
    ImGui::PopID();
}

// ===== 传感器编辑: 用通用配置模块 =====
// 收集: 遍历传感器表, 读每个传感器的字段 → kv
static void 传感器_收集(std::vector<std::pair<std::string, std::string>>& fields)
{
    auto addF = [&](const std::string& k, float v)   { char b[32]; snprintf(b,sizeof(b),"%.6f",v); fields.push_back({k,b}); };
    auto addI = [&](const std::string& k, int32_t v) { char b[32]; snprintf(b,sizeof(b),"%d",v); fields.push_back({k,b}); };
    auto addU = [&](const std::string& k, uint32_t v){ char b[32]; snprintf(b,sizeof(b),"%u",v); fields.push_back({k,b}); };
    for (size_t i = 0; i < g_传感器表.size(); ++i) {
        BatchPattern& s = g_传感器表[i];
        if (s.results.empty()) continue;
        uintptr_t bv = (uintptr_t)s.results[0]; if (!bv) continue;
        std::string pfx = s.name + "_";
        addF(pfx+"Distance",         *(float*)(bv+0x00));
        addF(pfx+"PeripheralDist",   *(float*)(bv+0x04));
        addF(pfx+"BackDist",         *(float*)(bv+0x08));
        addF(pfx+"AngleHorizontal",  *(float*)(bv+0x0C));
        addF(pfx+"AngleVertical",    *(float*)(bv+0x10));
        addU(pfx+"SightNode",        *(uint32_t*)(bv+0x14));
        addI(pfx+"UseSightNodeForDir",*(uint8_t*)(bv+0x18)?1:0);
        addU(pfx+"VisionRaycastTemplate",*(uint32_t*)(bv+0x1C));
        addU(pfx+"EyeType",          *(uint32_t*)(bv+0x20));
        addF(pfx+"IgnoreInsideFoliageDist",*(float*)(bv+0x24));
        addF(pfx+"InsideFoliageDist",*(float*)(bv+0x28));
    }
}
// 应用: kv → 写每个传感器的内存
static void 传感器_应用(const std::map<std::string, std::string>& ini)
{
    for (size_t i = 0; i < g_传感器表.size(); ++i) {
        BatchPattern& s = g_传感器表[i];
        if (s.results.empty()) continue;
        uintptr_t bv = (uintptr_t)s.results[0]; if (!bv) continue;
        std::string pfx = s.name + "_";
        auto setF = [&](const std::string& k, uintptr_t o) { auto it=ini.find(k); if (it!=ini.end()) { float v=strtof(it->second.c_str(),nullptr); WriteGameMemory((void*)(bv+o),&v,sizeof(v)); } };
        auto setU = [&](const std::string& k, uintptr_t o) { auto it=ini.find(k); if (it!=ini.end()) { uint32_t v=(uint32_t)strtoul(it->second.c_str(),nullptr,10); WriteGameMemory((void*)(bv+o),&v,sizeof(v)); } };
        auto setB = [&](const std::string& k, uintptr_t o) { auto it=ini.find(k); if (it!=ini.end()) { uint8_t v=(uint8_t)strtoul(it->second.c_str(),nullptr,10); WriteGameMemory((void*)(bv+o),&v,sizeof(v)); } };
        setF(pfx+"Distance", 0x00); setF(pfx+"PeripheralDist", 0x04);
        setF(pfx+"BackDist", 0x08); setF(pfx+"AngleHorizontal", 0x0C);
        setF(pfx+"AngleVertical", 0x10); setU(pfx+"SightNode", 0x14);
        setB(pfx+"UseSightNodeForDir", 0x18); setU(pfx+"VisionRaycastTemplate", 0x1C);
        setU(pfx+"EyeType", 0x20); setF(pfx+"IgnoreInsideFoliageDist", 0x24);
        setF(pfx+"InsideFoliageDist", 0x28);
    }
}
// 传感器配置模块实例 (就绪条件: 扫描完成)
static 配置模块 g_传感器配置 = {
    "SavedSensorConfig.ini", "SensorCfg",
    传感器_收集, 传感器_应用,
    []() -> bool { return g_传感器扫描状态 == 2; }
};
static void Render传感器配置工具栏() { 配置_渲染工具栏(g_传感器配置); }


// ============================================================
// 武器编辑配置 (按哈希逐个编辑, 配置文件存当前选中武器的 哈希+弹丸+弹匣)
// 状态为普通全局变量(非static), 菜单函数.h 用 extern 引用, UI 读写这些。
// ============================================================
uint64_t g_we_当前hash = 0;
武器编辑::弹丸数据 g_we_proj = {};
武器编辑::弹匣数据 g_we_mag = {};
bool g_we_有弹丸 = false, g_we_有弹匣 = false;

// ---- 子表分组 (后坐力/散布/人体工学/武器装填/其他) ----
// 直接复用 菜单函数.h 里 UI 用的同一套字段表: 以后往字段表加字段, 保存配置自动跟上,
// 不会再出现 UI 有、配置没存 的脱节。key 用 "前缀.英文名(去空格)", 前缀区分同表不同分区。
struct 武器子表分组 {
    const char*           前缀;
    const WeaponSubTable* 表;
    const WeapFieldDesc*  字段;
    int                   个数;
};
static const 武器子表分组 g_we_子表分组[] = {
    { "Recoil",     &g_tblRecoil,  g_Fields后坐力,   (int)_countof(g_Fields后坐力)   },
    { "Spread",     &g_tblRecoil,  g_Fields散布,     (int)_countof(g_Fields散布)     },
    { "Ergonomics", &g_tblRecoil,  g_Fields人体工学, (int)_countof(g_Fields人体工学) },
    { "Reload",     &g_tblReload,  g_ReloadFields,   g_ReloadFieldCount              },
    { "Misc",       &g_tblRecoil,  g_Fields其他,     (int)_countof(g_Fields其他)     },
};

// 拼 key: 前缀 + '.' + 英文名去掉空格/连字符
static std::string 武器_子表键(const char* 前缀, const char* en)
{
    std::string k = 前缀;
    k += '.';
    for (const char* p = en; *p; p++)
        if (*p != ' ' && *p != '-') k += *p;
    return k;
}

// 收集: 把当前选中武器的 哈希+弹丸+弹匣 写进 kv
static void 武器_收集(std::vector<std::pair<std::string, std::string>>& fields)
{
    if (g_we_当前hash == 0) return;   // 没选武器, 不存
    char b[32];
    snprintf(b, sizeof(b), "%llu", (unsigned long long)g_we_当前hash); fields.push_back({ "WeaponHash", b });
    // 优先从特征码表现读 —— 界面走的就是这条路, 存的必须和看到的一致
    InitWeaponSubTables();
    uintptr_t pe = LookupWeaponSubEntry(g_tblProj, g_we_当前hash);
    uintptr_t me = LookupWeaponSubEntry(g_tblMag,  g_we_当前hash);

    if (pe) {
        int32_t bid = 0; SafeReadInt(pe + 0x00, bid);
        float   fr  = 0.0f; SafeReadFloat(pe + 0x08, fr);
        uint64_t ep = 0; 安全读内存(&ep, pe + 0x28, sizeof(ep));
        snprintf(b, sizeof(b), "%d",   bid); fields.push_back({ "bulletId", b });
        snprintf(b, sizeof(b), "%.6f", fr);  fields.push_back({ "fireRate", b });
        snprintf(b, sizeof(b), "%llu", (unsigned long long)ep); fields.push_back({ "projHashId", b });
    }
    else if (g_we_有弹丸) {
        snprintf(b, sizeof(b), "%d",   g_we_proj.bulletId);    fields.push_back({ "bulletId", b });
        snprintf(b, sizeof(b), "%.6f", g_we_proj.fireRate);    fields.push_back({ "fireRate", b });
        snprintf(b, sizeof(b), "%d",   g_we_proj.entityType);  fields.push_back({ "entityType", b });
        snprintf(b, sizeof(b), "%lld", (long long)g_we_proj.hashId); fields.push_back({ "projHashId", b });
    }

    static const char* magKeys[5] =
        { "capacity", "initialClips", "refillClips", "maxClips", "reloadThreshold" };
    if (me) {
        for (int i = 0; i < 5; i++) {
            int32_t v = 0; SafeReadInt(me + (uintptr_t)i * 4, v);
            snprintf(b, sizeof(b), "%d", v); fields.push_back({ magKeys[i], b });
        }
    }
    else if (g_we_有弹匣) {
        snprintf(b, sizeof(b), "%d", g_we_mag.capacity);        fields.push_back({ "capacity", b });
        snprintf(b, sizeof(b), "%d", g_we_mag.initialClips);    fields.push_back({ "initialClips", b });
        snprintf(b, sizeof(b), "%d", g_we_mag.refillClips);     fields.push_back({ "refillClips", b });
        snprintf(b, sizeof(b), "%d", g_we_mag.maxClips);        fields.push_back({ "maxClips", b });
        snprintf(b, sizeof(b), "%d", g_we_mag.reloadThreshold); fields.push_back({ "reloadThreshold", b });
    }

    // ---- 子表: 后坐力/散布/人体工学/武器装填/其他 ----
    // 表未命中或该武器无条目时整组跳过(不写空值), 免得应用时把 0 写回去
    for (const auto& g : g_we_子表分组) {
        if (!g.表->ok) continue;
        uintptr_t e2 = LookupWeaponSubEntry(*g.表, g_we_当前hash);
        if (!e2) continue;
        for (int i = 0; i < g.个数; i++) {
            const WeapFieldDesc& fd = g.字段[i];
            uintptr_t a = e2 + fd.off;
            if (fd.type == FT_FLOAT) {
                float v = 0.0f; SafeReadFloat(a, v);
                snprintf(b, sizeof(b), "%.6f", v);
            }
            else if (fd.type == FT_BOOL) {
                uint8_t u = 0; SafeReadByte(a, u);
                snprintf(b, sizeof(b), "%d", u ? 1 : 0);
            }
            else {   // FT_INT32 / FT_FIREMODE 都按 int32 存
                int32_t v = 0; SafeReadInt(a, v);
                snprintf(b, sizeof(b), "%d", v);
            }
            fields.push_back({ 武器_子表键(g.前缀, fd.en), b });
        }
    }
}

// 应用: 从 kv 读出哈希, 按哈希写回弹丸/弹匣 (那个武器的数据表需已加载)
static void 武器_应用(const std::map<std::string, std::string>& ini)
{
    auto it = ini.find("WeaponHash");
    if (it == ini.end()) return;
    uint64_t hash = strtoull(it->second.c_str(), nullptr, 10);
    if (!hash) return;
    auto getI = [&](const char* k, int32_t def) -> int32_t { auto i=ini.find(k); return i!=ini.end()?(int32_t)strtol(i->second.c_str(),nullptr,10):def; };
    auto getF = [&](const char* k, float def) -> float   { auto i=ini.find(k); return i!=ini.end()?strtof(i->second.c_str(),nullptr):def; };
    auto getLL= [&](const char* k, int64_t def)-> int64_t { auto i=ini.find(k); return i!=ini.end()?(int64_t)strtoll(i->second.c_str(),nullptr,10):def; };

    // 特征码表路径: 逐字段写, 没存的键就不动
    InitWeaponSubTables();
    uintptr_t pe = LookupWeaponSubEntry(g_tblProj, hash);
    uintptr_t me = LookupWeaponSubEntry(g_tblMag,  hash);

    // ---- 子表先写: 下面 pe/me 分支会提前 return, 放这里两条路径都能生效 ----
    for (const auto& g : g_we_子表分组) {
        if (!g.表->ok) continue;
        uintptr_t e2 = LookupWeaponSubEntry(*g.表, hash);
        if (!e2) continue;
        for (int i = 0; i < g.个数; i++) {
            const WeapFieldDesc& fd = g.字段[i];
            auto si = ini.find(武器_子表键(g.前缀, fd.en));
            if (si == ini.end()) continue;          // 配置里没这键 → 不动
            uintptr_t a = e2 + fd.off;
            if (fd.type == FT_FLOAT) {
                float v = strtof(si->second.c_str(), nullptr);
                WriteGameMemory((void*)a, &v, sizeof(v));
            }
            else if (fd.type == FT_BOOL) {
                uint8_t u = (uint8_t)(strtol(si->second.c_str(), nullptr, 10) ? 1 : 0);
                WriteGameMemory((void*)a, &u, sizeof(u));
            }
            else {
                int32_t v = (int32_t)strtol(si->second.c_str(), nullptr, 10);
                WriteGameMemory((void*)a, &v, sizeof(v));
            }
        }
    }

    if (pe || me) {
        if (pe) {
            auto i1 = ini.find("bulletId");
            if (i1 != ini.end()) { int32_t v = (int32_t)strtol(i1->second.c_str(), nullptr, 10);
                                   WriteGameMemory((void*)(pe + 0x00), &v, sizeof(v)); }
            auto i2 = ini.find("fireRate");
            if (i2 != ini.end()) { float v = strtof(i2->second.c_str(), nullptr);
                                   WriteGameMemory((void*)(pe + 0x08), &v, sizeof(v)); }
            auto i3 = ini.find("projHashId");
            if (i3 != ini.end()) { uint64_t v = strtoull(i3->second.c_str(), nullptr, 10);
                                   WriteGameMemory((void*)(pe + 0x28), &v, sizeof(v)); }
        }
        if (me) {
            static const char* mk[5] =
                { "capacity", "initialClips", "refillClips", "maxClips", "reloadThreshold" };
            for (int i = 0; i < 5; i++) {
                auto mi = ini.find(mk[i]);
                if (mi == ini.end()) continue;
                int32_t v = (int32_t)strtol(mi->second.c_str(), nullptr, 10);
                WriteGameMemory((void*)(me + (uintptr_t)i * 4), &v, sizeof(v));
            }
        }
        return;
    }

    // 回退: 旧 DataManager 路径
    武器编辑::弹丸数据 proj{};
    if (武器编辑::读弹丸(hash, proj)) {
        proj.bulletId   = getI("bulletId", proj.bulletId);
        proj.fireRate   = getF("fireRate", proj.fireRate);
        proj.entityType = getI("entityType", proj.entityType);
        proj.hashId     = getLL("projHashId", proj.hashId);
        武器编辑::写弹丸(hash, proj);
    }
    武器编辑::弹匣数据 mag{};
    if (武器编辑::读弹匣(hash, mag)) {
        mag.capacity        = getI("capacity", mag.capacity);
        mag.initialClips    = getI("initialClips", mag.initialClips);
        mag.refillClips     = getI("refillClips", mag.refillClips);
        mag.maxClips        = getI("maxClips", mag.maxClips);
        mag.reloadThreshold = getI("reloadThreshold", mag.reloadThreshold);
        武器编辑::写弹匣(hash, mag);
    }
    // 应用后刷新界面显示 (若当前选中的就是这把)
    if (g_we_当前hash == hash) {
        g_we_有弹丸 = 武器编辑::读弹丸(hash, g_we_proj);
        g_we_有弹匣 = 武器编辑::读弹匣(hash, g_we_mag);
    }
}

static 配置模块 g_武器配置 = {
    "SavedWeaponConfig.ini", "WeaponCfg",
    武器_收集, 武器_应用,
    nullptr,
    []() -> std::string { return g_we_当前hash ? std::to_string((unsigned long long)g_we_当前hash) : std::string(); },
    [](const std::string& k) -> bool {
        uint64_t h = strtoull(k.c_str(), nullptr, 10);
        if (!h) return false;
        g_we_当前hash = h;
        g_we_有弹丸 = 武器编辑::读弹丸(h, g_we_proj);
        g_we_有弹匣 = 武器编辑::读弹匣(h, g_we_mag);
        return true;
    }
};
static void Render武器配置工具栏() { 配置_渲染工具栏(g_武器配置); }


// ============================================================
// 策略编辑配置 (按策略ID编辑, 配置存 策略ID + 各字段; 字段表驱动)
// ============================================================
// 算当前策略条目地址 (mod.base + 偏移 + id*8 解引用); 失败返回 0
static uintptr_t 策略_取条目地址(int stratId) {
    ModuleInfo mod = GetGameModule();
    if (!mod.base || stratId < 0) return 0;
    static uintptr_t s_off = 0;
    if (s_off == 0) s_off = 偏移_策略修改地址;   // 宏内含扫描, 只取一次缓存
    return 安全读指针(mod.base + s_off + (uintptr_t)stratId * 8);
}

// 字段表: {key, 偏移, 类型}  类型 0=u32 1=float 2=u64
struct 策略字段 { const char* key; uintptr_t off; int type; };
static const 策略字段 g_策略字段表[] = {
    {"Category",0x3C,0},{"Uses",0x50,0},{"SpawnTime",0x54,1},{"SpawnRadius",0x58,1},
    {"BeaconLinger",0x60,1},{"ExtraTravel",0x64,1},{"Cooldown",0x68,1},{"CooldownFail",0x6C,1},
    {"OriginType",0x70,0},{"CallInType",0x74,0},{"ObjReq",0x7C,0},{"CooldownType",0x94,0},
    {"PaySpawnPos",0xA0,0},{"Package",0xA8,2},{"Icon",0xB0,2},{"HUDType",0xB8,0},
    {"Cost",0xBC,0},{"Enabled",0xC0,0},{"DependsOn",0xC4,0},{"AddStrat",0xC8,0},
    {"MaxLoadout",0xCC,0},{"BeaconColor",0xD4,0},{"ShipLaser",0xD8,0},
    {"UseAltCd",0x130,0},{"ExtraHellpods",0x134,0},
    {"Flags78",0x78,0},{"Flags80",0x80,0},{"Flags90",0x90,0},   // 标志位整字保存
};

static void 策略_收集(std::vector<std::pair<std::string, std::string>>& fields) {
    uintptr_t e = 策略_取条目地址(g_stratEditId);
    if (!e) return;
    char b[32];
    for (auto& f : g_策略字段表) {
        if (f.type == 1) { float v = 0; if (!安全读内存(&v, e + f.off, 4)) return; snprintf(b, sizeof(b), "%.6f", v); }
        else if (f.type == 2) { uint64_t v = 0; if (!安全读内存(&v, e + f.off, 8)) return; snprintf(b, sizeof(b), "%llu", (unsigned long long)v); }
        else { uint32_t v = 0; if (!安全读内存(&v, e + f.off, 4)) return; snprintf(b, sizeof(b), "%u", v); }
        fields.push_back({ f.key, b });
    }
    uintptr_t pay = 安全读指针(e + 0x98);
    if (pay) {
        uint64_t v0 = 0, v8 = 0;
        if (安全读内存(&v0, pay + 0, 8)) { snprintf(b, sizeof(b), "%llu", (unsigned long long)v0); fields.push_back({ "Payload1", b }); }
        if (安全读内存(&v8, pay + 8, 8)) { snprintf(b, sizeof(b), "%llu", (unsigned long long)v8); fields.push_back({ "Payload2", b }); }
    }
    uintptr_t btn = 安全读指针(e + 0x40);
    if (btn) for (int i = 0; i < 9; i++) {
        uint32_t v = 0; if (!安全读内存(&v, btn + i * 4, 4)) break;
        char k[16]; snprintf(k, sizeof(k), "Btn%d", i);
        snprintf(b, sizeof(b), "%u", v); fields.push_back({ k, b });
    }
}

static void 策略_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 策略_取条目地址(g_stratEditId);
    if (!e) return;
    for (auto& f : g_策略字段表) {
        auto i = ini.find(f.key);
        if (i == ini.end()) continue;
        if (f.type == 1) { float v = strtof(i->second.c_str(), nullptr); WriteGameMemory((void*)(e + f.off), &v, 4); }
        else if (f.type == 2) { uint64_t v = strtoull(i->second.c_str(), nullptr, 10); WriteGameMemory((void*)(e + f.off), &v, 8); }
        else { uint32_t v = (uint32_t)strtoul(i->second.c_str(), nullptr, 10); WriteGameMemory((void*)(e + f.off), &v, 4); }
    }
    uintptr_t pay = 安全读指针(e + 0x98);
    if (pay) {
        auto i1 = ini.find("Payload1"); if (i1 != ini.end()) { uint64_t v = strtoull(i1->second.c_str(),nullptr,10); WriteGameMemory((void*)(pay + 0), &v, 8); }
        auto i2 = ini.find("Payload2"); if (i2 != ini.end()) { uint64_t v = strtoull(i2->second.c_str(),nullptr,10); WriteGameMemory((void*)(pay + 8), &v, 8); }
    }
    uintptr_t btn = 安全读指针(e + 0x40);
    if (btn) for (int j = 0; j < 9; j++) {
        char k[16]; snprintf(k, sizeof(k), "Btn%d", j);
        auto i = ini.find(k);
        if (i != ini.end()) { uint32_t v = (uint32_t)strtoul(i->second.c_str(),nullptr,10); WriteGameMemory((void*)(btn + j * 4), &v, 4); }
    }
}

static 配置模块 g_策略配置 = {
    "SavedStrategyConfig.ini", "StrategyCfg",
    策略_收集, 策略_应用, nullptr,
    []()->std::string{ return std::to_string(g_stratEditId); },
    [](const std::string& k)->bool{ g_stratEditId=atoi(k.c_str()); return g_stratEditId>=0; }
};
static void Render策略配置工具栏() { 配置_渲染工具栏(g_策略配置); }


// ============================================================
// 子弹编辑系列 (伤害/状态/弹道/爆炸/弧光/激光) 配置
// 共同模式: entryAddr = *(mod.base + 偏移宏 + id*8), 字段都在 entryAddr+偏移, 无二级指针。
// 每个编辑器独立一套(独立文件名+类型标签+模块实例), 互不干扰。
// 字段类型: 0=u32/位域整字 1=float 2=u64
// ============================================================
struct 子弹字段 { const char* key; uintptr_t off; int type; };

// 通用: 算指针表条目地址 (偏移宏值缓存在调用处传入)
static uintptr_t 子弹_取条目地址(uintptr_t 偏移值, int id) {
    ModuleInfo mod = GetGameModule();
    if (!mod.base || id < 0 || 偏移值 == 0) return 0;
    return 安全读指针(mod.base + 偏移值 + (uintptr_t)id * 8);
}
// 通用: 按字段表收集
static void 子弹_收集字段(std::vector<std::pair<std::string, std::string>>& fields,
                          uintptr_t e, const 子弹字段* tbl, int n) {
    char b[32];
    for (int i = 0; i < n; i++) {
        const 子弹字段& f = tbl[i];
        if (f.type == 1) { float v = 0; if (!安全读内存(&v, e + f.off, 4)) continue; snprintf(b, sizeof(b), "%.6f", v); }
        else if (f.type == 2) { uint64_t v = 0; if (!安全读内存(&v, e + f.off, 8)) continue; snprintf(b, sizeof(b), "%llu", (unsigned long long)v); }
        else { uint32_t v = 0; if (!安全读内存(&v, e + f.off, 4)) continue; snprintf(b, sizeof(b), "%u", v); }
        fields.push_back({ f.key, b });
    }
}
// 通用: 按字段表应用
static void 子弹_应用字段(const std::map<std::string, std::string>& ini,
                          uintptr_t e, const 子弹字段* tbl, int n) {
    for (int i = 0; i < n; i++) {
        const 子弹字段& f = tbl[i];
        auto it = ini.find(f.key);
        if (it == ini.end()) continue;
        if (f.type == 1) { float v = strtof(it->second.c_str(), nullptr); WriteGameMemory((void*)(e + f.off), &v, 4); }
        else if (f.type == 2) { uint64_t v = strtoull(it->second.c_str(), nullptr, 10); WriteGameMemory((void*)(e + f.off), &v, 8); }
        else { uint32_t v = (uint32_t)strtoul(it->second.c_str(), nullptr, 10); WriteGameMemory((void*)(e + f.off), &v, 4); }
    }
}

// ---- 伤害编辑 ----
static const 子弹字段 g_伤害字段[] = {
    {"Damage",0x04,0},{"ArmorDamage",0x08,0},{"Pen25",0x0C,0},{"Pen60",0x10,0},
    {"Pen80",0x14,0},{"Pen90",0x18,0},{"Demolition",0x1C,0},{"ForceStrength",0x20,0},
    {"ForceImpulse",0x24,0},{"ElementType",0x28,0},
    {"StatusType1",0x2C,0},{"StatusFactor1",0x30,1},{"StatusType2",0x34,0},{"StatusFactor2",0x38,1},
    {"StatusType3",0x3C,0},{"StatusFactor3",0x40,1},{"StatusType4",0x44,0},{"StatusFactor4",0x48,1},
};
// 多项目: 段键=伤害ID; 收集/应用都针对当前 g_damageEditId (由 切换键 设好)
static void 伤害_收集(std::vector<std::pair<std::string, std::string>>& f) {
    uintptr_t e = 子弹_取条目地址(偏移_伤害修改地址, g_damageEditId); if (!e) return;
    子弹_收集字段(f, e, g_伤害字段, _countof(g_伤害字段));
}
static void 伤害_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 子弹_取条目地址(偏移_伤害修改地址, g_damageEditId); if (!e) return;
    子弹_应用字段(ini, e, g_伤害字段, _countof(g_伤害字段));
}
static 配置模块 g_伤害配置 = {
    "SavedDamageConfig.ini", "DamageCfg", 伤害_收集, 伤害_应用, nullptr,
    []() -> std::string { return std::to_string(g_damageEditId); },            // 取当前键
    [](const std::string& k) -> bool { g_damageEditId = atoi(k.c_str()); return g_damageEditId >= 0; }  // 切换键
};
static void Render伤害配置工具栏() { 配置_渲染工具栏(g_伤害配置); }

// ---- 状态伤害编辑 ----
// 不保存 +0: 那里是状态 ID 本身, 加载器靠它回填 table[id]=entry, 写坏会让整张表错位。
static const 子弹字段 g_状态字段[] = {
    {"Strength",0x24,1},{"Duration",0x28,1},{"UseDamageId",0x2C,0},
    {"Flags30",0x30,0},{"EffectIdA",0x50,0},{"EffectIdB",0x54,0},
    {"Rate60",0x60,1},{"Flags64",0x64,0},
};
static uintptr_t 状态_取条目地址(int id)
{
    ModuleInfo mod = GetGameModule();
    uintptr_t off = 偏移_状态修改地址;
    if (!mod.base || id < 状态ID最小 || id >= 状态ID上限 || !off) return 0;
    uintptr_t e = (g_状态表步长 == 8)
        ? 安全读指针(mod.base + off + (uintptr_t)id * 8)
        : mod.base + off + (uintptr_t)id * g_状态表步长;
    return 合理数据指针(e) ? e : 0;
}
static void 状态_收集(std::vector<std::pair<std::string, std::string>>& f) {
    uintptr_t e = 状态_取条目地址(g_statusEditId); if (!e) return;
    子弹_收集字段(f, e, g_状态字段, _countof(g_状态字段));
}
static void 状态_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 状态_取条目地址(g_statusEditId); if (!e) return;
    子弹_应用字段(ini, e, g_状态字段, _countof(g_状态字段));
}
static 配置模块 g_状态配置 = { "SavedStatusConfig.ini", "StatusCfg", 状态_收集, 状态_应用, nullptr,
    []()->std::string{ return std::to_string(g_statusEditId); },
    [](const std::string& k)->bool{ g_statusEditId=atoi(k.c_str());
        return g_statusEditId>=状态ID最小 && g_statusEditId<状态ID上限; } };
static void Render状态配置工具栏() { 配置_渲染工具栏(g_状态配置); }

// ---- 弹道编辑 ----
static const 子弹字段 g_弹道字段[] = {
    {"Caliber",0x18,1},{"ProjCount",0x1C,0},{"Speed",0x20,1},{"Mass",0x24,1},
    {"Drag",0x28,1},{"GravityMul",0x2C,1},{"SimSteps",0x30,0},{"Lifetime",0x34,1},
    {"LifetimeRand",0x38,1},{"UseDamageId",0x3C,0},{"PenSlowdown",0x40,1},
    {"ProjHash",0x80,2},{"DetonateAngle",0x88,1},{"Flags8C",0x8C,0},{"ImpactExplosionId",0x90,0},
    {"ExplodeProximity",0x94,1},{"ExplodeDelay",0x98,1},{"ExpireExplosionId",0x9C,0},
    {"ArmDistance",0xA0,1},{"SurfaceImpactType",0xA8,0},{"RicochetImpactType",0xAC,0},
    {"MaxRicochet",0xB0,0},{"RicochetAngle",0xB4,1},{"RicochetSpeed",0xB8,1},
    {"RicochetAngleLoss",0xBC,1},{"RicochetVSpread",0xC0,1},{"RicochetHSpread",0xC4,1},
    {"EffectDamageType",0xE8,0},{"FlameTemplate",0xEC,0},
    {"AxisX",0x100,1},{"AxisY",0x104,1},{"AxisZ",0x108,1},{"FlagsF0",0xF0,0},{"FlagsFC",0xFC,0},
};
static void 弹道_收集(std::vector<std::pair<std::string, std::string>>& f) {
    uintptr_t e = 子弹_取条目地址(偏移_弹道修改地址, g_projectileEditId); if (!e) return;
    子弹_收集字段(f, e, g_弹道字段, _countof(g_弹道字段));
}
static void 弹道_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 子弹_取条目地址(偏移_弹道修改地址, g_projectileEditId); if (!e) return;
    子弹_应用字段(ini, e, g_弹道字段, _countof(g_弹道字段));
}
static 配置模块 g_弹道配置 = { "SavedProjectileConfig.ini", "ProjectileCfg", 弹道_收集, 弹道_应用, nullptr,
    []()->std::string{ return std::to_string(g_projectileEditId); },
    [](const std::string& k)->bool{ g_projectileEditId=atoi(k.c_str()); return g_projectileEditId>=0; } };
static void Render弹道配置工具栏() { 配置_渲染工具栏(g_弹道配置); }

// ---- 爆炸编辑 (位域 0x74 整字保存) ----
static const 子弹字段 g_爆炸字段[] = {
    {"UseDamageId",0x04,0},{"InnerRadius",0x10,1},{"OuterRadius",0x14,1},{"StaggerRadius",0x18,1},
    {"ConeAngle",0x1C,1},{"CameraShakeRadius",0x20,1},{"CraterType",0x44,0},{"SurfaceImpactType",0x48,0},
    {"HitEffectDmgType",0x4C,0},{"ShrapnelAmount",0x50,0},{"ShrapnelProjId",0x54,0},{"Flags74",0x74,0},
};
static void 爆炸_收集(std::vector<std::pair<std::string, std::string>>& f) {
    uintptr_t e = 子弹_取条目地址(偏移_爆炸修改地址, g_explosionEditId); if (!e) return;
    子弹_收集字段(f, e, g_爆炸字段, _countof(g_爆炸字段));
}
static void 爆炸_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 子弹_取条目地址(偏移_爆炸修改地址, g_explosionEditId); if (!e) return;
    子弹_应用字段(ini, e, g_爆炸字段, _countof(g_爆炸字段));
}
static 配置模块 g_爆炸配置 = { "SavedExplosionConfig.ini", "ExplosionCfg", 爆炸_收集, 爆炸_应用, nullptr,
    []()->std::string{ return std::to_string(g_explosionEditId); },
    [](const std::string& k)->bool{ g_explosionEditId=atoi(k.c_str()); return g_explosionEditId>=0; } };
static void Render爆炸配置工具栏() { 配置_渲染工具栏(g_爆炸配置); }

// ---- 弧光编辑 ----
static const 子弹字段 g_弧光字段[] = {
    {"Speed",0x04,1},{"MaxDistance",0x08,1},{"AngleSpreadDist",0x0C,1},{"FirstShotSprDist",0x10,1},
    {"MaxAngleSpread",0x14,1},{"FirstShotMaxSpr",0x18,1},{"MaxChainLength",0x1C,0},{"MaxChainSplit",0x20,0},
    {"UseDamageId",0x24,0},{"HitEffectDmgType",0x48,0},{"BoltPath",0x50,2},{"DemolitionStrength",0x58,0},
};
static void 弧光_收集(std::vector<std::pair<std::string, std::string>>& f) {
    uintptr_t e = 子弹_取条目地址(偏移_弧光修改地址, g_arcEditId); if (!e) return;
    子弹_收集字段(f, e, g_弧光字段, _countof(g_弧光字段));
}
static void 弧光_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 子弹_取条目地址(偏移_弧光修改地址, g_arcEditId); if (!e) return;
    子弹_应用字段(ini, e, g_弧光字段, _countof(g_弧光字段));
}
static 配置模块 g_弧光配置 = { "SavedArcConfig.ini", "ArcCfg", 弧光_收集, 弧光_应用, nullptr,
    []()->std::string{ return std::to_string(g_arcEditId); },
    [](const std::string& k)->bool{ g_arcEditId=atoi(k.c_str()); return g_arcEditId>=0; } };
static void Render弧光配置工具栏() { 配置_渲染工具栏(g_弧光配置); }

// ---- 激光编辑 ----
static const 子弹字段 g_激光字段[] = {
    {"Radius",0x04,1},{"Length",0x08,1},{"DamageId",0x0C,0},
    {"ShoulderFocal",0x24,1},{"DecalSize",0x28,1},{"ImpactType",0x2C,0},
    {"BeamEffectType",0x30,2},{"BeamFadeType",0x38,2},{"BeamUnitHash",0x40,2},
};
static void 激光_收集(std::vector<std::pair<std::string, std::string>>& f) {
    uintptr_t e = 子弹_取条目地址(偏移_激光修改地址, g_laserEditId); if (!e) return;
    子弹_收集字段(f, e, g_激光字段, _countof(g_激光字段));
}
static void 激光_应用(const std::map<std::string, std::string>& ini) {
    uintptr_t e = 子弹_取条目地址(偏移_激光修改地址, g_laserEditId); if (!e) return;
    子弹_应用字段(ini, e, g_激光字段, _countof(g_激光字段));
}
static 配置模块 g_激光配置 = { "SavedLaserConfig.ini", "LaserCfg", 激光_收集, 激光_应用, nullptr,
    []()->std::string{ return std::to_string(g_laserEditId); },
    [](const std::string& k)->bool{ g_laserEditId=atoi(k.c_str()); return g_laserEditId>=0; } };
static void Render激光配置工具栏() { 配置_渲染工具栏(g_激光配置); }


// ============================================================
// 挂载改装配置 (5个槽位, 每槽 itemHash(u64)@0 + attachNode(u32)@8 + mountSide(u32)@0xC)
// entryAddr = g_mount.dataTable + id*entryStride; 存当前 currentId + 5槽位数据
// ============================================================
static void 挂载_收集(std::vector<std::pair<std::string, std::string>>& fields) {
    if (!g_mount.initialized || !g_mount.dataTable) return;
    uintptr_t e = g_mount.dataTable + (uintptr_t)g_mount.currentId * g_mount.entryStride;
    char b[40];
    snprintf(b, sizeof(b), "%u", g_mount.currentId); fields.push_back({ "MountId", b });
    for (int s = 0; s < 5; s++) {
        uintptr_t slot = e + s * sizeof(MountSlot);
        uint64_t ih = 0; uint32_t an = 0, ms = 0;
        安全读内存(&ih, slot + 0x0, 8); 安全读内存(&an, slot + 0x8, 4); 安全读内存(&ms, slot + 0xC, 4);
        char k[24];
        snprintf(k, sizeof(k), "S%d_ItemHash", s); snprintf(b, sizeof(b), "%llu", (unsigned long long)ih); fields.push_back({ k, b });
        snprintf(k, sizeof(k), "S%d_AttachNode", s); snprintf(b, sizeof(b), "%u", an); fields.push_back({ k, b });
        snprintf(k, sizeof(k), "S%d_MountSide", s); snprintf(b, sizeof(b), "%u", ms); fields.push_back({ k, b });
    }
}
static void 挂载_应用(const std::map<std::string, std::string>& ini) {
    if (!g_mount.initialized || !g_mount.dataTable) return;
    auto it = ini.find("MountId"); if (it == ini.end()) return;
    uint32_t id = (uint32_t)strtoul(it->second.c_str(), nullptr, 10);
    uintptr_t e = g_mount.dataTable + (uintptr_t)id * g_mount.entryStride;
    for (int s = 0; s < 5; s++) {
        uintptr_t slot = e + s * sizeof(MountSlot);
        char k[24];
        snprintf(k, sizeof(k), "S%d_ItemHash", s); auto a=ini.find(k); if(a!=ini.end()){ uint64_t v=strtoull(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(slot+0x0),&v,8); }
        snprintf(k, sizeof(k), "S%d_AttachNode", s); auto bb=ini.find(k); if(bb!=ini.end()){ uint32_t v=(uint32_t)strtoul(bb->second.c_str(),nullptr,10); WriteGameMemory((void*)(slot+0x8),&v,4); }
        snprintf(k, sizeof(k), "S%d_MountSide", s); auto c=ini.find(k); if(c!=ini.end()){ uint32_t v=(uint32_t)strtoul(c->second.c_str(),nullptr,10); WriteGameMemory((void*)(slot+0xC),&v,4); }
    }
}
static 配置模块 g_挂载配置 = {
    "SavedMountConfig.ini", "MountCfg",
    挂载_收集, 挂载_应用,
    []()->bool{ return g_mount.initialized && g_mount.dataTable != 0; },
    []()->std::string{ return std::to_string(g_mount.currentId); },
    [](const std::string& k)->bool{ g_mount.currentId=(uint32_t)strtoul(k.c_str(),nullptr,10); return true; }
};
static void Render挂载配置工具栏() { 配置_渲染工具栏(g_挂载配置); }


// ============================================================
// 装备编辑配置 (6装备u64 + 3治疗针u32 + CanDrop u8)
// entryAddr = g_inventory.dataTable + id*entryStride; 存当前 currentId + 各字段
// ============================================================
static void 装备_收集(std::vector<std::pair<std::string, std::string>>& fields) {
    if (!g_inventory.initialized || !g_inventory.dataTable) return;
    uintptr_t e = g_inventory.dataTable + (uintptr_t)g_inventory.currentId * g_inventory.entryStride;
    char b[40];
    snprintf(b, sizeof(b), "%u", g_inventory.currentId); fields.push_back({ "InvId", b });
    const char* eq[] = { "Primary","Secondary","Support","Throwable","Backpack","Melee" };
    for (int i = 0; i < 6; i++) { uint64_t v = 0; 安全读内存(&v, e + i * 8, 8); snprintf(b, sizeof(b), "%llu", (unsigned long long)v); fields.push_back({ eq[i], b }); }
    uint32_t s1=0,s2=0,s3=0; uint8_t cd=0;
    安全读内存(&s1, e + 48, 4); 安全读内存(&s2, e + 52, 4); 安全读内存(&s3, e + 56, 4); 安全读内存(&cd, e + 60, 1);
    snprintf(b, sizeof(b), "%u", s1); fields.push_back({ "StimStart", b });
    snprintf(b, sizeof(b), "%u", s2); fields.push_back({ "StimRefill", b });
    snprintf(b, sizeof(b), "%u", s3); fields.push_back({ "StimMax", b });
    snprintf(b, sizeof(b), "%u", (uint32_t)cd); fields.push_back({ "CanDrop", b });
}
static void 装备_应用(const std::map<std::string, std::string>& ini) {
    if (!g_inventory.initialized || !g_inventory.dataTable) return;
    auto it = ini.find("InvId"); if (it == ini.end()) return;
    uint32_t id = (uint32_t)strtoul(it->second.c_str(), nullptr, 10);
    uintptr_t e = g_inventory.dataTable + (uintptr_t)id * g_inventory.entryStride;
    const char* eq[] = { "Primary","Secondary","Support","Throwable","Backpack","Melee" };
    for (int i = 0; i < 6; i++) { auto a=ini.find(eq[i]); if(a!=ini.end()){ uint64_t v=strtoull(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+i*8),&v,8); } }
    auto w32=[&](const char*k,uintptr_t o){ auto a=ini.find(k); if(a!=ini.end()){ uint32_t v=(uint32_t)strtoul(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+o),&v,4); } };
    w32("StimStart",48); w32("StimRefill",52); w32("StimMax",56);
    auto cd=ini.find("CanDrop"); if(cd!=ini.end()){ uint8_t v=(uint8_t)strtoul(cd->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+60),&v,1); }
}
static 配置模块 g_装备配置 = {
    "SavedInventoryConfig.ini", "InventoryCfg",
    装备_收集, 装备_应用,
    []()->bool{ return g_inventory.initialized && g_inventory.dataTable != 0; },
    []()->std::string{ return std::to_string(g_inventory.currentId); },
    [](const std::string& k)->bool{ g_inventory.currentId=(uint32_t)strtoul(k.c_str(),nullptr,10); return true; }
};
static void Render装备配置工具栏() { 配置_渲染工具栏(g_装备配置); }


// ============================================================
// 阵营编辑配置 (3类型u32 + 目标节点u32 + 4忽略u64 + 5float)
// ============================================================
static void 阵营_收集(std::vector<std::pair<std::string, std::string>>& fields) {
    if (!g_faction.initialized || !g_findFactions) return;
    uintptr_t e = FindFactionDataByHash(g_faction.currentHash);
    if (!e) return;
    char b[40];
    snprintf(b, sizeof(b), "%llu", (unsigned long long)g_faction.currentHash); fields.push_back({ "FacHash", b });
    auto u32=[&](const char*k,uintptr_t o){ uint32_t v=0; 安全读内存(&v,e+o,4); snprintf(b,sizeof(b),"%u",v); fields.push_back({k,b}); };
    auto u64=[&](const char*k,uintptr_t o){ uint64_t v=0; 安全读内存(&v,e+o,8); snprintf(b,sizeof(b),"%llu",(unsigned long long)v); fields.push_back({k,b}); };
    auto flt=[&](const char*k,uintptr_t o){ float v=0; 安全读内存(&v,e+o,4); snprintf(b,sizeof(b),"%.6f",v); fields.push_back({k,b}); };
    u32("Type1",0); u32("Type2",4); u32("Type3",8); u32("TargetNode",12);
    u64("Ignore1",16); u64("Ignore2",24); u64("Ignore3",32); u64("Ignore4",40);
    // float 偏移按 main.cpp 的 F_FACTION: 0x40 起始 (旧值 0x30 差 0x10, 存的是别的字段)
    flt("SideAtkDist",0x40); flt("FBkAtkDist",0x44); flt("Priority",0x48); flt("SpawnInfRad",0x4C); flt("SpawnInf",0x50);
}
static void 阵营_应用(const std::map<std::string, std::string>& ini) {
    if (!g_faction.initialized || !g_findFactions) return;
    auto it = ini.find("FacHash"); if (it == ini.end()) return;
    uint64_t hash = strtoull(it->second.c_str(), nullptr, 10);
    uintptr_t e = FindFactionDataByHash(hash);
    if (!e) return;
    auto w32=[&](const char*k,uintptr_t o){ auto a=ini.find(k); if(a!=ini.end()){ uint32_t v=(uint32_t)strtoul(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+o),&v,4); } };
    auto w64=[&](const char*k,uintptr_t o){ auto a=ini.find(k); if(a!=ini.end()){ uint64_t v=strtoull(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+o),&v,8); } };
    auto wf =[&](const char*k,uintptr_t o){ auto a=ini.find(k); if(a!=ini.end()){ float v=strtof(a->second.c_str(),nullptr); WriteGameMemory((void*)(e+o),&v,4); } };
    w32("Type1",0); w32("Type2",4); w32("Type3",8); w32("TargetNode",12);
    w64("Ignore1",16); w64("Ignore2",24); w64("Ignore3",32); w64("Ignore4",40);
    wf("SideAtkDist",0x40); wf("FBkAtkDist",0x44); wf("Priority",0x48); wf("SpawnInfRad",0x4C); wf("SpawnInf",0x50);
}
static 配置模块 g_阵营配置 = {
    "SavedFactionConfig.ini", "FactionCfg",
    阵营_收集, 阵营_应用,
    []()->bool{ return g_faction.initialized && g_findFactions != nullptr; },
    []()->std::string{ return std::to_string(g_faction.currentHash); },
    [](const std::string& k)->bool{ g_faction.currentHash=strtoull(k.c_str(),nullptr,10); return true; }
};
static void Render阵营配置工具栏() { 配置_渲染工具栏(g_阵营配置); }


// ============================================================
// 敌人替换配置 (原ID -> 新ID 列表, hook TemplateToHashIdFunc)
// ============================================================
static void 敌人_收集(std::vector<std::pair<std::string, std::string>>& fields) {
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    char k[16], b[40];
    snprintf(b, sizeof(b), "%zu", g_敌人替换表.size());
    fields.push_back({ "Count", b });
    for (size_t i = 0; i < g_敌人替换表.size(); i++) {
        snprintf(k, sizeof(k), "Old%zu", i);
        snprintf(b, sizeof(b), "%llu", (unsigned long long)g_敌人替换表[i].原ID);
        fields.push_back({ k, b });
        snprintf(k, sizeof(k), "New%zu", i);
        snprintf(b, sizeof(b), "%llu", (unsigned long long)g_敌人替换表[i].新ID);
        fields.push_back({ k, b });
    }
}
static void 敌人_应用(const std::map<std::string, std::string>& ini) {
    清空敌人替换();
    auto c = ini.find("Count");
    int n = (c != ini.end()) ? atoi(c->second.c_str()) : 0;
    char k[16];
    for (int i = 0; i < n; i++) {
        snprintf(k, sizeof(k), "Old%d", i);
        auto o = ini.find(k);
        snprintf(k, sizeof(k), "New%d", i);
        auto nw = ini.find(k);
        if (o == ini.end() || nw == ini.end()) continue;
        uint64_t oldId = strtoull(o->second.c_str(), nullptr, 10);
        uint64_t newId = strtoull(nw->second.c_str(), nullptr, 10);
        添加敌人替换(oldId, newId);
    }
    if (n > 0)
        Menu::敌人替换 = true;
}
static 配置模块 g_敌人配置 = {
    "SavedEnemySwapConfig.ini", "EnemySwapCfg",
    敌人_收集, 敌人_应用,
    []()->bool{ return true; }
};
static void Render敌人配置工具栏() { 配置_渲染工具栏(g_敌人配置); }


// ============================================================
// 生命组件配置 (按目标哈希查询地址, 字段 0x00~0x38; 复用 子弹字段 表机制)
// 存 目标哈希 + 各字段; 应用时按哈希重新查地址写回
// ============================================================
static const 子弹字段 g_生命字段[] = {
    {"Health",0x00,0},{"HealthRate",0x04,1},{"HealthDisabled",0x08,0},{"HealthCooldown",0x0C,1},
    {"RegenSeg",0x10,0},{"RegenRate",0x14,1},{"Constitution",0x18,0},{"ConstRate",0x1C,1},
    {"ConstInteract",0x20,0},{"ZoneBleed",0x24,1},{"UnitSize",0x28,0},{"UnitMass",0x2C,1},
    {"KillScore",0x30,0},{"SwayMul",0x34,1},{"MoveSpeedMul",0x38,1},
};
// 单个伤害区域的字段表 (相对 zBase 的偏移; 类型 0=u32 1=float)
// bool 字段按 u8 处理, 用类型 3 标记
static const 子弹字段 g_生命区域字段[] = {
    {"Name",0x00,0},{"DmgMul",0x5C,1},{"DmgMulDPS",0x60,1},{"DurableResist",0x64,1},
    {"Armor",0x68,0},{"ArmorAngleChk",0x6C,3},{"MaxArmor",0x70,0},{"IgnoreArmorSelf",0x74,3},
    {"ZoneHealth",0x78,0},{"ZoneConst",0x7C,0},{"Immortal",0x80,3},
    {"DownOnDown",0x84,3},{"DeathOnDown",0x85,3},{"DownOnDeath",0x86,3},{"DeathOnDeath",0x87,3},
    {"AffectMainMul",0x88,1},{"KillChildOnDeath",0xC0,3},{"RegenEnabled",0xC4,3},
    {"BleedoutEnabled",0xC8,3},{"AffectedByExpl",0xCC,3},{"ExplDmgMul",0xD0,1},
    {"AffectedByCollision",0xD4,3},{"OnDeadDisableAll",0xD8,3},{"ExplVerifyMode",0xDC,0},
    {"MainHealthCappedZone",0xE0,3},{"HitEffectRecvType",0xE4,0},{"UseSurfaceEffect",0xE8,3},
};
// 通用: u8(bool) 也纳入 子弹_收集/应用字段, 但那俩只处理 0/1/2。这里区域含 type=3(u8), 单独处理。
static void 生命区域_收集(std::vector<std::pair<std::string,std::string>>& fields, uintptr_t z, const char* pfx) {
    char k[40], b[32];
    for (auto& f : g_生命区域字段) {
        snprintf(k, sizeof(k), "%s_%s", pfx, f.key);
        if (f.type == 1) { float v=0; if(!安全读内存(&v,z+f.off,4)) continue; snprintf(b,sizeof(b),"%.6f",v); }
        else if (f.type == 3) { uint8_t v=0; if(!安全读内存(&v,z+f.off,1)) continue; snprintf(b,sizeof(b),"%u",(unsigned)v); }
        else { uint32_t v=0; if(!安全读内存(&v,z+f.off,4)) continue; snprintf(b,sizeof(b),"%u",v); }
        fields.push_back({ k, b });
    }
}
static void 生命区域_应用(const std::map<std::string,std::string>& ini, uintptr_t z, const char* pfx) {
    char k[40];
    for (auto& f : g_生命区域字段) {
        snprintf(k, sizeof(k), "%s_%s", pfx, f.key);
        auto it = ini.find(k); if (it == ini.end()) continue;
        const char* s = it->second.c_str();
        if (f.type == 1) { float v=strtof(s,nullptr); WriteGameMemory((void*)(z+f.off),&v,4); }
        else if (f.type == 3) { uint8_t v=(uint8_t)strtoul(s,nullptr,10); WriteGameMemory((void*)(z+f.off),&v,1); }
        else { uint32_t v=(uint32_t)strtoul(s,nullptr,10); WriteGameMemory((void*)(z+f.off),&v,4); }
    }
}
static void 生命_收集(std::vector<std::pair<std::string, std::string>>& fields) {
    uint64_t hash = g_健康组件.目标哈希;
    uintptr_t e = 健康组件_查询(hash);
    if (!e) return;
    char b[40], k[24];
    snprintf(b, sizeof(b), "%llu", (unsigned long long)hash); fields.push_back({ "TargetHash", b });
    // 基础字段
    子弹_收集字段(fields, e, g_生命字段, _countof(g_生命字段));
    // 元素伤害 4组 (eBase = 0x4F18 + ei*8: type u32, mult float)
    for (int ei = 0; ei < 4; ei++) {
        uintptr_t eb = e + 0x4F18 + ei * 8;
        uint32_t t=0; float m=0;
        if (安全读内存(&t,eb,4)) { snprintf(k,sizeof(k),"Elem%d_Type",ei); snprintf(b,sizeof(b),"%u",t); fields.push_back({k,b}); }
        if (安全读内存(&m,eb+4,4)) { snprintf(k,sizeof(k),"Elem%d_Mul",ei); snprintf(b,sizeof(b),"%.6f",m); fields.push_back({k,b}); }
    }
    // 伤害区域 0~38 (zBase = zi==0? 0xA0 : 0x248+(zi-1)*0x208)
    for (int zi = 0; zi <= 38; zi++) {
        uintptr_t zBase = e + (zi==0 ? 0xA0 : (0x248 + (uintptr_t)(zi-1)*0x208));
        snprintf(k, sizeof(k), "Z%d", zi);
        生命区域_收集(fields, zBase, k);
    }
    // 其他
    { uint8_t v=0; if(安全读内存(&v,e+0x50A8,1)){ snprintf(b,sizeof(b),"%u",(unsigned)v); fields.push_back({"NeedDemo",b}); } }
    { uint8_t v=0; if(安全读内存(&v,e+0x50FC,1)){ snprintf(b,sizeof(b),"%u",(unsigned)v); fields.push_back({"CanDieNatural",b}); } }
    { int32_t v=0; if(安全读内存(&v,e+0x5100,4)){ snprintf(b,sizeof(b),"%d",v); fields.push_back({"DeathProp",b}); } }
}
static void 生命_应用(const std::map<std::string, std::string>& ini) {
    auto it = ini.find("TargetHash"); if (it == ini.end()) return;
    uint64_t hash = strtoull(it->second.c_str(), nullptr, 10);
    uintptr_t e = 健康组件_查询(hash);
    if (!e) return;
    g_健康组件.目标哈希 = hash;
    子弹_应用字段(ini, e, g_生命字段, _countof(g_生命字段));
    for (int ei = 0; ei < 4; ei++) {
        uintptr_t eb = e + 0x4F18 + ei * 8;
        char k[24];
        snprintf(k,sizeof(k),"Elem%d_Type",ei); auto a=ini.find(k); if(a!=ini.end()){ uint32_t v=(uint32_t)strtoul(a->second.c_str(),nullptr,10); WriteGameMemory((void*)eb,&v,4); }
        snprintf(k,sizeof(k),"Elem%d_Mul",ei); auto c=ini.find(k); if(c!=ini.end()){ float v=strtof(c->second.c_str(),nullptr); WriteGameMemory((void*)(eb+4),&v,4); }
    }
    for (int zi = 0; zi <= 38; zi++) {
        uintptr_t zBase = e + (zi==0 ? 0xA0 : (0x248 + (uintptr_t)(zi-1)*0x208));
        char k[24]; snprintf(k, sizeof(k), "Z%d", zi);
        生命区域_应用(ini, zBase, k);
    }
    { auto a=ini.find("NeedDemo"); if(a!=ini.end()){ uint8_t v=(uint8_t)strtoul(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+0x50A8),&v,1); } }
    { auto a=ini.find("CanDieNatural"); if(a!=ini.end()){ uint8_t v=(uint8_t)strtoul(a->second.c_str(),nullptr,10); WriteGameMemory((void*)(e+0x50FC),&v,1); } }
    { auto a=ini.find("DeathProp"); if(a!=ini.end()){ int32_t v=atoi(a->second.c_str()); WriteGameMemory((void*)(e+0x5100),&v,4); } }
}
static 配置模块 g_生命配置 = {
    "SavedHealthConfig.ini", "HealthCfg",
    生命_收集, 生命_应用,
    []()->bool{ return g_健康组件.查找函数 != 0; },
    []()->std::string{ uint64_t h=g_健康组件.目标哈希; return h? std::to_string((unsigned long long)h):std::string(); },
    [](const std::string& k)->bool{ uint64_t h=strtoull(k.c_str(),nullptr,10); if(!h) return false; g_健康组件.目标哈希=h; return 健康组件_查询(h)!=0; }
};
static void Render生命配置工具栏() { 配置_渲染工具栏(g_生命配置); }


// ============================================================
// Feature 编辑器配置 (轨道轰炸/飞鹰轰炸/DSS轰炸/DSS飞鹰)
// 每个独立一套(独立文件名+类型标签+模块实例), 互不干扰。
// 共用字段读写辅助(按 FieldDesc 表), 各 feature 自己的收集/应用各调一次。
// ============================================================
static void Feature_收集(std::vector<std::pair<std::string, std::string>>& kv,
                         FeatureTable& tbl, const FieldDesc* fields, int n) {
    uintptr_t e = tbl.Entry();
    if (!e) return;
    char b[48];
    snprintf(b, sizeof(b), "%d", tbl.selected); kv.push_back({ "Index", b });
    // Hash 存在哈希查找表的槽里(不在条目数据区内), 以前没收集,
    // 所以在界面上改了 Hash, 保存再导入就丢了 -> 这是"对不上"的主因。
    {
        uint64_t h = SafeReadFeatureHash(tbl, tbl.selected);
        if (h) { snprintf(b, sizeof(b), "%llu", (unsigned long long)h); kv.push_back({ "Hash", b }); }
    }
    for (int i = 0; i < n; i++) {
        uintptr_t a = e + fields[i].offset;
        switch (fields[i].type) {
        // %.6f 遇到大数会被 32 字节缓冲截断(截断后 strtof 解析出的值就不是原值了),
        // 改 %.9g: float 有效位 9 位内可无损往返, 且不会超长。
        case FT_FLOAT:  { float v=0; if(!安全读内存(&v,a,4)) continue; snprintf(b,sizeof(b),"%.9g",v); break; }
        case FT_INT32:  { int32_t v=0; if(!安全读内存(&v,a,4)) continue; snprintf(b,sizeof(b),"%d",v); break; }
        case FT_UINT32: case FT_BALLISTIC: { uint32_t v=0; if(!安全读内存(&v,a,4)) continue; snprintf(b,sizeof(b),"%u",v); break; }
        case FT_UINT16: { uint16_t v=0; if(!安全读内存(&v,a,2)) continue; snprintf(b,sizeof(b),"%u",(unsigned)v); break; }
        case FT_BOOL:   { uint8_t v=0; if(!安全读内存(&v,a,1)) continue; snprintf(b,sizeof(b),"%u",(unsigned)v); break; }
        case FT_UINT64: { uint64_t v=0; if(!安全读内存(&v,a,8)) continue; snprintf(b,sizeof(b),"%llu",(unsigned long long)v); break; }
        default: continue;
        }
        kv.push_back({ fields[i].nameEn, b });
    }
}
static void Feature_应用(const std::map<std::string, std::string>& ini,
                         FeatureTable& tbl, const FieldDesc* fields, int n) {
    // selected 已由 切换键 从段头 [键] 设好。段头是 "_" (老的单项目文件) 时
    // 切换键 会把 selected 置 -1, 这里退回读段内的 Index; 两个都没有就不写,
    // 免得整段字段被灌进条目 0 (以前 atoi("_")==0 就是这么串的)。
    if (tbl.selected < 0) {
        auto idx = ini.find("Index");
        if (idx == ini.end()) { Log("[配置] Feature: 段无 Index, 跳过"); return; }
        tbl.selected = atoi(idx->second.c_str());
        if (tbl.selected < 0) return;
    }
    uintptr_t e = tbl.Entry();
    if (!e) return;
    // 先恢复 Hash (槽在哈希查找表里, 不在条目里)
    {
        auto hh = ini.find("Hash");
        if (hh != ini.end()) {
            uint64_t h = strtoull(hh->second.c_str(), nullptr, 10);
            if (h && h != SafeReadFeatureHash(tbl, tbl.selected))
                SafeWriteFeatureHash(tbl, tbl.selected, h);
        }
    }
    for (int i = 0; i < n; i++) {
        auto f = ini.find(fields[i].nameEn);
        if (f == ini.end()) continue;
        uintptr_t a = e + fields[i].offset;
        const char* s = f->second.c_str();
        switch (fields[i].type) {
        case FT_FLOAT:  { float v=strtof(s,nullptr); WriteGameMemory((void*)a,&v,4); break; }
        case FT_INT32:  { int32_t v=atoi(s); WriteGameMemory((void*)a,&v,4); break; }
        case FT_UINT32: case FT_BALLISTIC: { uint32_t v=(uint32_t)strtoul(s,nullptr,10); WriteGameMemory((void*)a,&v,4); break; }
        case FT_UINT16: { uint16_t v=(uint16_t)strtoul(s,nullptr,10); WriteGameMemory((void*)a,&v,2); break; }
        case FT_BOOL:   { uint8_t v=(uint8_t)strtoul(s,nullptr,10); WriteGameMemory((void*)a,&v,1); break; }
        case FT_UINT64: { uint64_t v=strtoull(s,nullptr,10); WriteGameMemory((void*)a,&v,8); break; }
        }
    }
}

// ---- 轨道轰炸 ----
static void 轨道轰炸_收集(std::vector<std::pair<std::string,std::string>>& kv){ Feature_收集(kv,g_tblBombardment,g_BombardmentFields,g_BombardmentFieldCount); }
static void 轨道轰炸_应用(const std::map<std::string,std::string>& ini){ Feature_应用(ini,g_tblBombardment,g_BombardmentFields,g_BombardmentFieldCount); }
// 段头解析: 必须是纯数字才当 ID 用。"_" (老单项目文件的段头) 置 -1,
// 让 Feature_应用 退回段内 Index; 以前直接 atoi 会把 "_" 变成 0, 数据全写进条目 0。
static bool Feature_切换键(FeatureTable& tbl, const std::string& k) {
    if (k.empty()) return false;
    for (char c : k) if (c < '0' || c > '9') { tbl.selected = -1; return true; }
    tbl.selected = atoi(k.c_str());
    return tbl.selected >= 0;
}
static 配置模块 g_轨道轰炸配置 = { "SavedBombardment.ini", "BombardmentCfg", 轨道轰炸_收集, 轨道轰炸_应用, []()->bool{ return g_tblBombardment.Entry()!=0; },
    []()->std::string{ return std::to_string(g_tblBombardment.selected); },
    [](const std::string& k)->bool{ return Feature_切换键(g_tblBombardment, k); } };
static void Render轨道轰炸配置工具栏() { 配置_渲染工具栏(g_轨道轰炸配置); }

// ---- 飞鹰轰炸 ----
static void 飞鹰轰炸_收集(std::vector<std::pair<std::string,std::string>>& kv){ Feature_收集(kv,g_tblEagle,g_EagleFields,g_EagleFieldCount); }
static void 飞鹰轰炸_应用(const std::map<std::string,std::string>& ini){ Feature_应用(ini,g_tblEagle,g_EagleFields,g_EagleFieldCount); }
static 配置模块 g_飞鹰轰炸配置 = { "SavedEagle.ini", "EagleCfg", 飞鹰轰炸_收集, 飞鹰轰炸_应用, []()->bool{ return g_tblEagle.Entry()!=0; },
    []()->std::string{ return std::to_string(g_tblEagle.selected); },
    [](const std::string& k)->bool{ return Feature_切换键(g_tblEagle, k); } };
static void Render飞鹰轰炸配置工具栏() { 配置_渲染工具栏(g_飞鹰轰炸配置); }

// ---- DSS轰炸 ----
static void DSS轰炸_收集(std::vector<std::pair<std::string,std::string>>& kv){ Feature_收集(kv,g_tblDSSBomb,g_DSSBombFields,g_DSSBombFieldCount); }
static void DSS轰炸_应用(const std::map<std::string,std::string>& ini){ Feature_应用(ini,g_tblDSSBomb,g_DSSBombFields,g_DSSBombFieldCount); }
static 配置模块 g_DSS轰炸配置 = { "SavedDSSBombardment.ini", "DSSBombCfg", DSS轰炸_收集, DSS轰炸_应用, []()->bool{ return g_tblDSSBomb.Entry()!=0; },
    []()->std::string{ return std::to_string(g_tblDSSBomb.selected); },
    [](const std::string& k)->bool{ return Feature_切换键(g_tblDSSBomb, k); } };
static void RenderDSS轰炸配置工具栏() { 配置_渲染工具栏(g_DSS轰炸配置); }

// ---- DSS飞鹰 ----
static void DSS飞鹰_收集(std::vector<std::pair<std::string,std::string>>& kv){ Feature_收集(kv,g_tblDSSEagle,g_DSSEagleFields,g_DSSEagleFieldCount); }
static void DSS飞鹰_应用(const std::map<std::string,std::string>& ini){ Feature_应用(ini,g_tblDSSEagle,g_DSSEagleFields,g_DSSEagleFieldCount); }
static 配置模块 g_DSS飞鹰配置 = { "SavedDSSEagle.ini", "DSSEagleCfg", DSS飞鹰_收集, DSS飞鹰_应用, []()->bool{ return g_tblDSSEagle.Entry()!=0; },
    []()->std::string{ return std::to_string(g_tblDSSEagle.selected); },
    [](const std::string& k)->bool{ return Feature_切换键(g_tblDSSEagle, k); } };
static void RenderDSS飞鹰配置工具栏() { 配置_渲染工具栏(g_DSS飞鹰配置); }


// ============================================================
// 全局导出 / 一键导入: 把所有功能的配置打包成一个总文件, 一次性恢复。
// 总文件格式:
//   GlobalConfig=1
//   ###DamageCfg###          <- 模块标题作大段头
//   [100]                    <- 该模块内仍按 [键] 分段(多项目)
//   key=value
//   [200]
//   ...
//   ###StatusCfg###
//   [5]
//   ...
// 各模块的段内容直接复用 配置_读分段/配置_应用所有段 的机制。
// ============================================================
static 配置模块* g_所有配置模块[] = {
    &g_传感器配置, &g_武器配置, &g_策略配置,
    &g_伤害配置, &g_状态配置, &g_弹道配置, &g_爆炸配置, &g_弧光配置, &g_激光配置,
    &g_挂载配置, &g_装备配置, &g_阵营配置, &g_敌人配置, &g_生命配置,
    &g_轨道轰炸配置, &g_飞鹰轰炸配置, &g_DSS轰炸配置, &g_DSS飞鹰配置,
};

// 取一个模块用于导出的全部段: 已保存文件的段 + 当前内存里有效项目(若就绪)
static std::map<std::string, std::map<std::string, std::string>> 全局_取模块段(配置模块& m) {
    std::string t;
    auto 段 = 配置_读分段(GetConfigDir() + m.文件名, t);
    if (!t.empty() && t != m.标题) 段.clear();   // 类型不符的旧文件丢弃, 防串用
    // 把当前内存里的有效项目也并入(等同保存时的累积), 这样未单独保存的当前项也能导出
    if (!m.就绪 || m.就绪()) {
        std::string key = 配置_当前段键(m);
        if (!key.empty()) {
            std::vector<std::pair<std::string, std::string>> fields;
            m.收集(fields);
            if (!fields.empty()) {
                std::map<std::string, std::string> seg;
                for (auto& kv : fields) seg[kv.first] = kv.second;
                段[key] = seg;
            }
        }
    }
    return 段;
}

// 全局导出核心: 聚合所有模块的段, 生成总文件文本 (文件导出/云上传共用)
static std::string 全局_导出到字符串() {
    std::ostringstream f;
    f << "GlobalConfig=1\n";
    int 模块数 = 0;
    for (配置模块* mp : g_所有配置模块) {
        auto 段 = 全局_取模块段(*mp);
        if (段.empty()) continue;
        f << "###" << mp->标题 << "###\n";
        for (auto& s : 段) {
            f << "[" << s.first << "]\n";
            for (auto& kv : s.second) f << kv.first << "=" << kv.second << "\n";
        }
        模块数++;
    }
    Log("[全局] 已聚合 %d 个模块", 模块数);
    return f.str();
}

// 全局导出: 写入一个总文件
static void 全局_导出(const char* fullpath) {
    std::ofstream f(fullpath, std::ios::binary);
    if (!f.is_open()) { Log("[全局] 导出写入失败: %s", fullpath); return; }
    f << 全局_导出到字符串();
    Log("[全局] 已导出到 %s", fullpath);
}

// 全局导入核心: 从输入流拆分 → 每个模块应用所有段 + 写回各自 BOX 文件
static int 全局_导入流(std::istream& f) {
    配置模块* curMod = nullptr;
    std::map<std::string, std::map<std::string, std::string>> 段;
    std::string line, cur = "_";
    int 恢复数 = 0;
    auto flush = [&]() {
        if (curMod && !段.empty()) {
            配置_应用所有段(*curMod, 段);                                   // 应用到游戏
            配置_写分段(GetConfigDir() + curMod->文件名, curMod->标题, 段);  // 持久化到各自文件
            恢复数++;
        }
        段.clear(); cur = "_";
    };
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        if (line.rfind("###", 0) == 0) {            // 模块大段头 ###标题###
            flush();
            std::string t = line.substr(3);
            size_t e = t.rfind("###"); if (e != std::string::npos) t = t.substr(0, e);
            curMod = nullptr;
            for (配置模块* mp : g_所有配置模块) if (t == mp->标题) { curMod = mp; break; }
            continue;
        }
        if (line.rfind("GlobalConfig", 0) == 0) continue;
        if (line[0] == '[') { size_t r = line.find(']'); if (r != std::string::npos) cur = line.substr(1, r - 1); continue; }
        size_t eq = line.find('='); if (eq == std::string::npos) continue;
        段[cur][line.substr(0, eq)] = line.substr(eq + 1);
    }
    flush();
    Log("[全局] 已恢复 %d 个模块", 恢复数);
    return 恢复数;
}

// 全局导入: 从总文件
static void 全局_导入(const char* fullpath) {
    std::ifstream f(fullpath, std::ios::binary);
    if (!f.is_open()) { Log("[全局] 导入打开失败: %s", fullpath); return; }
    全局_导入流(f);
}

// 全局导入: 从内存字符串 (云下载用)。返回恢复的模块数
static int 全局_从字符串导入(const std::string& text) {
    std::istringstream f(text);
    return 全局_导入流(f);
}

// ---- 全局导出/导入 UI: 对话框独立线程(不卡渲染); 状态变量已在前文定义 ----
static DWORD WINAPI 全局对话框线程(LPVOID p) {
    int 模式 = (int)(intptr_t)p;   // 1=导出 2=导入
    std::string dir = GetConfigDir();
    std::string dirNoSlash = dir;
    if (!dirNoSlash.empty() && dirNoSlash.back() == '\\') dirNoSlash.pop_back();

    char file[MAX_PATH] = {};
    std::string full = dir + (模式 == 1 ? "AllConfig.ini" : "*.ini");
    strncpy_s(file, sizeof(file), full.c_str(), _TRUNCATE);

    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hWnd;
    ofn.lpstrFilter = "INI Files\0*.ini\0All Files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = sizeof(file);
    ofn.lpstrInitialDir = dirNoSlash.c_str();
    ofn.lpstrDefExt = "ini";

    BOOL ok;
    if (模式 == 1) { ofn.Flags = OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR; ok = GetSaveFileNameA(&ofn); }
    else           { ofn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;   ok = GetOpenFileNameA(&ofn); }

    if (ok) {
        strncpy_s(g_全局待处理路径, sizeof(g_全局待处理路径), file, _TRUNCATE);
        InterlockedExchange(&g_全局待处理, 模式);
    }
    InterlockedExchange(&g_全局对话框忙, 0);
    return 0;
}

static void 全局_启动对话框(int 模式) {
    if (InterlockedCompareExchange(&g_全局对话框忙, 1, 0) != 0) return;
    HANDLE h = CreateThread(nullptr, 0, 全局对话框线程, (LPVOID)(intptr_t)模式, 0, nullptr);
    if (h) CloseHandle(h);
    else InterlockedExchange(&g_全局对话框忙, 0);
}

