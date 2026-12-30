#pragma once
#include <algorithm>
#include <map>
#include <mutex>
#include "deps/minhook/hde64.h"   // 超级Hook: 用 hde64_disasm 计算指令长度

// 安全读取游戏内存中的 float，失败返回 false（独立函数，不含 C++ 对象，可用 __try）
static bool SafeReadFloat(uintptr_t ptr, float& out)
{
    if (!ptr) return false;
    __try { memcpy(&out, (void*)ptr, sizeof(float)); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// 安全读取游戏内存中的 int32，失败返回 false
static bool SafeReadInt(uintptr_t ptr, int32_t& out)
{
    if (!ptr) return false;
    __try { memcpy(&out, (void*)ptr, sizeof(int32_t)); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// 安全读取游戏内存中的 uint8，失败返回 false
static bool SafeReadByte(uintptr_t ptr, uint8_t& out)
{
    if (!ptr) return false;
    __try { memcpy(&out, (void*)ptr, sizeof(uint8_t)); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// 安全读取一个指针 (8 字节). 失败 (空指针/无效页) 返回 0
// 独立函数, 不含 C++ 对象, 可用 __try
static uintptr_t 安全读指针(uintptr_t ptr)
{
    if (!ptr) return 0;
    __try { return *(uintptr_t*)ptr; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

// 安全 memcpy: 从 src 拷 size 字节到 dst, 任一侧无效都返回 false
// 用于读 Render 函数里的字段, 因为那些函数有 std::vector 不能用 __try
static bool 安全读内存(void* dst, uintptr_t src, size_t size)
{
    if (!src || !dst || !size) return false;
    __try { memcpy(dst, (void*)src, size); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// 用户态数据指针的粗筛: 挡住 0 / 小整数 / 被当成指针读出来的 PE 头常量等明显垃圾值。
// 不保证可读 (页可能随时失效), 真正的读写仍要走 安全读内存 / WriteGameMemory。
static inline bool 合理数据指针(uintptr_t p)
{
    return p >= 0x10000 && p < 0x7FFFFFFFFFFFull && (p & 3) == 0;
}

template<typename Type>
Type 读(uintptr_t lpAddr)
{
    if (lpAddr == 0) return Type();
    return *reinterpret_cast<Type*>(lpAddr);
}

// 前向声明: 模板函数 写<T> 会调用它, 实现在下面
void 写字节数组(uintptr_t 地址, const std::vector<BYTE>& 数据);

template<typename Type>
void 写(uintptr_t lpAddr, const Type& value)
{
    if (lpAddr == 0) return;
    // 走 写字节数组 路径: 先把目标页改成 PAGE_EXECUTE_READWRITE 再写, 兼容只读页
    const BYTE* p = reinterpret_cast<const BYTE*>(&value);
    写字节数组(lpAddr, std::vector<BYTE>(p, p + sizeof(Type)));
}

std::vector<BYTE> 读字节数组(uintptr_t 地址, size_t 长度)
{
    std::vector<BYTE> 结果(长度);
    if (地址 == 0 || 长度 == 0) return 结果;
    memcpy(结果.data(), reinterpret_cast<void*>(地址), 长度);
    return 结果;
}


// ===== 页保护登记表 =====
// 写字节数组 会把目标页强制改成 RWX 且不还原。这里登记每个页"第一次被改动之前"的
// 原始保护属性, 卸载补丁时调 还原页保护() 把属性也一起还原, 否则页会永远停在 RWX。
static std::map<uintptr_t, DWORD> g_页保护登记;
static std::mutex g_页保护锁;

static inline uintptr_t 取页大小()
{
    static uintptr_t 页大小 = 0;
    if (!页大小) { SYSTEM_INFO si = {}; GetSystemInfo(&si); 页大小 = si.dwPageSize ? si.dwPageSize : 0x1000; }
    return 页大小;
}

// 登记 [地址, 地址+长度) 覆盖到的每个页的原始保护属性。
// 只登记第一次 —— 后续重复写入不会把已经变成 RWX 的属性覆盖掉登记值。
static void 记录页保护(uintptr_t 地址, size_t 长度)
{
    if (地址 == 0 || 长度 == 0) return;
    const uintptr_t 页大小 = 取页大小();
    uintptr_t 起 = 地址 & ~(页大小 - 1);
    uintptr_t 止 = (地址 + 长度 - 1) & ~(页大小 - 1);

    std::lock_guard<std::mutex> 锁(g_页保护锁);
    for (uintptr_t p = 起; p <= 止; p += 页大小)
    {
        if (g_页保护登记.count(p)) continue;      // 已登记, 保留最早那次的属性
        MEMORY_BASIC_INFORMATION mbi = {};
        if (VirtualQuery((void*)p, &mbi, sizeof(mbi)) == sizeof(mbi) && mbi.Protect)
            g_页保护登记[p] = mbi.Protect;
    }
}

// 把 [地址, 地址+长度) 覆盖到的页的保护属性还原成登记值, 并清掉登记。
// 卸载补丁 (写回原始字节) 之后调用。
static void 还原页保护(uintptr_t 地址, size_t 长度)
{
    if (地址 == 0 || 长度 == 0) return;
    const uintptr_t 页大小 = 取页大小();
    uintptr_t 起 = 地址 & ~(页大小 - 1);
    uintptr_t 止 = (地址 + 长度 - 1) & ~(页大小 - 1);

    std::lock_guard<std::mutex> 锁(g_页保护锁);
    for (uintptr_t p = 起; p <= 止; p += 页大小)
    {
        auto it = g_页保护登记.find(p);
        if (it == g_页保护登记.end()) continue;   // 没登记过, 说明这页不是我们改的
        DWORD 旧 = 0;
        VirtualProtect((void*)p, 页大小, it->second, &旧);
        g_页保护登记.erase(it);
    }
}

void 写字节数组(uintptr_t 地址, const std::vector<BYTE>& 数据)
{
    if (地址 == 0 || 数据.empty()) return;
    HANDLE hProc = GetCurrentProcess();
    size_t 长度 = 数据.size();
    void* 目标 = reinterpret_cast<void*>(地址);

    // 改保护属性之前先把原始属性登记下来, 供 还原页保护() 用
    记录页保护(地址, 长度);

    // 写入前: 强制把目标页改为 RWX, 不还原 (用户要求)
    // 优先 VirtualProtect, 失败则降级到 NtProtectVirtualMemory
    {
        DWORD _old = 0;
        if (!VirtualProtect(目标, 长度, PAGE_EXECUTE_READWRITE, &_old))
        {
            typedef NTSTATUS(NTAPI* pNtProtectVirtualMemory)(HANDLE, PVOID*, PSIZE_T, ULONG, PULONG);
            static pNtProtectVirtualMemory _NtProtect = nullptr;
            if (!_NtProtect)
                _NtProtect = (pNtProtectVirtualMemory)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtProtectVirtualMemory");
            if (_NtProtect)
            {
                PVOID b = 目标; SIZE_T s = 长度; ULONG op = 0;
                _NtProtect(hProc, &b, &s, PAGE_EXECUTE_READWRITE, &op);
            }
        }
    }

    // 方法1：WriteProcessMemory（内核态写入，自动处理保护）
    SIZE_T written = 0;
    if (WriteProcessMemory(hProc, 目标, 数据.data(), 长度, &written) && written == 长度)
    {
        FlushInstructionCache(hProc, 目标, 长度);
        return;
    }

    // 方法2：直接 memcpy (此时已经是 RWX, 不需再改保护)
    __try
    {
        memcpy(目标, 数据.data(), 长度);
        FlushInstructionCache(hProc, 目标, 长度);
        return;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}

    // 方法3：NtProtectVirtualMemory 强制修改保护后写入
    typedef NTSTATUS(NTAPI* pNtProtectVirtualMemory)(HANDLE, PVOID*, PSIZE_T, ULONG, PULONG);
    static pNtProtectVirtualMemory NtProtect = nullptr;
    if (!NtProtect)
        NtProtect = (pNtProtectVirtualMemory)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtProtectVirtualMemory");

    if (NtProtect)
    {
        PVOID baseAddr = 目标;
        SIZE_T regionSize = 长度;
        ULONG oldProt = 0;
        NTSTATUS status = NtProtect(hProc, &baseAddr, &regionSize, PAGE_EXECUTE_READWRITE, &oldProt);
        if (status >= 0) // NT_SUCCESS
        {
            memcpy(目标, 数据.data(), 长度);
            FlushInstructionCache(hProc, 目标, 长度);
            return; // 不还原保护属性
        }
    }

    // 方法4：NtWriteVirtualMemory 强制内核写入
    typedef NTSTATUS(NTAPI* pNtWriteVirtualMemory)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
    static pNtWriteVirtualMemory NtWrite = nullptr;
    if (!NtWrite)
        NtWrite = (pNtWriteVirtualMemory)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtWriteVirtualMemory");

    if (NtWrite)
    {
        SIZE_T bytesWritten = 0;
        NTSTATUS status = NtWrite(hProc, 目标, (PVOID)数据.data(), 长度, &bytesWritten);
        if (status >= 0)
        {
            FlushInstructionCache(hProc, 目标, 长度);
            return;
        }
    }

    // 方法5：最后手段 - 用新页面映射覆盖（处理 SEC_IMAGE 等特殊页面）
    DWORD oldProt2 = 0;
    VirtualProtectEx(hProc, 目标, 长度, PAGE_EXECUTE_READWRITE, &oldProt2);
    memcpy(目标, 数据.data(), 长度);
    FlushInstructionCache(hProc, 目标, 长度);
    // 不还原保护属性 (用户要求)
}

struct 补丁信息
{
    uintptr_t 地址;
    std::vector<BYTE> 原始字节;
    std::vector<BYTE> 补丁字节;
    bool 已应用;
};

// 挂起/恢复其他线程（防止hook安装时线程竞争）
static void 挂起其他线程()
{
    DWORD 当前线程 = GetCurrentThreadId();
    DWORD 进程ID = GetCurrentProcessId();
    HANDLE 快照 = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (快照 == INVALID_HANDLE_VALUE) return;

    THREADENTRY32 te;
    te.dwSize = sizeof(te);
    if (Thread32First(快照, &te))
    {
        do
        {
            if (te.th32OwnerProcessID == 进程ID && te.th32ThreadID != 当前线程)
            {
                HANDLE h = OpenThread(THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
                if (h) { SuspendThread(h); CloseHandle(h); }
            }
        } while (Thread32Next(快照, &te));
    }
    CloseHandle(快照);
}

static void 恢复其他线程()
{
    DWORD 当前线程 = GetCurrentThreadId();
    DWORD 进程ID = GetCurrentProcessId();
    HANDLE 快照 = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (快照 == INVALID_HANDLE_VALUE) return;

    THREADENTRY32 te;
    te.dwSize = sizeof(te);
    if (Thread32First(快照, &te))
    {
        do
        {
            if (te.th32OwnerProcessID == 进程ID && te.th32ThreadID != 当前线程)
            {
                HANDLE h = OpenThread(THREAD_SUSPEND_RESUME, FALSE, te.th32ThreadID);
                if (h) { ResumeThread(h); CloseHandle(h); }
            }
        } while (Thread32Next(快照, &te));
    }
    CloseHandle(快照);
}

class AOBHook
{
public:
    uintptr_t 地址;
    size_t 覆盖长度;

    bool 已安装 = false;
    bool shellcode已写入 = false;
    uintptr_t 跳板地址 = 0;      // 记住 shellcode 地址, 供 重新安装 用

    std::vector<BYTE> 原始字节;

public:
    AOBHook(uintptr_t addr, size_t len)
        : 地址(addr), 覆盖长度(len)
    {
        原始字节.resize(len);
        memcpy(原始字节.data(), (void*)addr, len);
    }

    void 写内存(uintptr_t addr, const void* data, size_t size)
    {
        std::vector<BYTE> buf((const BYTE*)data, (const BYTE*)data + size);
        写字节数组(addr, buf);
    }

    void 安装(uintptr_t shellcode地址, const std::vector<BYTE>& 你的代码)
    {
        if (已安装) { printf("[AOBHook] 已安装, 跳过\n"); return; }
        if (覆盖长度 < 5) { printf("[AOBHook] 覆盖长度<5, 跳过\n"); return; }

        // ❗检查跳转范围（关键）
        int64_t diff = (int64_t)shellcode地址 - (int64_t)地址;
        if (diff > 0x7FFFFFFF || diff < -0x7FFFFFFF)
        {
            printf("[AOBHook] 距离超限! hook=0x%llX sc=0x%llX diff=%lld\n", 地址, shellcode地址, diff);
            return;
        }
        printf("[AOBHook] 安装 hook=0x%llX sc=0x%llX diff=%lld\n", 地址, shellcode地址, diff);
        跳板地址 = shellcode地址;

        // ===== 写 shellcode（只写一次）=====
        if (!shellcode已写入)
        {
            std::vector<BYTE> buffer = 你的代码;

            uintptr_t 跳回地址 = 地址 + 覆盖长度;
            uintptr_t jmp位置 = shellcode地址 + buffer.size();

            int32_t 偏移 = (int32_t)(跳回地址 - (jmp位置 + 5));

            buffer.push_back(0xE9);
            buffer.insert(buffer.end(), (BYTE*)&偏移, (BYTE*)&偏移 + 4);

            写内存(shellcode地址, buffer.data(), buffer.size());

            shellcode已写入 = true;
        }

        // ===== 挂起线程 → 写hook → 恢复线程 =====
        挂起其他线程();

        int32_t jmp偏移 = (int32_t)(shellcode地址 - (地址 + 5));

        std::vector<BYTE> patch(覆盖长度, 0x90);
        patch[0] = 0xE9;
        *(int32_t*)(&patch[1]) = jmp偏移;

        写内存(地址, patch.data(), patch.size());

        // 验证写入
        BYTE verify = *(BYTE*)地址;
        if (verify == 0xE9)
            printf("[AOBHook] 写入成功! 首字节=0xE9\n");
        else
            printf("[AOBHook] 写入失败! 首字节=0x%02X (期望0xE9)\n", verify);

        已安装 = true;

        恢复其他线程();
    }

    // 卸载后重新装回去。shellcode 早就写好了, 这里只要把 5 字节 jmp 重新写回原地址。
    // 用于"关掉功能再打开"的场景 —— 不需要重新扫特征码和申请内存。
    void 重新安装()
    {
        if (已安装 || !shellcode已写入 || !跳板地址) return;

        挂起其他线程();

        int32_t jmp偏移 = (int32_t)(跳板地址 - (地址 + 5));
        std::vector<BYTE> patch(覆盖长度, 0x90);
        patch[0] = 0xE9;
        *(int32_t*)(&patch[1]) = jmp偏移;
        写内存(地址, patch.data(), patch.size());

        已安装 = true;

        恢复其他线程();
    }

    void 卸载()
    {
        if (!已安装) return;

        挂起其他线程();
        写内存(地址, 原始字节.data(), 原始字节.size());
        还原页保护(地址, 原始字节.size());   // 字节还原了, 页保护属性也要还原
        已安装 = false;
        恢复其他线程();
    }
};

static std::vector<uintptr_t> 远程内存列表;

// 源码是 UTF-8 (/utf-8)，系统控制台默认 CP936，直接 printf 中文会乱码。
// 打开控制台后切到 UTF-8，并用 WriteConsoleW 输出。
static void 初始化调试控制台()
{
    AllocConsole();
    FILE* stream = nullptr;
    freopen_s(&stream, "CONOUT$", "w", stdout);
    freopen_s(&stream, "CONOUT$", "w", stderr);
    std::ios::sync_with_stdio();

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleTitleW(L"Debug Console");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!hOut || hOut == INVALID_HANDLE_VALUE) return;

    CONSOLE_FONT_INFOEX cfi{};
    cfi.cbSize = sizeof(cfi);
    cfi.dwFontSize.Y = 16;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"NSimSun");
    SetCurrentConsoleFontEx(hOut, FALSE, &cfi);

    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode))
        SetConsoleMode(hOut, mode | ENABLE_PROCESSED_OUTPUT);
}

static void Log(const char* fmt, ...)
{
    char buf[2048];
    int n = snprintf(buf, sizeof(buf), "[HD2] ");
    if (n < 0) n = 0;
    va_list args;
    va_start(args, fmt);
    int remain = (int)sizeof(buf) - n;
    int m = (remain > 0) ? vsnprintf(buf + n, (size_t)remain, fmt, args) : 0;
    va_end(args);
    if (m < 0) m = 0;
    int total = n + m;
    if (total >= (int)sizeof(buf)) total = (int)sizeof(buf) - 1;
    if (total < (int)sizeof(buf) - 2) {
        buf[total++] = '\n';
        buf[total] = 0;
    }

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut && hOut != INVALID_HANDLE_VALUE) {
        wchar_t wbuf[2048];
        int wlen = MultiByteToWideChar(CP_UTF8, 0, buf, total, wbuf, 2047);
        if (wlen > 0) {
            DWORD written = 0;
            WriteConsoleW(hOut, wbuf, (DWORD)wlen, &written, nullptr);
            return;
        }
    }
    fwrite(buf, 1, (size_t)total, stdout);
    fflush(stdout);
}


uintptr_t 申请内存(size_t 大小, uintptr_t 目标模块基址)
{
    if (大小 == 0) 大小 = 1;
    SIZE_T realSize = (大小 + 0xFFF) & ~0xFFF;

    if (目标模块基址 == 0)
    {
        LPVOID 地址 = VirtualAlloc(NULL, realSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
        if (地址) 远程内存列表.push_back((uintptr_t)地址);
        return (uintptr_t)地址;
    }

    // 方法1：先尝试在模块后面直接分配
    uintptr_t 建议地址 = 目标模块基址 + 0x1000000; // +16MB
    LPVOID 地址 = VirtualAlloc((LPVOID)建议地址, realSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (地址)
    {
        远程内存列表.push_back((uintptr_t)地址);
        return (uintptr_t)地址;
    }

    // 方法2：尝试不同偏移
    uintptr_t 偏移列表[] = {
        0x100000,   // 1MB
        0x200000,   // 2MB
        0x500000,   // 5MB
        0x1000000,  // 16MB
        0x2000000,  // 32MB
        0x5000000,  // 80MB
        0x10000000, // 256MB
        0x20000000, // 512MB
    };

    for (int i = 0; i < sizeof(偏移列表) / sizeof(偏移列表[0]); i++)
    {
        // 上方
        建议地址 = 目标模块基址 + 偏移列表[i];
        地址 = VirtualAlloc((LPVOID)建议地址, realSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
        if (地址)
        {
            远程内存列表.push_back((uintptr_t)地址);
            return (uintptr_t)地址;
        }

        // 下方
        if (目标模块基址 > 偏移列表[i])
        {
            建议地址 = 目标模块基址 - 偏移列表[i];
            地址 = VirtualAlloc((LPVOID)建议地址, realSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
            if (地址)
            {
                远程内存列表.push_back((uintptr_t)地址);
                return (uintptr_t)地址;
            }
        }
    }

    // 方法3：让系统分配（最可靠）
    地址 = VirtualAlloc(NULL, realSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (地址)
    {
        int64_t diff = (int64_t)(uintptr_t)地址 - (int64_t)目标模块基址;
        if (diff > 0x7FFFFFFF || diff < -0x7FFFFFFF)
        {
            Log("[警告] 分配地址 0x%llX 距离模块 0x%llX 超过2GB", (uintptr_t)地址, 目标模块基址);
        }
        远程内存列表.push_back((uintptr_t)地址);
        return (uintptr_t)地址;
    }

    Log("[错误] 申请内存失败！");
    return 0;
}


struct ModuleInfo { uintptr_t base; size_t size; };

static ModuleInfo GetGameModule()
{
    ModuleInfo info = {};
    HMODULE hMod = GetModuleHandleA("game.dll");
    if (!hMod)
    {
        Log("[Module] game.dll not found, falling back to main module");
        hMod = GetModuleHandleA(nullptr); // fallback to exe
    }
    if (hMod)
    {
        MODULEINFO mi;
        if (GetModuleInformation(GetCurrentProcess(), hMod, &mi, sizeof(mi)))
        {
            info.base = (uintptr_t)mi.lpBaseOfDll;
            info.size = mi.SizeOfImage;
        }
    }
    return info;
}

// SIG_GAME_BASE 定义在 游戏偏移.h (与其他 SIG_ 特征码集中放置)。
// 本文件 PatternScan(...SIG_GAME_BASE) 用到它, 但包含顺序在 游戏偏移.h 之前, 故此处前置声明。
extern const char* SIG_GAME_BASE;

// 安全拷贝(独立无C++对象, 可用__try; 失败返回false)
// 被 PatternScan / PatternScanAll 等函数调用, 必须在它们之前定义
static bool 安全拷贝内存(void* dst, const void* src, size_t n)
{
    __try { memcpy(dst, src, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ============================================================
// PatternScan (优化版): BM 坏字符跳跃算法 + 64KB 缓冲
// 比旧版 4KB 逐字节匹配快 5~10 倍
// ============================================================
static uintptr_t PatternScan(uintptr_t base, size_t size, const char* pattern, int index = 0)
{
    // ── 解析特征码 ──
    std::vector<uint8_t> bytes;
    std::vector<bool>    mask;
    for (const char* p = pattern; *p; )
    {
        while (*p == ' ') p++;
        if (!*p) break;
        if (*p == '?') { bytes.push_back(0); mask.push_back(false); while (*p == '?') p++; }
        else { bytes.push_back((uint8_t)strtoul(p, nullptr, 16)); mask.push_back(true); while (*p && *p != ' ') p++; }
    }
    if (bytes.empty()) return 0;
    int patLen = (int)bytes.size();

    // ── BM 坏字符跳表 ──
    int badChar[256];
    for (int c = 0; c < 256; ++c) badChar[c] = -1;
    for (int k = 0; k < patLen; ++k)
        if (mask[k]) badChar[bytes[k]] = k;
    // 有通配位: 钳制跳距, 防漏匹配 (参考 TZM 实现)
    int lastWild = -1;
    for (int k = 0; k < patLen; ++k) if (!mask[k]) lastWild = k;
    if (lastWild >= 0)
        for (int c = 0; c < 256; ++c)
            if (badChar[c] < lastWild) badChar[c] = lastWild;

    // ── 大缓冲扫描 (64KB, 旧版仅 4KB) ──
    const size_t BUF_SIZE = 0x10000;
    const size_t OVERLAP  = 0x100;
    std::vector<uint8_t> buf(BUF_SIZE);

    MEMORY_BASIC_INFORMATION mbi;
    int foundCount = 0;

    for (uintptr_t addr = base; addr < base + size; )
    {
        if (!VirtualQuery((void*)addr, &mbi, sizeof(mbi)))
            break;
        if (mbi.State == MEM_COMMIT && (mbi.Protect & 0xE0) != 0)
        {
            uintptr_t regionStart = addr;
            uintptr_t regionEnd = addr + mbi.RegionSize;
            if (regionEnd > base + size) regionEnd = base + size;

            for (uintptr_t chunk = regionStart; chunk < regionEnd; )
            {
                size_t chunkSize = regionEnd - chunk;
                if (chunkSize > BUF_SIZE) chunkSize = BUF_SIZE;
                if ((int)chunkSize < patLen) break;

                if (!安全拷贝内存(buf.data(), (const void*)chunk, chunkSize)) break;

                // BM 匹配
                int lim = (int)chunkSize - patLen;
                int i = 0;
                while (i <= lim)
                {
                    int j = patLen - 1;
                    while (j >= 0 && (!mask[j] || buf[i + j] == bytes[j])) --j;
                    if (j < 0)
                    {
                        if (foundCount == index) return chunk + i;
                        foundCount++;
                        ++i;
                    }
                    else
                    {
                        int skip = j - badChar[buf[i + j]];
                        i += (skip > 1) ? skip : 1;
                    }
                }

                // 前进: 留 OVERLAP 防跨块漏匹配
                if ((size_t)chunkSize >= regionEnd - chunk) break;
                size_t advance = (chunkSize > OVERLAP + (size_t)patLen) ? chunkSize - OVERLAP : chunkSize;
                if (advance == 0) advance = 1;
                chunk += advance;
            }
        }
        addr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    }
    return 0;
}

// ============================================================
// PatternScanAllMatches: 一次扫描收集全部命中 (用于 SIG_地址 等被反复扫)
// 返回所有命中地址, 最多 maxHits 个
// ============================================================
static std::vector<uintptr_t> PatternScanAllMatches(uintptr_t base, size_t size, const char* pattern, int maxHits = 16)
{
    std::vector<uintptr_t> result;
    // ── 解析特征码 ──
    std::vector<uint8_t> bytes;
    std::vector<bool>    mask;
    for (const char* p = pattern; *p; )
    {
        while (*p == ' ') p++;
        if (!*p) break;
        if (*p == '?') { bytes.push_back(0); mask.push_back(false); while (*p == '?') p++; }
        else { bytes.push_back((uint8_t)strtoul(p, nullptr, 16)); mask.push_back(true); while (*p && *p != ' ') p++; }
    }
    if (bytes.empty()) return result;
    int patLen = (int)bytes.size();

    // ── BM 坏字符跳表 ──
    int badChar[256];
    for (int c = 0; c < 256; ++c) badChar[c] = -1;
    for (int k = 0; k < patLen; ++k)
        if (mask[k]) badChar[bytes[k]] = k;
    int lastWild = -1;
    for (int k = 0; k < patLen; ++k) if (!mask[k]) lastWild = k;
    if (lastWild >= 0)
        for (int c = 0; c < 256; ++c)
            if (badChar[c] < lastWild) badChar[c] = lastWild;

    const size_t BUF_SIZE = 0x10000;
    const size_t OVERLAP  = 0x100;
    std::vector<uint8_t> buf(BUF_SIZE);

    MEMORY_BASIC_INFORMATION mbi;
    for (uintptr_t addr = base; addr < base + size; )
    {
        if (!VirtualQuery((void*)addr, &mbi, sizeof(mbi)))
            break;
        if (mbi.State == MEM_COMMIT && (mbi.Protect & 0xE0) != 0)
        {
            uintptr_t regionStart = addr;
            uintptr_t regionEnd = addr + mbi.RegionSize;
            if (regionEnd > base + size) regionEnd = base + size;

            for (uintptr_t chunk = regionStart; chunk < regionEnd; )
            {
                size_t chunkSize = regionEnd - chunk;
                if (chunkSize > BUF_SIZE) chunkSize = BUF_SIZE;
                if ((int)chunkSize < patLen) break;

                if (!安全拷贝内存(buf.data(), (const void*)chunk, chunkSize)) break;

                int lim = (int)chunkSize - patLen;
                int i = 0;
                while (i <= lim)
                {
                    int j = patLen - 1;
                    while (j >= 0 && (!mask[j] || buf[i + j] == bytes[j])) --j;
                    if (j < 0)
                    {
                        result.push_back(chunk + i);
                        if ((int)result.size() >= maxHits) return result;
                        ++i;
                    }
                    else
                    {
                        int skip = j - badChar[buf[i + j]];
                        i += (skip > 1) ? skip : 1;
                    }
                }

                if ((size_t)chunkSize >= regionEnd - chunk) break;
                size_t advance = (chunkSize > OVERLAP + (size_t)patLen) ? chunkSize - OVERLAP : chunkSize;
                if (advance == 0) advance = 1;
                chunk += advance;
            }
        }
        addr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    }
    return result;
}

// 校验 [addr, addr+size) 是否完全落在单一已提交、可读(可选可写)的内存区域内
// 用于过滤特征码扫描的假阳性地址, 避免绘制时解引用无效内存导致崩溃
static bool 内存区间有效(uintptr_t addr, size_t size, bool 需可写)
{
    if (!addr || !size) return false;
    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery((void*)addr, &mbi, sizeof(mbi))) return false;
    if (mbi.State != MEM_COMMIT) return false;
    if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) return false;
    DWORD 读掩码 = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                   PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    if (!(mbi.Protect & 读掩码)) return false;
    if (需可写)
    {
        DWORD 写掩码 = PAGE_READWRITE | PAGE_WRITECOPY |
                       PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        if (!(mbi.Protect & 写掩码)) return false;
    }
    // 整个区间必须在本区域内(不跨区域, 避免尾部跨入不可读页)
    uintptr_t 区域末 = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    if (addr + size > 区域末) return false;
    return true;
}

// 全进程内存扫描(遍历所有可读已提交页, 含动态分配/堆内存)
// 用于不在模块范围内的动态内存特征码
// 优化: BM 坏字符跳跃算法, 与 PatternScan 对齐
static uintptr_t PatternScanAll(const char* pattern, int index = 0)
{
    std::vector<uint8_t> bytes;
    std::vector<bool>    mask;
    for (const char* p = pattern; *p; )
    {
        while (*p == ' ') p++;
        if (!*p) break;
        if (*p == '?') { bytes.push_back(0); mask.push_back(false); while (*p == '?') p++; }
        else { bytes.push_back((uint8_t)strtoul(p, nullptr, 16)); mask.push_back(true); while (*p && *p != ' ') p++; }
    }
    if (bytes.empty()) return 0;
    int patLen = (int)bytes.size();

    // ── BM 坏字符跳表 ──
    int badChar[256];
    for (int c = 0; c < 256; ++c) badChar[c] = -1;
    for (int k = 0; k < patLen; ++k)
        if (mask[k]) badChar[bytes[k]] = k;
    int lastWild = -1;
    for (int k = 0; k < patLen; ++k) if (!mask[k]) lastWild = k;
    if (lastWild >= 0)
        for (int c = 0; c < 256; ++c)
            if (badChar[c] < lastWild) badChar[c] = lastWild;

    SYSTEM_INFO si; GetSystemInfo(&si);
    uintptr_t minAddr = (uintptr_t)si.lpMinimumApplicationAddress;
    uintptr_t maxAddr = (uintptr_t)si.lpMaximumApplicationAddress;

    const size_t BUF_SIZE = 0x10000;
    const size_t OVERLAP  = 0x100;
    static std::vector<uint8_t> buf(BUF_SIZE);
    MEMORY_BASIC_INFORMATION mbi;
    int foundCount = 0;

    for (uintptr_t addr = minAddr; addr < maxAddr; )
    {
        if (!VirtualQuery((void*)addr, &mbi, sizeof(mbi))) { addr += 0x1000; continue; }

        // 可读已提交页(排除 NOACCESS / GUARD)
        bool readable = (mbi.State == MEM_COMMIT) &&
            (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                            PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) &&
            !(mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS));

        if (readable)
        {
            uintptr_t regionStart = (uintptr_t)mbi.BaseAddress;
            uintptr_t regionEnd = regionStart + mbi.RegionSize;
            for (uintptr_t chunk = regionStart; chunk < regionEnd; )
            {
                size_t chunkSize = regionEnd - chunk;
                if (chunkSize > BUF_SIZE) chunkSize = BUF_SIZE;
                if ((int)chunkSize < patLen) break;

                if (!安全拷贝内存(buf.data(), (const void*)chunk, chunkSize)) break;

                // BM 匹配
                int lim = (int)chunkSize - patLen;
                int i = 0;
                while (i <= lim)
                {
                    int j = patLen - 1;
                    while (j >= 0 && (!mask[j] || buf[i + j] == bytes[j])) --j;
                    if (j < 0)
                    {
                        if (foundCount == index) return chunk + i;
                        foundCount++;
                        ++i;
                    }
                    else
                    {
                        int skip = j - badChar[buf[i + j]];
                        i += (skip > 1) ? skip : 1;
                    }
                }

                // 前进: 留 OVERLAP 防跨块漏匹配
                size_t advance = (chunkSize > OVERLAP + (size_t)patLen) ? chunkSize - OVERLAP : chunkSize;
                if (advance == 0) advance = 1;
                chunk += advance;
            }
        }
        addr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    }
    return 0;
}

// ============================================================
// 批量特征码扫描 (多线程 + BM算法, 一遍内存同时匹配所有特征码)
// 用于动态内存里的大量特征码(如传感器组件), DLL内部直接memcpy
// ============================================================
struct BatchPattern {
    std::string name;                 // 名称
    std::string pattern;              // 特征码字符串
    std::vector<uint8_t> bytes;       // 解析后的字节
    std::vector<bool>    mask;        // true=精确匹配, false=通配
    volatile uintptr_t   result;      // 命中地址1(0=未找到, 兼容旧调用)
    int                  index;       // 取第几个匹配(默认0)
    volatile uintptr_t   result2;     // 命中地址2(兼容旧调用)
    volatile LONG        hitCount;    // 命中总数(可能 > MAX_HITS)
    uintptr_t            hits[64];    // 命中地址槽(最多 64 个)
    std::vector<uintptr_t> results;   // 校验有效后的命中(主线程填充, 供 UI 读取)
    int                  badChar[256];// BM 坏字符跳表(扫描前预构建)
    int                  lastWild;    // 最后一个通配位置(用于跳跃下限), -1=无
    std::vector<uint8_t> maskB;       // mask 的 uint8 版(1=精确,0=通配); 避免 vector<bool> 在 __try 内生成 proxy
};
static const int BATCH_MAX_HITS = 64;

// 解析特征码字符串到 bytes/mask
static void 解析特征码(const char* pattern, std::vector<uint8_t>& bytes, std::vector<bool>& mask)
{
    bytes.clear(); mask.clear();
    for (const char* p = pattern; *p; )
    {
        while (*p == ' ') p++;
        if (!*p) break;
        if (*p == '?') { bytes.push_back(0); mask.push_back(false); while (*p == '?') p++; }
        else { bytes.push_back((uint8_t)strtoul(p, nullptr, 16)); mask.push_back(true); while (*p && *p != ' ') p++; }
    }
}

// 内存区域
struct 扫描区域 { uintptr_t base; size_t size; };

// 批量扫描线程参数
struct 批量扫描参数 {
    const std::vector<扫描区域>* 区域;
    volatile LONG* 游标;          // 共享原子游标: 所有线程从此抢下一个区域索引(动态负载均衡)
    std::vector<BatchPattern>* 特征表;
};

static DWORD WINAPI 批量扫描线程(LPVOID 参数)
{
    批量扫描参数* arg = (批量扫描参数*)参数;
    const auto& 区域 = *arg->区域;
    auto& 表 = *arg->特征表;
    HANDLE hSelf = GetCurrentProcess();
    size_t 区域数 = 区域.size();

    const size_t WIN = 0x400000;          // 4MB 固定窗口(buffer 不随区域大小膨胀)
    const size_t OV  = 0x100;             // 窗口重叠(特征码 < 0x100 字节, 防跨块漏匹配)
    std::vector<uint8_t> buf(WIN);

    for (;;)
    {
        // 动态取下一个区域: 大区域被某线程占住时, 其他线程继续抢小区域, 吃满全部核心
        LONG ri = InterlockedIncrement(arg->游标) - 1;
        if ((size_t)ri >= 区域数) break;
        size_t r = (size_t)ri;

        uintptr_t rs = 区域[r].base;
        size_t rsz = 区域[r].size;
        if (rsz == 0) continue;

        for (size_t off = 0; off < rsz; )
        {
            size_t want = rsz - off;
            if (want > WIN) want = WIN;
            SIZE_T got = 0;
            ReadProcessMemory(hSelf, (LPCVOID)(rs + off), buf.data(), want, &got);
            if (got == 0)
            {
                // 该块不可读(中间有坏页): 跳过一页继续, 不要 break(否则漏掉后面可读部分)
                off += 0x1000;
                continue;
            }

            const uint8_t* B = buf.data();
            size_t cs = got;
            uintptr_t blockBase = rs + off;
            for (size_t pidx = 0; pidx < 表.size(); ++pidx)
            {
                BatchPattern* patp = &表[pidx];
                int pl = (int)patp->bytes.size();
                if (pl == 0 || (size_t)pl > cs) continue;
                const uint8_t* pb = patp->bytes.data();
                const uint8_t* mk = patp->maskB.data();
                const int* bad = patp->badChar;
                int lim = (int)cs - pl;

                int i = 0;
                while (i <= lim)
                {
                    int j = pl - 1;
                    while (j >= 0 && (!mk[j] || B[i + j] == pb[j]))
                        --j;
                    if (j < 0)
                    {
                        uintptr_t hit = blockBase + i;
                        LONG slot = InterlockedIncrement(&patp->hitCount) - 1;
                        if (slot < BATCH_MAX_HITS)
                            patp->hits[slot] = hit;
                        ++i;
                    }
                    else
                    {
                        int skip = j - bad[B[i + j]];
                        i += (skip > 1) ? skip : 1;
                    }
                }
            }

            // 前进基于实际读到的 got(不是固定 WIN!), 否则部分读取时会跳过未扫内存 → 漏匹配
            if (got >= rsz - off) break;          // 已到区域末
            if (got <= OV)        off += got;      // 极小块, 不留重叠避免死循环
            else                  off += got - OV; // 留重叠防跨块漏匹配
        }
    }
    return 0;
}

// 批量扫描入口: 多线程扫全进程内存, 填充每个特征码的 results(支持任意多个命中)
static void 批量扫描全内存(std::vector<BatchPattern>& 表)
{
    // 解析所有特征码, 清空旧结果, 预构建 BM 坏字符表
    for (auto& p : 表)
    {
        解析特征码(p.pattern.c_str(), p.bytes, p.mask);
        p.result = 0; p.result2 = 0; p.hitCount = 0; p.results.clear();

        // mask 的 uint8 副本(供 __try 内零拷贝匹配使用, 避免 vector<bool> proxy)
        p.maskB.resize(p.mask.size());
        for (size_t k = 0; k < p.mask.size(); ++k) p.maskB[k] = p.mask[k] ? 1 : 0;

        // BM 坏字符表: 默认跳距 = -1(失配字节不在模式中, 可整体跳过 j+1)
        // badChar[c] = 字节 c 在模式中最后出现的位置(只统计非通配位)
        // 通配位会破坏坏字符假设, 故把"最后一个通配位"之前的所有字节跳距钳到最多到该通配位
        for (int c = 0; c < 256; ++c) p.badChar[c] = -1;
        p.lastWild = -1;
        int pl = (int)p.bytes.size();
        for (int k = 0; k < pl; ++k)
        {
            if (p.mask[k]) p.badChar[p.bytes[k]] = k;
            else           p.lastWild = k;   // 记录最后一个通配位
        }
        // 有通配位时, 为保证不漏匹配, 让所有坏字符跳距不超过"末尾到最后通配位"的安全距离:
        // 即把 badChar 中小于 lastWild 的位置统一视为 lastWild(等价于从该处重新比对)
        if (p.lastWild >= 0)
            for (int c = 0; c < 256; ++c)
                if (p.badChar[c] < p.lastWild) p.badChar[c] = p.lastWild;
    }

    // CE 默认扫描范围对齐:
    //  - 排除 MEM_IMAGE(模块代码/数据段)和 MEM_MAPPED(共享/文件映射)
    //  - 排除 PAGE_GUARD / PAGE_NOACCESS / 不可读页
    //  - 跳过 < 0x1000 字节的碎片区域(线程栈碎片/小堆块)
    SYSTEM_INFO si; GetSystemInfo(&si);
    uintptr_t addr = (uintptr_t)si.lpMinimumApplicationAddress;
    uintptr_t maxAddr = (uintptr_t)si.lpMaximumApplicationAddress;
    std::vector<扫描区域> 区域;
    MEMORY_BASIC_INFORMATION mbi;
    while (addr < maxAddr)
    {
        if (!VirtualQuery((void*)addr, &mbi, sizeof(mbi))) { addr += 0x1000; continue; }
        bool ok = (mbi.State == MEM_COMMIT) &&
            (mbi.Protect & (PAGE_READONLY | PAGE_EXECUTE_READ)) &&   // 只扫只读(正确数据在此)
            !(mbi.Protect & (PAGE_READWRITE | PAGE_WRITECOPY |      // 排除可写(垃圾命中来源)
                            PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) &&
            !(mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) &&
            (mbi.Type == MEM_PRIVATE);
        if (!ok) { addr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize; continue; }
        // 跳过碎片区域: 区域太小装不下任何特征码(所有特征码 < 256 字节, 留余量)
        if (mbi.RegionSize < 0x1000) { addr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize; continue; }
        区域.push_back({ (uintptr_t)mbi.BaseAddress, mbi.RegionSize });
        addr = (uintptr_t)mbi.BaseAddress + mbi.RegionSize;
    }
    if (区域.empty()) return;

    // 多线程: 所有线程共享一个原子游标, 动态抢区域(负载均衡, 吃满全部核心)
    int 线程数 = (int)si.dwNumberOfProcessors;
    if (线程数 < 2) 线程数 = 2;
    if (线程数 > 16) 线程数 = 16;

    volatile LONG 游标 = 0;   // 共享游标, 所有线程从这里抢下一个区域索引
    std::vector<HANDLE> 句柄;
    std::vector<批量扫描参数*> 参数表;
    for (int t = 0; t < 线程数; ++t)
    {
        批量扫描参数* a = new 批量扫描参数();
        a->区域 = &区域; a->特征表 = &表;
        a->游标 = &游标;
        参数表.push_back(a);
        HANDLE h = CreateThread(nullptr, 0, 批量扫描线程, a, 0, nullptr);
        if (h) 句柄.push_back(h);
        else { 批量扫描线程(a); }  // 创建失败则同步执行
    }
    if (!句柄.empty())
        WaitForMultipleObjects((DWORD)句柄.size(), 句柄.data(), TRUE, INFINITE);
    for (HANDLE h : 句柄) CloseHandle(h);

    // 全部线程结束后, 主线程统一处理每个特征码的 hits 数组 → 排序去重 → 校验有效性 → 填入 results
    // 此时无任何线程在写, 不存在竞态
    for (auto& pat : 表)
    {
        int n = (int)pat.hitCount;
        if (n > BATCH_MAX_HITS) n = BATCH_MAX_HITS;
        std::vector<uintptr_t> merged(pat.hits, pat.hits + n);
        std::sort(merged.begin(), merged.end());
        merged.erase(std::unique(merged.begin(), merged.end()), merged.end());
        // 过滤假阳性: 整个传感器结构(0x2C字节)必须落在可读的已提交区域内(目标是只读动态内存,不要求可写)
        std::vector<uintptr_t> valid;
        for (uintptr_t h : merged)
            if (内存区间有效(h, 0x2C, false)) valid.push_back(h);
        pat.results = std::move(valid);
        // 兼容旧字段: result/result2 取前两个
        pat.result  = pat.results.size() > 0 ? pat.results[0] : 0;
        pat.result2 = pat.results.size() > 1 ? pat.results[1] : 0;
    }

    for (auto* a : 参数表) delete a;
}

static uintptr_t ResolveRIP(uintptr_t instrAddr, int offsetPos, int instrLen)
{
    int32_t rel = *(int32_t*)(instrAddr + offsetPos);
    return instrAddr + instrLen + rel;
}

static uintptr_t FindGameBasePtr(uintptr_t moduleBase, size_t moduleSize)
{
    uintptr_t match = PatternScan(moduleBase, moduleSize, SIG_GAME_BASE);
    if (!match) { Log("[GameBase] Game base sig not found"); return 0; }
    Log("[GameBase] Game base sig at 0x%llX", match);
    uintptr_t ptr = ResolveRIP(match, 3, 7);
    Log("[GameBase] Game base ptr addr: 0x%llX", ptr);
    return ptr;
}
static bool EnsureGameBase(uintptr_t moduleBase, size_t moduleSize)
{
    if (g_gameBaseScanDone) return g_gameBaseScanOk;
    g_gameBaseScanDone = true;
    g_gameBasePtr = FindGameBasePtr(moduleBase, moduleSize);
    g_gameBaseScanOk = (g_gameBasePtr != 0);
    return g_gameBaseScanOk;
}


// Write to game memory (same process, handles page protection)
static bool WriteGameMemory(void* dst, const void* src, size_t size)
{
    if (!dst || !src || !size) return false;
    // 登记原始属性: 本函数自己捕获的 oldProtect 可能已经被之前的 写字节数组 改成 RWX 了,
    // 靠它还原等于还原成 RWX。登记表存的是"第一次被改之前"的真属性。
    记录页保护((uintptr_t)dst, size);
    DWORD oldProtect;
    if (VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtect))
    {
        bool ok = true;
        __try { memcpy(dst, src, size); }            // 兜底: 地址可能在校验后失效(TOCTOU)
        __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
        FlushInstructionCache(GetCurrentProcess(), dst, size);
        VirtualProtect(dst, size, oldProtect, &oldProtect);
        return ok;
    }
    HANDLE hProc = GetCurrentProcess();
    if (WriteProcessMemory(hProc, dst, src, size, nullptr))
    {
        FlushInstructionCache(hProc, dst, size);
        return true;
    }
    return false;
}

//超级hook
// ============================================================
// 通用超级Hook (进程内版, 等价于易语言"超级Hook.开始Hook_64")
// 一次 hook 任意地址, 自动把完整寄存器上下文(GPR+RFLAGS+XMM0~15)
// 抓进结构体传给 C++ 回调; 回调可修改结构体内的寄存器值来影响原逻辑。
// 用法:
//   void 我的回调(超级Hook上下文* ctx) { float v = ctx->xmm0.f[0]; ctx->rax = 0; }
//   int id = 开始Hook_64(原地址, 我的回调);   // 失败返回 -1
//   结束Hook_64(id);                          // 卸载
// ============================================================

#pragma pack(push, 1)
// 128 位 XMM 寄存器, 可按不同类型读取同一份数据
union 超级XMM {
    float    f[4];     // 4 个单精度 (movss/movups 浮点常用 f[0])
    double   d[2];     // 2 个双精度 (movsd 常用 d[0])
    uint32_t u32[4];
    uint64_t u64[2];
    uint8_t  bytes[16];
};

// 寄存器快照。stub 把寄存器存进来传给回调, 回调返回后再从这里恢复。
// 字段顺序 = stub 压栈顺序, 改动须同步 stub 汇编, 不要随意调整。
struct 超级Hook上下文 {
    // 通用寄存器 (rsp 为命中 hook 那一刻的真实栈指针)
    uint64_t rax, rcx, rdx, rbx, rsp, rbp, rsi, rdi;
    uint64_t r8, r9, r10, r11, r12, r13, r14, r15;
    uint64_t rflags;
    // 浮点/向量寄存器
    超级XMM xmm0, xmm1, xmm2,  xmm3,  xmm4,  xmm5,  xmm6,  xmm7;
    超级XMM xmm8, xmm9, xmm10, xmm11, xmm12, xmm13, xmm14, xmm15;
    // hook 触发点的原始地址 (回调可据此区分多个 hook)
    uint64_t hook地址;
};
#pragma pack(pop)

typedef void(*超级Hook回调)(超级Hook上下文* ctx);

// stub 保存/恢复的 XMM 数量。16 = 全部 xmm0~15 都保存恢复, 最稳妥通用。
// (xmm8~15 虽是 Win64 非易失寄存器、回调本不会破坏, 但全存可让回调放心读写任意 xmm,
//  代价仅是 hook 命中时多跑十几条指令, 不影响游戏性能。)
static const int 超级Hook_XMM数量 = 16;

// 单个 hook 的内部记录 (卸载时还原现场)
struct 超级Hook记录 {
    uintptr_t  原地址 = 0;        // 被 hook 的指令地址
    uintptr_t  stub = 0;          // 分配的 stub 内存
    超级Hook回调 回调 = nullptr;
    int        覆盖长度 = 0;      // 被 jmp 覆盖的字节数 (>=5, 完整指令边界)
    BYTE       原始字节[32] = {}; // 卸载时写回
    bool       已用 = false;
};

static std::vector<超级Hook记录> g_超级Hook表;

// ---- stub 机器码 emit 辅助 (基址寄存器固定为 rax, 即 ctx 指针) ----
static void _h_app4(std::vector<BYTE>& v, uint32_t x) { for (int i = 0; i < 4; i++) v.push_back((BYTE)(x >> (i * 8))); }
static void _h_app8(std::vector<BYTE>& v, uint64_t x) { for (int i = 0; i < 8; i++) v.push_back((BYTE)(x >> (i * 8))); }
// mov [rax+disp], reg64    (reg = 0..15: rax,rcx,rdx,rbx,rsp,rbp,rsi,rdi,r8..r15)
static void _h_store_gpr(std::vector<BYTE>& v, int reg, int32_t disp) {
    v.push_back(0x48 | ((reg >= 8) ? 0x04 : 0x00)); v.push_back(0x89); int r3 = reg & 7;
    if (disp >= -128 && disp <= 127) { v.push_back((BYTE)(0x40 | (r3 << 3))); v.push_back((BYTE)disp); }
    else { v.push_back((BYTE)(0x80 | (r3 << 3))); _h_app4(v, (uint32_t)disp); }
}
// mov reg64, [rax+disp]
static void _h_load_gpr(std::vector<BYTE>& v, int reg, int32_t disp) {
    v.push_back(0x48 | ((reg >= 8) ? 0x04 : 0x00)); v.push_back(0x8B); int r3 = reg & 7;
    if (disp >= -128 && disp <= 127) { v.push_back((BYTE)(0x40 | (r3 << 3))); v.push_back((BYTE)disp); }
    else { v.push_back((BYTE)(0x80 | (r3 << 3))); _h_app4(v, (uint32_t)disp); }
}
// movups [rax+disp], xmm   (x = 0..15)  -- disp 恒 >127, 用 disp32
static void _h_store_xmm(std::vector<BYTE>& v, int x, int32_t disp) {
    if (x >= 8) v.push_back(0x44); v.push_back(0x0F); v.push_back(0x11);
    v.push_back((BYTE)(0x80 | ((x & 7) << 3))); _h_app4(v, (uint32_t)disp);
}
// movups xmm, [rax+disp]
static void _h_load_xmm(std::vector<BYTE>& v, int x, int32_t disp) {
    if (x >= 8) v.push_back(0x44); v.push_back(0x0F); v.push_back(0x10);
    v.push_back((BYTE)(0x80 | ((x & 7) << 3))); _h_app4(v, (uint32_t)disp);
}

// 安装一个超级Hook。成功返回 hookID(>=0), 失败返回 -1。
// 原地址: 要 hook 的指令地址(进程内绝对地址)。 回调: 命中时调用, 可读写 ctx 改寄存器。
static int 开始Hook_64(uintptr_t 原地址, 超级Hook回调 回调)
{
    if (!原地址 || !回调) { Log("[超级Hook] 参数无效"); return -1; }

    // 1) 用 hde64 累加指令长度, 直到覆盖 >=5 字节(jmp rel32 所需), 保证落在完整指令边界
    int 覆盖长度 = 0;
    while (覆盖长度 < 5) {
        hde64s hs;
        unsigned int len = hde64_disasm((const void*)(原地址 + 覆盖长度), &hs);
        if (hs.flags & F_ERROR) { Log("[超级Hook] 反汇编失败 @0x%llX", 原地址); return -1; }
        // 被偷的指令若是相对跳转/调用或 RIP 相对寻址, 复制到 stub 会错位 → 拒绝(避免静默崩溃)
        if (hs.flags & F_RELATIVE) { Log("[超级Hook] 目标含相对跳转, 暂不支持 @0x%llX", 原地址); return -1; }
        if ((hs.flags & F_MODRM) && hs.modrm_mod == 0 && hs.modrm_rm == 5) { Log("[超级Hook] 目标含RIP相对寻址, 暂不支持 @0x%llX", 原地址); return -1; }
        覆盖长度 += (int)len;
        if (覆盖长度 > 24) { Log("[超级Hook] 覆盖长度异常 @0x%llX", 原地址); return -1; }
    }

    // 2) 在 hook 地址附近申请内存。
    //    布局: [stub代码 在块首 0x000] [ctx结构体在 0x400] [0x590起全是空闲, 可自由写偏移/scratch]
    //    代码放块首 → jmp 目标 = 干净的块基址(...0000); ctx 放高处, 下方留大片连续空闲内存。
    //    注: VirtualAlloc 提交粒度=4KB一页, 故实际就是一整页, 空闲区随便用; 不够就把 0x1000 调大。
    const uintptr_t 数据偏移 = 0x400;                  // 代码区上限(实测代码约0x210字节, 留到0x400 够用且整齐)
    uintptr_t 内存 = 申请内存(0x1000, 原地址);          // 整页: [代码][ctx][空闲scratch]
    if (!内存) { Log("[超级Hook] 申请stub失败"); return -1; }
    uintptr_t stub = 内存;                              // 代码在块首, jmp 目标 = 基址(干净)
    uintptr_t ctx地址 = 内存 + 数据偏移;                // ctx 存到 +0x400, 其后(+0x590起)全是空闲内存
    // 校验 stub 与 hook 点的相对距离, 超出 rel32 范围则放弃 (否则 jmp 会跳飞)
    {
        int64_t diff = (int64_t)stub - (int64_t)(原地址 + 5);
        if (diff > 0x7FFFFFFF || diff < -0x80000000LL) { Log("[超级Hook] stub距离超过2GB, 放弃 @0x%llX", 原地址); return -1; }
    }

    // 3) 构建 stub 机器码: 存全部寄存器→调回调→恢复寄存器→执行原指令→跳回
    std::vector<BYTE> code;
    code.push_back(0x50);                              // push rax (暂存原rax)
    code.push_back(0x48); code.push_back(0xB8); _h_app8(code, (uint64_t)ctx地址); // movabs rax, ctx
    int 通用[] = { 1,2,3,5,6,7,8,9,10,11,12,13,14,15 };// 除 rax/rsp 外的通用寄存器
    for (int r : 通用) _h_store_gpr(code, r, r * 8);
    code.insert(code.end(), { 0x48,0x8B,0x0C,0x24 });  // mov rcx,[rsp]  (原rax)
    _h_store_gpr(code, 1, 0x00);                       // ctx->rax = 原rax
    code.insert(code.end(), { 0x48,0x8D,0x4C,0x24,0x08 });// lea rcx,[rsp+8] (命中时真实rsp)
    _h_store_gpr(code, 1, 0x20);                       // ctx->rsp
    code.push_back(0x9C); code.push_back(0x59);        // pushfq; pop rcx
    _h_store_gpr(code, 1, 0x80);                       // ctx->rflags
    for (int x = 0; x < 超级Hook_XMM数量; x++) _h_store_xmm(code, x, 0x88 + x * 16);
    code.push_back(0x48); code.push_back(0xB9); _h_app8(code, (uint64_t)原地址); // movabs rcx, 原地址
    _h_store_gpr(code, 1, 0x188);                      // ctx->hook地址
    // 调回调 (Win64: rcx=ctx, 栈16对齐+32影子空间)
    code.insert(code.end(), { 0x48,0x89,0xC1 });       // mov rcx,rax
    code.insert(code.end(), { 0x48,0x89,0xE6 });       // mov rsi,rsp  (rsi 调用方保留)
    code.insert(code.end(), { 0x48,0x83,0xE4,0xF0 });  // and rsp,-16
    code.insert(code.end(), { 0x48,0x83,0xEC,0x20 });  // sub rsp,32
    code.push_back(0x48); code.push_back(0xB8); _h_app8(code, (uint64_t)回调); // movabs rax,回调
    code.insert(code.end(), { 0xFF,0xD0 });            // call rax
    code.insert(code.end(), { 0x48,0x89,0xF4 });       // mov rsp,rsi
    code.push_back(0x48); code.push_back(0xB8); _h_app8(code, (uint64_t)ctx地址); // movabs rax,ctx
    // 恢复寄存器 (xmm 全部, 通用除 rax/rcx/rsp)
    for (int x = 0; x < 超级Hook_XMM数量; x++) _h_load_xmm(code, x, 0x88 + x * 16);
    int 恢复[] = { 2,3,5,6,7,8,9,10,11,12,13,14,15 };
    for (int r : 恢复) _h_load_gpr(code, r, r * 8);
    // 末尾: rax/rcx/rflags (rflags 必须最后恢复, 之后只用不影响标志位的 pop)
    _h_load_gpr(code, 1, 0x00);                        // mov rcx, ctx->rax (最终rax)
    code.insert(code.end(), { 0x48,0x89,0x0C,0x24 });  // mov [rsp],rcx  (写回压栈槽)
    _h_load_gpr(code, 1, 0x08);                        // mov rcx, ctx->rcx (最终rcx)
    code.insert(code.end(), { 0xFF,0xB0,0x80,0x00,0x00,0x00 }); // push qword[rax+0x80] (rflags)
    code.push_back(0x9D);                              // popfq
    code.push_back(0x58);                              // pop rax (最终rax, rsp归位)
    // 执行被覆盖的原指令(原样拷贝), 再跳回 原地址+覆盖长度
    for (int i = 0; i < 覆盖长度; i++) code.push_back(*(BYTE*)(原地址 + i));
    code.insert(code.end(), { 0xFF,0x25,0x00,0x00,0x00,0x00 }); // jmp qword[rip+0]
    _h_app8(code, (uint64_t)(原地址 + 覆盖长度));

    if (code.size() > 数据偏移) { Log("[超级Hook] stub代码过长(%zu字节), 撞入ctx区", code.size()); return -1; }

    // 4) 初始化 ctx 缓冲清零, 写入 stub 代码
    {
        std::vector<BYTE> 零(sizeof(超级Hook上下文), 0);
        WriteGameMemory((void*)ctx地址, 零.data(), 零.size());
    }
    WriteGameMemory((void*)stub, code.data(), code.size());

    // 5) 在原地址写 5 字节 jmp rel32 -> stub, 多余字节补 NOP
    超级Hook记录 rec;
    rec.原地址 = 原地址; rec.stub = stub; rec.回调 = 回调; rec.覆盖长度 = 覆盖长度;
    memcpy(rec.原始字节, (void*)原地址, 覆盖长度);
    rec.已用 = true;

    挂起其他线程();
    std::vector<BYTE> 补丁(覆盖长度, 0x90);             // 先全填 NOP
    补丁[0] = 0xE9;
    int32_t rel = (int32_t)(stub - (原地址 + 5));
    memcpy(&补丁[1], &rel, 4);
    WriteGameMemory((void*)原地址, 补丁.data(), 补丁.size());
    恢复其他线程();

    // 6) 登记, 复用空槽位
    int id = -1;
    for (size_t i = 0; i < g_超级Hook表.size(); i++) if (!g_超级Hook表[i].已用) { g_超级Hook表[i] = rec; id = (int)i; break; }
    if (id < 0) { g_超级Hook表.push_back(rec); id = (int)g_超级Hook表.size() - 1; }
    Log("[超级Hook] 安装成功 id=%d @0x%llX 覆盖=%d字节 stub=0x%llX", id, 原地址, 覆盖长度, stub);
    return id;
}

// 卸载超级Hook(还原原始字节)。
static void 结束Hook_64(int hookID)
{
    if (hookID < 0 || hookID >= (int)g_超级Hook表.size()) return;
    超级Hook记录& rec = g_超级Hook表[hookID];
    if (!rec.已用) return;
    挂起其他线程();
    WriteGameMemory((void*)rec.原地址, rec.原始字节, rec.覆盖长度);
    还原页保护(rec.原地址, rec.覆盖长度);   // 字节还原了, 页保护属性也要还原
    恢复其他线程();
    rec.已用 = false;
    Log("[超级Hook] 已卸载 id=%d @0x%llX", hookID, rec.原地址);
}