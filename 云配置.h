#pragma once
// ============================================================
// 云配置: 把全局配置上传到自建服务器 / 浏览下载导入。
// 依赖 保存配置.h 的 全局_导出到字符串() 与 全局_从字符串导入()。
// 网络用 Windows 自带 WinHTTP (不引第三方库)。
// 所有网络请求在独立线程执行 (不卡渲染), 结果经原子标志交回渲染线程。
//
// 服务器协议 (纯文本; 中文走 UTF-8):
//   POST /up?title=&author=&cat=   body=INI   -> 新 id
//   GET  /cats                                -> 每行一个分类
//   GET  /list?cat=                           -> 每行 "id\t标题\t作者\t时间"
//   GET  /get?id=&cat=                        -> INI 正文
// ============================================================
#include <winhttp.h>
#include <string>
#include <vector>
#include <mutex>
#pragma comment(lib, "winhttp.lib")

// ===== 服务器地址 (改成你自己的) =====
#define CLOUD_HOST  L"43.254.106.108"
#define CLOUD_PORT  9090

// 列表图标 (Segoe MDL2 Assets, UTF-8 编码): 下载 0xE896, 心形 0xEB51
#define ICON_DOWNLOAD "\xEE\xA2\x96"
#define ICON_HEART    "\xEE\xAD\x91"

