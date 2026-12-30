#pragma once
#pragma once

typedef HRESULT(WINAPI* fnPresent1)(IDXGISwapChain1*, UINT, UINT, const DXGI_PRESENT_PARAMETERS*);
typedef HRESULT(WINAPI* fnResizeBuffers)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
typedef void(WINAPI* fnExecuteCommandLists)(ID3D12CommandQueue*, UINT, ID3D12CommandList* const*);

/* Globals */
static HMODULE g_hModule = nullptr;

static fnPresent1            g_oPresent1 = nullptr;
static fnResizeBuffers       g_oResizeBuffers = nullptr;
static fnExecuteCommandLists g_oExecCmdLists = nullptr;

/* DX11 native mode */
typedef HRESULT(WINAPI* fnPresent)(IDXGISwapChain*, UINT, UINT);
static fnPresent g_oPresent = nullptr;
static bool g_bUseDX12 = true; // auto-detected at hook install time
static int  g_activeHook = 0; // 0=none, 1=hkPresent, 2=hkPresent1 — only the owner renders

// 卸载进行中标志: 一旦置位, hkWndProc/hkPresent 立即放行原始路径, 不再碰 ImGui,
// 避免卸载销毁 ImGui 上下文时, 窗口/渲染线程并发访问已销毁对象导致偶发崩溃。
static volatile bool g_bShuttingDown = false;

static ID3D12CommandQueue* g_pCommandQueue = nullptr;

static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;
static ID3D11On12Device* g_p11On12 = nullptr;

static const int MAX_BACK_BUFFERS = 8;
static UINT g_nBufferCount = 0;
static ID3D11Resource* g_pWrappedBuffers[MAX_BACK_BUFFERS] = {};
static ID3D11RenderTargetView* g_pRenderTargets[MAX_BACK_BUFFERS] = {};

static const wchar_t* g_szGameWindow = L"HELLDIVERS\u2122 2";

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

static LRESULT WINAPI hkWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    // 卸载进行中: 不再碰 ImGui, 直接走原始 WndProc, 防止访问已销毁的 ImGui 上下文
    if (g_bShuttingDown)
        return CallWindowProcW(g_oWndProc, hWnd, msg, wParam, lParam);

    if (msg == WM_KEYDOWN && wParam == (WPARAM)g_菜单热键 && !(lParam & (1ull << 30)))
        g_bShowMenu = !g_bShowMenu;

    // ImGui 始终接收消息以维护内部状态 (键鼠状态、IME、字符消息等)
    ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam);

    // 菜单可见时屏蔽所有"会被游戏当成操作"的输入消息, 防止透传到游戏
    if (g_bShowMenu)
    {
        switch (msg)
        {
        // 键盘
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP:
        case WM_CHAR:
        case WM_SYSCHAR:
        case WM_DEADCHAR:
        case WM_UNICHAR:
        // 鼠标按键
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
        case WM_MBUTTONDBLCLK:
        case WM_XBUTTONDOWN:
        case WM_XBUTTONUP:
        case WM_XBUTTONDBLCLK:
        // 鼠标移动 / 滚轮
        case WM_MOUSEMOVE:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
        // RawInput (游戏可能也通过 WndProc 路径接收)
        case WM_INPUT:
            return 0;  // 直接吞掉, 不传给游戏
        default:
            break;
        }
    }

    return CallWindowProcW(g_oWndProc, hWnd, msg, wParam, lParam);
}

/* Render targets */
static void CreateRenderTargets(IDXGISwapChain* pSwapChain)
{
    for (UINT i = 0; i < g_nBufferCount; i++)
    {
        ID3D12Resource* pBuf = nullptr;
        HRESULT hrGet = pSwapChain->GetBuffer(i, __uuidof(ID3D12Resource), (void**)&pBuf);
        if (FAILED(hrGet) || !pBuf) { Log("GetBuffer failed buf=%u hr=0x%08X", i, hrGet); continue; }

        D3D11_RESOURCE_FLAGS flags = { D3D11_BIND_RENDER_TARGET };
        HRESULT hrWrap = g_p11On12->CreateWrappedResource(pBuf, &flags,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT,
            __uuidof(ID3D11Resource), (void**)&g_pWrappedBuffers[i]);
        pBuf->Release();

        if (FAILED(hrWrap) || !g_pWrappedBuffers[i])
        {
            Log("CreateWrappedResource failed buf=%u hr=0x%08X (HDR/4K format unsupported?)", i, hrWrap);
            g_pWrappedBuffers[i] = nullptr;
            g_pRenderTargets[i] = nullptr;
            continue;
        }

        HRESULT hrRTV = g_pDevice->CreateRenderTargetView(g_pWrappedBuffers[i], nullptr, &g_pRenderTargets[i]);
        if (FAILED(hrRTV) || !g_pRenderTargets[i])
        {
            Log("CreateRenderTargetView failed buf=%u hr=0x%08X", i, hrRTV);
            g_pWrappedBuffers[i]->Release();
            g_pWrappedBuffers[i] = nullptr;
            g_pRenderTargets[i] = nullptr;
        }
    }
}

static void CleanupRenderTargets()
{
    for (UINT i = 0; i < MAX_BACK_BUFFERS; i++)
    {
        if (g_pRenderTargets[i]) { g_pRenderTargets[i]->Release();  g_pRenderTargets[i] = nullptr; }
        if (g_pWrappedBuffers[i]) { g_pWrappedBuffers[i]->Release(); g_pWrappedBuffers[i] = nullptr; }
    }
}

