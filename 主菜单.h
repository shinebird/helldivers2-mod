#pragma once

// 4个 feature 配置工具栏 (定义在 保存配置.h)
static void Render轨道轰炸配置工具栏();
static void Render飞鹰轰炸配置工具栏();
static void RenderDSS轰炸配置工具栏();
static void RenderDSS飞鹰配置工具栏();
// 云配置面板 (定义在 云配置.h, 在 保存配置.h 之后 include)
static void Render云配置();

void DrawMenu()
{
    // 取消游戏鼠标限制，让窗口可以随意拖动
    ClipCursor(NULL);

    ImGui::SetNextWindowSize(ImVec2(800, 800), ImGuiCond_FirstUseEver);
    ImGui::Begin("HELLDIVERS 2 - BOX Pro Max", nullptr, ImGuiWindowFlags_NoCollapse);

    // 第一行：FPS 和分辨率信息（左侧）
    ImGui::Text(T("FPS: %.1f  |  ", "FPS: %.1f  |  "), ImGui::GetIO().Framerate);
    ImGui::SameLine(0, 0);
    ImGui::Text(T("分辨率: %.0fx%.0f", "Resolution: %.0fx%.0f"),
        ImGui::GetIO().DisplaySize.x,
        ImGui::GetIO().DisplaySize.y);

    // 语言切换按钮（右侧）
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 90);
    if (ImGui::Button(g_bLangCN ? "English" : "中文", ImVec2(70, 0)))
        g_bLangCN = !g_bLangCN;
    {
        // ===== 菜单显隐热键提示 + 绑定按钮 =====
        // 录制基线: 进入录制时拍下当前键状态, 只接受"基线未按 → 现在按下"的边沿
        static bool 菜单热键基线[256] = {};
        static bool 菜单热键基线已设 = false;
        if (!g_菜单热键录制)
        {
            菜单热键基线已设 = false;
        }
        else if (!菜单热键基线已设)
        {
            for (int vk = 0; vk < 256; vk++)
                菜单热键基线[vk] = (GetAsyncKeyState(vk) & 0x8000) != 0;
            菜单热键基线已设 = true;
        }
        else
        {
            for (int vk = 0x08; vk <= 0xFE; vk++)
            {
                bool 现按 = (GetAsyncKeyState(vk) & 0x8000) != 0;
                if (!现按) { 菜单热键基线[vk] = false; continue; }
                if (菜单热键基线[vk]) continue;
                if (vk == VK_ESCAPE) { g_菜单热键录制 = false; break; }
                g_菜单热键 = vk;
                g_菜单热键录制 = false;
                break;
            }
        }

        char hotkeyBtn[64];
        if (g_菜单热键录制)
            snprintf(hotkeyBtn, sizeof(hotkeyBtn), "%s", T("请按键...", "Press a key..."));
        else
            snprintf(hotkeyBtn, sizeof(hotkeyBtn), T("绑定: %s", "Bind: %s"), MenuHotkeyName(g_菜单热键));

        char tipBuf[128];
        snprintf(tipBuf, sizeof(tipBuf),
            T("%s - 隐藏/显示 | END - 卸载", "%s - Hide/Show | END - Unload"),
            MenuHotkeyName(g_菜单热键));

        ImVec2 btnSize = ImGui::CalcTextSize(hotkeyBtn);
        btnSize.x += ImGui::GetStyle().FramePadding.x * 2 + 4;
        float tipW = ImGui::CalcTextSize(tipBuf).x;
        ImGui::SameLine(ImGui::GetWindowWidth() - 90 - btnSize.x - tipW - 28);

        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 0.0f, 1.0f));
        ImGui::TextUnformatted(tipBuf);
        ImGui::PopStyleColor();

        ImGui::SameLine();
        if (ImGui::Button(hotkeyBtn))
            g_菜单热键录制 = !g_菜单热键录制;
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip(T("点击后按下任意键以绑定 (ESC 取消)",
                "Click then press any key (ESC to cancel)"));
    }
    ImGui::Separator(); ImGui::Spacing();

    // TAB 导航
    if (ImGui::BeginTabBar("MainTabBar", ImGuiTabBarFlags_None))
    {
        // ========== 人物功能 ==========
        if (ImGui::BeginTabItem(T("游戏作弊", "Player Func")))
        {
            if (ImGui::CollapsingHeader(T("人物作弊", "Player Functions"), ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::Checkbox(T("超级无敌", "God Mode"), &Menu::超级无敌); ImGui::SameLine();
                ImGui::Checkbox(T("无限手雷", "Infinite Grenade"), &Menu::无限手雷); ImGui::SameLine();
                ImGui::Checkbox(T("无限耐力", "Infinite Stamina"), &Menu::无限耐力); ImGui::SameLine();
                ImGui::Checkbox(T("无限子弹", "Infinite Ammo"), &Menu::无限子弹); ImGui::SameLine();
                ImGui::Checkbox(T("无限针管", "Infinite Stim"), &Menu::无限针管); ImGui::SameLine();
                ImGui::Checkbox(T("无限兴奋", "Infinite Adrenaline"), &Menu::无限兴奋); ImGui::SameLine();
                ImGui::Checkbox(T("无限背包", "Infinite Backpack"), &Menu::无限背包); ImGui::SameLine();
                ImGui::Checkbox(T("无限弹夹", "Infinite Magazine"), &Menu::无限弹夹); ImGui::SameLine();
                ImGui::Checkbox(T("无限补给", "Infinite Supply"), &Menu::无限补给);

                ImGui::Checkbox(T("武器无后", "No Recoil"), &Menu::武器无后); ImGui::SameLine();
                ImGui::Checkbox(T("准星不晃", "Stable Crosshair"), &Menu::准星不晃); ImGui::SameLine();
                ImGui::Checkbox(T("无需换弹", "No Reload"), &Menu::无需换弹); ImGui::SameLine();
                ImGui::Checkbox(T("两枪秒杀", "Two Shot Kill"), &Menu::两枪秒杀); ImGui::SameLine();
                ImGui::Checkbox(T("怪物跟随", "Monster Follow"), &Menu::怪物跟随); ImGui::SameLine();
                ImGui::Checkbox(T("超级霸体", "Super Armor"), &Menu::超级霸体); ImGui::SameLine();
                ImGui::Checkbox(T("消除伤害", "Remove Damage"), &Menu::消除伤害); ImGui::SameLine();
                ImGui::Checkbox(T("地图全显", "Full Map"), &Menu::地图资源); ImGui::SameLine();
                ImGui::Checkbox(T("背包 CD", "Backpack CD"), &Menu::背包CD);

                ImGui::Checkbox(T("移除减速", "Remove Slowdown"), &Menu::移除减速); ImGui::SameLine();
                ImGui::Checkbox(T("坠落无伤", "No Fall Damage"), &Menu::坠落无伤); ImGui::SameLine();
                ImGui::Checkbox(T("移动射击", "Move While Shoot"), &Menu::移动射击); ImGui::SameLine();
                ImGui::Checkbox(T("无视干扰", "Ignore Interference"), &Menu::无视干扰); ImGui::SameLine();
                ImGui::Checkbox(T("单人开门", "Solo Door"), &Menu::单人开门); ImGui::SameLine();
                ImGui::Checkbox(T("护甲穿透", "Armor Pierce"), &Menu::护甲穿透); ImGui::SameLine();
                ImGui::Checkbox(T("武器舒适", "Weapon Comfort"), &Menu::武器舒适); ImGui::SameLine();
                ImGui::Checkbox(T("无限刺激", "Inf Stim"), &Menu::无限刺激); ImGui::SameLine();
                ImGui::Checkbox(T("单人载具", "Single-person vehicle"), &Menu::单人载具);

                ImGui::Checkbox(T("超级射速", "Super Fire Rate"), &Menu::超级射速);
            }


            if (ImGui::CollapsingHeader(T("策略作弊", "Strategy Functions"), ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::Checkbox(T("无限策略", "Infinite Strategy"), &Menu::无限策略); ImGui::SameLine();
                ImGui::Checkbox(T("战略次数", "Unlimited Uses"), &Menu::无次数限制); ImGui::SameLine();
                ImGui::Checkbox(T("战略碰撞", "Ball No Collision"), &Menu::指令球无碰撞); ImGui::SameLine();
                ImGui::Checkbox(T("解锁装备", "Unlock Equipment"), &Menu::解锁装备); ImGui::SameLine();
                ImGui::Checkbox(T("解锁策略", "Unlock Strategy"), &Menu::解锁策略); ImGui::SameLine();
                ImGui::Checkbox(T("解锁武器", "Unlock Weapon"), &Menu::解锁武器); ImGui::SameLine();
                ImGui::Checkbox(T("解锁其他", "Unlock Other"), &Menu::解锁其他); ImGui::SameLine();
                ImGui::Checkbox(T("喷射背包", "Jetpack"), &Menu::喷射背包); ImGui::SameLine();
                ImGui::Checkbox(T("喷气背包", "Jetpack"), &Menu::喷气背包);

                ImGui::Checkbox(T("无限护罩", "Infinite Shield"), &Menu::无限护罩); ImGui::SameLine();
                ImGui::Checkbox(T("轨道炮台", "Orbital Turret"), &Menu::轨道炮台); ImGui::SameLine();
                ImGui::Checkbox(T("无需蓄力", "No Charge"), &Menu::无需蓄力); ImGui::SameLine();
                ImGui::Checkbox(T("星体蓄力", "Star Charge"), &Menu::星体蓄力); ImGui::SameLine();
                ImGui::Checkbox(T("榴弹手枪", "Grenade Pistol"), &Menu::榴弹手枪); ImGui::SameLine();
                ImGui::Checkbox(T("无限增援", "Infinite Reinforce"), &Menu::无限增援); ImGui::SameLine();
                ImGui::Checkbox(T("策略秒到", "Instant Strategy"), &Menu::策略秒到); ImGui::SameLine();
                ImGui::Checkbox(T("策略固定", "Fix Strategy"), &Menu::策略固定); ImGui::SameLine();
                ImGui::Checkbox(T("策略移位", "Shift Strategy"), &Menu::策略移位);

                ImGui::Checkbox(T("炮台无敌", "Turret Invincible"), &Menu::炮台无敌); ImGui::SameLine();
                ImGui::Checkbox(T("炮台常在", "Turret Always"), &Menu::炮台常在); ImGui::SameLine();
                ImGui::Checkbox(T("无限机炮", "Infinite Cannon"), &Menu::无限机炮); ImGui::SameLine();
                ImGui::Checkbox(T("防弹盾牌", "Bulletproof Shield"), &Menu::防弹盾牌); ImGui::SameLine();
                ImGui::Checkbox(T("破解地堡", "Hack Bunker"), &Menu::破解地堡); ImGui::SameLine();
                ImGui::Checkbox(T("天气变好", "Good Weather"), &Menu::天气变好); ImGui::SameLine();
                ImGui::Checkbox(T("无需策略", "No Strategy"), &Menu::无需策略); ImGui::SameLine();
                ImGui::Checkbox(T("无限强化", "Infinite Enhance"), &Menu::无限强化); ImGui::SameLine();
                ImGui::Checkbox(T("减少仇恨", "Reduce Hatred"), &Menu::减少仇恨);

                ImGui::Checkbox(T("敌人感知", "Enemy Perception"), &Menu::敌人感知); ImGui::SameLine();
                ImGui::Checkbox(T("箭头正确", "Correct Arrow"), &Menu::箭头正确); ImGui::SameLine();
                ImGui::Checkbox(T("无限电锯", "Infinite Chainsaw"), &Menu::无限电锯); ImGui::SameLine();
                ImGui::Checkbox(T("无限G50", "Infinite G50"), &Menu::无限G50); ImGui::SameLine();
                ImGui::Checkbox(T("无限时间", "Infinite Time"), &Menu::无限时间); ImGui::SameLine();
                ImGui::Checkbox(T("哨站任务", "Outpost Mission"), &Menu::哨站任务); ImGui::SameLine();
                ImGui::Checkbox(T("显示哨站", "Show Outpost"), &Menu::显示哨站); ImGui::SameLine();
                ImGui::Checkbox(T("地图边界", "Map Boundary"), &Menu::地图边界); ImGui::SameLine();
                ImGui::Checkbox(T("降落悬浮", "Land Hover"), &Menu::降落悬浮);

                ImGui::Checkbox(T("手动悬浮", "Manual Hover"), &Menu::手动悬浮); ImGui::SameLine();
                ImGui::Checkbox(T("清除炮台", "Clear Turrets"), &Menu::清除炮台); ImGui::SameLine();
                ImGui::Checkbox(T("永不过热", "No Overheat"), &Menu::永不过热);
            }


            if (ImGui::CollapsingHeader(T("箭头游戏", "Game Functions"), ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::Checkbox(T("街机连击", "Arcade Combo"), &Menu::街机连击); ImGui::SameLine();
                ImGui::Checkbox(T("街机回合", "Arcade Rounds"), &Menu::街机回合); ImGui::SameLine();
                ImGui::Checkbox(T("街机时间", "Arcade Time"), &Menu::街机时间); ImGui::SameLine();
                ImGui::Checkbox(T("坐标游戏", "Coord Game"), &Menu::坐标游戏); ImGui::SameLine();
                ImGui::Checkbox(T("迷你游戏", "Mini Game"), &Menu::迷你游戏); ImGui::SameLine();
                ImGui::Checkbox(T("管道游戏", "Pipe Game"), &Menu::管道游戏); ImGui::SameLine();
                ImGui::Checkbox(T("跳过代码", "Skip Code"), &Menu::跳过代码);
            }

            if (ImGui::CollapsingHeader(T("刷怪功能", "Spawn Monster"), ImGuiTreeNodeFlags_DefaultOpen))
            {
                Render刷怪功能();
            }

            if (ImGui::CollapsingHeader(T("数值修改", "Numeric Editing"), ImGuiTreeNodeFlags_DefaultOpen))
            {
                Render作弊数值();

            }
            // ===== 配置保存/应用工具栏 =====
            Render游戏作弊配置栏();
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 游戏功能 ==========
        if (ImGui::BeginTabItem(T("游戏功能", "Game Func")))
        {
            Render游戏功能();
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 材料货币 ==========
        if (ImGui::BeginTabItem(T("材料货币", "BlueCoin")))
        {
            if (ImGui::BeginTabBar("BCoinTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("隔空发币", "AirDrop Coin")))
                {
                    ImGui::PushID("BCoinEditor");
                    RenderBCoinEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("手动材料", "Manual Materials")))
                {
                    ImGui::PushID("BCoinEditor");
                    Render手动材料();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("自动战备", "Auto Stratagem")))
                {
                    ImGui::PushID("AutoStratagem");
                    Render自动战备();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 武器编辑 ==========
        if (ImGui::BeginTabItem(T("武器编辑", "Weapon Edit")))
        {
            if (ImGui::BeginTabBar("WeaponEditTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("武器属性", "Weapon Attribute")))
                {
                    ImGui::PushID("WeaponAttribute");
                    RenderWeaponAttribute();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("武器交换", "Bullet Swapper")))
                {
                    ImGui::PushID("BulletSwapper");
                    RenderBulletSwapper();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("武器配件", "Weapon Accessory")))
                {
                    ImGui::PushID("WeaponAccessory");
                    RenderWeaponAccessory();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("传感器编辑", "Sensor Editor")))
                {
                    ImGui::PushID("SensorEditor");
                    RenderSensorEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("武器编辑", "Weapon Editor")))
                {
                    ImGui::PushID("WeaponEditor");
                    RenderWeaponEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 策略编辑 ==========
        if (ImGui::BeginTabItem(T("策略编辑", "Strategy Edit")))
        {
            if (ImGui::BeginTabBar("StratTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("策略编辑", "Strategy Editor")))
                {
                    ImGui::PushID("StrategyEditor");
                    RenderStrategyEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("轨道编辑", "Orbit Editor")))
                {
                    ImGui::PushID("OrbitEditor");
                    RenderOrbitEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("轨道激光", "Orbit Laser")))
                {
                    ImGui::PushID("OrbitLaserEditor");
                    RenderOrbitLaserEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("飞鹰编辑", "Eagle Editor")))
                {
                    ImGui::PushID("EagleEditor");
                    RenderEagleEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("炮台属性", "Turret Detection")))
                {
                    ImGui::PushID("TurretDetection");
                    RenderTurretEdit();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("护盾编辑", "Shield Edit")))
                {
                    ImGui::PushID("ShieldEdit");
                    RenderShieldEdit();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("背包修改", "Backpack Edit")))
                {
                    ImGui::PushID("BackpackEdit");
                    RenderBackpackEdit();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("传送背包", "Warp Pack")))
                {
                    ImGui::PushID("WarpPackEdit");
                    RenderWarpPackEdit();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("策略交换", "Strategy Swap")))
                {
                    ImGui::PushID("BackpackEdit");
                    Render策略交换();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("地雷编辑", "Minefield Editor")))
                {
                    ImGui::PushID("MinefieldEditor");
                    RenderMinefieldEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 子弹编辑 ==========
        if (ImGui::BeginTabItem(T("子弹编辑", "Bullet Edit")))
        {
            if (ImGui::BeginTabBar("BulletTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("伤害编辑", "Damage Editor")))
                {
                    ImGui::PushID("DamageEditor");
                    RenderDamageEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("状态伤害", "Status Effect")))
                {
                    ImGui::PushID("StatusEditor");
                    RenderStatusEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("弹道编辑", "Projectile Editor")))
                {
                    ImGui::PushID("ProjectileEditor");
                    RenderProjectileEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("爆炸编辑", "Explosion Editor")))
                {
                    ImGui::PushID("ExplosionEditor");
                    RenderExplosionEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("弧光编辑", "Arc Editor")))
                {
                    ImGui::PushID("ArcEditor");
                    RenderArcEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("激光编辑", "Laser Editor")))
                {
                    ImGui::PushID("LaserEditor");
                    RenderLaserEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("ID捕捉", "ID Capture")))
                {
                    ImGui::PushID("IDCapture");
                    RenderIDCapture();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                else
                {
                    IDCapture离开();
                }

                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 人物编辑 ==========
        if (ImGui::BeginTabItem(T("人物编辑", "Player Edit")))
        {
            if (ImGui::BeginTabBar("PlayerEditTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("人物数值", "Player Values")))
                {
                    ImGui::PushID("PlayerValues");
                    if (ImGui::CollapsingHeader(T("人物速度", "Player Speed")))
                    {
                        ImGui::PushID("PlayerSpeed");
                        RenderPlayerSpeed();
                        ImGui::PopID();
                    }
                    if (ImGui::CollapsingHeader(T("自由行走", "Free Walk")))
                    {
                        ImGui::PushID("FreeWalk");
                        RenderFreeWalk();
                        ImGui::PopID();
                    }
                    if (ImGui::CollapsingHeader(T("生命恢复", "HP Regen")))
                    {
                        ImGui::PushID("HpRegen");
                        RenderHpRegen();
                        ImGui::PopID();
                    }
                    if (ImGui::CollapsingHeader(T("装备改装 (军械/头盔/盔甲/披风)", "Gear Edit (Arm/Helm/Armor/Cape)")))
                    {
                        ImGui::PushID("GearEdit");
                        RenderGearEdit();
                        ImGui::PopID();
                    }
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("人物状态", "Player Stats")))
                {
                    ImGui::PushID("PlayerStats");
                    RenderPlayerStats();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("护甲词条", "Passive Bonus")))
                {
                    ImGui::PushID("PassiveBonus");
                    RenderPassiveBonus();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("人物投掷", "Player Throw")))
                {
                    ImGui::PushID("PlayerThrow");
                    RenderPlayerThrow();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 挂载编辑 (包含子页面) ==========
        if (ImGui::BeginTabItem(T("挂载编辑", "Mount Edit")))
        {
            if (ImGui::BeginTabBar("MountTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("挂载改装", "Mount Editor")))
                {
                    ImGui::PushID("MountEditor");
                    RenderMountEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("装备编辑", "Inventory Editor")))
                {
                    ImGui::PushID("InventoryEditor");
                    RenderInventoryEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("阵营编辑", "Faction Editor")))
                {
                    ImGui::PushID("FactionEditor");
                    RenderFactionEditor();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("敌人替换", "Enemy Swapper")))
                {
                    ImGui::PushID("EnemySwapper");
                    RenderEnemySwapper();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("生命组件", "Health Component")))
                {
                    ImGui::PushID("HealthComp");
                    RenderHealthComponent();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::EndTabItem();
        }

        // ========== 星球任务 ==========
        if (ImGui::BeginTabItem(T("星球任务", "Planet Mission")))
        {
            if (ImGui::BeginTabBar("MissionTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("星球修改", "Planet Mod")))
                {
                    ImGui::PushID("PlanetMod");
                    RenderPlanetMod();
                    // ========== 星球修饰符效果 (选中星球数据编辑) 仅在"星球修改"子页显示 ==========
                    ImGui::Spacing();
                    Render星球修饰符效果();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem(T("微调任务", "Mission Editor")))
                {
                    ImGui::PushID("MissionEditor");
                    RenderMissionEditor(true);
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem(T("任务编辑", "Task Editor")))
                {
                    ImGui::PushID("TaskEditor");
                    Render任务编辑();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Spacing();

            ImGui::EndTabItem();
        }

        // ========== 轰炸编辑 ==========
        if (ImGui::BeginTabItem(T("轰炸编辑", "Bomb Edit")))
        {
            if (ImGui::BeginTabBar("BombTabBar", ImGuiTabBarFlags_None))
            {
                if (ImGui::BeginTabItem(T("轨道轰炸", "Bombardment")))
                {
                    ImGui::PushID("BombEditor");
                    RenderFeatureEditor("轰炸编辑", "Bombardment Editor",
                        g_tblBombardment, g_BombardmentFields, g_BombardmentFieldCount,
                        "SavedBombardment.ini", &g_bombAutoApply,
                        &g_bombIniCache, &g_bombCacheValid, false);
                    Render轨道轰炸配置工具栏();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("飞鹰轰炸", "Eagle")))
                {
                    ImGui::PushID("EagleEditor");
                    RenderFeatureEditor("飞鹰编辑器", "Eagle Editor",
                        g_tblEagle, g_EagleFields, g_EagleFieldCount,
                        "SavedEagle.ini", &g_eagleAutoApply, &g_eagleIniCache, &g_eagleCacheValid,
                        true);
                    Render飞鹰轰炸配置工具栏();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("DSS轰炸", "DSS Bombardment")))
                {
                    ImGui::PushID("DSSBombEditor");
                    RenderFeatureEditor("DSS轰炸", "DSS Bombardment",
                        g_tblDSSBomb, g_DSSBombFields, g_DSSBombFieldCount,
                        "SavedDSSBombardment.ini", &g_dssBombAutoApply, &g_dssBombIniCache, &g_dssBombCacheValid,
                        true);
                    RenderDSS轰炸配置工具栏();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem(T("DSS飞鹰", "DSS Eagle")))
                {
                    ImGui::PushID("DSSEagleEditor");
                    InitFeatureTables();
                    DSS飞鹰_刷新基址();
                    RenderFeatureEditor("DSS飞鹰", "DSS Eagle",
                        g_tblDSSEagle, g_DSSEagleFields, g_DSSEagleFieldCount,
                        "SavedDSSEagle.ini", &g_dssEagleAutoApply, &g_dssEagleIniCache, &g_dssEagleCacheValid,
                        true);
                    RenderDSS飞鹰配置工具栏();
                    ImGui::PopID();
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        // ========== 预加载 (含子菜单: 预先加载 / 云端配置) ==========
        if (ImGui::BeginTabItem(T("预加载", "Preload")))
        {
            if (ImGui::BeginTabBar("PreloadTabBar", ImGuiTabBarFlags_None))
            {
                // ---- 子菜单: 预先加载 ----
                if (ImGui::BeginTabItem(T("预先加载", "Preload")))
                {
                    ImGui::PushID("AutoPreload");
                    RenderAutoPreload();
                    ImGui::PopID();
                    ImGui::PushID("MenuTheme");
                    Render菜单外观();
                    ImGui::PopID();
                    ImGui::Spacing();
                    ImGui::EndTabItem();
                }

                // ---- 子菜单: 云端配置 (定义在 云配置.h) ----
                if (ImGui::BeginTabItem(T("云端配置", "Cloud")))
                {
                    ImGui::PushID("CloudConfig");
                    Render云配置();
                    ImGui::PopID();
                    ImGui::Spacing();
                    ImGui::EndTabItem();
                }

                ImGui::EndTabBar();
            }
            ImGui::Spacing();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::Spacing();

    ImGui::End();



}