// ---- UTF-8(窄) -> 宽字符 ----
static std::wstring 云_U8ToW(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}
// ---- 宽字符 -> UTF-8 (文件名当标题用) ----
static std::string 云_WToU8(const std::wstring& w) {
    if (w.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}

// ---- URL 编码 (对 UTF-8 字节逐个转义, 保留字母数字和 -_.~) ----
static std::string 云_UrlEncode(const std::string& s) {
    static const char* hex = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back((char)c);
        } else {
            out.push_back('%'); out.push_back(hex[c >> 4]); out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

// ---- 核心请求: method=L"GET"/L"POST"; path 形如 L"/list?cat=xxx"
//      body 为 POST 正文(UTF-8 字节, 可空); 返回 false=失败, true=成功(out=响应体) ----
static bool 云_请求(const wchar_t* method, const std::wstring& path,
                    const std::string& body, std::string& out) {
    out.clear();
    bool ok = false;
    HINTERNET hSession = WinHttpOpen(L"HD2Mod/1.0",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;
    // 超时: 解析/连接/发送/接收 各 8 秒
    WinHttpSetTimeouts(hSession, 8000, 8000, 8000, 8000);
    HINTERNET hConnect = WinHttpConnect(hSession, CLOUD_HOST, CLOUD_PORT, 0);
    if (hConnect) {
        HINTERNET hReq = WinHttpOpenRequest(hConnect, method, path.c_str(),
            nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);  // 0=非 HTTPS
        if (hReq) {
            const wchar_t* hdr = L"Content-Type: text/plain; charset=utf-8\r\n";
            BOOL sent = WinHttpSendRequest(hReq, hdr, -1L,
                body.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)body.data(),
                (DWORD)body.size(), (DWORD)body.size(), 0);
            if (sent && WinHttpReceiveResponse(hReq, nullptr)) {
                // 读状态码
                DWORD code = 0, sz = sizeof(code);
                WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                    WINHTTP_HEADER_NAME_BY_INDEX, &code, &sz, WINHTTP_NO_HEADER_INDEX);
                // 读响应体
                DWORD avail = 0;
                do {
                    avail = 0;
                    if (!WinHttpQueryDataAvailable(hReq, &avail)) break;
                    if (avail == 0) break;
                    std::string chunk(avail, 0);
                    DWORD got = 0;
                    if (!WinHttpReadData(hReq, &chunk[0], avail, &got)) break;
                    chunk.resize(got);
                    out += chunk;
                } while (avail > 0);
                ok = (code >= 200 && code < 300);
            }
            WinHttpCloseHandle(hReq);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return ok;
}

// ============================================================
// 云配置状态 + 后台任务 (网络在独立线程, 渲染线程只读结果)
// ============================================================
struct 云配置项 { int id; std::string 标题, 作者, 时间; long 下载 = 0; long 点赞 = 0; };

struct 云配置状态 {
    std::mutex 锁;
    // 分类
    std::vector<std::string> 分类列表;
    int 选中分类 = -1;
    // 当前分类下的配置列表
    std::vector<云配置项> 列表;
    int 选中项 = -1;
    std::string 当前排序 = "time";   // time | downloads | likes
    // 输入框 (上传用)
    char 上传作者[64] = {};
    int  上传分类 = 0;
    // 忙标志 (0=空闲, 防重复点击)
    volatile LONG 忙 = 0;
    // 状态提示
    std::string 提示; float 提示计时 = 0.0f; bool 提示成功 = true;
};
static 云配置状态 g_云;

// 设提示 (线程安全)
static void 云_设提示(const std::string& s, bool 成功) {
    std::lock_guard<std::mutex> lk(g_云.锁);
    g_云.提示 = s; g_云.提示计时 = 3.0f; g_云.提示成功 = 成功;
}

// 把响应体按行拆 (去空行/去\r)
static std::vector<std::string> 云_拆行(const std::string& s) {
    std::vector<std::string> out;
    size_t p = 0;
    while (p < s.size()) {
        size_t nl = s.find('\n', p);
        std::string line = s.substr(p, nl == std::string::npos ? std::string::npos : nl - p);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) out.push_back(line);
        if (nl == std::string::npos) break;
        p = nl + 1;
    }
    return out;
}

// ---- 任务1: 拉分类列表 ----
static DWORD WINAPI 云_拉分类线程(LPVOID) {
    std::string resp;
    bool ok = 云_请求(L"GET", L"/cats", "", resp);
    if (ok) {
        auto cats = 云_拆行(resp);
        std::lock_guard<std::mutex> lk(g_云.锁);
        g_云.分类列表 = cats;
        if (g_云.选中分类 >= (int)cats.size()) g_云.选中分类 = -1;
    } else 云_设提示("连接服务器失败", false);
    InterlockedExchange(&g_云.忙, 0);
    return 0;
}

// ---- 任务2: 拉某分类的配置列表 ----
static DWORD WINAPI 云_拉列表线程(LPVOID p) {
    std::string* cat = (std::string*)p;
    std::string sort;
    { std::lock_guard<std::mutex> lk(g_云.锁); sort = g_云.当前排序; }
    std::wstring path = L"/list?cat=" + 云_U8ToW(云_UrlEncode(*cat));
    if (!sort.empty()) path += L"&sort=" + 云_U8ToW(sort);
    delete cat;
    std::string resp;
    bool ok = 云_请求(L"GET", path, "", resp);
    if (ok) {
        std::vector<云配置项> items;
        for (auto& line : 云_拆行(resp)) {
            // 服务端格式: id \t 标题 \t 作者 \t 时间 \t 下载 \t 点赞
            std::vector<std::string> f;
            size_t p2 = 0;
            while (true) {
                size_t t = line.find('\t', p2);
                f.push_back(line.substr(p2, t == std::string::npos ? std::string::npos : t - p2));
                if (t == std::string::npos) break;
                p2 = t + 1;
            }
            if (f.size() < 4) continue;             // 至少要有 id/标题/作者/时间
            云配置项 it;
            it.id   = atoi(f[0].c_str());
            it.标题 = f[1];
            it.作者 = f[2];
            it.时间 = f[3];
            it.下载 = (f.size() > 4) ? atol(f[4].c_str()) : 0;
            it.点赞 = (f.size() > 5) ? atol(f[5].c_str()) : 0;
            items.push_back(it);
        }
        std::lock_guard<std::mutex> lk(g_云.锁);
        g_云.列表 = items; g_云.选中项 = -1;
    } else 云_设提示("拉取列表失败", false);
    InterlockedExchange(&g_云.忙, 0);
    return 0;
}

// ---- 任务3: 选文件并上传 (弹文件框→读→校验首行→上传) ----
// 标题取文件名(去扩展名); 作者/分类来自 UI。整个流程在后台线程, 不卡渲染。
struct 云上传参数 { std::string 作者, 分类; };
static DWORD WINAPI 云_上传线程(LPVOID p) {
    云上传参数* a = (云上传参数*)p;

    // 1. 弹文件选择对话框 (后台线程里开, 不卡渲染)
    wchar_t file[MAX_PATH] = {};
    std::wstring initDir = 云_U8ToW(GetConfigDir());
    if (!initDir.empty() && initDir.back() == L'\\') initDir.pop_back();
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hWnd;
    ofn.lpstrFilter = L"配置文件 (*.ini)\0*.ini\0";   // 只允许 .ini, 不给"所有文件"选项
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrInitialDir = initDir.c_str();
    ofn.lpstrDefExt = L"ini";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (!GetOpenFileNameW(&ofn)) {           // 用户取消
        delete a;
        InterlockedExchange(&g_云.忙, 0);
        return 0;
    }

    // 扩展名硬校验: 必须 .ini (防在文件名框手打 *.* 绕过过滤器选到 exe 等)
    {
        std::wstring wp = file;
        size_t dot = wp.find_last_of(L'.');
        std::wstring ext = (dot == std::wstring::npos) ? L"" : wp.substr(dot + 1);
        for (auto& ch : ext) if (ch >= L'A' && ch <= L'Z') ch = ch - L'A' + L'a';
        if (ext != L"ini") {
            云_设提示("只能上传 .ini 配置文件", false);
            delete a; InterlockedExchange(&g_云.忙, 0); return 0;
        }
    }

    // 2. 读文件全部内容 (二进制, 原样字节)
    std::ifstream f(file, std::ios::binary);
    if (!f.is_open()) {
        云_设提示("打不开所选文件", false);
        delete a; InterlockedExchange(&g_云.忙, 0); return 0;
    }
    std::ostringstream ss; ss << f.rdbuf();
    std::string body = ss.str();
    f.close();

    // 3. 内容硬校验: 首行必须是 GlobalConfig (全局导出文件的固定标志)
    //    去掉宽松的"含###"判断, 防二进制文件碰巧含 ### 蒙混过关
    if (body.rfind("GlobalConfig", 0) != 0) {
        云_设提示("这不是有效的配置文件(请选全局导出的 .ini)", false);
        delete a; InterlockedExchange(&g_云.忙, 0); return 0;
    }

    // 4. 标题 = 文件名去扩展名 (UTF-8)
    std::wstring wpath = file;
    size_t slash = wpath.find_last_of(L"\\/");
    std::wstring wname = (slash == std::wstring::npos) ? wpath : wpath.substr(slash + 1);
    size_t dot = wname.find_last_of(L'.');
    if (dot != std::wstring::npos) wname = wname.substr(0, dot);
    std::string title = 云_WToU8(wname);
    if (title.empty()) title = "config";

    // 5. 上传
    std::wstring url = L"/up?title=" + 云_U8ToW(云_UrlEncode(title))
                     + L"&author=" + 云_U8ToW(云_UrlEncode(a->作者))
                     + L"&cat=" + 云_U8ToW(云_UrlEncode(a->分类));
    std::string resp;
    bool ok = 云_请求(L"POST", url, body, resp);
    delete a;
    if (ok) 云_设提示("上传成功!", true);
    else if (resp.find("DUP") != std::string::npos)
        云_设提示("该分类已有同名配置, 请改文件名后再传", false);
    else 云_设提示("上传失败(检查网络/服务器)", false);
    InterlockedExchange(&g_云.忙, 0);
    return 0;
}

// ---- 任务4: 下载选中配置并导入 ----
struct 云下载参数 { int id; std::string 分类; };
static DWORD WINAPI 云_下载线程(LPVOID p) {
    云下载参数* a = (云下载参数*)p;
    char idbuf[16]; snprintf(idbuf, sizeof(idbuf), "%d", a->id);
    std::wstring path = L"/get?id=" + 云_U8ToW(idbuf)
                      + L"&cat=" + 云_U8ToW(云_UrlEncode(a->分类));
    std::string resp;
    bool ok = 云_请求(L"GET", path, "", resp);
    delete a;
    if (ok) {
        // 安全校验: 必须是我们导出的总文件 (防脏数据写内存)
        if (resp.rfind("GlobalConfig", 0) != 0) {
            云_设提示("下载内容格式不对, 已拒绝", false);
        } else {
            int n = 全局_从字符串导入(resp);
            char msg[64]; snprintf(msg, sizeof(msg), "已导入 %d 个模块", n);
            云_设提示(msg, true);
        }
    } else 云_设提示("下载失败", false);
    InterlockedExchange(&g_云.忙, 0);
    return 0;
}

// ---- 任务5: 点赞 (LIKES+1; 不防重复) ----
struct 云点赞参数 { int id; std::string 分类; };
static DWORD WINAPI 云_点赞线程(LPVOID p) {
    云点赞参数* a = (云点赞参数*)p;
    char idbuf[16]; snprintf(idbuf, sizeof(idbuf), "%d", a->id);
    std::wstring path = L"/like?id=" + 云_U8ToW(idbuf)
                      + L"&cat=" + 云_U8ToW(云_UrlEncode(a->分类));
    std::string cat = a->分类;
    delete a;
    std::string resp;
    bool ok = 云_请求(L"POST", path, "", resp);
    if (ok) {
        云_设提示("点赞成功!", true);
        // 点赞后刷新当前列表, 让点赞数即时更新 (本线程内直接再拉一次)
        std::string sort;
        { std::lock_guard<std::mutex> lk(g_云.锁); sort = g_云.当前排序; }
        std::wstring lp = L"/list?cat=" + 云_U8ToW(云_UrlEncode(cat));
        if (!sort.empty()) lp += L"&sort=" + 云_U8ToW(sort);
        std::string lresp;
        if (云_请求(L"GET", lp, "", lresp)) {
            std::vector<云配置项> items;
            for (auto& line : 云_拆行(lresp)) {
                std::vector<std::string> f; size_t p2 = 0;
                while (true) { size_t t = line.find('\t', p2);
                    f.push_back(line.substr(p2, t == std::string::npos ? std::string::npos : t - p2));
                    if (t == std::string::npos) break; p2 = t + 1; }
                if (f.size() < 4) continue;
                云配置项 it; it.id = atoi(f[0].c_str()); it.标题 = f[1]; it.作者 = f[2]; it.时间 = f[3];
                it.下载 = (f.size() > 4) ? atol(f[4].c_str()) : 0;
                it.点赞 = (f.size() > 5) ? atol(f[5].c_str()) : 0;
                items.push_back(it);
            }
            std::lock_guard<std::mutex> lk(g_云.锁);
            g_云.列表 = items;   // 选中项保持 (不重置, 用户体验更好)
        }
    } else 云_设提示("点赞失败", false);
    InterlockedExchange(&g_云.忙, 0);
    return 0;
}

// 启动一个后台线程 (忙时拒绝)
static bool 云_启动(LPTHREAD_START_ROUTINE fn, LPVOID arg) {
    if (InterlockedCompareExchange(&g_云.忙, 1, 0) != 0) return false;
    HANDLE h = CreateThread(nullptr, 0, fn, arg, 0, nullptr);
    if (h) { CloseHandle(h); return true; }
    InterlockedExchange(&g_云.忙, 0);
    return false;
}

// ============================================================
// 云配置 UI: 上传区 + 左分类 / 右列表 + 下载导入
// 在某个菜单 Tab 里调用 Render云配置() 即可。
// ============================================================
static void Render云配置() {
    bool 忙 = (g_云.忙 != 0);

    // ---- 上传区: 选一个已导出的 .ini 文件上传 (标题=文件名) ----
    ImGui::TextColored(ImVec4(0.7f,0.85f,1.0f,1), T("上传配置(选一个全局导出的 .ini 文件; 文件名即配置名)", "Upload a global-exported .ini (filename = config name)"));
    ImGui::TextColored(ImVec4(1.0f,0.8f,0.3f,1), T("上传必须先填写作者、选择分类; 请勿乱传无关文件! 避免造成封卡; 需要单独设定分类的联系开发者; 此功能只是方便大家分享使用,欢迎加入~!", "Fill author & pick category; do NOT upload junk! Contact dev for custom categories. Made for sharing, welcome~!"));

    // 顶部一行: 作者框 + 分类下拉 + 选文件上传 + 刷新 + 下载并导入
    ImGui::Text(T("作者:", "Author:"));
    ImGui::SameLine();
    ImGui::PushItemWidth(140);
    ImGui::InputTextWithHint("##云作者", T("必填", "required"), g_云.上传作者, sizeof(g_云.上传作者));
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::Text(T("分类:", "Category:"));
    ImGui::SameLine();
    // 上传分类下拉: 用已拉到的分类列表; 若为空提示先刷新
    {
        std::lock_guard<std::mutex> lk(g_云.锁);
        std::string cur = (g_云.上传分类 >= 0 && g_云.上传分类 < (int)g_云.分类列表.size())
                          ? g_云.分类列表[g_云.上传分类] : std::string(T("(选分类)","(pick)"));
        ImGui::PushItemWidth(110);
        if (ImGui::BeginCombo("##云上传分类", cur.c_str())) {
            for (int i = 0; i < (int)g_云.分类列表.size(); i++)
                if (ImGui::Selectable(g_云.分类列表[i].c_str(), g_云.上传分类 == i)) g_云.上传分类 = i;
            ImGui::EndCombo();
        }
        ImGui::PopItemWidth();
    }
    ImGui::SameLine();
    if (忙) ImGui::BeginDisabled();
    if (ImGui::Button(T("选文件上传", "Pick file & Upload"))) {
        // 作者必填校验 (去掉纯空格)
        std::string author = g_云.上传作者;
        size_t s = author.find_first_not_of(" \t");
        bool 作者有效 = (s != std::string::npos);
        std::string cat;
        { std::lock_guard<std::mutex> lk(g_云.锁);
          if (g_云.上传分类 >= 0 && g_云.上传分类 < (int)g_云.分类列表.size()) cat = g_云.分类列表[g_云.上传分类]; }
        if (!作者有效)   云_设提示("请先填写作者名字", false);
        else if (cat.empty()) 云_设提示("请先选择分类(没有就先点刷新)", false);
        else {
            云上传参数* a = new 云上传参数{ author, cat };
            if (!云_启动(云_上传线程, a)) { delete a; }
        }
    }
    ImGui::SameLine();
    if (ImGui::Button(T("刷新分类/列表", "Refresh"))) 云_启动(云_拉分类线程, nullptr);
    ImGui::SameLine();
    if (ImGui::Button(T("下载并导入选中", "Download & Import"))) {
        云下载参数* a = nullptr;
        { std::lock_guard<std::mutex> lk(g_云.锁);
          if (g_云.选中项 >= 0 && g_云.选中项 < (int)g_云.列表.size() &&
              g_云.选中分类 >= 0 && g_云.选中分类 < (int)g_云.分类列表.size())
              a = new 云下载参数{ g_云.列表[g_云.选中项].id, g_云.分类列表[g_云.选中分类] };
        }
        if (a) { if (!云_启动(云_下载线程, a)) delete a; }
        else   云_设提示("请先在列表里选中一个配置", false);
    }
    if (忙) ImGui::EndDisabled();
    if (忙) { ImGui::SameLine(); ImGui::TextColored(ImVec4(1,0.85f,0.2f,1), T("(请求中...)", "(loading...)")); }

    // ---- 状态提示 (放在按钮行下方) ----
    {
        std::lock_guard<std::mutex> lk(g_云.锁);
        if (g_云.提示计时 > 0.0f) {
            g_云.提示计时 -= ImGui::GetIO().DeltaTime;
            ImVec4 col = g_云.提示成功 ? ImVec4(0.2f,1.0f,0.2f,1) : ImVec4(1.0f,0.3f,0.3f,1);
            ImGui::TextColored(col, "%s", g_云.提示.c_str());
        } else {
            ImGui::NewLine();
        }
    }

    ImGui::Separator();

    // ---- 左分类(固定窄) / 右列表(自适应加宽); 高度给排序按钮腾一点 ----
    const float 列表高 = 670.0f;
    ImGui::BeginChild("##云分类", ImVec2(140, 列表高 + 28), true);
    {
        std::lock_guard<std::mutex> lk(g_云.锁);
        for (int i = 0; i < (int)g_云.分类列表.size(); i++) {
            if (ImGui::Selectable(g_云.分类列表[i].c_str(), g_云.选中分类 == i)) {
                g_云.选中分类 = i;
                std::string* cat = new std::string(g_云.分类列表[i]);
                if (!云_启动(云_拉列表线程, cat)) delete cat;   // 忙则忽略
            }
        }
        if (g_云.分类列表.empty())
            ImGui::TextColored(ImVec4(0.6f,0.6f,0.6f,1), T("点刷新", "Refresh"));
    }
    ImGui::EndChild();
    ImGui::SameLine();

    // 右侧: 排序按钮行 + 点赞按钮, 下面是列表
    ImGui::BeginGroup();
    {
        // 切换排序: 设置排序字段并重新拉当前分类
        auto 切排序 = [&](const char* s) {
            std::string cat;
            { std::lock_guard<std::mutex> lk(g_云.锁); g_云.当前排序 = s;
              if (g_云.选中分类 >= 0 && g_云.选中分类 < (int)g_云.分类列表.size()) cat = g_云.分类列表[g_云.选中分类]; }
            if (!cat.empty()) { std::string* p = new std::string(cat); if (!云_启动(云_拉列表线程, p)) delete p; }
        };
        std::string curSort;
        { std::lock_guard<std::mutex> lk(g_云.锁); curSort = g_云.当前排序; }
        auto 排序按钮 = [&](const char* 文, const char* val) {
            bool on = (curSort == val);
            if (on) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f,0.5f,0.8f,1));
            if (ImGui::Button(文)) 切排序(val);
            if (on) ImGui::PopStyleColor();
        };
        if (忙) ImGui::BeginDisabled();
        排序按钮(T("最近上传","Newest"), "time");      ImGui::SameLine();
        排序按钮(T("最多下载","Top DL"), "downloads"); ImGui::SameLine();
        排序按钮(T("最多点赞","Top Like"), "likes");   ImGui::SameLine();
        // 点赞选中项
        if (ImGui::Button(T("给选中点赞","Like"))) {
            云点赞参数* a = nullptr;
            { std::lock_guard<std::mutex> lk(g_云.锁);
              if (g_云.选中项 >= 0 && g_云.选中项 < (int)g_云.列表.size() &&
                  g_云.选中分类 >= 0 && g_云.选中分类 < (int)g_云.分类列表.size())
                  a = new 云点赞参数{ g_云.列表[g_云.选中项].id, g_云.分类列表[g_云.选中分类] }; }
            if (a) { if (!云_启动(云_点赞线程, a)) delete a; }
            else   云_设提示("请先在列表里选中一个配置", false);
        }
        if (忙) ImGui::EndDisabled();

        // 列表 (宽度 0 = 占满剩余宽度)
        ImGui::BeginChild("##云列表", ImVec2(0, 列表高), true);
        {
            std::lock_guard<std::mutex> lk(g_云.锁);
            for (int i = 0; i < (int)g_云.列表.size(); i++) {
                云配置项& it = g_云.列表[i];
                char label[320];
                // 显示顺序: 下载图标+数 / 点赞图标+数 / 作者 / 时间 / 配置名
                snprintf(label, sizeof(label), ICON_DOWNLOAD " %ld   " ICON_HEART " %ld   [%s]  %s   %s##cfg%d",
                         it.下载, it.点赞, it.作者.c_str(), it.时间.c_str(), it.标题.c_str(), it.id);
                if (ImGui::Selectable(label, g_云.选中项 == i)) g_云.选中项 = i;
            }
            if (g_云.列表.empty())
                ImGui::TextColored(ImVec4(0.6f,0.6f,0.6f,1), T("选左侧分类查看配置", "Select a category"));
        }
        ImGui::EndChild();
    }
    ImGui::EndGroup();
}