/* Shared ImGui context / font / style setup (called by both DX11 and DX12 init) */
// 应用自定义"BOX"主题 (与原配色一致)
static void Apply自定义主题()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.08f, 0.12f, g_菜单背景透明度);
    c[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.12f, 0.20f, 1.00f);
    c[ImGuiCol_TitleBgActive] = ImVec4(0.15f, 0.18f, 0.30f, 1.00f);
    c[ImGuiCol_Border] = ImVec4(0.30f, 0.35f, 0.50f, 0.50f);
    c[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.14f, 0.20f, 1.00f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.22f, 0.30f, 1.00f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.28f, 0.38f, 1.00f);
    c[ImGuiCol_Button] = ImVec4(0.18f, 0.22f, 0.35f, 1.00f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.30f, 0.48f, 1.00f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.30f, 0.36f, 0.56f, 1.00f);
    c[ImGuiCol_Header] = ImVec4(0.18f, 0.22f, 0.35f, 1.00f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.30f, 0.48f, 1.00f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.30f, 0.36f, 0.56f, 1.00f);
    c[ImGuiCol_CheckMark] = ImVec4(0.45f, 0.65f, 1.00f, 1.00f);
    c[ImGuiCol_SliderGrab] = ImVec4(0.35f, 0.50f, 0.85f, 1.00f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.45f, 0.60f, 0.95f, 1.00f);
    c[ImGuiCol_Separator] = ImVec4(0.25f, 0.30f, 0.42f, 0.50f);
    c[ImGuiCol_Text] = ImVec4(0.90f, 0.92f, 0.96f, 1.00f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.45f, 0.48f, 0.55f, 1.00f);
}

// 应用"自选色板"主题: 基于自定义主题, 但用 g_菜单自选颜色 派生强调色
static void Apply自选主题()
{
    Apply自定义主题();
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* c = style.Colors;
    ImVec4 main = g_菜单自选颜色;
    auto mix = [](ImVec4 base, float r, float g, float b, float w) {
        return ImVec4(base.x * (1 - w) + r * w, base.y * (1 - w) + g * w, base.z * (1 - w) + b * w, base.w);
    };
    c[ImGuiCol_TitleBgActive]    = ImVec4(main.x * 0.5f, main.y * 0.5f, main.z * 0.5f, 1.0f);
    c[ImGuiCol_FrameBgHovered]   = ImVec4(main.x * 0.4f, main.y * 0.4f, main.z * 0.4f, 1.0f);
    c[ImGuiCol_FrameBgActive]    = ImVec4(main.x * 0.6f, main.y * 0.6f, main.z * 0.6f, 1.0f);
    c[ImGuiCol_Button]           = ImVec4(main.x * 0.5f, main.y * 0.5f, main.z * 0.5f, 1.0f);
    c[ImGuiCol_ButtonHovered]    = ImVec4(main.x * 0.7f, main.y * 0.7f, main.z * 0.7f, 1.0f);
    c[ImGuiCol_ButtonActive]     = main;
    c[ImGuiCol_Header]           = ImVec4(main.x * 0.5f, main.y * 0.5f, main.z * 0.5f, 1.0f);
    c[ImGuiCol_HeaderHovered]    = ImVec4(main.x * 0.7f, main.y * 0.7f, main.z * 0.7f, 1.0f);
    c[ImGuiCol_HeaderActive]     = main;
    c[ImGuiCol_CheckMark]        = main;
    c[ImGuiCol_SliderGrab]       = main;
    c[ImGuiCol_SliderGrabActive] = ImVec4(main.x * 1.2f, main.y * 1.2f, main.z * 1.2f, 1.0f);
    c[ImGuiCol_TabActive]        = main;
    c[ImGuiCol_TabHovered]       = ImVec4(main.x * 1.1f, main.y * 1.1f, main.z * 1.1f, 1.0f);
    (void)mix; // 保留 lambda 可扩展
}

// 实时切换主题 (在每帧 NewFrame 后调用即可)
static void Apply菜单主题()
{
    switch (g_菜单主题)
    {
    case 1: ImGui::StyleColorsDark();    break;
    case 2: ImGui::StyleColorsLight();   break;
    case 3: ImGui::StyleColorsClassic(); break;
    case 4: Apply自选主题();             break;
    default: Apply自定义主题();          break;
    }
    // 不论主题, 始终覆盖 WindowBg 的 alpha 应用到当前的"背景透明度"
    ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w = g_菜单背景透明度;
    // 始终覆盖默认文字颜色 (TextColored 用 PushStyleColor 不受影响, 仍保留预设彩色)
    ImGui::GetStyle().Colors[ImGuiCol_Text] = g_菜单字体颜色;
}

