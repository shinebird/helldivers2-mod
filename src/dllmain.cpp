#include "../头文件.h"


// 注入后自动预加载: 在独立后台线程执行, 不卡渲染。
// 读配置, 若开了"启动时自动加载", 则重试式调用 Apply预加载 (等游戏资源系统就绪)。
static DWORD WINAPI 预加载_自动加载线程(LPVOID)
{
    Load预加载Config();
    if (!g_preloadAutoLoadOnStart) return 0;   // 没开自动加载就不做

    // 等游戏资源系统就绪 (loader 特征码扫得到), 最多重试 ~60 秒
    for (int i = 0; i < 60; i++) {
        if (预加载_初始化() && g_预加载Loader) {
            int n = Apply预加载();
            g_preloadCnt_All = n;
            Log("[预加载] 注入后自动加载完成, 共 %d 个包", n);
            return 0;
        }
        Sleep(1000);   // 资源系统还没起来, 等 1 秒重试
    }
    Log("[预加载] 自动加载超时: 资源系统未就绪");
    return 0;
}

static DWORD WINAPI MainThread(LPVOID)
{
    //初始化调试控制台();


    Log("DLL loaded (DX11/DX12 auto-detect)");

    HWND hGameWnd = nullptr;
    while (!hGameWnd) { hGameWnd = FindWindowW(nullptr, g_szGameWindow); if (!hGameWnd) Sleep(3000); }

    Game模块 = reinterpret_cast<ULONG64>(GetModuleHandleW(L"game.dll"));
    游戏主模块 = reinterpret_cast<ULONG64>(GetModuleHandleW(L"helldivers2.exe"));

    // === 注入器授权校验 ===
    // 注入器会在 game.dll+0xA10 写入 4 字节 1。读到 1 才继续, 否则装死(不装任何 hook)。
    // 地址用 模块基址+偏移 (ASLR 下绝对地址每次变, 偏移固定)。__try 防地址意外失效导致崩溃。
    {
        bool 授权通过 = false;
        for (int i = 0; i < 50 && Game模块; i++)   // 最多等 5 秒, 覆盖注入器"注入完到写暗号"的时间差
        {
            uint32_t v = 0;
            __try { v = *(volatile uint32_t*)(Game模块 + 0xA10); }
            __except (EXCEPTION_EXECUTE_HANDLER) { v = 0; }
            if (v == 1) { 授权通过 = true; break; }
            Sleep(100);
        }
        if (!授权通过) return 0;   // 未授权(裸 DLL 被通用注入器加载): 什么都不做, 安静退出
    }

    安装准星Hook();
    安装人物Hook();

    InstallHooks();

    安装战备键盘钩子();   // 自动战备: 低级键盘钩子, 拦触发键 + 搓码

    hd2::bc_init();

    // 注入后自动预加载 (后台线程, 不卡)
    { HANDLE h = CreateThread(nullptr, 0, 预加载_自动加载线程, nullptr, 0, nullptr); if (h) CloseHandle(h); }

    while (!GetAsyncKeyState(VK_END)) Sleep(100);

    卸载战备键盘钩子();
    hd2::bc_shutdown();
    卸载准星Hook();
    卸载人物Hook();
    Cleanup();
    FreeLibraryAndExitThread(g_hModule, 0);
    return 0;
}



BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReason, LPVOID)
{
    if (dwReason == DLL_PROCESS_ATTACH)
    {
        g_hModule = hModule;
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
    }
    return TRUE;
}