static void SetupImGuiContext()
{
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    // imgui.ini(窗口大小/位置)交给 ImGui 默认管理, 写到游戏工作目录, 不自定义路径
    // 关键: 让 imgui 后端永远不调 SetCursor() — 否则它每帧根据 MouseDrawCursor
    // 反复 Set 系统光标, 跟游戏自己的光标管理打架, 导致菜单隐藏后系统光标闪烁
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

    const char* fontPaths[] = { "C:\\Windows\\Fonts\\msyh.ttc", "C:\\Windows\\Fonts\\msyh.ttf", "C:\\Windows\\Fonts\\simhei.ttf" };
    for (int i = 0; i < 3; i++)
    {
        if (GetFileAttributesA(fontPaths[i]) != INVALID_FILE_ATTRIBUTES)
        {
            io.Fonts->AddFontFromFileTTF(fontPaths[i], 16.0f, nullptr, io.Fonts->GetGlyphRangesChineseFull()); break;
        }
    }

    // 合并图标字体 (Segoe MDL2 Assets, 系统自带) — 仅用于云配置列表的下载/点赞图标。
    // 图标在 Unicode 私用区: 下载 0xE896, 心形 0xEB51。MergeMode 合并到上面的中文主字体。
    {
        const char* iconFont = "C:\\Windows\\Fonts\\segmdl2.ttf";
        if (GetFileAttributesA(iconFont) != INVALID_FILE_ATTRIBUTES)
        {
            static const ImWchar iconRanges[] = { 0xE896, 0xE896, 0xEB51, 0xEB51, 0 };  // 须 static (ImGui 要求存活)
            ImFontConfig cfg; cfg.MergeMode = true; cfg.PixelSnapH = true;
            io.Fonts->AddFontFromFileTTF(iconFont, 16.0f, &cfg, iconRanges);
        }
    }

    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f; style.FrameRounding = 4.0f; style.GrabRounding = 4.0f;
    style.PopupRounding = 4.0f;  style.ScrollbarRounding = 4.0f;
    style.WindowPadding = ImVec2(12, 12); style.FramePadding = ImVec2(8, 4); style.ItemSpacing = ImVec2(8, 6);
    style.WindowBorderSize = 1.0f; style.FrameBorderSize = 0.0f; style.WindowTitleAlign = ImVec2(0.5f, 0.5f);

    // 注入时加载菜单外观配置: BOX\MenuTheme.ini 存在则读取, 不存在(首次运行)则立即写一份默认配置。
    // GetConfigDir() 会自动创建 BOX 文件夹。置已加载标志, 防止 Render菜单外观 重复加载覆盖运行时修改。
    if (!Load菜单外观Config())
        Save菜单外观Config();
    g_菜单主题已加载 = true;

    Apply自定义主题();
}

/* DX11 native: create render target from back buffer */
static void CreateRenderTargetDX11(IDXGISwapChain* pSwapChain)
{
    if (g_pRenderTargets[0]) { g_pRenderTargets[0]->Release(); g_pRenderTargets[0] = nullptr; }
    ID3D11Texture2D* pBackBuffer = nullptr;
    if (FAILED(pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer)) || !pBackBuffer)
        return;
    g_pDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_pRenderTargets[0]);
    pBackBuffer->Release();
}

/* Init ImGui (DX12 + D3D11On12) */
static bool InitImGui(IDXGISwapChain* pSwapChain)
{
    if (!g_pCommandQueue) return false;

    ID3D12Resource* pRes12 = nullptr;
    if (FAILED(pSwapChain->GetBuffer(0, __uuidof(ID3D12Resource), (void**)&pRes12)))
        return false;

    ID3D12Device* pD3D12Device = nullptr;
    pRes12->GetDevice(__uuidof(ID3D12Device), (void**)&pD3D12Device);
    pRes12->Release();
    if (!pD3D12Device) return false;

    IUnknown* ppQueues[] = { g_pCommandQueue };
    HRESULT hr = D3D11On12CreateDevice(pD3D12Device, 0, nullptr, 0, ppQueues, 1, 0,
        &g_pDevice, &g_pContext, nullptr);
    pD3D12Device->Release();
    if (FAILED(hr)) return false;

    g_pDevice->QueryInterface(__uuidof(ID3D11On12Device), (void**)&g_p11On12);

    DXGI_SWAP_CHAIN_DESC desc;
    if (SUCCEEDED(pSwapChain->GetDesc(&desc)))
    {
        g_nBufferCount = desc.BufferCount;
        if (g_nBufferCount > MAX_BACK_BUFFERS) g_nBufferCount = MAX_BACK_BUFFERS;
        g_hWnd = desc.OutputWindow;
    }
    if (!g_hWnd) g_hWnd = FindWindowW(nullptr, g_szGameWindow);

    CreateRenderTargets(pSwapChain);
    SetupImGuiContext();

    ImGui_ImplWin32_Init(g_hWnd);
    ImGui_ImplDX11_Init(g_pDevice, g_pContext);
    g_oWndProc = (WNDPROC)SetWindowLongPtrW(g_hWnd, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

    Log("ImGui initialized (DX12)");
    return true;
}

/* Init ImGui (native DX11, for --use-d3d11) */
static bool InitImGuiDX11(IDXGISwapChain* pSwapChain)
{
    if (FAILED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&g_pDevice)))
        return false;
    g_pDevice->GetImmediateContext(&g_pContext);

    DXGI_SWAP_CHAIN_DESC desc;
    if (SUCCEEDED(pSwapChain->GetDesc(&desc)))
    {
        g_nBufferCount = 1;
        g_hWnd = desc.OutputWindow;
    }
    if (!g_hWnd) g_hWnd = FindWindowW(nullptr, g_szGameWindow);

    CreateRenderTargetDX11(pSwapChain);
    SetupImGuiContext();

    ImGui_ImplWin32_Init(g_hWnd);
    ImGui_ImplDX11_Init(g_pDevice, g_pContext);
    g_oWndProc = (WNDPROC)SetWindowLongPtrW(g_hWnd, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

    Log("ImGui initialized (DX11)");
    return true;
}

/* Hooks */
static void WINAPI hkExecCmdLists(ID3D12CommandQueue* pQueue, UINT NumCmdLists, ID3D12CommandList* const* ppCmdLists)
{
    if (!g_pCommandQueue)
    {
        D3D12_COMMAND_QUEUE_DESC desc = pQueue->GetDesc();
        if (desc.Type == D3D12_COMMAND_LIST_TYPE_DIRECT)
        {
            g_pCommandQueue = pQueue; Log("CommandQueue captured: 0x%p", pQueue);
        }
    }
    g_oExecCmdLists(pQueue, NumCmdLists, ppCmdLists);
}

static void DoRender(IDXGISwapChain* pSwapChain)
{
    if (g_bShuttingDown) return;   // 卸载中, 不再渲染
    UINT bufIdx = 0;
    if (g_bUseDX12)
    {
        IDXGISwapChain3* pSC3 = nullptr;
        pSwapChain->QueryInterface(__uuidof(IDXGISwapChain3), (void**)&pSC3);
        if (pSC3) { bufIdx = pSC3->GetCurrentBackBufferIndex(); pSC3->Release(); }
        if (bufIdx >= g_nBufferCount) return;
        if (!g_pWrappedBuffers[bufIdx] || !g_pRenderTargets[bufIdx]) return; // 4K/HDR下wrap失败时跳过该帧
        g_p11On12->AcquireWrappedResources(&g_pWrappedBuffers[bufIdx], 1);
    }
    else
    {
        if (!g_pRenderTargets[bufIdx]) return;
    }
    g_pContext->OMSetRenderTargets(1, &g_pRenderTargets[bufIdx], nullptr);

    hd2::bc_tick();

    // 整帧使用同一个快照
    bool showMenu = g_bShowMenu;

    // 仅菜单可见时画软件光标; NewFrame 之前赋值, 整帧用同一个 showMenu 快照避免 WndProc 线程竞态
    ImGui::GetIO().MouseDrawCursor = showMenu;

    // 实时主题 + 字体缩放
    Apply菜单主题();
    ImGui::GetIO().FontGlobalScale = g_菜单字体缩放;

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    /* ========== Menu ========== */
    if (showMenu)
        DrawMenu();



    
    // 这些功能需要每帧调用，不放在1000ms定时器内
    // 修改武器同时控制武器属性、武器射速、射击模式
    {
        static bool _last_武器属性 = false;
        bool _cur = Menu::武器属性;
        if (_cur != _last_武器属性)
        {
            _last_武器属性 = _cur;
            武器属性(_cur);
            武器射速(_cur);
            射击模式(_cur);
        }
    }

    DWORD now = GetTickCount();
    static DWORD last = 0;
    if (now - last > 1000)
    {
        last = now;


        // 仅在菜单状态切换时才调用对应的功能函数，避免 DLL 加载时触发 PatternScan
        #define 开关调用(var, func) do { static bool _last_##var = false; bool _cur = Menu::var; if (_cur != _last_##var) { _last_##var = _cur; func(_cur); } } while(0)

        // 基础功能
        开关调用(无限手雷, 无限手雷);
        开关调用(无限耐力, 无限耐力);
        开关调用(无限子弹, 无限子弹);
        开关调用(无限针管, 无限针管);
        开关调用(超级无敌, 超级无敌);
        开关调用(无限兴奋, 无限兴奋);
        开关调用(无限背包, 无限背包);
        开关调用(无限弹夹, 无限弹夹);
        开关调用(无限补给, 无限补给);

        // 武器功能
        开关调用(武器无后, 武器无后);
        开关调用(准星不晃, 准星不晃);
        开关调用(无需换弹, 无需换弹);
        开关调用(两枪秒杀, 两枪秒杀);
        开关调用(怪物跟随, 怪物跟随);
        开关调用(超级霸体, 超级霸体);
        开关调用(消除伤害, 消除伤害);
        开关调用(地图资源, 地图资源);

        // 其他功能
        开关调用(移除减速, 移除减速);
        开关调用(坠落无伤, 坠落无伤);
        开关调用(移动射击, 移动射击);
        开关调用(单人开门, 单人开门);
        开关调用(护甲穿透, 护甲穿透);
        开关调用(武器舒适, 武器舒适);
        开关调用(人物速度, 人物速度);
        开关调用(实体交换, 实体交换);
        开关调用(敌人替换, 敌人替换);
        开关调用(开启修改, 护甲词条);
        开关调用(人物状态, 人物状态);
        开关调用(武器配件, 武器配件);
        开关调用(健康组件, 健康组件);
        开关调用(投掷编辑, 玩家投掷);

        // 策略功能
        开关调用(无限策略, 无限策略);
        开关调用(无次数限制, 无次数限制);
        开关调用(指令球无碰撞, 指令球无碰撞);
        开关调用(解锁装备, 解锁装备);
        开关调用(解锁策略, 解锁策略);
        开关调用(解锁武器, 解锁武器);
        开关调用(解锁其他, 解锁其他);
        开关调用(喷射背包, 喷射背包);
        开关调用(喷气背包, 喷气背包);
        开关调用(无限护罩, 无限护罩);
        开关调用(轨道炮台, 轨道炮台);
        开关调用(无需蓄力, 无需蓄力);
        开关调用(星体蓄力, 星体蓄力);
        开关调用(榴弹手枪, 榴弹手枪);
        开关调用(无限增援, 无限增援);
        开关调用(策略秒到, 策略秒到);
        开关调用(策略固定, 策略固定);
        开关调用(策略移位, 策略移位);
        开关调用(炮台无敌, 炮台无敌);
        开关调用(炮台常在, 炮台常在);
        开关调用(地雷编辑, 地雷编辑);
        开关调用(无限机炮, 无限机炮);
        开关调用(防弹盾牌, 防弹盾牌);
        开关调用(破解地堡, 破解地堡);
        开关调用(天气变好, 天气变好);
        开关调用(无需策略, 无需策略);
        开关调用(无限强化, 无限强化);
        开关调用(减少仇恨, 减少仇恨);
        开关调用(敌人感知, 敌人感知);
        开关调用(箭头正确, 箭头正确);
        开关调用(无限电锯, 无限电锯);
        开关调用(无限G50, 无限G50);
        开关调用(无限时间, 无限时间);
        开关调用(哨站任务, 哨站任务);
        开关调用(显示哨站, 显示哨站);
        开关调用(击杀任务, 击杀任务);
        开关调用(入侵模式, 入侵模式);
        开关调用(连杀奖励, 连杀奖励);
        开关调用(撤离模组, 撤离模组);
        开关调用(高价值资产, 高价值资产);
        开关调用(策略呼叫时间, 策略呼叫时间);
        开关调用(提取时间, 提取时间);
        开关调用(近战攻速, 近战攻速);
        开关调用(快速卧倒, 快速卧倒);
        开关调用(地图边界, 地图边界);
        开关调用(降落悬浮, 降落悬浮);
        开关调用(手动悬浮, 手动悬浮);
        开关调用(清除炮台, 清除炮台);
        开关调用(永不过热, 永不过热);
        开关调用(地狱炸弹时间, 地狱炸弹时间);
        开关调用(瞬间引爆, 瞬间引爆);
        开关调用(护罩冷却时间, 护罩冷却时间);
        开关调用(护盾能量, 护盾能量);
        开关调用(耐力设置, 耐力设置);
        开关调用(无限刺激, 无限刺激);
        开关调用(单人载具, 单人载具);
        开关调用(超级射速, 超级射速);
        开关调用(修改子弹, 修改子弹);
        开关调用(无限传送, 无限传送);
        开关调用(传送包距离, 传送包距离);
        开关调用(跳跃背包时间, 跳跃背包时间);
        开关调用(跳跃背包无限, 跳跃背包无限);
        开关调用(无视干扰, 无视干扰);
        开关调用(炮台属性, 炮台属性);
        开关调用(护盾修改, 护盾修改);
        开关调用(背包修改, 背包修改);
        开关调用(传送背包, 传送背包);
        开关调用(传送背包, 传送背包添加状态);
        开关调用(轨道编辑, 轨道编辑);
        开关调用(轨道激光, 轨道激光);
        开关调用(飞鹰编辑, 飞鹰编辑);
        开关调用(星球修改, 星球修改);
        开关调用(星球任务修改, 星球任务修改);
        开关调用(星球标签, 星球标签);
        开关调用(地图编辑, 地图编辑);
        开关调用(活动编辑, 活动编辑);
        开关调用(操作编辑, 操作编辑);
        开关调用(操作修饰符, 操作修饰符);
        开关调用(任务操作修改, 任务操作修改);
        开关调用(地图生成设置, 地图生成设置);
        开关调用(任务修改, 任务修改);
        开关调用(操作修改, 操作修改);
        开关调用(交换所有非城市操作, 交换所有非城市操作);
        开关调用(交换所有非城市种子, 交换所有非城市种子);
        开关调用(交换所有城市索引, 交换所有城市索引);
        开关调用(交换所有城市种子, 交换所有城市种子);
        开关调用(添加样本, 添加样本);
        开关调用(样本限制, 样本限制);
        开关调用(超级结算, 超级结算);
        开关调用(主线任务, 主线任务);
        开关调用(支线任务, 支线任务);
        开关调用(呼叫飞机, 呼叫飞机);

        // 游戏功能
        开关调用(街机连击, 街机连击);
        开关调用(街机回合, 街机回合);
        开关调用(街机时间, 街机时间);
        开关调用(坐标游戏, 坐标游戏);
        开关调用(迷你游戏, 迷你游戏);
        开关调用(管道游戏, 管道游戏);

        开关调用(刷怪启用, 刷怪启用);
        开关调用(刷怪连续, 刷怪连续);
        开关调用(移除怪物上限, 移除怪物上限);

        // 装备改装 hook
        开关调用(军械修改, 军械修改);
        开关调用(头盔修改, 头盔修改);
        开关调用(盔甲修改, 盔甲修改);
        开关调用(披风修改, 披风修改);

        // 三叉戟 (动态内存)
        // (已移除 - 改用其他方法)

        #undef 开关调用
    }

    // ========== 刷怪功能：定时/持续触发 ==========
    if (Menu::刷怪启用)
    {
        float dt = ImGui::GetIO().DeltaTime;
        g_刷怪计时器 += dt;
        float delay = (float)(g_刷怪延时秒 > 0 ? g_刷怪延时秒 : 1);

        // 热键边沿触发: 仅在"上一帧未按、本帧按下"那一瞬间为 true
        static bool _hkLast = false;
        bool _hkNow = (g_刷怪热键 != 0) && ((GetAsyncKeyState(g_刷怪热键) & 0x8000) != 0);
        bool hkEdge = _hkNow && !_hkLast;
        _hkLast = _hkNow;

        bool trigger = hkEdge;
        if (Menu::刷怪连续) trigger = true;
        if (trigger && g_刷怪计时器 >= delay)
        {
            g_刷怪计时器 = 0.0f;
            执行刷怪(g_刷怪怪物选择, g_刷怪坐标模式, g_刷怪数量);
        }
    }
    else
    {
        g_刷怪计时器 = 0.0f;
    }

    // ========== 自由行走: 按键累加式位移 ==========
    if (g_自由行走 && g_人物存值地址)
    {
        // pp = 游戏侧坐标指针 (跳板 +0x10), 指向 [float x, y, z]
        uintptr_t pp = *(uintptr_t*)(g_人物存值地址 + 0x10);
        if (pp)
        {
            // 6 个方向: 键码 / 步进 / 作用轴(0=X,1=Y,2=Z) / 符号
            struct Dir { int vk; float step; int axis; float sign; };
            Dir dirs[6] = {
                { g_自由行走键_上, g_自由行走步进_上, 2, +1.0f },
                { g_自由行走键_下, g_自由行走步进_下, 2, -1.0f },
                { g_自由行走键_前, g_自由行走步进_前, 1, +1.0f },
                { g_自由行走键_后, g_自由行走步进_后, 1, -1.0f },
                { g_自由行走键_左, g_自由行走步进_左, 0, -1.0f },
                { g_自由行走键_右, g_自由行走步进_右, 0, +1.0f },
            };
            // 边沿触发状态: 上一帧是否按下
            static bool 上一帧[6] = {};
            // 相机相对方向: 从准星指向计算前/右向量 (每帧更新, 跟随视角转动)
            float fwdX = 0.0f, fwdY = 1.0f;  // 默认向北
            float rightX = 1.0f, rightY = 0.0f;
            if (g_准星存值地址)
            {
                float cross[3], player[3];
                memcpy(cross, (void*)g_准星存值地址, sizeof(cross));
                memcpy(player, (void*)pp, sizeof(player));
                float dx = cross[0] - player[0];
                float dy = cross[1] - player[1];
                float len = sqrtf(dx*dx + dy*dy);
                if (len > 0.001f) { fwdX = dx / len; fwdY = dy / len; }
                rightX = fwdY;   // 前向量顺时针90° = 右向量
                rightY = -fwdX;
            }
            for (int i = 0; i < 6; i++)
            {
                bool 现按 = (dirs[i].vk != 0) && ((GetAsyncKeyState(dirs[i].vk) & 0x8000) != 0);
                bool 边沿 = 现按 && !上一帧[i];
                上一帧[i] = 现按;
                if (边沿)
                {
                    float xyz[3];
                    memcpy(xyz, (void*)pp, sizeof(xyz));         // 读当前真实坐标
                    float s = dirs[i].sign * dirs[i].step;
                    if (dirs[i].axis == 1)      // 前进/后退 → 相机前向
                        { xyz[0] += fwdX * s; xyz[1] += fwdY * s; }
                    else if (dirs[i].axis == 0) // 左移/右移 → 相机右向
                        { xyz[0] += rightX * s; xyz[1] += rightY * s; }
                    else                        // 上升/下降 → 世界Z轴不变
                        { xyz[2] += s; }
                    WriteGameMemory((void*)pp, xyz, sizeof(xyz)); // 立即写回
                }
            }

            // 瞬移到准星: 把准星实时坐标写入人物坐标指针
            static bool 准星上一帧 = false;
            bool 准星现按 = (g_自由行走键_准星 != 0) && ((GetAsyncKeyState(g_自由行走键_准星) & 0x8000) != 0);
            bool 准星边沿 = 准星现按 && !准星上一帧;
            准星上一帧 = 准星现按;
            if (准星边沿 && g_准星存值地址)
            {
                float cross[3];
                memcpy(cross, (void*)g_准星存值地址, sizeof(cross));   // 准星 vec3 (x,y,z)
                if (!(cross[0] == 0.0f && cross[1] == 0.0f && cross[2] == 0.0f))
                    WriteGameMemory((void*)pp, cross, sizeof(cross));
            }
        }
    }

    // 挂载/装备/阵营自动应用已迁移到通用配置模块(保存配置.h), 此处旧逻辑移除
    // Auto apply for feature editors (Bombardment/Eagle/DSS)
    auto featureAutoApply = [&](FeatureTable& tbl, const FieldDesc* fields, int cnt,
        bool autoOn, std::map<std::string, std::string>& cache, bool cacheOk) {
            if (!autoOn || !tbl.valid || !cacheOk) return;
            uintptr_t e = tbl.Entry();
            if (!e) return;
            for (int i = 0; i < cnt; i++) {
                if (!cache.count(fields[i].nameEn)) continue;
                uintptr_t a = e + fields[i].offset;
                switch (fields[i].type) {
                case FT_FLOAT: { float v = strtof(cache[fields[i].nameEn].c_str(), nullptr); WriteGameMemory((void*)a, &v, 4); break; }
                case FT_INT32: { int32_t v = atoi(cache[fields[i].nameEn].c_str()); WriteGameMemory((void*)a, &v, 4); break; }
                case FT_UINT32: { uint32_t v = (uint32_t)strtoul(cache[fields[i].nameEn].c_str(), nullptr, 10); WriteGameMemory((void*)a, &v, 4); break; }
                case FT_BOOL: { uint8_t v = (uint8_t)strtoul(cache[fields[i].nameEn].c_str(), nullptr, 10); WriteGameMemory((void*)a, &v, 1); break; }
                case FT_UINT64: { uint64_t v = strtoull(cache[fields[i].nameEn].c_str(), nullptr, 10); WriteGameMemory((void*)a, &v, 8); break; }
                }
            }
        };
    featureAutoApply(g_tblBombardment, g_BombardmentFields, g_BombardmentFieldCount, g_bombAutoApply, g_bombIniCache, g_bombCacheValid);
    featureAutoApply(g_tblEagle, g_EagleFields, g_EagleFieldCount, g_eagleAutoApply, g_eagleIniCache, g_eagleCacheValid);
    featureAutoApply(g_tblDSSBomb, g_DSSBombFields, g_DSSBombFieldCount, g_dssBombAutoApply, g_dssBombIniCache, g_dssBombCacheValid);
    featureAutoApply(g_tblDSSEagle, g_DSSEagleFields, g_DSSEagleFieldCount, g_dssEagleAutoApply, g_dssEagleIniCache, g_dssEagleCacheValid);
    /* ========================== */





    ImGui::EndFrame();
    if (showMenu) {
        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }
    // 菜单隐藏时不调用 Render → DrawData 不会被提交 → 完全不会画任何东西 (包括光标)

    if (g_bUseDX12)
    {
        g_p11On12->ReleaseWrappedResources(&g_pWrappedBuffers[bufIdx], 1);
        g_pContext->Flush();
    }
}
static HRESULT WINAPI hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
    if (g_bShuttingDown) return g_oPresent(pSwapChain, SyncInterval, Flags);
    if (!g_bInit && g_activeHook == 0)
    {
        g_bUseDX12 = false;
        if (InitImGuiDX11(pSwapChain)) { g_bInit = true; g_activeHook = 1; Log("Render ready (DX11 via Present)!"); }
        else return g_oPresent(pSwapChain, SyncInterval, Flags);
    }
    if (g_activeHook == 1) DoRender(pSwapChain);
    return g_oPresent(pSwapChain, SyncInterval, Flags);
}

/* DX12/DX11 Present1 hook (vtable[22]) — auto-detect backend on first call */
static HRESULT WINAPI hkPresent1(IDXGISwapChain1* pSwapChain, UINT SyncInterval, UINT PresentFlags, const DXGI_PRESENT_PARAMETERS* pParams)
{
    if (g_bShuttingDown) return g_oPresent1(pSwapChain, SyncInterval, PresentFlags, pParams);
    if (!g_bInit && g_activeHook == 0)
    {
        // Detect: if we can get a D3D11Device directly, game is running native DX11
        ID3D11Device* pTestDev = nullptr;
        if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pTestDev)))
        {
            pTestDev->Release();
            g_bUseDX12 = false;
            Log("Detected DX11 (via Present1)");
            if (InitImGuiDX11(pSwapChain)) { g_bInit = true; g_activeHook = 2; Log("Render ready (DX11 via Present1)!"); }
        }
        else
        {
            g_bUseDX12 = true;
            if (InitImGui(pSwapChain)) { g_bInit = true; g_activeHook = 2; Log("Render ready (DX12)!"); }
        }
        if (!g_bInit) return g_oPresent1(pSwapChain, SyncInterval, PresentFlags, pParams);
    }
    if (g_activeHook == 2) DoRender(pSwapChain);
    return g_oPresent1(pSwapChain, SyncInterval, PresentFlags, pParams);
}

static HRESULT WINAPI hkResizeBuffers(IDXGISwapChain* pSwapChain, UINT BufferCount,
    UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT Flags)
{
    if (g_bInit) { CleanupRenderTargets(); if (g_pContext) g_pContext->Flush(); }
    HRESULT hr = g_oResizeBuffers(pSwapChain, BufferCount, Width, Height, NewFormat, Flags);
    if (g_bInit && SUCCEEDED(hr))
    {
        if (g_bUseDX12)
        {
            DXGI_SWAP_CHAIN_DESC desc;
            if (SUCCEEDED(pSwapChain->GetDesc(&desc)))
            {
                g_nBufferCount = desc.BufferCount; if (g_nBufferCount > MAX_BACK_BUFFERS) g_nBufferCount = MAX_BACK_BUFFERS;
            }
            CreateRenderTargets(pSwapChain);
        }
        else
        {
            CreateRenderTargetDX11(pSwapChain);
        }
    }
    return hr;
}

/* VTable extraction */
static bool GetSwapChainVTable(void** pVTable, size_t size)
{
    WNDCLASSEXA wc = { sizeof(wc), CS_CLASSDC, DefWindowProcA, 0, 0,
                       GetModuleHandleA(nullptr), nullptr, nullptr, nullptr, nullptr, "DX11Dummy", nullptr };
    if (!RegisterClassExA(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
    {
        Log("GetSwapChainVTable: RegisterClassExA failed err=%lu", GetLastError());
        return false;
    }

    HWND hWnd = CreateWindowExA(0, wc.lpszClassName, "", WS_OVERLAPPEDWINDOW, 0, 0, 100, 100,
                                nullptr, nullptr, wc.hInstance, nullptr);
    if (!hWnd)
    {
        Log("GetSwapChainVTable: CreateWindowExA failed err=%lu", GetLastError());
        UnregisterClassA(wc.lpszClassName, wc.hInstance);
        return false;
    }

    bool ok = false;
    ID3D11Device* pDev = nullptr;
    ID3D11DeviceContext* pCtx = nullptr;
    IDXGIDevice* pDXGI = nullptr;
    IDXGIAdapter* pAdp = nullptr;
    IDXGIFactory2* pFac = nullptr;
    IDXGISwapChain1* pSC = nullptr;
    D3D_FEATURE_LEVEL fl;

    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
                                   D3D11_SDK_VERSION, &pDev, &fl, &pCtx);
    if (FAILED(hr) || !pDev)
    {
        Log("GetSwapChainVTable: D3D11CreateDevice failed hr=0x%08X", hr);
        goto cleanup;
    }

    hr = pDev->QueryInterface(__uuidof(IDXGIDevice), (void**)&pDXGI);
    if (FAILED(hr) || !pDXGI) { Log("GetSwapChainVTable: QI IDXGIDevice failed hr=0x%08X", hr); goto cleanup; }

    hr = pDXGI->GetAdapter(&pAdp);
    if (FAILED(hr) || !pAdp) { Log("GetSwapChainVTable: GetAdapter failed hr=0x%08X", hr); goto cleanup; }

    hr = pAdp->GetParent(__uuidof(IDXGIFactory2), (void**)&pFac);
    if (FAILED(hr) || !pFac) { Log("GetSwapChainVTable: GetParent IDXGIFactory2 failed hr=0x%08X", hr); goto cleanup; }

    {
        DXGI_SWAP_CHAIN_DESC1 sd = {};
        sd.BufferCount = 2; sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.SampleDesc.Count = 1;
        sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

        hr = pFac->CreateSwapChainForHwnd(pDev, hWnd, &sd, nullptr, nullptr, &pSC);
        if (FAILED(hr) || !pSC) { Log("GetSwapChainVTable: CreateSwapChainForHwnd failed hr=0x%08X", hr); goto cleanup; }

        memcpy(pVTable, *(void***)pSC, size);
        ok = true;
    }

cleanup:
    if (pSC)   pSC->Release();
    if (pFac)  pFac->Release();
    if (pAdp)  pAdp->Release();
    if (pDXGI) pDXGI->Release();
    if (pCtx)  pCtx->Release();
    if (pDev)  pDev->Release();
    DestroyWindow(hWnd);
    UnregisterClassA(wc.lpszClassName, wc.hInstance);
    return ok;
}

static bool GetCommandQueueVTable(void** pVTable, size_t size)
{
    ID3D12Device* pDev = nullptr;
    if (FAILED(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), (void**)&pDev)))
        return false;
    D3D12_COMMAND_QUEUE_DESC desc = {}; desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    ID3D12CommandQueue* pQ = nullptr;
    if (FAILED(pDev->CreateCommandQueue(&desc, __uuidof(ID3D12CommandQueue), (void**)&pQ)))
    {
        pDev->Release(); return false;
    }
    memcpy(pVTable, *(void***)pQ, size);
    pQ->Release(); pDev->Release();
    return true;
}

/* Install hooks — hook both Present and Present1, detect DX11/DX12 at runtime */
static void InstallHooks()
{
    void* scVTable[25] = {};
    if (!GetSwapChainVTable(scVTable, sizeof(scVTable))) { Log("Failed to get SwapChain vtable"); return; }

    MH_Initialize();

    // Hook both Present (vtable[8]) and Present1 (vtable[22])
    // Whichever the game calls first will trigger the DX11/DX12 auto-detect
    MH_CreateHook(scVTable[8], (void*)hkPresent, (void**)&g_oPresent);
    MH_CreateHook(scVTable[22], (void*)hkPresent1, (void**)&g_oPresent1);
    MH_CreateHook(scVTable[13], (void*)hkResizeBuffers, (void**)&g_oResizeBuffers);

    // Try to hook ExecuteCommandLists for DX12 command queue capture
    void* cqVTable[15] = {};
    if (GetCommandQueueVTable(cqVTable, sizeof(cqVTable)))
        MH_CreateHook(cqVTable[10], (void*)hkExecCmdLists, (void**)&g_oExecCmdLists);

    MH_EnableHook(MH_ALL_HOOKS);
    Log("All hooks installed (DX11+DX12 dual-mode)");
}

static void Cleanup()
{
    // === 卸载顺序至关重要, 避免窗口线程/渲染线程并发访问正在销毁的对象 (偶发崩溃根因) ===

    // 1) 置卸载标志: hkWndProc/hkPresent 看到后立即走原始路径, 不再碰 ImGui
    g_bShuttingDown = true;

    // 2) 先恢复 WndProc, 堵住消息入口。之后窗口线程不再进入 hkWndProc。
    if (g_hWnd && g_oWndProc)
    {
        SetWindowLongPtrW(g_hWnd, GWLP_WNDPROC, (LONG_PTR)g_oWndProc);
        g_oWndProc = nullptr;
    }

    // 3) 摘 DX hook: vtable 还原成原始 Present, 之后渲染线程不再进入 hkPresent
    MH_DisableHook(MH_ALL_HOOKS);

    // 4) 等足够久, 让可能仍停在 hkWndProc/hkPresent 函数体内的 in-flight 调用全部返回
    //    (这些函数代码随 DLL 卸载消失, 必须确保无线程停留其中)
    Sleep(300);

    // 5) 还原内联 hook 的原始字节
    卸载准星Hook();
    卸载人物Hook();

    // 6) MinHook 释放 trampoline 内存
    MH_Uninitialize();

    // 7) 现在没有任何线程会再碰 ImGui, 安全销毁
    if (g_bInit)
    {
        ImGui_ImplDX11_Shutdown(); ImGui_ImplWin32_Shutdown(); ImGui::DestroyContext();
        CleanupRenderTargets();
        if (g_bUseDX12 && g_p11On12) { g_p11On12->Release(); g_p11On12 = nullptr; }
        if (g_pContext) { g_pContext->Release(); g_pContext = nullptr; }
        if (g_pDevice) { g_pDevice->Release();  g_pDevice = nullptr; }
    }

    // 8) 复位状态变量, 保证(若同进程内)再次安装时从干净状态开始
    g_bInit = false;
    g_activeHook = 0;
    g_pCommandQueue = nullptr;
    g_nBufferCount = 0;
    g_hWnd = nullptr;

    Log("Cleanup done");
}
