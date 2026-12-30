#pragma once

#include <mutex>
#include <map>

namespace Menu
{
    // ========== 角色功能  ==========
    bool 无限手雷 = false;
    bool 无限耐力 = false;
    bool 无限子弹 = false;
    bool 无限针管 = false;
    bool 超级无敌 = false;
    bool 无限背包 = false;
    bool 武器无后 = false;
    bool 准星不晃 = false;
    bool 无需换弹 = false;
    bool 两枪秒杀 = false;
    bool 怪物跟随 = false;
    bool 无限兴奋 = false;
    bool 消除伤害 = false;
    bool 地图资源 = false;
    bool 无限弹夹 = false;
    bool 无限补给 = false;
    bool 超级霸体 = false;
    bool 背包CD = false;
    bool 移除减速 = false;
    bool 坠落无伤 = false;
    bool 移动射击 = false;
    bool 无视干扰 = false;
    bool 单人开门 = false;
    bool 护甲穿透 = false;
    bool 武器舒适 = false;
    bool 人物速度 = false;
    bool 人物状态 = false;
    bool 开启修改 = false;
    bool 投掷编辑 = false;
    bool 武器配件 = false;
    bool 健康组件 = false;
    bool 武器属性 = false;
    bool 武器射速 = false;
    bool 射击模式 = false;
    bool 轨道编辑 = false;
    bool 轨道激光 = false;
    bool 飞鹰编辑 = false;
    bool 实体交换 = false;
    bool 敌人替换 = false;

    // ========== 策略作弊  ==========
    bool 无限策略 = false;
    bool 无次数限制 = false;
    bool 指令球无碰撞 = false;
    bool 解锁装备 = false;
    bool 解锁策略 = false;
    bool 解锁武器 = false;
    bool 解锁其他 = false;
    bool 喷射背包 = false;
    bool 喷气背包 = false;
    bool 无限护罩 = false;
    bool 轨道炮台 = false;
    bool 永不过热 = false;   // 合并原 镰刀不热 + 激光不热
    bool 炮台不热 = false;
    bool 无需蓄力 = false;
    bool 星体蓄力 = false;
    bool 无限增援 = false;
    bool 榴弹手枪 = false;
    bool 策略秒到 = false;
    bool 策略固定 = false;
    bool 策略移位 = false;
    bool 炮台无敌 = false;
    bool 炮台常在 = false;
    bool 无限机炮 = false;
    bool 防弹盾牌 = false;
    bool 破解地堡 = false;
    bool 天气变好 = false;
    bool 无需策略 = false;
    bool 无限强化 = false;
    bool 减少仇恨 = false;
    bool 敌人感知 = false;
    bool 炮台属性 = false;
    bool 护盾修改 = false;
    bool 背包修改 = false;
    bool 传送背包 = false;
    bool 传感器编辑 = false;
    bool 箭头正确 = false;
    bool 无限电锯 = false;
    bool 无限G50 = false;
    bool 无限时间 = false;
    bool 哨站任务 = false;
    bool 显示哨站 = false;
    bool 击杀任务 = false;
    bool 入侵模式 = false;
    bool 连杀奖励 = false;
    bool 撤离模组 = false;
    bool 高价值资产 = false;
    bool 策略呼叫时间 = false;
    bool 提取时间 = false;
    bool 近战攻速 = false;
    bool 快速卧倒 = false;
    bool 地图边界 = false;
    bool 降落悬浮 = false;
    bool 手动悬浮 = false;
    bool 无限传送 = false;
    bool 传送包距离 = false;
    bool 清除炮台 = false;
    bool 地狱炸弹时间 = false;
    bool 瞬间引爆 = false;
    bool 护罩冷却时间 = false;
    bool 护盾能量 = false;
    bool 耐力设置 = false;
    bool 无限刺激 = false;
    bool 单人载具 = false;
    bool 超级射速 = false;
    bool 修改子弹 = false;
    bool 跳跃背包时间 = false;
    bool 跳跃背包无限 = false;
    bool 星球修改 = false;
    bool 星球任务修改 = false;
    bool 星球标签 = false;
    bool 地图编辑 = false;
    bool 活动编辑 = false;
    bool 操作编辑 = false;
    bool 操作修饰符 = false;
    bool 任务操作修改 = false;
    bool 地图生成设置 = false;
    bool 任务修改 = false;
    bool 解锁星球 = false;
    bool 解锁城市任务 = false;
    bool 操作修改 = false;
    bool 交换所有非城市操作 = false;
    bool 交换所有非城市种子 = false;
    bool 交换所有城市索引 = false;
    bool 交换所有城市种子 = false;
    bool 添加样本 = false;
    bool 样本限制 = false;
    bool 超级结算 = false;
    bool 主线任务 = false;
    bool 支线任务 = false;
    bool 呼叫飞机 = false;
    bool 修改空投 = false;
    bool 蓝币上限 = false;
    bool 策略交换前置 = false;
    bool 策略选择交换 = false;
    bool 任务策略ID = false;
    bool 任务策略交换 = false;
    bool 空投舱交换 = false;
    bool 空投舱高度 = false;
    bool 支援射速 = false;
    bool 当前弹夹 = false;
    bool 当前模式换弹 = false;
    bool 充能武器属性 = false;
    bool 支援武器属性 = false;
    bool 当前武器属性 = false;
    bool 移除弹夹上限 = false;
    bool FOV设置 = false;
    bool 策略数量 = false;
    bool 加强难度 = false;
    bool 生命恢复 = false;
    bool 强化怪物 = false;
    bool 任务合并 = false;
    bool 解锁普通任务 = false;
    bool 增加任务1 = false;
    bool 增加任务2 = false;
    // ========== 游戏作弊  ==========


    bool 街机连击 = false;
    bool 街机回合 = false;
    bool 跳过代码 = false;
    bool 街机时间 = false;
    bool 坐标游戏 = false;
    bool 迷你游戏 = false;
    bool 管道游戏 = false;

    // ========== 刷怪功能 ==========
    bool 刷怪启用 = false;
    bool 刷怪连续 = false;
    bool 移除怪物上限 = false;
    bool 移除敌人技能CD = false;

    // ========== 装备改装 (军械/头盔/盔甲/披风) ==========
    bool 军械修改 = false;
    bool 头盔修改 = false;
    bool 盔甲修改 = false;
    bool 披风修改 = false;
    bool 地雷编辑 = false;


}

void 无限子弹(bool 开关)
{
    static uintptr_t 无限子弹地址 = 0;
    static uintptr_t 无限子弹2地址 = 0;
    static uintptr_t 无限弹药3地址 = 0;
    static uintptr_t 无限弹药4地址 = 0;
    static uintptr_t 无限弹药5地址 = 0;
    static uintptr_t 加特林子弹地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static std::vector<uint8_t> 原始字节2;
    static std::vector<uint8_t> 原始字节3;
    static std::vector<uint8_t> 原始字节4;
    static std::vector<uint8_t> 原始字节5;
    static std::vector<uint8_t> 原始字节6;
    static bool 已开启 = false;

    // 首次使用时通过特征码搜索地址
    if (无限子弹地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限子弹地址 = PatternScan(mod.base, mod.size, SIG_无限子弹);
            无限子弹2地址 = PatternScan(mod.base, mod.size, SIG_无限子弹2);
            无限弹药3地址 = PatternScan(mod.base, mod.size, SIG_无限弹药3);
            无限弹药4地址 = PatternScan(mod.base, mod.size, SIG_无限弹药4);
            无限弹药5地址 = PatternScan(mod.base, mod.size, SIG_无限弹药5);
            加特林子弹地址 = PatternScan(mod.base, mod.size, SIG_加特林子弹);
        }
        if (无限子弹地址 == 0 || 无限子弹2地址 == 0 || 无限弹药3地址 == 0 ||
            无限弹药4地址 == 0 || 无限弹药5地址 == 0 || 加特林子弹地址 == 0)
        {
            Menu::无限子弹 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())  原始字节  = 读字节数组(无限子弹地址,    5);
        if (原始字节2.empty()) 原始字节2 = 读字节数组(无限子弹2地址,   5);
        if (原始字节3.empty()) 原始字节3 = 读字节数组(无限弹药3地址,   3);
        if (原始字节4.empty()) 原始字节4 = 读字节数组(无限弹药4地址,   5);
        if (原始字节5.empty()) 原始字节5 = 读字节数组(无限弹药5地址,   5);
        if (原始字节6.empty()) 原始字节6 = 读字节数组(加特林子弹地址, 4);

        写字节数组(无限子弹地址,    { 0x0F, 0x1F, 0x44, 0x00, 0x00 });
        写字节数组(无限子弹2地址,   { 0x90, 0x90, 0x90, 0x90, 0x90 });
        写字节数组(无限弹药3地址,   { 0x90, 0x90, 0x90 });
        写字节数组(无限弹药4地址,   { 0x90, 0x90, 0x90, 0x90, 0x90 });
        写字节数组(无限弹药5地址,   { 0x90, 0x90, 0x90, 0x90, 0x90 });
        写字节数组(加特林子弹地址, { 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())  写字节数组(无限子弹地址,    原始字节);
        if (!原始字节2.empty()) 写字节数组(无限子弹2地址,   原始字节2);
        if (!原始字节3.empty()) 写字节数组(无限弹药3地址,   原始字节3);
        if (!原始字节4.empty()) 写字节数组(无限弹药4地址,   原始字节4);
        if (!原始字节5.empty()) 写字节数组(无限弹药5地址,   原始字节5);
        if (!原始字节6.empty()) 写字节数组(加特林子弹地址, 原始字节6);
    }

    已开启 = 开关;
}

void 无限耐力(bool 开关)
{
    static uintptr_t 无限耐力地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    // 首次使用时通过特征码搜索地址
    if (无限耐力地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限耐力地址 = PatternScan(mod.base, mod.size, SIG_无限耐力);
        }
        if (无限耐力地址 == 0)
        {
            Menu::无限耐力 = false;  // 搜索地址为空，菜单返回假
            return;
        }
    }

    if (开关 == 已开启) return;  // 状态未改变，直接退出

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限耐力地址, 5);
        写字节数组(无限耐力地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限耐力地址, 原始字节);
    }

    已开启 = 开关;
}

void 无限手雷(bool 开关)
{
    static uintptr_t 无限手雷地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    // 首次使用时通过特征码搜索地址
    if (无限手雷地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限手雷地址 = PatternScan(mod.base, mod.size, SIG_无限手雷);
        }
        if (无限手雷地址 == 0)
        {
            Menu::无限手雷 = false;  // 搜索地址为空，菜单返回假
            return;
        }
    }

    if (开关 == 已开启) return;  // 状态未改变，直接退出

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限手雷地址, 4);  // 手雷是4字节
        写字节数组(无限手雷地址, { 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限手雷地址, 原始字节);
    }

    已开启 = 开关;
}

void 无限针管(bool 开关)
{
    static uintptr_t 无限针管地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    // 首次使用时通过特征码搜索地址
    if (无限针管地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限针管地址 = PatternScan(mod.base, mod.size, SIG_无限针管);
        }
        if (无限针管地址 == 0)
        {
            Menu::无限针管 = false;  // 搜索地址为空，菜单返回假
            return;
        }
    }

    if (开关 == 已开启) return;  // 状态未改变，直接退出

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限针管地址, 5);  // 针管是5字节
        写字节数组(无限针管地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限针管地址, 原始字节);
    }

    已开启 = 开关;
}

void 单人开门(bool 开关)
{
    static uintptr_t 单人开门地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (单人开门地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            单人开门地址 = PatternScan(mod.base, mod.size, SIG_单人开门);
        }
        if (单人开门地址 == 0)
        {
            Menu::单人开门 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(单人开门地址, 6);
        写字节数组(单人开门地址, { 0x41, 0xB8, 0x03, 0x00, 0x00, 0x00 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(单人开门地址, 原始字节);
    }

    已开启 = 开关;
}

void 无限背包(bool 开关)
{
    static uintptr_t 无限背包地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限背包地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限背包地址 = PatternScan(mod.base, mod.size, SIG_无限背包);
        }
        if (无限背包地址 == 0)
        {
            Menu::无限背包 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限背包地址, 4);
        写字节数组(无限背包地址, { 0x90, 0x90, 0x90,0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限背包地址, 原始字节);
    }

    已开启 = 开关;
}

void 箭头正确(bool 开关)
{
    // 一比一移植用户 2026-08-24 的新 CT 表:
    //   correctcombo: [ENABLE] nop 2 / [DISABLE] db 75 09
    // patch 点就是特征码命中处 (无偏移), 把 jne short 改成 2 个 nop 让判定直通。
    static uintptr_t 箭头正确地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (箭头正确地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        uintptr_t 候选 = 0;
        if (mod.base && mod.size)
        {
            候选 = PatternScan(mod.base, mod.size, SIG_箭头正确);
        }
        if (候选 == 0)
        {
            Menu::箭头正确 = false;
            return;
        }

        // 备份 + 自校验。必须用 安全读内存 (带 __try): 读字节数组 是裸 memcpy, 命中点靠近
        // 内存区块尾部时越界读会直接崩线程, 而本函数会被配置加载(APPLY_SW)在装 hook 之前
        // 调用 —— 崩在这里的症状是菜单完全不出现且毫无提示。
        // 首字节必须是 0x75 (jne short), 对应 CT 的 [DISABLE] db 75 09。
        uint8_t buf[2] = {};
        if (!安全读内存(buf, 候选, 2) || buf[0] != 0x75)
        {
            Menu::箭头正确 = false;
            return;
        }

        原始字节.assign(buf, buf + 2);
        箭头正确地址 = 候选;
    }

    if (开关 == 已开启) return;

    if (开关)
        写字节数组(箭头正确地址, { 0x90, 0x90 });   // nop 2
    else
        写字节数组(箭头正确地址, 原始字节);         // 还原 (CT: db 75 09)

    已开启 = 开关;
}

void 武器无后(bool 开关)
{
    static uintptr_t 武器无后地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (武器无后地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            武器无后地址 = PatternScan(mod.base, mod.size, SIG_武器无后);
        if (武器无后地址 == 0)
        {
            Menu::武器无后 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(武器无后地址, 5);
        写字节数组(武器无后地址, { 0xC3, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(武器无后地址, 原始字节);
    }

    已开启 = 开关;
}

void 准星不晃(bool 开关)
{
    static uintptr_t 准星不晃地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (准星不晃地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            准星不晃地址 = PatternScan(mod.base, mod.size, SIG_准星不晃);
        }
        if (准星不晃地址 == 0)
        {
            Menu::准星不晃 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(准星不晃地址, 4);
        写字节数组(准星不晃地址, { 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(准星不晃地址, 原始字节);
    }

    已开启 = 开关;
}

void 无需换弹(bool 开关)
{
    // 一比一移植用户 2026-08-24 的新 CT 表 (三处 patch):
    //   ReloadDD  = ReloadDDFind+$16  -> nop 5      (CE 的 $16 是十六进制 0x16)
    //   SingleRINF= 函数头            -> C3 CC CC CC CC (直接 ret)
    //   RemoveDec = 命中处            -> nop 2
    // CT 用 readMem 备份原始字节, 这里等价用 安全读内存 存进 static vector。
    static uintptr_t 换弹重载地址 = 0;
    static uintptr_t 换弹跳过地址 = 0;
    static uintptr_t 换弹去减地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static std::vector<uint8_t> 原始字节2;
    static std::vector<uint8_t> 原始字节3;
    static bool 已开启 = false;

    if (换弹重载地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        uintptr_t 重载候选 = 0, 跳过候选 = 0, 去减候选 = 0;
        if (mod.base && mod.size)
        {
            重载候选 = PatternScan(mod.base, mod.size, SIG_换弹重载, 0);
            // 特征码逐字节解码:
            //   0x00  48 8D 04 52              lea rax,[rdx+rdx*2]
            //   0x04  48 8D 0C 85 ?? ?? ?? ??  lea rcx,[rax*4+disp32]
            //   0x0C  49 8B 42 ??              mov rax,[r10+disp8]
            //   0x10  44 89 74 01 ??           mov [rcx+rax+disp8],r14d   <- nop 5 的目标
            // 所以 patch 点是 +0x10, 不是 CT 表写的 +$16: 特征码总长只有 20 字节
            // (0x00~0x13), 0x16 已越过尾部。ModRM 的 74 是 mod=01 带 8 位位移,
            // 故 44 89 74 01 是 5 字节指令(跨 0x10~0x14), 与 nop 5 的长度刚好吻合。
            if (重载候选) 重载候选 += 0x10;

            跳过候选 = PatternScan(mod.base, mod.size, SIG_换弹跳过, 0);
            去减候选 = PatternScan(mod.base, mod.size, SIG_换弹去减, 0);
        }
        if (重载候选 == 0 || 跳过候选 == 0 || 去减候选 == 0)
        {
            Menu::无需换弹 = false;
            return;
        }

        // 备份原始字节。必须用 安全读内存 (带 __try): 读字节数组 是裸 memcpy,
        // 命中点靠近内存区块尾部时越界读会直接崩线程, 而本函数会被配置加载(APPLY_SW)
        // 在装 hook 之前调用 —— 崩在这里的症状是菜单完全不出现且毫无提示。
        uint8_t buf1[5] = {}, buf2[5] = {}, buf3[2] = {};
        if (!安全读内存(buf1, 重载候选, 5) ||
            !安全读内存(buf2, 跳过候选, 5) ||
            !安全读内存(buf3, 去减候选, 2))
        {
            Menu::无需换弹 = false;
            return;
        }

        // 自校验: +0x10 处应是 44 89 74 01 (mov [rcx+rax+disp8],r14d), 去减处应是 FF 0F。
        // 对不上说明特征码命中错位置, 不 patch 以免写坏无关代码。
        if (buf1[0] != 0x44 || buf1[1] != 0x89 || buf1[2] != 0x74 || buf1[3] != 0x01 ||
            buf3[0] != 0xFF || buf3[1] != 0x0F)
        {
            Menu::无需换弹 = false;
            return;
        }

        原始字节.assign(buf1, buf1 + 5);
        原始字节2.assign(buf2, buf2 + 5);
        原始字节3.assign(buf3, buf3 + 2);
        换弹重载地址 = 重载候选;
        换弹跳过地址 = 跳过候选;
        换弹去减地址 = 去减候选;
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        写字节数组(换弹重载地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });   // ReloadDD:  nop 5
        写字节数组(换弹跳过地址, { 0xC3, 0xCC, 0xCC, 0xCC, 0xCC });   // SingleRINF: ret
        写字节数组(换弹去减地址, { 0x90, 0x90 });                     // RemoveDec: nop 2
    }
    else
    {
        写字节数组(换弹重载地址, 原始字节);
        写字节数组(换弹跳过地址, 原始字节2);
        写字节数组(换弹去减地址, 原始字节3);
    }

    已开启 = 开关;
}


void 两枪秒杀(bool 开关)
{
    static uintptr_t 两枪秒杀地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (两枪秒杀地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            两枪秒杀地址 = PatternScan(mod.base, mod.size, SIG_两枪秒杀);
        }
        if (两枪秒杀地址 == 0)
        {
            Menu::两枪秒杀 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(两枪秒杀地址, 7);
        写字节数组(两枪秒杀地址, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(两枪秒杀地址, 原始字节);
    }

    已开启 = 开关;
}

void 怪物跟随(bool 开关)
{
    static uintptr_t 怪物跟随地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (怪物跟随地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            怪物跟随地址 = PatternScan(mod.base, mod.size, SIG_怪物跟随);
        }
        if (怪物跟随地址 == 0)
        {
            Menu::怪物跟随 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(怪物跟随地址, 5);
        写字节数组(怪物跟随地址, { 0xC3, 0x89, 0x5C, 0x24, 0x08 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(怪物跟随地址, 原始字节);
    }

    已开启 = 开关;
}


void 无限兴奋(bool 开关)
{
    static uintptr_t 无限兴奋地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限兴奋地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限兴奋地址 = PatternScan(mod.base, mod.size, SIG_无限兴奋);
        }
        if (无限兴奋地址 == 0)
        {
            Menu::无限兴奋 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限兴奋地址, 5);
        写字节数组(无限兴奋地址, { 0x4D, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限兴奋地址, 原始字节);
    }

    已开启 = 开关;
}



void 街机连击(bool 开关)
{
    static uintptr_t 街机连击地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (街机连击地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            街机连击地址 = PatternScan(mod.base, mod.size, SIG_街机连击);
        }
        if (街机连击地址 == 0)
        {
            Menu::街机连击 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(街机连击地址, 2);
        写字节数组(街机连击地址, { 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(街机连击地址, 原始字节);
    }

    已开启 = 开关;
}



void 街机回合(bool 开关)
{
    static uintptr_t 街机回合地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (街机回合地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            街机回合地址 = PatternScan(mod.base, mod.size, SIG_街机回合);
        }
        if (街机回合地址 == 0)
        {
            Menu::街机回合 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(街机回合地址, 2);
        写字节数组(街机回合地址, { 0xEB, 0x04 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(街机回合地址, 原始字节);
    }

    已开启 = 开关;
}

void 街机时间(bool 开关)
{
    static uintptr_t 街机时间地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (街机时间地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            街机时间地址 = PatternScan(mod.base, mod.size, SIG_街机时间);
        }
        if (街机时间地址 == 0)
        {
            Menu::街机时间 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(街机时间地址, 5);
        写字节数组(街机时间地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(街机时间地址, 原始字节);
    }

    已开启 = 开关;
}



void 坐标游戏(bool 开关)
{
    static uintptr_t 坐标游戏地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (坐标游戏地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            坐标游戏地址 = PatternScan(mod.base, mod.size, SIG_坐标游戏);
        }
        if (坐标游戏地址 == 0)
        {
            Menu::坐标游戏 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(坐标游戏地址, 6);
        写字节数组(坐标游戏地址, { 0xEB, 0x04, 0x8C, 0x01, 0x00, 0x00 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(坐标游戏地址, 原始字节);
    }

    已开启 = 开关;
}



void 迷你游戏(bool 开关)
{
    static uintptr_t 迷你游戏地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (迷你游戏地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            迷你游戏地址 = PatternScan(mod.base, mod.size, SIG_迷你游戏);
        }
        if (迷你游戏地址 == 0)
        {
            Menu::迷你游戏 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(迷你游戏地址, 6);
        写字节数组(迷你游戏地址, { 0xEB, 0x04, 0x8C, 0x01, 0x00, 0x00 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(迷你游戏地址, 原始字节);
    }

    已开启 = 开关;
}



void 管道游戏(bool 开关)
{
    static uintptr_t 管道游戏地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (管道游戏地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            管道游戏地址 = PatternScan(mod.base, mod.size, SIG_管道游戏);
        }
        if (管道游戏地址 == 0)
        {
            Menu::管道游戏 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(管道游戏地址, 10);
        写字节数组(管道游戏地址, { 0x48, 0x89, 0x44, 0x24, 0x38, 0xEB, 0x03, 0x38, 0x76, 0x2F });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(管道游戏地址, 原始字节);
    }

    已开启 = 开关;
}



void 消除伤害(bool 开关)
{
    static uintptr_t 消除伤害地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (消除伤害地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            消除伤害地址 = PatternScan(mod.base, mod.size, SIG_消除伤害);
        }
        if (消除伤害地址 == 0)
        {
            Menu::消除伤害 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(消除伤害地址, 5);
        写字节数组(消除伤害地址, { 0xC3, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(消除伤害地址, 原始字节);
    }

    已开启 = 开关;
}



void 地图资源(bool 开关)
{
    static uintptr_t 地图1地址 = 0;
    static uintptr_t 地图2地址 = 0;
    static uintptr_t 地图3地址 = 0;
    static uintptr_t 地图4地址 = 0;
    static uintptr_t 地图5地址 = 0;
    static uintptr_t 地图6地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static std::vector<uint8_t> 原始字节2;
    static std::vector<uint8_t> 原始字节3;
    static std::vector<uint8_t> 原始字节4;
    static std::vector<uint8_t> 原始字节5;
    static std::vector<uint8_t> 原始字节6;
    static bool 已开启 = false;

    if (地图1地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            地图1地址 = PatternScan(mod.base, mod.size, SIG_地图1);
            地图2地址 = PatternScan(mod.base, mod.size, SIG_地图2);
            地图3地址 = PatternScan(mod.base, mod.size, SIG_地图3);
            地图4地址 = PatternScan(mod.base, mod.size, SIG_地图4);
            地图5地址 = PatternScan(mod.base, mod.size, SIG_地图5);
            地图6地址 = PatternScan(mod.base, mod.size, SIG_地图6);
        }
        if (地图1地址 == 0 || 地图2地址 == 0 || 地图3地址 == 0 ||
            地图4地址 == 0 || 地图5地址 == 0 || 地图6地址 == 0)
        {
            Menu::地图资源 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())  原始字节  = 读字节数组(地图1地址, 5);
        if (原始字节2.empty()) 原始字节2 = 读字节数组(地图2地址, 6);
        if (原始字节3.empty()) 原始字节3 = 读字节数组(地图3地址, 6);
        if (原始字节4.empty()) 原始字节4 = 读字节数组(地图4地址, 2);
        if (原始字节5.empty()) 原始字节5 = 读字节数组(地图5地址, 6);
        if (原始字节6.empty()) 原始字节6 = 读字节数组(地图6地址, 6);

        写字节数组(地图1地址, { 0x66, 0x41, 0xBD, 0x01, 0x00 });
        写字节数组(地图2地址, { 0xEB, 0x04, 0xAC, 0x05, 0x00, 0x00 });
        写字节数组(地图3地址, { 0x0F, 0x87, 0x4E, 0x03, 0x00, 0x00 });
        写字节数组(地图4地址, { 0xEB, 0x1C });
        写字节数组(地图5地址, { 0x90, 0xE9, 0xC9, 0x00, 0x00, 0x00 });
        写字节数组(地图6地址, { 0x90, 0xE9, 0x26, 0x02, 0x00, 0x00 });
    }
    else
    {
        if (!原始字节.empty())  写字节数组(地图1地址, 原始字节);
        if (!原始字节2.empty()) 写字节数组(地图2地址, 原始字节2);
        if (!原始字节3.empty()) 写字节数组(地图3地址, 原始字节3);
        if (!原始字节4.empty()) 写字节数组(地图4地址, 原始字节4);
        if (!原始字节5.empty()) 写字节数组(地图5地址, 原始字节5);
        if (!原始字节6.empty()) 写字节数组(地图6地址, 原始字节6);
    }

    已开启 = 开关;
}



void 护甲穿透(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_护甲穿透);
        if (!原始地址) { Menu::护甲穿透 = false; return; }

        原始字节 = 读字节数组(原始地址, 8);

        补丁代码地址 = 申请内存(100, mod.base);
        if (!补丁代码地址) { Menu::护甲穿透 = false; return; }
        g_护甲穿透补丁地址 = 补丁代码地址;

        uintptr_t 跳回地址 = 原始地址 + 8;

        std::vector<BYTE> 补丁代码 = {
            0x53, 0x51,

            0x48, 0x89, 0x41, 0x18,

            0x8B, 0x58, 0x0C, 0x89, 0x59, 0x0C,
            0x8B, 0x58, 0x10, 0x89, 0x59, 0x10,
            0x8B, 0x58, 0x14, 0x89, 0x59, 0x14,

            0xC7, 0x40, 0x0C, 0x06, 0x00, 0x00, 0x00,
            0xC7, 0x40, 0x10, 0x06, 0x00, 0x00, 0x00,
            0xC7, 0x40, 0x14, 0x06, 0x00, 0x00, 0x00,

            0x59, 0x5B,

            0x0F, 0xB7, 0x40, 0x0C,
            0x66, 0x89, 0x47, 0x18,
        };
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + 补丁代码.size() + 5));
        补丁代码.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            补丁代码.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(8, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}


void 武器舒适(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_武器舒适);
        if (!原始地址) { Log("[武器舒适] sig not found"); Menu::武器舒适 = false; return; }
        Log("[武器舒适] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 19);

        补丁代码地址 = 申请内存(100, 原始地址);
        if (!补丁代码地址) { Log("[武器舒适] alloc failed"); return; }

        uintptr_t 跳回地址 = 原始地址 + 19;

        std::vector<BYTE> 补丁代码 = {
            0x68, 0x00, 0xC0, 0x79, 0x44,                          // push 0x4479C000
            0xF3, 0x0F, 0x10, 0x0C, 0x24,                          // movss xmm1, [rsp]
            0x48, 0x83, 0xC4, 0x08,                                // add rsp, 0x8
            0xEB, 0x08,                                            // jmp +0x8
            0xF3, 0x0F, 0x10, 0x88, 0x54, 0x01, 0x00, 0x00,        // movss xmm1, [rax+0x154]
            0x48, 0x8B, 0xCB,                                      // mov rcx, rbx
            0x0F, 0x29, 0xB4, 0x24, 0x40, 0x06, 0x00, 0x00,        // movaps [rsp+0x640], xmm6
        };
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + 补丁代码.size() + 5));
        补丁代码.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            补丁代码.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(19, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

void 无限弹夹(bool 开关)
{
    static uintptr_t 主武器弹夹地址 = 0;
    static uintptr_t 榴弹手枪弹夹地址 = 0;
    static uintptr_t 镰刀激光弹夹地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static std::vector<uint8_t> 原始字节2;
    static std::vector<uint8_t> 原始字节3;
    static bool 已开启 = false;

    if (主武器弹夹地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            主武器弹夹地址 = PatternScan(mod.base, mod.size, SIG_主武器弹夹);
            榴弹手枪弹夹地址 = PatternScan(mod.base, mod.size, SIG_榴弹手枪弹夹);
            镰刀激光弹夹地址 = PatternScan(mod.base, mod.size, SIG_镰刀激光弹夹);
        }
        if (主武器弹夹地址 == 0 || 榴弹手枪弹夹地址 == 0 || 镰刀激光弹夹地址 == 0)
        {
            Menu::无限弹夹 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())  原始字节  = 读字节数组(主武器弹夹地址,   5);
        if (原始字节2.empty()) 原始字节2 = 读字节数组(榴弹手枪弹夹地址, 3);
        if (原始字节3.empty()) 原始字节3 = 读字节数组(镰刀激光弹夹地址, 5);

        写字节数组(主武器弹夹地址,   { 0x90, 0x90, 0x90, 0x90, 0x90 });
        写字节数组(榴弹手枪弹夹地址, { 0x90, 0x90, 0x90 });
        写字节数组(镰刀激光弹夹地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())  写字节数组(主武器弹夹地址,   原始字节);
        if (!原始字节2.empty()) 写字节数组(榴弹手枪弹夹地址, 原始字节2);
        if (!原始字节3.empty()) 写字节数组(镰刀激光弹夹地址, 原始字节3);
    }

    已开启 = 开关;
}



void 无限补给(bool 开关)
{
    static uintptr_t 无限补给地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限补给地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限补给地址 = PatternScan(mod.base, mod.size, SIG_无限补给);
        }
        if (无限补给地址 == 0)
        {
            Menu::无限补给 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限补给地址, 6);
        写字节数组(无限补给地址, { 0x90, 0xE9, 0xBD, 0x01, 0x00, 0x00 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限补给地址, 原始字节);
    }

    已开启 = 开关;
}



void 超级霸体(bool 开关)
{
    static uintptr_t 超级霸体地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (超级霸体地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            超级霸体地址 = PatternScan(mod.base, mod.size, SIG_超级霸体);
        if (超级霸体地址 == 0)
        {
            Menu::超级霸体 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(超级霸体地址, 6);
        写字节数组(超级霸体地址, { 0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(超级霸体地址, 原始字节);
    }

    已开启 = 开关;
}



void 移除减速(bool 开关)
{
    static uintptr_t 移除减速地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (移除减速地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            移除减速地址 = PatternScan(mod.base, mod.size, SIG_移除减速);
        }
        if (移除减速地址 == 0)
        {
            Menu::移除减速 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(移除减速地址, 4);
        写字节数组(移除减速地址, { 0x41, 0xB6, 0x01, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(移除减速地址, 原始字节);
    }

    已开启 = 开关;
}



void 坠落无伤(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_坠落无伤);
        if (!原始地址) { Log("[坠落无伤] sig not found"); Menu::坠落无伤 = false; return; }
        Log("[坠落无伤] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 7);

        补丁代码地址 = 申请内存(100, 原始地址);
        if (!补丁代码地址) { Log("[坠落无伤] alloc failed"); return; }

        int32_t rbpDisp = 0;
        安全读内存(&rbpDisp, 原始地址 + 3, 4);
        uint32_t rbpOff = (uint32_t)(-(int32_t)rbpDisp);

        std::vector<BYTE> 补丁代码 = 原始字节; // lea rbp,[r11+disp]
        补丁代码.push_back(0x50);              // push rax
        补丁代码.push_back(0x9C);              // pushfq
        补丁代码.insert(补丁代码.end(), { 0x8B, 0x85 }); // mov eax,[rbp+off]
        for (int i = 0; i < 4; i++) 补丁代码.push_back(((BYTE*)&rbpOff)[i]);
        补丁代码.insert(补丁代码.end(), {
            0x3D, 0x32, 0x98, 0x2E, 0xE3,      // cmp eax,E32E9832
            0x75, 0x07,                         // jne +7
            0x9D,                               // popfq
            0x58,                               // pop rax
            0x41, 0x5E,                         // pop r14
            0x5B,                               // pop rbx
            0x5D,                               // pop rbp
            0xC3,                               // ret
            0x9D,                               // popfq
            0x58,                               // pop rax
        });
        uintptr_t 跳回地址 = 原始地址 + 7;
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + 补丁代码.size() + 5));
        补丁代码.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            补丁代码.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(7, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

void 移动射击(bool 开关)
{
    static uintptr_t 移动射击地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (移动射击地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            移动射击地址 = PatternScan(mod.base, mod.size, SIG_移动射击);
        }
        if (移动射击地址 == 0)
        {
            Menu::移动射击 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(移动射击地址, 5);
        写字节数组(移动射击地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(移动射击地址, 原始字节);
    }

    已开启 = 开关;
}



void 无限策略(bool 开关)
{
    static uintptr_t 无限策略地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限策略地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        uintptr_t 命中 = 0;
        if (mod.base && mod.size)
            命中 = PatternScan(mod.base, mod.size, SIG_无限策略);
        // cvttss2si rax,xmm1 在 +0x0A, 其后 +0x0F 是下一条指令, 在这里把 rax 清零
        if (命中)
            无限策略地址 = 命中 + 0x0F;
        if (无限策略地址 == 0)
        {
            Menu::无限策略 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限策略地址, 8);
        写字节数组(无限策略地址, { 0x48, 0x31, 0xC0, 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限策略地址, 原始字节);
    }

    已开启 = 开关;
}

void 无次数限制(bool 开关)
{
    static uintptr_t 无次数限制地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无次数限制地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            无次数限制地址 = PatternScan(mod.base, mod.size, SIG_无次数限制);
        if (无次数限制地址 == 0)
        {
            Menu::无次数限制 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无次数限制地址, 3);
        写字节数组(无次数限制地址, { 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无次数限制地址, 原始字节);
    }

    已开启 = 开关;
}

void 指令球无碰撞(bool 开关)
{
    static uintptr_t 指令球无碰撞地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (指令球无碰撞地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            指令球无碰撞地址 = PatternScan(mod.base, mod.size, SIG_指令球无碰撞);
        if (指令球无碰撞地址 == 0)
        {
            Menu::指令球无碰撞 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(指令球无碰撞地址, 7);
        写字节数组(指令球无碰撞地址, { 0x48, 0x31, 0xC0, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(指令球无碰撞地址, 原始字节);
    }

    已开启 = 开关;
}

void 解锁装备(bool 开关)
{
    static uintptr_t 解锁装备地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (解锁装备地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            解锁装备地址 = PatternScan(mod.base, mod.size, SIG_解锁装备);
        }
        if (解锁装备地址 == 0)
        {
            Menu::解锁装备 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(解锁装备地址, 3);
        写字节数组(解锁装备地址, { 0xB0, 0x01, 0xC3 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(解锁装备地址, 原始字节);
    }

    已开启 = 开关;
}



void 解锁武器(bool 开关)
{
    static uintptr_t 解锁武器地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (解锁武器地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            解锁武器地址 = PatternScan(mod.base, mod.size, SIG_解锁武器);
        }
        if (解锁武器地址 == 0)
        {
            Menu::解锁武器 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(解锁武器地址, 3);
        写字节数组(解锁武器地址, { 0xB0, 0x01, 0xC3 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(解锁武器地址, 原始字节);
    }

    已开启 = 开关;
}



void 解锁策略(bool 开关)
{
    static uintptr_t 解锁策略地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (解锁策略地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            解锁策略地址 = PatternScan(mod.base, mod.size, SIG_解锁策略);
        }
        if (解锁策略地址 == 0)
        {
            Menu::解锁策略 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(解锁策略地址, 5);
        写字节数组(解锁策略地址, { 0xB0, 0x01, 0xC3, 0x24, 0x08 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(解锁策略地址, 原始字节);
    }

    已开启 = 开关;
}



void 解锁其他(bool 开关)
{
    // 三个 hook 点, 每处插入一个循环: 遍历解锁表(步长0xB8), 把每项标志位设为2(已解锁), 再还原原指令。
    // 还原用各 hook 真实原始字节(AOBHook自动保存), 避免手写SIB出错。
    struct 解锁Hook { const char* sig; int 覆盖; };
    static uintptr_t 地址[3] = { 0, 0, 0 };
    static AOBHook* hooks[3] = { nullptr, nullptr, nullptr };
    static uintptr_t cave基址 = 0;
    static bool 初始化 = false;
    static bool 已开启 = false;

    if (!初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        地址[0] = PatternScan(mod.base, mod.size, SIG_解锁其他1);
        地址[1] = PatternScan(mod.base, mod.size, SIG_解锁其他2);
        地址[2] = PatternScan(mod.base, mod.size, SIG_解锁其他3);
        if (!地址[0] || !地址[1] || !地址[2])
        {
            Log("[解锁其他] sig not found 1:0x%llX 2:0x%llX 3:0x%llX", 地址[0], 地址[1], 地址[2]);
            Menu::解锁其他 = false; return;
        }

        // 原指令长度: hook1 带 REX.X 前缀(42)=8字节; hook2/3 无前缀=7字节。覆盖长度必须精确, 否则跳回落在指令中间崩溃。
        int 覆盖[3] = { 8, 7, 7 };
        hooks[0] = new AOBHook(地址[0], 覆盖[0]);
        hooks[1] = new AOBHook(地址[1], 覆盖[1]);
        hooks[2] = new AOBHook(地址[2], 覆盖[2]);

        cave基址 = 申请内存(0x80 * 3, 地址[0]);
        if (!cave基址) { Menu::解锁其他 = false; return; }
        初始化 = true;
    }

    if (!hooks[0]) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        for (int i = 0; i < 3; i++)
        {
            std::vector<BYTE> c;
            // 循环遍历解锁表, 把每项 +0 处写 2 (已解锁); 用 rax 做表内偏移基址(从0x1AA0起,步长0xB8)
            // 寄存器选择对三处统一: 用 rax(偏移累加) + r10/rbx(表基址) — 但三处基址寄存器不同:
            //   1: 表基址在 r10, 索引循环用 rax;  原 mov eax,[rcx+r10+0x1AA0]
            //   2: 表基址在 rax, 循环用 rbx;      原 mov ecx,[rcx+rax+0x1AA0]
            //   3: 表基址在 rbx, 循环用 rax;      原 mov eax,[rcx+rbx+0x1AA0]
            // 为简单且与记事本一致, 分别硬编码每个 cave 的循环。
            if (i == 0)
            {
                // 表基址 r10, 偏移用 rax
                c.insert(c.end(), { 0x50, 0x53, 0x51, 0x9C });             // push rax,rbx,rcx; pushfq
                c.insert(c.end(), { 0xB8, 0xA0, 0x1A, 0x00, 0x00 });       // mov eax,0x1AA0
                // loop:
                c.insert(c.end(), { 0x42, 0x8B, 0x5C, 0x10, 0x04 });       // mov ebx,[rax+r10+04]
                c.insert(c.end(), { 0x85, 0xDB });                         // test ebx,ebx
                c.insert(c.end(), { 0x74, 0x12 });                         // je end (+0x12)
                c.insert(c.end(), { 0x4A, 0x8D, 0x1C, 0x10 });             // lea rbx,[rax+r10]
                c.insert(c.end(), { 0xB9, 0x02, 0x00, 0x00, 0x00 });       // mov ecx,2
                c.insert(c.end(), { 0x89, 0x0B });                         // mov [rbx],ecx
                c.insert(c.end(), { 0x05, 0xB8, 0x00, 0x00, 0x00 });       // add eax,0xB8
                c.insert(c.end(), { 0xEB, 0xE5 });                         // jmp loop
                // end:
                c.insert(c.end(), { 0x9D, 0x59, 0x5B, 0x58 });             // popfq; pop rcx,rbx,rax
            }
            else if (i == 1)
            {
                // 表基址 rax, 偏移用 rbx
                c.insert(c.end(), { 0x53, 0x51, 0x52, 0x9C });             // push rbx,rcx,rdx; pushfq
                c.insert(c.end(), { 0xBB, 0xA0, 0x1A, 0x00, 0x00 });       // mov ebx,0x1AA0
                // loop:
                c.insert(c.end(), { 0x8B, 0x4C, 0x18, 0x04 });             // mov ecx,[rax+rbx+04]
                c.insert(c.end(), { 0x85, 0xC9 });                         // test ecx,ecx
                c.insert(c.end(), { 0x74, 0x13 });                         // je end (+0x13)
                c.insert(c.end(), { 0x48, 0x8D, 0x0C, 0x18 });             // lea rcx,[rax+rbx]
                c.insert(c.end(), { 0xBA, 0x02, 0x00, 0x00, 0x00 });       // mov edx,2
                c.insert(c.end(), { 0x89, 0x11 });                         // mov [rcx],edx
                c.insert(c.end(), { 0x81, 0xC3, 0xB8, 0x00, 0x00, 0x00 }); // add ebx,0xB8
                c.insert(c.end(), { 0xEB, 0xE5 });                         // jmp loop
                // end:
                c.insert(c.end(), { 0x9D, 0x5A, 0x59, 0x5B });             // popfq; pop rdx,rcx,rbx
            }
            else
            {
                // 表基址 rbx, 偏移用 rax
                c.insert(c.end(), { 0x50, 0x51, 0x52, 0x9C });             // push rax,rcx,rdx; pushfq
                c.insert(c.end(), { 0xB8, 0xA0, 0x1A, 0x00, 0x00 });       // mov eax,0x1AA0
                // loop:
                c.insert(c.end(), { 0x8B, 0x4C, 0x18, 0x04 });             // mov ecx,[rax+rbx+04]
                c.insert(c.end(), { 0x85, 0xC9 });                         // test ecx,ecx
                c.insert(c.end(), { 0x74, 0x12 });                         // je end (+0x12)
                c.insert(c.end(), { 0x48, 0x8D, 0x0C, 0x18 });             // lea rcx,[rax+rbx]
                c.insert(c.end(), { 0xBA, 0x02, 0x00, 0x00, 0x00 });       // mov edx,2
                c.insert(c.end(), { 0x89, 0x11 });                         // mov [rcx],edx
                c.insert(c.end(), { 0x05, 0xB8, 0x00, 0x00, 0x00 });       // add eax,0xB8
                c.insert(c.end(), { 0xEB, 0xE6 });                         // jmp loop
                // end:
                c.insert(c.end(), { 0x9D, 0x5A, 0x59, 0x58 });             // popfq; pop rdx,rcx,rax
            }
            // 还原本 hook 的真实原指令 (AOBHook 自动保存的字节)
            c.insert(c.end(), hooks[i]->原始字节.begin(), hooks[i]->原始字节.end());
            // AOBHook 安装时自动追加 jmp 回 地址+覆盖长度
            hooks[i]->安装(cave基址 + 0x80 * i, c);
        }
    }
    else
    {
        for (int i = 0; i < 3; i++) if (hooks[i]) hooks[i]->卸载();
    }

    已开启 = 开关;
}



void 喷射背包(bool 开关)
{
    static uintptr_t 喷射背包1地址 = 0;
    static uintptr_t 喷射背包2地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static std::vector<uint8_t> 原始字节2;
    static bool 已开启 = false;

    if (喷射背包1地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            喷射背包1地址 = PatternScan(mod.base, mod.size, SIG_喷射背包1);
            喷射背包2地址 = PatternScan(mod.base, mod.size, SIG_喷射背包2);
        }
        if (喷射背包1地址 == 0 || 喷射背包2地址 == 0)
        {
            Menu::喷射背包 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())  原始字节  = 读字节数组(喷射背包1地址, 3);
        if (原始字节2.empty()) 原始字节2 = 读字节数组(喷射背包2地址, 5);

        写字节数组(喷射背包1地址, { 0x90, 0x90, 0x90 });
        写字节数组(喷射背包2地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())  写字节数组(喷射背包1地址, 原始字节);
        if (!原始字节2.empty()) 写字节数组(喷射背包2地址, 原始字节2);
    }

    已开启 = 开关;
}



void 喷气背包(bool 开关)
{
    static uintptr_t 喷气背包地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (喷气背包地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            喷气背包地址 = PatternScan(mod.base, mod.size, SIG_喷气背包);
        }
        if (喷气背包地址 == 0)
        {
            Menu::喷气背包 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(喷气背包地址, 4);
        写字节数组(喷气背包地址, { 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(喷气背包地址, 原始字节);
    }

    已开启 = 开关;
}



void 无限护罩(bool 开关)
{
    static uintptr_t 无限护罩地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限护罩地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限护罩地址 = PatternScan(mod.base, mod.size, SIG_无限护罩);
        }
        if (无限护罩地址 == 0)
        {
            Menu::无限护罩 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限护罩地址, 5);
        写字节数组(无限护罩地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限护罩地址, 原始字节);
    }

    已开启 = 开关;
}



void 轨道炮台(bool 开关)
{
    static uintptr_t 轨道炮台地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (轨道炮台地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            轨道炮台地址 = PatternScan(mod.base, mod.size, SIG_轨道炮台);
        }
        if (轨道炮台地址 == 0)
        {
            Menu::轨道炮台 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(轨道炮台地址, 5);
        写字节数组(轨道炮台地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(轨道炮台地址, 原始字节);
    }

    已开启 = 开关;
}



// 永不过热 —— 合并原「镰刀不热」+「激光不热」。
// 两处都是把过热判定的条件跳转 jb(72) 改成无条件 jmp(EB), 各 1 字节。
// 两条特征码互相独立: 只命中一条也照样启用那一条(部分武器生效好过整个功能失效)。
void 永不过热(bool 开关)
{
    static uintptr_t 长枪地址 = 0, 短枪地址 = 0;
    static uint8_t 长枪原始 = 0, 短枪原始 = 0;
    static bool 已扫描 = false;
    static bool 已开启 = false;

    if (!已扫描)
    {
        已扫描 = true;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) { 已扫描 = false; return; }

        uintptr_t s1 = PatternScan(mod.base, mod.size, SIG_永不过热_长枪);
        uintptr_t s2 = PatternScan(mod.base, mod.size, SIG_永不过热_短枪);
        if (s1) 长枪地址 = s1 + OFF_永不过热_长枪;
        if (s2) 短枪地址 = s2 + OFF_永不过热_短枪;

        // 只认原字节确实是 72(jb) 的位置, 防止特征码偏移打歪写坏别的指令
        if (长枪地址) {
            auto b = 读字节数组(长枪地址, 1);
            if (b.size() == 1 && b[0] == 0x72) 长枪原始 = b[0];
            else { Log("[永不过热] 长枪 +%d 不是 72 而是 %02X, 放弃", OFF_永不过热_长枪, b.empty() ? 0 : b[0]); 长枪地址 = 0; }
        }
        if (短枪地址) {
            auto b = 读字节数组(短枪地址, 1);
            if (b.size() == 1 && b[0] == 0x72) 短枪原始 = b[0];
            else { Log("[永不过热] 短枪 +%d 不是 72 而是 %02X, 放弃", OFF_永不过热_短枪, b.empty() ? 0 : b[0]); 短枪地址 = 0; }
        }

        Log("[永不过热] 长枪=0x%llX 短枪=0x%llX",
            (unsigned long long)长枪地址, (unsigned long long)短枪地址);

        if (!长枪地址 && !短枪地址) { Menu::永不过热 = false; return; }
    }

    if (!长枪地址 && !短枪地址) { Menu::永不过热 = false; return; }
    if (开关 == 已开启) return;

    if (开关)
    {
        if (长枪地址) 写字节数组(长枪地址, { 0xEB });   // jb → jmp
        if (短枪地址) 写字节数组(短枪地址, { 0xEB });
    }
    else
    {
        if (长枪地址) 写字节数组(长枪地址, { 长枪原始 });
        if (短枪地址) 写字节数组(短枪地址, { 短枪原始 });
    }

    已开启 = 开关;
}



void 炮台不热(bool 开关)
{
    static uintptr_t 炮台不热地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (炮台不热地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            炮台不热地址 = PatternScan(mod.base, mod.size, SIG_炮台不热);
        }
        if (炮台不热地址 == 0)
        {
            Menu::炮台不热 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(炮台不热地址, 6);
        写字节数组(炮台不热地址, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(炮台不热地址, 原始字节);
    }

    已开启 = 开关;
}



void 无需蓄力(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_无需蓄力);
        if (!原始地址) { Log("[无需蓄力] sig not found"); Menu::无需蓄力 = false; return; }
        Log("[无需蓄力] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 7);

        补丁代码地址 = 申请内存(100, 原始地址);
        if (!补丁代码地址) { Log("[无需蓄力] alloc failed"); return; }

        std::vector<BYTE> 补丁代码 = {
            0x43, 0xC7, 0x44, 0xF7, 0x04, 0xFC, 0xFF, 0x3F, 0x40,  // mov [r15+r14*8+04],403FFFFC
            0xF3, 0x43, 0x0F, 0x10, 0x44, 0xF7, 0x04,              // movss xmm0,[r15+r14*8+04]
        };
        uintptr_t 跳回地址 = 原始地址 + 7;
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + 补丁代码.size() + 5));
        补丁代码.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            补丁代码.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(7, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

// 2026版: 命中 game.dll+77EDB0, 所在函数 game.dll+77EAD0 是"能否开火"判定, 此分支为:
//   movss  xmm0,[rbx+rdi*8+0C]     ; 当前蓄力值
//   comiss xmm0,[rax+94]           ; rax = 武器设置(上一条 call 的返回值), +94 = 蓄力门槛
//   setae  al                      ; 蓄力 >= 门槛 → 可开火
// 旧补丁用 mov eax,3F800000 给 xmm0 赋值, 把 rax 冲掉了 → comiss 读 [3F800094] 访问违例 = 崩溃。
// 新写法: 直接把 setae al (0F 93 C0) 改成 mov al,1 (B0 01 90), 3 字节原地补丁, 不碰任何寄存器, 不需要跳板。
// 旧"地址2"(F3 0F 10 44 D0 0C) 新版命中的是无关代码, 已删除。
// 连发(去红色冷却)已放弃, 实测无效的点: 762DEE 热量写回 / 763053 4C→7C / 762E1E jz→nop / 永不过热 / 蓄力下降速率 +9C。
void 星体蓄力(bool 开关)
{
    static uintptr_t 补丁地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (补丁地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;

        uintptr_t 命中 = PatternScan(mod.base, mod.size, SIG_星体蓄力);
        if (!命中) { Log("[星体蓄力] sig not found"); Menu::星体蓄力 = false; return; }

        // 特征码 +0x0D 处应为 setae al
        uintptr_t 地址 = 命中 + 0x0D;
        std::vector<BYTE> 当前 = 读字节数组(地址, 3);
        if (当前.size() != 3 || 当前[0] != 0x0F || 当前[1] != 0x93 || 当前[2] != 0xC0)
        {
            Log("[星体蓄力] setae 字节不符"); Menu::星体蓄力 = false; return;
        }
        补丁地址 = 地址;
        原始字节 = 当前;
        Log("[星体蓄力] patch at 0x%llX", 补丁地址);
    }

    if (开关 == 已开启) return;

    if (开关)
        写字节数组(补丁地址, { 0xB0, 0x01, 0x90 });   // mov al,1; nop
    else
        写字节数组(补丁地址, 原始字节);

    已开启 = 开关;
}

void 榴弹手枪(bool 开关)
{
    static uintptr_t 榴弹手枪地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (榴弹手枪地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            uintptr_t hit = PatternScan(mod.base, mod.size, SIG_榴弹手枪);
            if (hit) 榴弹手枪地址 = hit + 7; // 2B 5D 5C = sub ebx,[rbp+5C]
        }
        if (榴弹手枪地址 == 0)
        {
            Menu::榴弹手枪 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(榴弹手枪地址, 4);
        写字节数组(榴弹手枪地址, { 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(榴弹手枪地址, 原始字节);
    }

    已开启 = 开关;
}



void 无限增援(bool 开关)
{
    static uintptr_t 无限增援地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限增援地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限增援地址 = PatternScan(mod.base, mod.size, SIG_无限增援);
        }
        if (无限增援地址 == 0)
        {
            Menu::无限增援 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限增援地址, 5);
        写字节数组(无限增援地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限增援地址, 原始字节);
    }

    已开启 = 开关;
}



void 策略秒到(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    // 第二处: add rcx,[rax+18] → xor rcx,rcx + nop
    static uintptr_t 地址2 = 0;
    static std::vector<BYTE> 原始字节2;

    if (地址2 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            地址2 = PatternScan(mod.base, mod.size, SIG_策略秒到2);
        if (地址2)
            原始字节2 = 读字节数组(地址2, 4);   // 48 03 48 18
        else
            Log("[策略秒到2] sig not found");
    }

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_策略秒到);
        if (!原始地址) { Log("[策略秒到] sig not found"); Menu::策略秒到 = false; return; }
        Log("[策略秒到] sig at 0x%llX", 原始地址);

        // 原始14字节:
        //   BA 66F70961          mov edx,6109F766
        //   F3 0F11 04 07        movss [rdi+rax],xmm0
        //   48 8B 46 60          mov rax,[rsi+60]
        原始字节 = 读字节数组(原始地址, 14);

        补丁代码地址 = 申请内存(64, 原始地址);
        if (!补丁代码地址) { Log("[策略秒到] alloc failed"); 原始地址 = 0; 原始字节.clear(); return; }

        std::vector<BYTE> code;

        code.push_back(0x58);                               // pop rax
        code.push_back(0x50);                               // push rax
        code.push_back(0x51);                               // push rcx
        code.insert(code.end(), { 0x48, 0x83, 0xEC, 0x00 }); // sub rsp,00

        code.insert(code.end(), { 0x66, 0x0F, 0x7E, 0xC0 });             // movd eax,xmm0
        code.insert(code.end(), { 0x3D, 0x00, 0x00, 0x00, 0x3F });       // cmp eax,3F000000
        code.insert(code.end(), { 0x7E, 0x09 });                         // jle +9
        code.insert(code.end(), { 0xB8, 0x00, 0x00, 0x00, 0x3F });       // mov eax,3F000000
        code.insert(code.end(), { 0x66, 0x0F, 0x6E, 0xC0 });             // movd xmm0,eax

        code.insert(code.end(), { 0x48, 0x83, 0xC4, 0x00 }); // add rsp,00
        code.push_back(0x59);                               // pop rcx
        code.push_back(0x58);                               // pop rax

        // 原始14字节
        code.insert(code.end(), 原始字节.begin(), 原始字节.end());

        // push rax / mov rax,原始地址+13 / jmp rax
        uintptr_t 跳回 = 原始地址 + 13;
        code.push_back(0x50);
        code.insert(code.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++)
            code.push_back(((uint8_t*)&跳回)[i]);
        code.insert(code.end(), { 0xFF, 0xE0 });

        写字节数组(补丁代码地址, code);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // push rax(1) + mov rax,imm64(10) + jmp rax(2) + pop rax(1) = 14字节
        std::vector<BYTE> 跳转 = { 0x50, 0x48, 0xB8 };
        for (int i = 0; i < 8; i++)
            跳转.push_back(((uint8_t*)&补丁代码地址)[i]);
        跳转.insert(跳转.end(), { 0xFF, 0xE0 });
        跳转.push_back(0x58);        // 跳板的回跳落点
        写字节数组(原始地址, 跳转);

        // 第二处: xor rcx,rcx (3字节) + nop (1字节)
        if (地址2 && !原始字节2.empty())
            写字节数组(地址2, { 0x48, 0x31, 0xC9, 0x90 });
    }
    else
    {
        写字节数组(原始地址, 原始字节);

        if (地址2 && !原始字节2.empty())
            写字节数组(地址2, 原始字节2);
    }
    已开启 = 开关;
}
// 超级射速: hook 点是一条 call (E8 xx xx xx xx, 5字节), 开 = NOP 掉这条 call
void 超级射速(bool 开关)
{
    static uintptr_t 超级射速地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (超级射速地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            超级射速地址 = PatternScan(mod.base, mod.size, SIG_超级射速);
        if (超级射速地址 == 0)
        {
            Log("[超级射速] sig not found");
            Menu::超级射速 = false;
            return;
        }
        Log("[超级射速] sig at 0x%llX", 超级射速地址);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(超级射速地址, 5);
        写字节数组(超级射速地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });  // nop x5
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(超级射速地址, 原始字节);
    }

    已开启 = 开关;
}

void 策略固定(bool 开关)
{
    static uintptr_t 策略固定地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (策略固定地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            策略固定地址 = PatternScan(mod.base, mod.size, SIG_策略固定);
        }
        if (策略固定地址 == 0)
        {
            Menu::策略固定 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(策略固定地址, 9);
        写字节数组(策略固定地址, { 0x41, 0xBD, 0x03, 0x00, 0x00, 0x00, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(策略固定地址, 原始字节);
    }

    已开启 = 开关;
}
// ====== 星球标签: 超级Hook, 一比一还原 CT 表 ======
// CT 站点 game.dll+103DA87 (SIG_星球标签 命中处), 原 17 字节:
//   48 69 FD 30010000  imul rdi,rbp,00000130
//   48 69 F5 18010000  imul rsi,rbp,00000118
//   49 03 FD           add  rdi,r13
// CT 补丁: push rax / mov rax,cave / jmp rax / nop nop nop / pop rax
// CT cave 逐条对应到超级Hook:
//   pop rax + 8组push + sub rsp,40    → 框架自动 (还多存 xmm0~15 与 rflags)
//   mov rcx,r13                       → ctx->r13  (星球表基址)
//   mov edx,ebp                       → ctx->rbp  (星球ID)
//   call hd.dll+1727E0                → 回调里直接 call
//   add rsp,40 + 8组pop               → 框架自动
//   原3条指令 + jmp game.dll+103DA97  → 框架自动搬原字节并回跳
// hd.dll+1727E0 (CT 反汇编):
//   85 D2 / 74 12       test edx,edx / je 1727F6 → ID=0 直接 ret
//   44 8B C2            mov r8d,edx               (ID)
//   48 8B D1            mov rdx,rcx               (星球表基址)
//   48 8B 0D 5F174E00   mov rcx,[hd.dll+653F50]   ← P, 数据结构指针
//   E9 6AC20200         jmp hd.dll+19EA60         (尾调, 游戏自己把数据填进 P)
// !! hd.dll 是 CT 表作者自己的 mod, 本项目输出 Helldivers2.dll, 进程里没有 hd.dll。
//    不 call 它, 也不读它的 P=[hd.dll+653F50]。cave 装进 rcx/rdx 的两个寄存器就是
//    全部输入: rcx=r13(星球表基址), rdx=ebp(星球ID)。
// 做法: 自己开一块 P (g_星球标签P) 顶替 [hd.dll+653F50], 回调里把 19EA60 的拷贝
// 逻辑用 C++ 重写。这样 CE 表那些 P+0x30 / P+0x54 / P+0xD8 偏移可以原样照用。
// hd.dll+19EA60(rcx=P, rdx=表基址, r8d=ID) 一比一对应:
//   mov [rcx+000008C8],rdx                            P+0x8C8 = 表基址
//   mov [rcx+10],r8d                                  P+0x10  = ID
//   lea r9,[rdx+00078C6C]  / mov [rcx+18],r9          DSS源  (全局)
//   imul r10d,r8d,130 / add r10,460E8 / add r10,rdx
//                          / mov [rcx+20],r10         行动源 (每星球)
//   lea rcx,[rdx+000748F8] / mov [r15+28],rcx         效果源 (全局)
//   movups [r14],[r9]   ×2 + mov eax    → P+0x30 拷 0x24
//   movups [rbx],[r10]  ×8 + mov eax    → P+0x54 拷 0x84
//   movups [rdi],[rcx]  ×1              → P+0xD8 拷 0x10
//   三个 call 1908D0(rcx=P+0xE8, r8d=hash) 是把 hash 解析成名称字符串填 P+0x188 起,
//   我们菜单用自己的 HashCombo 显示名字, 这步不需要。
// 条目数取自紧挨 hook 点上方的循环边界 cmp esi,[r13+00078D14]。
void 星球标签(bool 开关)
{
    static int hookID = -1;

    if (开关)
    {
        if (hookID >= 0) return;
        g_星球标签错误[0] = 0;
        ModuleInfo mod = GetGameModule();
        if (!mod.base)
        {
            snprintf(g_星球标签错误, sizeof(g_星球标签错误), "game.dll 未找到");
            Menu::星球标签 = false; return;
        }
        // 站点校验: 特征码只卡两条 imul 的头, 可能命中多处。
        // 按 CT 表验完整三条指令 + 两个立即数 130/118, 命中错处就不装。
        uintptr_t 站点 = 0;
        for (int idx = 0; idx < 32; idx++)
        {
            uintptr_t 命中 = PatternScan(mod.base, mod.size, SIG_星球标签, idx);
            if (!命中) break;
            BYTE t[17] = {};
            if (!安全读内存(t, 命中, sizeof(t))) continue;
            if (t[0]  != 0x48 || t[1]  != 0x69 || t[2]  != 0xFD) continue; // imul rdi,rbp,imm32
            if (t[7]  != 0x48 || t[8]  != 0x69 || t[9]  != 0xF5) continue; // imul rsi,rbp,imm32
            if (t[14] != 0x49 || t[15] != 0x03 || t[16] != 0xFD) continue; // add  rdi,r13
            if (*(uint32_t*)(t + 3)  != 0x130) continue;                   // CT: 00000130
            if (*(uint32_t*)(t + 10) != 0x118) continue;                   // CT: 00000118
            站点 = 命中;
            g_星球标签_步长 = *(uint32_t*)(t + 3);                         // imul 立即数 = 条目步长
            break;
        }
        if (!站点)
        {
            snprintf(g_星球标签错误, sizeof(g_星球标签错误),
                "站点未找到 (imul rdi,rbp,130 / imul rsi,rbp,118 / add rdi,r13)");
            Menu::星球标签 = false; return;
        }

        // 条目数偏移: 取紧挨 hook 点上方的循环边界。CT 布局 (站点 = 103DA87):
        //   站点-0x0B  FF C6                inc esi
        //   站点-0x09  41 3B B5 148D0700    cmp esi,[r13+00078D14]   ← 这条的 disp32
        //   站点-0x02  72 A9                jb  (循环回边)
        // 读不到就用默认 0x78D14, 只影响菜单 ID 上限, 不影响 hook。
        {
            BYTE c[7] = {};
            if (安全读内存(c, 站点 - 0x09, sizeof(c)) &&
                c[0] == 0x41 && c[1] == 0x3B && c[2] == 0xB5)
                g_星球标签_条目计数偏移 = *(uint32_t*)(c + 3);
        }

        g_星球标签命中次数 = 0;
        g_星球标签_表基址 = 0;
        g_星球标签_条目数 = 0;
        memset(g_星球标签P, 0, sizeof(g_星球标签P));
        // CT cave 的 call hd.dll+1727E0 换成自己的回调, 内部即 19EA60 的 C++ 版。
        hookID = 开始Hook_64(站点, [](超级Hook上下文* ctx) {
            uintptr_t 表基址 = ctx->r13;                // CT cave: mov rcx,r13  → 19EA60 的 rdx
            uint32_t  ID     = (uint32_t)ctx->rbp;      // CT cave: mov edx,ebp  → 19EA60 的 r8d
            // 1727E0: test edx,edx / je ret —— ID=0 直接返回
            if (!表基址 || ID == 0) return;

            // 首次命中同步成游戏当前星球, 之后由菜单编辑框接管 (改它可编辑别的星球)
            if (g_星球标签_编辑ID < 0) g_星球标签_编辑ID = (int)ID;
            uint32_t 目标ID = (uint32_t)g_星球标签_编辑ID;

            uintptr_t P = g_星球标签_P;
            // 19EA60 的三个源地址。CT 的 r8d 固定是当前星球, 这里换成编辑框选的 ID。
            uintptr_t DSS源  = 表基址 + g_星球标签_块A偏移;                        // lea r9,[rdx+78C6C]
            uintptr_t 行动源 = 表基址 + (uintptr_t)目标ID * g_星球标签_步长
                                      + g_星球标签_块B偏移;                        // imul+add+add
            uintptr_t 效果源 = 表基址 + g_星球标签_块C偏移;                        // lea rcx,[rdx+748F8]

            *(uintptr_t*)(P + 星球标签_P_表基址) = 表基址;   // mov [rcx+8C8],rdx
            *(uint32_t*) (P + 星球标签_P_ID)     = 目标ID;   // mov [rcx+10],r8d
            *(uintptr_t*)(P + 星球标签_P_DSS源)  = DSS源;    // mov [rcx+18],r9
            *(uintptr_t*)(P + 星球标签_P_行动源) = 行动源;   // mov [rcx+20],r10
            *(uintptr_t*)(P + 星球标签_P_效果源) = 效果源;   // mov [r15+28],rcx

            // 三块 movups 拷贝。CT 有 cmp [rcx+10],r8d / je 只在 ID 变时刷,
            // 我们每次都刷 —— 菜单要看实时值, 每帧拷 0xB8 字节可忽略。
            安全读内存((void*)(P + 星球标签_P_DSS),  DSS源,  星球标签_长_DSS);
            安全读内存((void*)(P + 星球标签_P_行动), 行动源, 星球标签_长_行动);
            安全读内存((void*)(P + 星球标签_P_效果), 效果源, 星球标签_长_效果);

            g_星球标签_表基址 = 表基址;
            g_星球标签_末次ID = ID;
            g_星球标签_条目数 = *(uint32_t*)(表基址 + g_星球标签_条目计数偏移);
            g_星球标签命中次数++;
        });
        if (hookID < 0)
        {
            snprintf(g_星球标签错误, sizeof(g_星球标签错误), "超级Hook 安装失败 @%llX", 站点);
            Menu::星球标签 = false; return;
        }
        g_星球标签有效 = true;
    }
    else
    {
        if (hookID < 0) return;
        结束Hook_64(hookID);
        hookID = -1;
        g_星球标签有效 = false;
        g_星球标签命中次数 = 0;
        g_星球标签_表基址 = 0;
        g_星球标签_条目数 = 0;
        g_星球标签_编辑ID = -1;   // 下次开启重新同步成游戏当前星球
    }
}



void 策略移位(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_策略移位);
        if (!原始地址) { Log("[策略移位] sig not found"); Menu::策略移位 = false; return; }
        Log("[策略移位] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 10);

        补丁代码地址 = 申请内存(100, 原始地址);
        if (!补丁代码地址) { Log("[策略移位] alloc failed"); return; }

        // 布局:
        //   +0x00  C7 05 [rel32] 00006040   mov [slot], 0x40600000  (10字节)
        //   +0x0A  F2 44 0F 10 9C 10 E0 02 00 00  movsd xmm11,[rax+rdx+2E0]  (10字节, 2026版 xmm13→xmm11)
        //   +0x14  F3 44 0F 58 1D [rel32]    addss xmm11,[slot]  (9字节)
        //   +0x1D  E9 [rel32]                jmp 回原始地址+10  (5字节)
        //   +0x22  00 00 00 00               slot (4字节)

        uintptr_t slot地址    = 补丁代码地址 + 0x22;
        uintptr_t c705指令地址 = 补丁代码地址 + 0x00;
        uintptr_t addss指令地址 = 补丁代码地址 + 0x14;
        uintptr_t jmp指令地址  = 补丁代码地址 + 0x1D;

        int32_t c705偏移  = (int32_t)(slot地址 - (c705指令地址 + 10));
        int32_t addss偏移 = (int32_t)(slot地址 - (addss指令地址 + 9));
        uintptr_t 跳回地址 = 原始地址 + 10;
        int32_t 跳回偏移  = (int32_t)(跳回地址 - (jmp指令地址 + 5));

        std::vector<BYTE> 补丁代码 = {
            // +0x00 mov [slot], 0x40600000
            0xC7, 0x05,
            ((BYTE*)&c705偏移)[0], ((BYTE*)&c705偏移)[1], ((BYTE*)&c705偏移)[2], ((BYTE*)&c705偏移)[3],
            0x00, 0x00, 0x60, 0x40,
            // +0x0A movsd xmm11,[rax+rdx+2E0]
            0xF2, 0x44, 0x0F, 0x10, 0x9C, 0x10, 0xE0, 0x02, 0x00, 0x00,
            // +0x14 addss xmm11,[slot]
            0xF3, 0x44, 0x0F, 0x58, 0x1D,
            ((BYTE*)&addss偏移)[0], ((BYTE*)&addss偏移)[1], ((BYTE*)&addss偏移)[2], ((BYTE*)&addss偏移)[3],
            // +0x1D jmp 回原始地址+10
            0xE9,
            ((BYTE*)&跳回偏移)[0], ((BYTE*)&跳回偏移)[1], ((BYTE*)&跳回偏移)[2], ((BYTE*)&跳回偏移)[3],
            // +0x22 slot
            0x00, 0x00, 0x00, 0x00,
        };

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(10, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

// 2026 版: game.dll+91A501 - 89 41 14 - mov [rcx+14],eax  → 3 个 nop
// 旧版是 9 字节 shellcode hook (mov rax,[rax+50] / cmp rcx,0xB2 / mov [rax+r13+14],ecx),
// 本版本这条写入是独立的 3 字节指令, 直接 nop 掉即可, 不需要申请内存做跳板。
// 该指令没有分支跳进来(邻近的 jz 目标在 +0xF), nop 掉不会破坏控制流。
void 炮台无敌(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_炮台无敌);
        if (!原始地址) { Log("[炮台无敌] sig not found"); Menu::炮台无敌 = false; return; }
        Log("[炮台无敌] sig at 0x%llX", 原始地址);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(原始地址, 3);
        写字节数组(原始地址, { 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

#if 0   // ---- 旧版实现 (9 字节 shellcode hook), 保留备查 ----
void 炮台无敌_旧(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_炮台无敌);
        if (!原始地址) { Log("[炮台无敌] sig not found"); Menu::炮台无敌 = false; return; }
        Log("[炮台无敌] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 9);

        补丁代码地址 = 申请内存(100, 原始地址);
        if (!补丁代码地址) { Log("[炮台无敌] alloc failed"); return; }

        // shellcode 布局:
        //   +0x00  48 8B 40 50              mov rax,[rax+50]         (4B, 执行原第一条指令)
        //   +0x04  48 81 F9 B2 00 00 00     cmp rcx,0xB2            (7B)
        //   +0x0B  0F 85 05 00 00 00        jne +5                  (6B)
        //   +0x11  B9 99 99 99 00           mov ecx,0x999999        (5B)
        //   +0x16  42 89 4C 28 14           mov [rax+r13+14],ecx    (5B, 原第二条指令)
        //   +0x1B  E9 [rel32]               jmp 回原始地址+9         (5B)
        //   total = 4+7+6+5+5+5 = 32 字节

        uintptr_t 跳回地址 = 原始地址 + 9;
        uintptr_t jmp指令地址 = 补丁代码地址 + 0x1B;
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (jmp指令地址 + 5));

        std::vector<BYTE> 补丁代码 = {
            0x48, 0x8B, 0x40, 0x50,                                     // mov rax,[rax+50]
            0x48, 0x81, 0xF9, 0xB2, 0x00, 0x00, 0x00,                   // cmp rcx,0xB2
            0x0F, 0x85, 0x05, 0x00, 0x00, 0x00,                         // jne +5
            0xB9, 0x99, 0x99, 0x99, 0x00,                               // mov ecx,0x999999
            0x42, 0x89, 0x4C, 0x28, 0x14,                               // mov [rax+r13+14],ecx
            0xE9,
            ((BYTE*)&跳回偏移)[0], ((BYTE*)&跳回偏移)[1], ((BYTE*)&跳回偏移)[2], ((BYTE*)&跳回偏移)[3],
        };

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(9, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
#endif  // ---- 旧版实现结束 ----

void 炮台常在(bool 开关)
{
    static uintptr_t 炮台常在地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (炮台常在地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            炮台常在地址 = PatternScan(mod.base, mod.size, SIG_炮台常在);
        }
        if (炮台常在地址 == 0)
        {
            Menu::炮台常在 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(炮台常在地址, 6);
        写字节数组(炮台常在地址, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(炮台常在地址, 原始字节);
    }

    已开启 = 开关;
}
void 清除炮台(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_清空炮台);
        if (!原始地址) { Menu::清除炮台 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}

// 地雷编辑: 捕获 minefield 参数表指针 (game.dll+4741E0 函数返回 rax)
// minefield_label 在 shellcode 尾部的 8 字节槽, hook 激活后被游戏函数填充
static uintptr_t g_地雷补丁地址 = 0;  // shellcode 基址 (由 地雷编辑() 初始化)
static uintptr_t g_地雷参数表 = 0;    // 指向 Minefield 参数表

void 地雷编辑(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_地雷编辑);
        if (!原始地址) { Log("[地雷编辑] sig not found"); Menu::地雷编辑 = false; return; }
        Log("[地雷编辑] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 5);

        补丁代码地址 = 申请内存(256, 原始地址);
        if (!补丁代码地址) { Log("[地雷编辑] alloc failed"); return; }
        g_地雷补丁地址 = 补丁代码地址;

        // shellcode 布局:
        //   +0x00  lea rsp,[rsp-28]          (5B)
        //   +0x05  call +0x1F                 (5B)  调用原始函数(从+0x1F开始)
        //   +0x0A  lea rsp,[rsp+28]          (5B)
        //   +0x0F  push rbx                  (1B)
        //   +0x10  mov rbx,[label]           (10B) rbx = minefield_label 地址
        //   +0x1A  mov [rbx],rax             (3B)  存储返回的指针
        //   +0x1D  pop rbx                   (1B)
        //   +0x1E  ret                       (1B)  返回调用者
        //   +0x1F  48 89 5C 24 18           (5B)  原始第一条指令
        //   +0x24  E9 [rel32]                (5B)  JMP 回 原始地址+5
        //   +0x29  minefield_label            (8B)  存储指针的槽

        uintptr_t labelAddr = 补丁代码地址 + 0x29;  // minefield_label 位置
        uintptr_t 原始函数体 = 补丁代码地址 + 0x1F;
        uintptr_t 跳回目标 = 原始地址 + 5;
        uintptr_t jmpBackAddr = 原始函数体 + 5;
        int32_t jmpBackOff = (int32_t)(跳回目标 - (jmpBackAddr + 5));

        std::vector<BYTE> 补丁代码 = {
            // +0x00  lea rsp,[rsp-28]
            0x48, 0x8D, 0x64, 0x24, 0xD8,
            // +0x05  call +0x1F (= 0x05+5+0x15 = 0x1F); rel32 = 0x15
            0xE8, 0x15, 0x00, 0x00, 0x00,
            // +0x0A  lea rsp,[rsp+28]
            0x48, 0x8D, 0x64, 0x24, 0x28,
            // +0x0F  push rbx
            0x53,
            // +0x10  mov rbx, labelAddr
            0x48, 0xBB,
            ((BYTE*)&labelAddr)[0], ((BYTE*)&labelAddr)[1], ((BYTE*)&labelAddr)[2], ((BYTE*)&labelAddr)[3],
            ((BYTE*)&labelAddr)[4], ((BYTE*)&labelAddr)[5], ((BYTE*)&labelAddr)[6], ((BYTE*)&labelAddr)[7],
            // +0x1A  mov [rbx],rax
            0x48, 0x89, 0x03,
            // +0x1D  pop rbx
            0x5B,
            // +0x1E  ret
            0xC3,
            // +0x1F  原始第一条指令: mov [rsp+18],rbx
            0x48, 0x89, 0x5C, 0x24, 0x18,
            // +0x24  JMP 回 原始地址+5
            0xE9,
            ((BYTE*)&jmpBackOff)[0], ((BYTE*)&jmpBackOff)[1], ((BYTE*)&jmpBackOff)[2], ((BYTE*)&jmpBackOff)[3],
            // +0x29  minefield_label 初始值 0
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        };

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(5, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
        g_地雷参数表 = 0;
    }
    已开启 = 开关;
}


void 无限机炮(bool 开关)
{
    static uintptr_t 无限机炮地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限机炮地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限机炮地址 = PatternScan(mod.base, mod.size, SIG_无限机炮);
        }
        if (无限机炮地址 == 0)
        {
            Menu::无限机炮 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限机炮地址, 5);
        写字节数组(无限机炮地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限机炮地址, 原始字节);
    }

    已开启 = 开关;
}



void 防弹盾牌(bool 开关)
{
    /*static uintptr_t 补丁代码地址 = 0;
    static AOBHook 防弹盾牌Hook(Game模块 + 偏移_防弹盾牌无敌, 15);*/

    // 只初始化一次
    //if (补丁代码地址 == 0)
    //{
    //    补丁代码地址 = 申请内存(100, Game模块);

    //    uintptr_t 跳回地址 = (Game模块 + 偏移_防弹盾牌无敌) + 15;

    //    std::vector<BYTE> 补丁代码 = {
    //        0x48, 0x85, 0xF6,                                           // test rsi, rsi
    //        0x74, 0x21,                                                 // je +0x21
    //        0x50,                                                       // push rax
    //        0x48, 0xB8, 0x5C, 0x7A, 0x89, 0xC3, 0x1A, 0xD7, 0xC8, 0x12, // mov rax, 0x12C8D71AC3897A5C
    //        0x48, 0x39, 0x06,                                           // cmp [rsi], rax
    //        0x75, 0x11,                                                 // jne +0x11
    //        0x0F, 0x2F, 0x0D, 0x34, 0x00, 0x00, 0x00,                   // comiss xmm1, [rip+0x34]
    //        0x76, 0x08,                                                 // jbe +0x8
    //        0xF3, 0x0F, 0x10, 0x0D, 0x2A, 0x00, 0x00, 0x00,             // movss xmm1, [rip+0x2A]
    //        0x58,                                                       // pop rax
    //        0xF3, 0x41, 0x0F, 0x5C, 0xCE,                               // subss xmm1, xmm14
    //        0xF3, 0x43, 0x0F, 0x11, 0x4C, 0x27, 0x4C,                   // movss [r15+r12+0x4C], xmm1
    //        0x0F, 0x28, 0xD1,                                           // movaps xmm2, xmm1
    //        0xFF, 0x25, 0x00, 0x00, 0x00, 0x00                          // jmp [rip+0]
    //    };

    //    // 追加跳回地址（小端序）
    //    for (int i = 0; i < sizeof(uintptr_t); i++)
    //        补丁代码.push_back(reinterpret_cast<BYTE*>(&跳回地址)[i]);

    //    写字节数组(补丁代码地址, 补丁代码);

    //    // 写入浮点数值 5.0f 到申请内存 + 0x50
    //    写<float>(补丁代码地址 + 0x50, 5.0f);
    //}

    //if (开关)
    //{
    //    防弹盾牌Hook.安装(补丁代码地址);
    //}
    //else
    //{
    //    防弹盾牌Hook.卸载();
    //}
}

void 破解地堡(bool 开关)
{
    static uintptr_t 破解地堡地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (破解地堡地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            破解地堡地址 = PatternScan(mod.base, mod.size, SIG_破解地堡);
        }
        if (破解地堡地址 == 0)
        {
            Menu::破解地堡 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(破解地堡地址, 6);
        写字节数组(破解地堡地址, { 0x41, 0xB8, 0x03, 0x00, 0x00, 0x00 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(破解地堡地址, 原始字节);
    }

    已开启 = 开关;
}



void 天气变好(bool 开关)
{
    static uintptr_t 天气变好1地址 = 0;
    static uintptr_t 天气变好2地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static std::vector<uint8_t> 原始字节2;
    static bool 已开启 = false;

    if (天气变好1地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            天气变好1地址 = PatternScan(mod.base, mod.size, SIG_天气变好1);
            天气变好2地址 = PatternScan(mod.base, mod.size, SIG_天气变好2);
        }
        if (天气变好1地址 == 0 || 天气变好2地址 == 0)
        {
            Menu::天气变好 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())  原始字节  = 读字节数组(天气变好1地址, 3);
        if (原始字节2.empty()) 原始字节2 = 读字节数组(天气变好2地址, 5);

        写字节数组(天气变好1地址, { 0xC3, 0x90, 0x90 });
        写字节数组(天气变好2地址, { 0xC3, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())  写字节数组(天气变好1地址, 原始字节);
        if (!原始字节2.empty()) 写字节数组(天气变好2地址, 原始字节2);
    }

    已开启 = 开关;
}



void 无需策略(bool 开关)
{
    static uintptr_t 无需策略地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无需策略地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无需策略地址 = PatternScan(mod.base, mod.size, SIG_无需策略);
        }
        if (无需策略地址 == 0)
        {
            Menu::无需策略 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无需策略地址, 6);
        // 原指令必须是 0F 84 rel32。写死 E9 15 02 00 00 会在位移变化后跳进指令中间崩溃。
        if (原始字节.size() >= 6 && 原始字节[0] == 0x0F && 原始字节[1] == 0x84)
        {
            int32_t rel = 0;
            memcpy(&rel, &原始字节[2], 4);
            int32_t jmpRel = rel + 1;
            std::vector<uint8_t> patch = { 0xE9, 0, 0, 0, 0, 0x90 };
            memcpy(&patch[1], &jmpRel, 4);
            写字节数组(无需策略地址, patch);
        }
        else
        {
            Log("[无需策略] 命中不是 je rel32, 取消");
            Menu::无需策略 = false;
            已开启 = false;
            return;
        }
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无需策略地址, 原始字节);
    }

    已开启 = 开关;
}



void 无限强化(bool 开关)
{
    static uintptr_t 无限强化地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (无限强化地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            无限强化地址 = PatternScan(mod.base, mod.size, SIG_无限强化);
        }
        if (无限强化地址 == 0)
        {
            Menu::无限强化 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(无限强化地址, 5);
        写字节数组(无限强化地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(无限强化地址, 原始字节);
    }

    已开启 = 开关;
}



void 减少仇恨(bool 开关)
{
    static uintptr_t 减少仇恨地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (减少仇恨地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            减少仇恨地址 = PatternScan(mod.base, mod.size, SIG_减少仇恨);
        }
        if (减少仇恨地址 == 0)
        {
            Menu::减少仇恨 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(减少仇恨地址, 5);
        写字节数组(减少仇恨地址, { 0x30, 0xC0, 0xC3, 0xCC, 0xCC });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(减少仇恨地址, 原始字节);
    }

    已开启 = 开关;
}



void 敌人感知(bool 开关)
{
    static uintptr_t 敌人感知地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (敌人感知地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            敌人感知地址 = PatternScan(mod.base, mod.size, SIG_敌人感知);
        }
        if (敌人感知地址 == 0)
        {
            Menu::敌人感知 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(敌人感知地址, 4);
        写字节数组(敌人感知地址, { 0xF3, 0x0F, 0x59, 0xC4 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(敌人感知地址, 原始字节);
    }

    已开启 = 开关;
}

void 人物状态(bool 开关)
{
    static uintptr_t 原始地址 = 0;      // game.dll+985378
    static uintptr_t 跳板地址 = 0;      // 申请的内存
    static std::vector<uint8_t> 原始字节; // 原始5字节
    static bool 已开启 = false;

    // 只初始化一次
    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base == 0) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_人物状态);
        if (!原始地址) { Log("[人物状态] sig not found"); return; }
        原始字节 = 读字节数组(原始地址, 5);

        // 只申请一次内存
        跳板地址 = 申请内存(100, Game模块);

        // 拼装shellcode：push rax / mov rax,跳板+0x50 / mov [rax],rsi / pop rax / 原始指令 / jmp 原始地址+5
        std::vector<BYTE> 字节集;

        字节集.push_back(0x50);                           // push rax

        字节集.push_back(0x48);                           // mov rax, &g_人物状态存值
        字节集.push_back(0xB8);
        uintptr_t 存值地址 = (uintptr_t)&g_人物状态存值;
        for (int i = 0; i < 8; i++)
            字节集.push_back(((BYTE*)&存值地址)[i]);

        字节集.push_back(0x48); 字节集.push_back(0x89);     // mov [rax], rbp  (结构基址在 rbp, SIG_人物状态 = mulss [rbp+4])
        字节集.push_back(0x28);

        字节集.push_back(0x58);                           // pop rax

        BYTE 原指令[] = { 0xF3, 0x0F, 0x59, 0x45, 0x04 }; // mulss xmm0,[rbp+04]
        字节集.insert(字节集.end(), 原指令, 原指令 + 5);

        uintptr_t 跳回 = 原始地址 + 5;                     // jmp 原始地址+5
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + 字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集.push_back(((BYTE*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        int32_t 跳偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> 跳转 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转.push_back(((BYTE*)&跳偏移)[i]);
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

// 人物速度数据 (人物速度.CT - spd_label)
struct SpeedData
{
    volatile float PlayerMultiplier;           // +0x00: Player Multiplier
    volatile float PlayerMultiplierOnShip;     // +0x04: Player Multiplier On Ship
    volatile float ExosuitMultiplier;          // +0x08: Exosuit Multiplier
    volatile float EnemyMultiplier;            // +0x0C: Enemy Multiplier
    volatile float CivilianMultiplier;         // +0x10: Civilian Multiplier
    volatile float SoldierMultiplier;          // +0x14: Soldier Multiplier
};
static SpeedData g_速度数据 = { 4.0f, 2.5f, 2.0f, 0.0f, 1.5f, 3.0f };

void 人物速度(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t sc地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_人物速度);
        if (!原始地址) { Menu::人物速度 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);

        sc地址 = 申请内存(512, mod.base);
        if (!sc地址) { Menu::人物速度 = false; return; }
    }

    if (!sc地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // 浮点常量（IEEE 754）
        uint32_t f8   = 0x41000000; // 8.0f   → 敌人默认速度
        uint32_t f15  = 0x41700000; // 15.0f  → 敌人
        uint32_t f5   = 0x40A00000; // 5.0f   → 民兵
        uint32_t f10  = 0x41200000; // 10.0f  → 飞船上步兵（跳过）
        uint32_t f100 = 0x42C80000; // 100.0f → 机甲/玩家
        uint32_t f30  = 0x41F00000; // 30.0f  → 飞船上玩家
        uint32_t f50  = 0x42480000; // 50.0f  → 士兵分支
        uint32_t f80  = 0x42A00000; // 80.0f  → 玩家判断
        uint32_t f110 = 0x42DC0000; // 110.0f → 士兵跳过

        uintptr_t dataAddr = (uintptr_t)&g_速度数据;

        std::vector<BYTE> c;

        // ── 序言：保存 rax，加载 dataAddr 到 rax ──────────────────────────────
        // push rax
        c.push_back(0x50);
        // mov rax, imm64
        c.push_back(0x48); c.push_back(0xB8);
        for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&dataAddr)[i]);

        // ── 读取 [rbx+14] 到 ecx，开始分支判断 ──────────────────────────────
        // mov ecx,[rbx+14]
        c.push_back(0x8B); c.push_back(0x4B); c.push_back(0x14);

        // cmp ecx, 8.0f  → je applyenemy
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f8)[i]);
        size_t je_e1 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // cmp ecx, 15.0f → je applyenemy
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f15)[i]);
        size_t je_e2 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // cmp ecx, 5.0f  → je applycivil
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f5)[i]);
        size_t je_civ = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // cmp [rbx+10], 5  → jne check_type01
        c.push_back(0x83); c.push_back(0x7B); c.push_back(0x10); c.push_back(0x05);
        size_t jne_type05 = c.size();
        c.push_back(0x0F); c.push_back(0x85); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // cmp ecx, 10.0f → je check_type01（飞船上步兵，跳过不处理）
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f10)[i]);
        size_t je_skip10 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // cmp ecx, 100.0f → je applymech
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f100)[i]);
        size_t je_mech1 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // cmp ecx, 30.0f → je applyship
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f30)[i]);
        size_t je_ship = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // jmp check_28_15（默认：检查 [rbx+28]）
        size_t jmp_check28 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── applyenemy_default：mov eax,[rax+14] (SoldierMultiplier) → write ──
        size_t applyenemy_default = c.size();
        // mov eax,[rax+14]  → SoldierMultiplier (+0x14)
        c.push_back(0x8B); c.push_back(0x40); c.push_back(0x14);
        size_t jmp_write1 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── applycivil_entry：检查 [rbx+18] ──────────────────────────────────
        size_t applycivil_entry = c.size();
        // cmp [rbx+18], 10.0f → je applyenemy_default
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x18);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f10)[i]);
        size_t je_civ_enemy = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // mov eax,[rax+10]  → CivilianMultiplier (+0x10)
        c.push_back(0x8B); c.push_back(0x40); c.push_back(0x10);
        size_t jmp_write2 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── applymech：检查 [rbx+14]/[rbx+18]/[rbx+28]/[rbx+2C] ─────────────
        size_t applymech = c.size();
        // cmp ecx, 100.0f → jne check_2C_A0
        c.push_back(0x81); c.push_back(0xF9);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f100)[i]);
        size_t jne_mech_100 = c.size();
        c.push_back(0x0F); c.push_back(0x85); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // cmp [rbx+18], 100.0f → jne applyenemy_default
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x18);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f100)[i]);
        size_t jne_mech_18 = c.size();
        c.push_back(0x0F); c.push_back(0x85); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // cmp [rbx+28], 80.0f → je load_player
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x28);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f80)[i]);
        size_t je_28_80 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // cmp [rbx+2C], 100.0f → jne applyenemy_default
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x2C);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f100)[i]);
        size_t jne_2C_100 = c.size();
        c.push_back(0x0F); c.push_back(0x85); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── load_player：mov eax,[rax+00] (PlayerMultiplier) ─────────────────
        size_t load_player = c.size();
        // mov eax,[rax]  → PlayerMultiplier (+0x00)
        c.push_back(0x8B); c.push_back(0x00);
        size_t jmp_write3 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── applyship：mov eax,[rax+04] (PlayerMultiplierOnShip) ─────────────
        size_t applyship = c.size();
        // mov eax,[rax+4]  → PlayerMultiplierOnShip (+0x04)
        c.push_back(0x8B); c.push_back(0x40); c.push_back(0x04);
        size_t jmp_write4 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── check_type01：cmp [rbx+10],1 → je applymech ──────────────────────
        size_t check_type01 = c.size();
        // cmp [rbx+10], 1 → je applymech
        c.push_back(0x83); c.push_back(0x7B); c.push_back(0x10); c.push_back(0x01);
        size_t je_type01 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // cmp [rbx+18], 50.0f → je check_soldier
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x18);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f50)[i]);
        size_t je_18_50 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // cmp [rbx+18], 30.0f → jne applyenemy_default
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x18);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f30)[i]);
        size_t jne_18_30 = c.size();
        c.push_back(0x0F); c.push_back(0x85); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // mov eax,[rax+0C]  → EnemyMultiplier (+0x0C)
        c.push_back(0x8B); c.push_back(0x40); c.push_back(0x0C);
        size_t jmp_write5 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── check_2C_A0：cmp [rbx+2C],80.0f → je load_player ─────────────────
        size_t check_2C_A0 = c.size();
        // cmp [rbx+2C], 80.0f → je load_player
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x2C);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f80)[i]);
        size_t je_2C_80 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // jmp applyenemy_default
        size_t jmp_enemy_def2 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── check_28_15：cmp [rbx+28],15.0f → je applymech ───────────────────
        size_t check_28_15 = c.size();
        // cmp [rbx+28], 15.0f → je applymech
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x28);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f15)[i]);
        size_t je_28_15 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // jmp applyenemy_default
        size_t jmp_enemy_def3 = c.size();
        c.push_back(0xE9); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);

        // ── check_soldier：cmp [rbx+2C],110.0f → je applyenemy_default ───────
        size_t check_soldier = c.size();
        // cmp [rbx+2C], 110.0f → je applyenemy_default
        c.push_back(0x81); c.push_back(0x7B); c.push_back(0x2C);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&f110)[i]);
        size_t je_2C_110 = c.size();
        c.push_back(0x0F); c.push_back(0x84); c.push_back(0); c.push_back(0); c.push_back(0); c.push_back(0);
        // mov eax,[rax+08]  → ExosuitMultiplier (+0x08)
        c.push_back(0x8B); c.push_back(0x40); c.push_back(0x08);
        // fall through to write

        // ── write：mov [rbx+6C],eax; pop rax; 原始指令 mulss xmm1,[rbx+6C] ───
        size_t write_speed = c.size();
        // mov [rbx+6C], eax
        c.push_back(0x89); c.push_back(0x43); c.push_back(0x6C);
        // pop rax
        c.push_back(0x58);
        // mulss xmm1,[rbx+6C]  （原始5字节）
        c.push_back(0xF3); c.push_back(0x0F); c.push_back(0x59); c.push_back(0x4B); c.push_back(0x6C);

        // ── 跳回原始地址+5 ────────────────────────────────────────────────────
        uintptr_t 跳回地址 = 原始地址 + 5;
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (sc地址 + (int)c.size() + 5));
        c.push_back(0xE9);
        for (int i = 0; i < 4; i++) c.push_back(((BYTE*)&跳回偏移)[i]);

        // ── 填充所有跳转偏移 ──────────────────────────────────────────────────
        // 6字节 JCC：偏移字段在 +2，next_ip = offset_pos+4（相对于偏移字段起始）
        auto fill6 = [&](size_t op, size_t target) {
            int32_t rel = (int32_t)(target - (op + 4));
            memcpy(&c[op], &rel, 4);
        };
        // 5字节 JMP E9：偏移字段在 +1，next_ip = offset_pos+4
        auto fill5 = [&](size_t op, size_t target) {
            int32_t rel = (int32_t)(target - (op + 4));
            memcpy(&c[op], &rel, 4);
        };

        fill6(je_e1 + 2,       applyenemy_default);
        fill6(je_e2 + 2,       applyenemy_default);
        fill6(je_civ + 2,      applycivil_entry);
        fill6(jne_type05 + 2,  check_type01);
        fill6(je_skip10 + 2,   check_type01);
        fill6(je_mech1 + 2,    applymech);
        fill6(je_ship + 2,     applyship);
        fill5(jmp_check28 + 1, check_28_15);
        fill5(jmp_write1 + 1,  write_speed);
        fill6(je_civ_enemy + 2, applyenemy_default);
        fill5(jmp_write2 + 1,  write_speed);
        fill6(jne_mech_100 + 2, check_2C_A0);
        fill6(jne_mech_18 + 2,  applyenemy_default);
        fill6(je_28_80 + 2,    load_player);
        fill6(jne_2C_100 + 2,  applyenemy_default);
        fill5(jmp_write3 + 1,  write_speed);
        fill5(jmp_write4 + 1,  write_speed);
        fill6(je_type01 + 2,   applymech);
        fill6(je_18_50 + 2,    check_soldier);
        fill6(jne_18_30 + 2,   applyenemy_default);
        fill5(jmp_write5 + 1,  write_speed);
        fill6(je_2C_80 + 2,    load_player);
        fill5(jmp_enemy_def2 + 1, applyenemy_default);
        fill6(je_28_15 + 2,    applymech);
        fill5(jmp_enemy_def3 + 1, applyenemy_default);
        fill6(je_2C_110 + 2,   applyenemy_default);

        写字节数组(sc地址, c);

        // patch 原始地址：E9 跳到 shellcode
        std::vector<BYTE> patch(5, 0x90);
        int32_t 跳偏移 = (int32_t)(sc地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
// 实体交换数据 (11.CT - Entity Swapper)
// 1:1 还原自 CE codecave: game.dll+1486DC7 → 代码洞 → hd.dll+1643A0
//   CE 逻辑(hd.dll+1643A0):
//     mov rax,[hd.dll+635998]   ; 取全局指针
//     cmp [rax+30],rcx          ; rcx = 命中点捕获的 game 侧 rax(实体指针)
//     je  done                  ; 相同 → 跳过(去重)
//     mov [rax+30],rcx          ; 不同 → 存入 *(全局)+0x30
//   即: 捕获命中点的 rax, 带去重地缓存到一个全局。本 mod 用全局变量替代旧 mod 的 635998→+0x30 结构链。
uintptr_t g_捕获实体 = 0;     // 对应 CE 中缓存的 *(*(hd.dll+635998))+0x30

// 菜单"当前武器": 基于捕获指针, 读写 [g_捕获实体+0x08] 的 8 字节(武器 hash)。
static const uintptr_t 捕获武器偏移 = 0x08;
static bool g_捕获武器下拉 = false;

// ── 武器原值备份表(安全网) ───────────────────────────────────────────────
// 用户首次点到某武器、hook 第一次捕获该指针时, 记录 [实体+0x08] 的原始 8 字节。
// 关键规则: insert-if-absent —— 同一实体只在"首次出现"时记录, 之后绝不覆盖,
//   否则会把用户改后的值当成原值, 还原失效。
// hook 回调跑在游戏线程, 菜单读写跑在渲染线程, 共享此表故必须加锁。
struct 武器备份项 {
    uintptr_t 字段地址;   // 实体 + 捕获武器偏移 (实际读写处)
    uint64_t  原始值;     // 首次捕获时的 8 字节
    bool      已修改;     // 是否被菜单改过(决定是否需要还原)
};
static std::map<uintptr_t, 武器备份项> g_武器备份;  // key = 实体指针
static std::mutex g_武器备份锁;

// SEH 读取辅助: 不能与 C++ 析构对象(如 lock_guard)同处一个函数, 故单独剥出。
static uint64_t 安全读u64(uintptr_t 地址)
{
    __try { return *(volatile uint64_t*)地址; }   // 命中点游戏自己已在读此地址, 安全
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

// SEH 写入辅助: 同上, 与 lock_guard 等析构对象分离。写成功返回 true。
static bool 安全写i32(uintptr_t 地址, int32_t 值)
{
    __try { *(volatile int32_t*)地址 = 值; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool 安全读i32(uintptr_t 地址, int32_t& 出)
{
    __try { 出 = *(volatile int32_t*)地址; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool 安全读f32(uintptr_t 地址, float& 出)
{
    __try { 出 = *(volatile float*)地址; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool 安全写f32(uintptr_t 地址, float 值)
{
    __try { *(volatile float*)地址 = 值; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool 安全写u64(uintptr_t 地址, uint64_t 值)
{
    __try { *(volatile uint64_t*)地址 = 值; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// 首次捕获某实体时登记原值(insert-if-absent)。返回该实体的字段地址。
static uintptr_t 登记武器备份(uintptr_t 实体)
{
    uintptr_t 字段 = 实体 + 捕获武器偏移;
    std::lock_guard<std::mutex> lk(g_武器备份锁);
    auto it = g_武器备份.find(实体);
    if (it == g_武器备份.end())
    {
        武器备份项 项{};
        项.字段地址 = 字段;
        项.原始值 = 安全读u64(字段);
        项.已修改 = false;
        g_武器备份[实体] = 项;
    }
    return 字段;
}

static void 还原武器(uintptr_t 实体);
static void 还原全部武器();

void 实体交换(bool 开关)
{
    static int hookID = -1;

    if (开关)
    {
        if (hookID >= 0) return;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) { Menu::实体交换 = false; return; }

        uintptr_t 原始地址 = PatternScan(mod.base, mod.size, 仓库武器替换);
        if (!原始地址) { Log("[实体交换] sig not found"); Menu::实体交换 = false; return; }
        Log("[实体交换] sig at 0x%llX", 原始地址);

        // 1:1 还原 CE codecave: 命中点捕获 rax。首次见到某实体时登记原值备份(安全网)。
        // stub 自动保护/恢复全部寄存器并补跑被覆盖的原指令, 回调只读 ctx->rax。
        hookID = 开始Hook_64(原始地址, [](超级Hook上下文* ctx) {
            uintptr_t 实体 = ctx->rax;
            if (实体 == 0) return;
            if (g_捕获实体 != 实体)        // cmp [rax+30],rcx / je
                g_捕获实体 = 实体;         // mov [rax+30],rcx
            登记武器备份(实体);            // insert-if-absent, 永不覆盖原值
        });
        if (hookID < 0) { Log("[实体交换] 安装失败"); Menu::实体交换 = false; return; }
    }
    else
    {
        if (hookID < 0) return;
        结束Hook_64(hookID);
        hookID = -1;
        g_捕获实体 = 0;
        // 注意: 关闭 hook 只停止捕获, 不自动还原。改过的值保持不变,
        //       还原仅由菜单"还原当前"/"还原全部"手动触发。
    }
}

// 敌人替换: hook TemplateToHashIdFunc, 生成时把原实体 ID 换成新 ID
struct 敌人替换项 {
    uint64_t 原ID = 0;
    uint64_t 新ID = 0;
};
static std::vector<敌人替换项> g_敌人替换表;
static std::mutex g_敌人替换锁;

static uint64_t 查找敌人替换ID(uint64_t 原ID)
{
    if (原ID == 0) return 0;
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    for (const auto& 项 : g_敌人替换表) {
        if (项.原ID == 原ID)
            return 项.新ID;
    }
    return 0;
}

static void 添加敌人替换(uint64_t 原ID, uint64_t 新ID)
{
    if (!原ID || !新ID || 原ID == 新ID) return;
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    for (auto& 项 : g_敌人替换表) {
        if (项.原ID == 原ID) { 项.新ID = 新ID; return; }
    }
    g_敌人替换表.push_back({ 原ID, 新ID });
}

static void 删除敌人替换(size_t 下标)
{
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    if (下标 < g_敌人替换表.size())
        g_敌人替换表.erase(g_敌人替换表.begin() + static_cast<std::vector<敌人替换项>::difference_type>(下标));
}

// 按原ID删除映射(列表式UI把目标改回"无"时调用)。没有则忽略。
static void 删除敌人替换按原ID(uint64_t 原ID)
{
    if (!原ID) return;
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    for (auto it = g_敌人替换表.begin(); it != g_敌人替换表.end(); ++it) {
        if (it->原ID == 原ID) { g_敌人替换表.erase(it); return; }
    }
}

// 一键把候选表里的所有怪物都替换成同一个目标(列表式UI"一键替换全部"用)。
// 目标自己不映射(避免自替换)。先清空旧表再整表重建。
static void 全部替换为(const std::vector<HashEntry>& 候选, uint64_t 目标ID)
{
    if (!目标ID) return;
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    g_敌人替换表.clear();
    for (const auto& e : 候选) {
        if (e.hash == 0 || e.hash == 目标ID) continue;   // 跳过[无]项和目标自身
        g_敌人替换表.push_back({ e.hash, 目标ID });
    }
}

static void 清空敌人替换()
{
    std::lock_guard<std::mutex> lk(g_敌人替换锁);
    g_敌人替换表.clear();
}

void 敌人替换(bool 开关)
{
    static int hookID = -1;

    if (开关)
    {
        if (hookID >= 0) return;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) { Menu::敌人替换 = false; return; }

        uintptr_t 原始地址 = PatternScan(mod.base, mod.size, SIG_模板转Hash);
        if (!原始地址) { Log("[敌人替换] TemplateToHashIdFunc sig not found"); Menu::敌人替换 = false; return; }
        Log("[敌人替换] sig at 0x%llX", 原始地址);

        // 最新 hd dump TemplateToHashIdFunc:
        //   特征仍是 49 8B C5 48 8B 8C 24 ?? ?? ?? ?? 48 33 CC (14 字节)
        //   codecave: mov rcx, r13 / call handler
        //   handler:  hash = *[rcx]; 命中替换表则 *[rcx] = 新ID
        // r13 是指向模板 hash 的指针, 不能再把 r13 本身当成 hash 值改掉。
        hookID = 开始Hook_64(原始地址, [](超级Hook上下文* ctx) {
            uint64_t r13 = ctx->r13;
            if (!r13) return;

            static bool s_logged = false;
            auto 是用户指针 = [](uint64_t p) -> bool {
                return p >= 0x10000 && (p & 0xFFFF800000000000ULL) == 0;
            };

            if (是用户指针(r13)) {
                uint64_t 原ID = 安全读u64(r13);
                if (!s_logged) {
                    s_logged = true;
                    Log("[敌人替换] r13=0x%llX [r13]=%llu",
                        (unsigned long long)r13, (unsigned long long)原ID);
                }
                uint64_t 新ID = 查找敌人替换ID(原ID);
                if (新ID) {
                    安全写u64(r13, 新ID);
                    return;
                }
            }

            uint64_t 新ID = 查找敌人替换ID(r13);
            if (!s_logged) {
                s_logged = true;
                Log("[敌人替换] r13(值)=%llu", (unsigned long long)r13);
            }
            if (新ID) {
                ctx->r13 = 新ID;
                ctx->rax = 新ID;
            }
        });
        if (hookID < 0) { Log("[敌人替换] 安装失败"); Menu::敌人替换 = false; return; }
    }
    else
    {
        if (hookID < 0) return;
        结束Hook_64(hookID);
        hookID = -1;
    }
}

// 写入武器值并标记"已修改"(菜单改 HashCombo 时调用)。写前确保已登记备份。
static void 写入武器(uintptr_t 实体, uint64_t 新值)
{
    登记武器备份(实体);   // 防御: 若菜单先于 hook(理论上不会), 也先存原值
    std::lock_guard<std::mutex> lk(g_武器备份锁);
    auto it = g_武器备份.find(实体);
    if (it == g_武器备份.end()) return;
    if (安全写u64(it->second.字段地址, 新值)) it->second.已修改 = true;
}

// 还原指定实体的武器原值(菜单"还原当前"用)。无备份则忽略。
static void 还原武器(uintptr_t 实体)
{
    std::lock_guard<std::mutex> lk(g_武器备份锁);
    auto it = g_武器备份.find(实体);
    if (it == g_武器备份.end()) return;
    安全写u64(it->second.字段地址, it->second.原始值);
    it->second.已修改 = false;
}

// 还原所有改过的武器(菜单"还原全部"用), 完成后清空备份表。
static void 还原全部武器()
{
    std::lock_guard<std::mutex> lk(g_武器备份锁);
    for (auto& kv : g_武器备份)
    {
        if (!kv.second.已修改) continue;
        安全写u64(kv.second.字段地址, kv.second.原始值);
    }
    g_武器备份.clear();
}

void 护甲词条(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_护甲词条);
        if (原始地址 == 0)
        {
            Log("[护甲词条] 特征码未找到");
            Menu::开启修改 = false;
            return;
        }

        原始字节 = 读字节数组(原始地址, 8);

        补丁代码地址 = 申请内存(128, mod.base);
        if (!补丁代码地址) { Menu::开启修改 = false; return; }
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t dataAddr = (uintptr_t)&g_护甲词条;

        std::vector<BYTE> sc;

        // 原始8字节先执行
        sc.insert(sc.end(), { 0x49, 0x8B, 0x43, 0x20 });          // mov rax,[r11+20]
        sc.insert(sc.end(), { 0x48, 0x8B, 0x34, 0xC8 });          // mov rsi,[rax+rcx*8]
        // 保存 rax，写入 rsi 到 g_护甲词条
        sc.push_back(0x50);                                        // push rax
        sc.push_back(0x48); sc.push_back(0xB8);                   // mov rax, dataAddr
        for (int i = 0; i < 8; i++) sc.push_back(((uint8_t*)&dataAddr)[i]);
        sc.insert(sc.end(), { 0x48, 0x89, 0x30 });                // mov [rax],rsi
        sc.push_back(0x58);                                        // pop rax
        // 跳回原始地址+8
        uintptr_t 跳回 = 原始地址 + 8;
        int32_t rel = (int32_t)(跳回 - (补丁代码地址 + (int)sc.size() + 5));
        sc.push_back(0xE9);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);

        写字节数组(补丁代码地址, sc);

        // patch 原始地址：前5字节写 E9 跳转，剩余3字节 NOP
        std::vector<BYTE> patch(8, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}






void 玩家投掷(bool 开关)
{
    static uintptr_t 投掷Hook地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 投掷Hook = nullptr;

    // 首次初始化
    if (投掷Hook地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        投掷Hook地址 = PatternScan(mod.base, mod.size, SIG_玩家投掷);
        if (投掷Hook地址 == 0)
        {
            Log("[玩家投掷] 特征码未找到");
            return;
        }

        补丁代码地址 = 申请内存(128, 投掷Hook地址);
        投掷Hook = new AOBHook(投掷Hook地址, 8);
    }

    if (投掷Hook地址 == 0 || !投掷Hook) return;

    if (开关)
    {
        uintptr_t dataAddr = (uintptr_t)&g_玩家投掷指针;

        std::vector<BYTE> 补丁代码;

        // push rax
        补丁代码.push_back(0x50);
        // push rbx
        补丁代码.push_back(0x53);
        // lea rax,[rax+0C]
        补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x40, 0x0C });
        // mov rbx, dataAddr
        补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&dataAddr)[i]);
        // mov [rbx],rax
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });
        // pop rbx
        补丁代码.push_back(0x5B);
        // pop rax
        补丁代码.push_back(0x58);
        // 原指令: mov ebx,[rax+68]
        补丁代码.insert(补丁代码.end(), { 0x8B, 0x58, 0x68 });
        // 原指令: mov edx,0xF6FA9626
        补丁代码.insert(补丁代码.end(), { 0xBA, 0x26, 0x96, 0xFA, 0xF6 });

        投掷Hook->安装(补丁代码地址, 补丁代码);
    }
    else
    {
        投掷Hook->卸载();
    }
}



void 武器配件(bool 开关)
{
    static uintptr_t 配件Hook地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 配件Hook = nullptr;

    // 首次初始化
    if (配件Hook地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        配件Hook地址 = PatternScan(mod.base, mod.size, SIG_武器配件);
        if (配件Hook地址 == 0)
        {
            Log("[武器配件] 特征码未找到");
            return;
        }

        补丁代码地址 = 申请内存(128, 配件Hook地址);
        配件Hook = new AOBHook(配件Hook地址, 7);
    }

    if (配件Hook地址 == 0 || !配件Hook) return;

    if (开关)
    {
        uintptr_t dataAddr = (uintptr_t)&g_武器配件指针;

        std::vector<BYTE> 补丁代码;

        // push rax
        补丁代码.push_back(0x50);
        // push rbx
        补丁代码.push_back(0x53);
        // lea rax, [rdi+rcx*8]
        补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x04, 0xCF });
        // mov rbx, dataAddr
        补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&dataAddr)[i]);
        // mov [rbx], rax
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });
        // pop rbx
        补丁代码.push_back(0x5B);
        // pop rax
        补丁代码.push_back(0x58);
        // 原指令: mov rdx,rdi
        补丁代码.insert(补丁代码.end(), { 0x48, 0x8B, 0xD7 });
        // 原指令: lea r9d,[rcx+02]
        补丁代码.insert(补丁代码.end(), { 0x44, 0x8D, 0x49, 0x02 });

        配件Hook->安装(补丁代码地址, 补丁代码);
    }
    else
    {
        配件Hook->卸载();
    }
}




// 健康组件: 用游戏的 FindHealthComponentByHashId 函数主动按哈希查询 (HD2WeaponEditor 方式)
// 不再 inline hook + 走动捕获; 开关仅控制是否解析查找函数地址。
// 实际查询/读写在菜单 RenderHealthComponent 里, 用 g_健康组件.目标哈希 调用查找函数。
typedef uintptr_t(__fastcall* FindHealthComp_t)(void* param);

void 健康组件(bool 开关)
{
    static bool 已开启 = false;
    if (开关 == 已开启) return;

    if (开关)
    {
        if (g_健康组件.查找函数 == 0)
        {
            ModuleInfo mod = GetGameModule();
            if (!mod.base || !mod.size) { Log("[健康组件] game.dll 不可用"); Menu::健康组件 = false; return; }
            uintptr_t imul = PatternScan(mod.base, mod.size, SIG_健康组件);
            if (!imul) { Log("[健康组件] imul 0x5650 未找到"); Menu::健康组件 = false; return; }

            uintptr_t fn = 0;
            for (int i = 0; i < 0x200 && imul >= mod.base + (uintptr_t)i; i++)
            {
                uint8_t b[9] = {};
                if (!安全读内存(b, imul - i, 9)) continue;
                if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[3] == 0x28
                    && b[4] == 0x4C && b[5] == 0x8B && b[6] == 0xD1)
                {
                    fn = imul - i;
                    break;
                }
            }
            if (!fn)
            {
                for (int i = 0; i < 0x200 && imul >= mod.base + (uintptr_t)i; i++)
                {
                    uint8_t b[4] = {};
                    if (!安全读内存(b, imul - i, 4)) continue;
                    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[3] == 0x28)
                    {
                        fn = imul - i;
                        break;
                    }
                }
            }
            if (!fn) { Log("[健康组件] 找到 imul 但回退不到函数入口 (imul=0x%llX)", (unsigned long long)imul); Menu::健康组件 = false; return; }
            g_健康组件.查找函数 = fn;
            Log("[健康组件] FindHealthComp at 0x%llX (imul=0x%llX, rva=+0x%llX)",
                (unsigned long long)fn, (unsigned long long)imul,
                (unsigned long long)(fn - mod.base));
        }
        已开启 = true;
    }
    else
    {
        g_健康组件.组件地址 = 0;
        已开启 = false;
    }
}

// 用目标哈希调用游戏函数, 返回该实体健康组件地址 (失败返回0)
static uintptr_t 健康组件_查询(uint64_t hashId)
{
    if (!hashId || !g_健康组件.查找函数) return 0;
    struct { uint64_t id; int32_t pad; } param = { hashId, 0 };
    __try {
        return ((FindHealthComp_t)g_健康组件.查找函数)(&param);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

// 生命组件伤害区域布局 (2026-09, 由 game.dll 拷贝循环核实):
//   默认区 DamageableZoneInfo  @+0x40, 大小 0x1C8
//   数组 DamageableZones[38]   @+0x208, 步长 0x228 (= 0x1C8 Info + 0x60 Actors)
//   ZoneName 在 Info+0x70 (前面两个 EffectSetting 各 0x38)
//   元素伤害 [4]{u32 type, float mul} @+0x53FC
// 返回值指向 ZoneName, 区域字段偏移仍从 0x00/0x5C/0x78 起。
static const uintptr_t HP_ZONE_DEFAULT = 0x40;
static const uintptr_t HP_ZONE_ARRAY   = 0x208;
static const uintptr_t HP_ZONE_STRIDE  = 0x228;
static const uintptr_t HP_ZONE_NAME    = 0x70;
static const uintptr_t HP_ELEM         = 0x53FC;
static const int       HP_ZONE_MAX     = 38;

static uintptr_t 生命区域基址(uintptr_t hp, int zi)
{
    if (!hp) return 0;
    if (zi <= 0) return hp + HP_ZONE_DEFAULT + HP_ZONE_NAME;
    return hp + HP_ZONE_ARRAY + HP_ZONE_NAME + (uintptr_t)(zi - 1) * HP_ZONE_STRIDE;
}




void 武器属性(bool 开关)
{
    // 特征码扫描版: SIG_武器属性1 ("66 0F 6E 40 04 41") 全部12处 + SIG_武器属性2 ("66 0F 6E 40 04 0F") 只取第二处。
    // 都是 movd xmm0,[rax+04] (5字节), 统一把 rax 存入 g_武器属性指针。一次申请内存, 所有跳板共用。
    static bool 初始化成功 = false;
    static std::vector<AOBHook*> hooks;

    if (!开关)
    {
        if (初始化成功) { Log("[武器属性] 卸载 %d 个Hook", (int)hooks.size()); for (auto* h : hooks) if (h) h->卸载(); }
        return;
    }

    // 关掉再开: hook 已经卸载但 初始化成功 还是 true, 原来会直接 return 什么都不做,
    // 功能就永久失效了。这里把已存在的 hook 重新装回去 (地址和跳板都还在)。
    if (初始化成功)
    {
        bool 有未装的 = false;
        for (auto* h : hooks) if (h && !h->已安装) { 有未装的 = true; break; }
        if (有未装的)
        {
            int n = 0;
            for (auto* h : hooks) if (h && !h->已安装) { h->重新安装(); n++; }
            Log("[武器属性] 重新安装 %d 个Hook", n);
        }
        return;
    }

    if (!初始化成功)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) { Log("[武器属性] Game模块不存在"); return; }

        std::vector<uintptr_t> 匹配 = PatternScanAllMatches(mod.base, mod.size, SIG_武器属性1, 32);
        Log("[武器属性] sig1 命中 %d 处", (int)匹配.size());

        // SIG_武器属性2 只取第二个匹配 (index=1) —— 新版实测正确的是第二处。
        std::vector<uintptr_t> 匹配2 = PatternScanAllMatches(mod.base, mod.size, SIG_武器属性2, 32);
        if (匹配2.size() >= 2)
        {
            匹配.push_back(匹配2[1]);
            Log("[武器属性] sig2 命中 %d 处, 取索引1 = game.dll+0x%llX",
                (int)匹配2.size(), (unsigned long long)(匹配2[1] - mod.base));
        }
        else
        {
            // 命中数不足 2 时原来是静默跳过, 功能少装一个 hook 却不报错。
            Log("[武器属性] 警告: sig2 只命中 %d 处 (需要>=2), 该 hook 未安装", (int)匹配2.size());
        }

        if (匹配.empty()) { Log("[武器属性] 特征码未找到"); return; }
        Log("[武器属性] 共 %d 处待安装 (sig1全部 + sig2第二个)", (int)匹配.size());

        uintptr_t base = 申请内存(0x40 * 匹配.size(), 匹配[0]);
        if (base == 0) { Log("[武器属性] 申请内存失败"); return; }

        uintptr_t dataAddr = (uintptr_t)&g_武器属性指针;
        for (size_t i = 0; i < 匹配.size(); i++)
        {
            AOBHook* h = new AOBHook(匹配[i], 5);   // movd xmm0,[rax+04] 5字节
            std::vector<BYTE> 补丁;
            补丁.push_back(0x53);                                  // push rbx
            补丁.push_back(0x48); 补丁.push_back(0xBB);            // mov rbx, imm64
            for (int k = 0; k < 8; k++) 补丁.push_back(((uint8_t*)&dataAddr)[k]);
            补丁.insert(补丁.end(), { 0x48, 0x89, 0x03 });         // mov [rbx], rax
            补丁.push_back(0x5B);                                  // pop rbx
            补丁.insert(补丁.end(), h->原始字节.begin(), h->原始字节.end()); // 还原真实原指令
            h->安装(base + 0x40 * i, 补丁);
            hooks.push_back(h);
        }
        // 原来直接报 hooks.size(), 那是"尝试"的个数; 安装可能因跳转距离超限失败,
        // 报实际装上的数量才看得出问题。
        int 实装 = 0;
        for (auto* h : hooks) if (h && h->已安装) 实装++;
        Log("[武器属性] 已安装 %d / %d 个Hook", 实装, (int)hooks.size());
        初始化成功 = true;
        return;
    }
}

void 射击模式(bool 开关)
{
    static uintptr_t 射击模式地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 射击模式Hook = nullptr;

    // 首次初始化
    if (射击模式地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        // 拷贝循环第一圈 (rdx 刚被设成 9):
        //   48 8B CE                mov rcx,rsi
        //   BA 09 00 00 00          mov edx,9
        //   48 8D 89 80 00 00 00    lea rcx,[rcx+80]
        //   0F 10 00                movups xmm0,[rax]      ← 挂这里
        //   48 8D 80 80 00 00 00    lea rax,[rax+80]
        // 此时 rax=表条目, rcx=实例+0x80, dest=rcx-0x80。
        uintptr_t sig = PatternScan(mod.base, mod.size, SIG_射击模式);
        if (sig == 0)
        {
            Log("[射击模式] 特征码未找到");
            Menu::射击模式 = false;
            return;
        }
        uintptr_t 目标 = sig + SIG_射击模式_偏移;

        // 校验: movups xmm0,[rax] + lea rax,[rax+80] (10 字节, E9 只需 5)
        {
            std::vector<BYTE> 校验 = 读字节数组(目标, 10);
            const BYTE 期望[10] = { 0x0F, 0x10, 0x00, 0x48, 0x8D, 0x80, 0x80, 0x00, 0x00, 0x00 };
            if (校验.size() != 10 || memcmp(校验.data(), 期望, 10) != 0)
            {
                Log("[射击模式] 目标不是 movups+lea rax @0x%llX (sig=0x%llX)", 目标, sig);
                Menu::射击模式 = false;
                return;
            }
        }

        射击模式地址 = 目标;
        Log("[射击模式] sig=0x%llX hook=0x%llX", sig, 射击模式地址);

        补丁代码地址 = 申请内存(128, 射击模式地址);
        if (!补丁代码地址) { Log("[射击模式] alloc failed"); 射击模式地址 = 0; return; }
        射击模式Hook = new AOBHook(射击模式地址, 10);
    }

    if (射击模式地址 == 0 || 补丁代码地址 == 0 || !射击模式Hook) return;

    if (开关)
    {
        uintptr_t tableAddr = (uintptr_t)&g_射击模式表指针;
        uintptr_t instAddr  = (uintptr_t)&g_射击模式指针;

        // rdx==9 只在拷贝循环第一圈成立, 用来丢掉别的调用路径。
        // rax = 哈希表条目 (源), rcx = 实例+0x80 (目的地+0x80)。
        std::vector<BYTE> 补丁代码;
        补丁代码.push_back(0x50);                              // push rax
        补丁代码.push_back(0x53);                              // push rbx
        补丁代码.push_back(0x9C);                              // pushfq
        补丁代码.insert(补丁代码.end(), { 0x48, 0x83, 0xFA, 0x09 });   // cmp rdx,09
        size_t jne = 补丁代码.size();
        补丁代码.insert(补丁代码.end(), { 0x75, 0x00 });        // jne 跳过 (回填)
        补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);     // mov rbx,tableAddr
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&tableAddr)[i]);
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });  // mov [rbx],rax
        补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x59, 0x80 }); // lea rbx,[rcx-80h]
        补丁代码.push_back(0x48); 补丁代码.push_back(0xB8);     // mov rax,instAddr
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&instAddr)[i]);
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x18 });  // mov [rax],rbx
        size_t 跳过 = 补丁代码.size();                          // ← popfq 的位置
        补丁代码[jne + 1] = (BYTE)(跳过 - (jne + 2));
        补丁代码.push_back(0x9D);                              // 跳过: popfq
        补丁代码.push_back(0x5B);                              // pop rbx
        补丁代码.push_back(0x58);                              // pop rax
        // 还原偷走的 10 字节: movups xmm0,[rax] + lea rax,[rax+80]
        补丁代码.insert(补丁代码.end(),
            射击模式Hook->原始字节.begin(), 射击模式Hook->原始字节.end());
        // AOBHook 自动追加 jmp 回 射击模式地址+10

        射击模式Hook->安装(补丁代码地址, 补丁代码);
    }
    else
    {
        射击模式Hook->卸载();
    }
}

void 武器射速(bool 开关)
{
    static uintptr_t 射速1地址 = 0;
    static uintptr_t 射速2地址 = 0;
    static uintptr_t 三叉射速地址 = 0;
    static uintptr_t 补丁代码1地址 = 0;
    static uintptr_t 补丁代码2地址 = 0;
    static uintptr_t 补丁代码3地址 = 0;
    static uintptr_t 三叉数据地址 = 0;
    static std::vector<BYTE> 原始字节1, 原始字节2, 原始字节3;
    static bool 已开启 = false;

    if (射速1地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        射速1地址   = PatternScan(mod.base, mod.size, SIG_射速1, 1);  // 取第二个匹配
        uintptr_t sig2 = PatternScan(mod.base, mod.size, SIG_射速2);

        // 三叉射速: 2026 版 SIG_三叉射速 在模块内 0 命中(指令序列变了, 不是位移问题),
        // 暫时屏蔽 —— 找到新字节后把下面两行换回 PatternScan 即可。
        // 关键: 三条特征码原来绑在同一个 if 里, 第三条搜不到就整个 return,
        // 射速1/射速2 明明解析对了也用不上。现在解耦, 三叉缺失不再连坐。
        三叉射速地址 = 0;

        if (!射速1地址 || !sig2)
        {
            Log("[武器射速] sig not found 1:0x%llX 2:0x%llX", 射速1地址, sig2);
            射速1地址 = 0;
            Menu::武器射速 = false; return;
        }

        // SIG_射速2 命中点是 lea rcx,[rbp-80], 目标指令紧跟在特征码结尾:
        //   48 8D 4D 80                         lea rcx,[rbp-80]
        //   41 8D 54 24 02                      lea edx,[r12+02]
        //   66 66 66 0F 1F 84 00 00 00 00 00    nop
        //   48 8D 89 80 00 00 00                lea rcx,[rcx+80]  ← 目标
        射速2地址 = sig2 + SIG_射速2_偏移;

        // 校验目标确实是 lea rcx,[rcx+80], 不对就别乱打 —— 偏移再变时直接报错而不是打飞
        {
            std::vector<BYTE> 校验 = 读字节数组(射速2地址, 7);
            const BYTE 期望[7] = { 0x48, 0x8D, 0x89, 0x80, 0x00, 0x00, 0x00 };
            if (校验.size() != 7 || memcmp(校验.data(), 期望, 7) != 0)
            {
                Log("[武器射速] 射速2 目标不是 lea rcx,[rcx+80] @0x%llX", 射速2地址);
                射速1地址 = 0; 射速2地址 = 0;
                Menu::武器射速 = false; return;
            }
        }

        Log("[武器射速] 1:0x%llX 2:0x%llX 3:0x%llX%s",
            射速1地址, 射速2地址, 三叉射速地址, 三叉射速地址 ? "" : " (三叉已屏蔽)");

        原始字节1 = 读字节数组(射速1地址,   11);
        原始字节2 = 读字节数组(射速2地址,   7);
        if (三叉射速地址) 原始字节3 = 读字节数组(三叉射速地址, 6);

        uintptr_t base = 申请内存(0x100 * 3 + 8, 射速1地址);
        if (!base) { Log("[武器射速] alloc failed"); 射速1地址 = 0; return; }
        补丁代码1地址 = base + 0x000;
        补丁代码2地址 = base + 0x100;
        补丁代码3地址 = base + 0x200;
        三叉数据地址  = base + 0x300;

        g_武器射速补丁地址[0] = 补丁代码1地址;
        g_武器射速补丁地址[1] = 补丁代码2地址;
        g_武器射速补丁地址[2] = 补丁代码3地址;
        g_三叉射速指针 = 三叉数据地址;

        uintptr_t dataAddr = (uintptr_t)&g_武器射速指针;

        // shellcode1: 存 rax-4 到全局, 再还原被偷的 11 字节
        //   偷的原始指令(game.dll+14BB961):
        //     0F 10 48 10          movups xmm1,[rax+10]
        //     48 8D 8D E00B0000    lea rcx,[rbp+00000BE0]
        //   CE 里的写法:
        //     lea rcx,[rax-04]  /  push rbx / mov rbx,数据地址 / mov [rbx],rcx / pop rbx
        //   用 lea 算地址(不动 rax), 比旧版 sub rax,4 / mov / add rax,4 干净。
        //   还原部分直接回填 原始字节1, 不再手写 —— 那个 lea 的位移每版都在变
        //   (旧版硬编码 0x100, 本版是 0xBE0), 写死就等着下次再失效。
        {
            std::vector<BYTE> c;
            c.insert(c.end(), { 0x48, 0x8D, 0x48, 0xFC });   // lea rcx,[rax-04]
            c.push_back(0x53);                                // push rbx
            c.push_back(0x48); c.push_back(0xBB);             // mov rbx,dataAddr
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&dataAddr)[i]);
            c.insert(c.end(), { 0x48, 0x89, 0x0B });          // mov [rbx],rcx
            c.push_back(0x5B);                                // pop rbx
            c.insert(c.end(), 原始字节1.begin(), 原始字节1.end());  // 还原偷走的 11 字节
            uintptr_t 跳回 = 射速1地址 + 11;
            int32_t 偏移 = (int32_t)(跳回 - (补丁代码1地址 + c.size() + 5));
            c.push_back(0xE9);
            for (int i = 0; i < 4; i++) c.push_back(((BYTE*)&偏移)[i]);
            写字节数组(补丁代码1地址, c);
        }

        // shellcode2: 条件存 rax 到全局, 再还原 lea rcx,[rcx+80]
        //   push rbx / mov ebx,[rax+08] / cmp ebx,1 -> je 跳过 / test ebx,ebx -> je 跳过
        //   / mov rbx,数据地址 / mov [rbx],rax / 跳过: pop rbx / 还原
        //   比旧版多了 cmp ebx,1: [rax+8] 为 0 或 1 的都当占位条目滤掉, 只认真实射速结构。
        //   旧版的 pushfd/popfd 去掉了 —— 命中点前面就是对齐 nop(基本块边界),
        //   后面 lea 也不吃标志位, cmp/test 改了 flags 没人用。
        {
            std::vector<BYTE> c;
            c.push_back(0x53);                                // push rbx
            c.insert(c.end(), { 0x8B, 0x58, 0x08 });          // mov ebx,[rax+08]
            c.insert(c.end(), { 0x83, 0xFB, 0x01 });          // cmp ebx,01
            size_t je1 = c.size();
            c.insert(c.end(), { 0x74, 0x00 });                // je 跳过 (回填)
            c.insert(c.end(), { 0x85, 0xDB });                // test ebx,ebx
            size_t je2 = c.size();
            c.insert(c.end(), { 0x74, 0x00 });                // je 跳过 (回填)
            c.push_back(0x48); c.push_back(0xBB);             // mov rbx,dataAddr
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&dataAddr)[i]);
            c.insert(c.end(), { 0x48, 0x89, 0x03 });          // mov [rbx],rax
            size_t 跳过 = c.size();                            // ← pop rbx 的位置
            c[je1 + 1] = (BYTE)(跳过 - (je1 + 2));
            c[je2 + 1] = (BYTE)(跳过 - (je2 + 2));
            c.push_back(0x5B);                                // 跳过: pop rbx
            c.insert(c.end(), 原始字节2.begin(), 原始字节2.end());  // lea rcx,[rcx+80]
            uintptr_t 跳回 = 射速2地址 + 7;
            int32_t 偏移 = (int32_t)(跳回 - (补丁代码2地址 + c.size() + 5));
            c.push_back(0xE9);
            for (int i = 0; i < 4; i++) c.push_back(((BYTE*)&偏移)[i]);
            写字节数组(补丁代码2地址, c);
        }

        // shellcode3: 保存r15，还原 movd xmm0,[r15+74]  (三叉屏蔽时整段跳过)
        if (三叉射速地址)
        {
            std::vector<BYTE> c;
            c.push_back(0x4C); c.push_back(0x89); c.push_back(0x3D);
            int32_t offset = (int32_t)(三叉数据地址 - (补丁代码3地址 + 7));
            for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&offset)[i]);
            c.insert(c.end(), { 0x66, 0x41, 0x0F, 0x6E, 0x47, 0x74 });
            uintptr_t 跳回 = 三叉射速地址 + 6;
            int32_t 偏移 = (int32_t)(跳回 - (补丁代码3地址 + c.size() + 5));
            c.push_back(0xE9);
            for (int i = 0; i < 4; i++) c.push_back(((BYTE*)&偏移)[i]);
            写字节数组(补丁代码3地址, c);
        }
    }

    if (!补丁代码1地址 || 原始字节1.empty()) return;
    if (开关 == 已开启) return;

    auto 写跳转 = [](uintptr_t 目标, uintptr_t 跳板, int 长度) {
        std::vector<BYTE> patch(长度, 0x90);
        int32_t 偏移 = (int32_t)(跳板 - (目标 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &偏移, 4);
        写字节数组(目标, patch);
    };

    if (开关)
    {
        写跳转(射速1地址,   补丁代码1地址, 11);
        写跳转(射速2地址,   补丁代码2地址, 7);
        if (三叉射速地址) 写跳转(三叉射速地址, 补丁代码3地址, 6);
    }
    else
    {
        写字节数组(射速1地址,   原始字节1);
        写字节数组(射速2地址,   原始字节2);
        if (三叉射速地址) 写字节数组(三叉射速地址, 原始字节3);
    }
    已开启 = 开关;
}

void 轨道编辑(bool 开关)
{
    static uintptr_t 轨道编辑地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 轨道编辑Hook = nullptr;

    if (轨道编辑地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            轨道编辑地址 = PatternScan(mod.base, mod.size, SIG_轨道编辑);
        }
        if (轨道编辑地址 == 0)
        {
            Log("[轨道编辑] 特征码未找到");
            Menu::轨道编辑 = false;
            return;
        }

        补丁代码地址 = 申请内存(128, 轨道编辑地址);
        轨道编辑Hook = new AOBHook(轨道编辑地址, 9);   // 覆盖 add rax,0x260(6) + add rax,r10(3) = 9字节
    }

    if (轨道编辑地址 == 0 || 补丁代码地址 == 0 || !轨道编辑Hook) return;

    if (开关)
    {
        uintptr_t dataAddr = (uintptr_t)&g_轨道编辑指针;

        std::vector<BYTE> 补丁代码;
        // 还原被覆盖的原指令: add rax,imm32 ; add rax,r10  (执行后 rax = 轨道数据表条目地址)
        // 立即数不再硬编码(旧版 0x260, 现在 0x280), 直接搬 AOBHook 构造时抓到的真实 9 字节。
        // 这两条都是位置无关指令(无 rip 相对寻址、无跳转), 原样搬迁安全。
        补丁代码.insert(补丁代码.end(),
                        轨道编辑Hook->原始字节.begin(),
                        轨道编辑Hook->原始字节.end());
        // 存最终 rax 到 g_轨道编辑指针 (用 rcx 中转, 不破坏 rax)
        补丁代码.push_back(0x51);                                  // push rcx
        补丁代码.push_back(0x48); 补丁代码.push_back(0xB9);        // mov rcx, dataAddr
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&dataAddr)[i]);
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x01 });     // mov [rcx], rax
        补丁代码.push_back(0x59);                                  // pop rcx
        // AOBHook 自动追加 jmp 回 轨道编辑地址+9

        轨道编辑Hook->安装(补丁代码地址, 补丁代码);
    }
    else
    {
        轨道编辑Hook->卸载();
    }
}

void 飞鹰编辑(bool 开关)
{
    static uintptr_t 飞鹰编辑地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (飞鹰编辑地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base) return;
        uintptr_t sig地址 = PatternScan(mod.base, mod.size, SIG_飞鹰编辑器);
        if (!sig地址) { Log("[飞鹰编辑] sig not found"); Menu::飞鹰编辑 = false; return; }
        飞鹰编辑地址 = sig地址 + 0xB;
        Log("[飞鹰编辑] addr at 0x%llX", 飞鹰编辑地址);

        原始字节 = 读字节数组(飞鹰编辑地址, 7);

        补丁代码地址 = 申请内存(128, 飞鹰编辑地址);
        if (!补丁代码地址) { Log("[飞鹰编辑] alloc failed"); return; }

        uintptr_t dataAddr = (uintptr_t)&g_飞鹰编辑指针;

        std::vector<BYTE> 补丁代码;
        补丁代码.push_back(0x53);
        补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&dataAddr)[i]);
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });        // mov [rbx], rax
        补丁代码.push_back(0x5B);                                      // pop rbx
        补丁代码.insert(补丁代码.end(), { 0x0F, 0x10, 0x00 });        // movups xmm0,[rax]
        补丁代码.insert(补丁代码.end(), { 0x0F, 0x10, 0x48, 0x10 });  // movups xmm1,[rax+10]

        uintptr_t 跳回地址 = 飞鹰编辑地址 + 7;
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + 补丁代码.size() + 5));
        补丁代码.push_back(0xE9);
        for (int i = 0; i < 4; i++) 补丁代码.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, 补丁代码);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(7, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (飞鹰编辑地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(飞鹰编辑地址, patch);
    }
    else
    {
        写字节数组(飞鹰编辑地址, 原始字节);
    }
    已开启 = 开关;
}

// ========== 炮台属性 (用于函数炮台属性) ==========
void 炮台属性(bool 开关)
{
    // Hook 1: SIG_炮台旋转 — 炮台检测/无敌逻辑 (xorps/mulss)
    static uintptr_t 炮台旋转地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 炮台属性Hook = nullptr;

    // Hook 2: SIG_炮台检测 — 保存 rax (旋转数据) (mov eax,[rax+08])
    static uintptr_t 炮台检测地址 = 0;
    static AOBHook* 炮台检测Hook = nullptr;

    if (炮台旋转地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        炮台旋转地址 = PatternScan(mod.base, mod.size, SIG_炮台旋转);
        if (炮台旋转地址 == 0)
        {
            Log("[炮台属性] SIG_炮台旋转 特征码未找到");
            return;
        }

        炮台检测地址 = PatternScan(mod.base, mod.size, SIG_炮台检测);
        if (炮台检测地址 == 0)
        {
            Log("[炮台属性] SIG_炮台检测 特征码未找到");
            return;
        }

        补丁代码地址 = 申请内存(0x200, 炮台旋转地址);
        炮台属性Hook = new AOBHook(炮台旋转地址, 7);
        炮台检测Hook = new AOBHook(炮台检测地址, 7);
        Log("[炮台属性] 旋转:0x%llX 检测:0x%llX 补丁:0x%llX", 炮台旋转地址, 炮台检测地址, 补丁代码地址);
    }

    if (炮台旋转地址 == 0 || 炮台检测地址 == 0 || !炮台属性Hook || !炮台检测Hook) return;

    if (开关)
    {
        // ---- Hook 1: SIG_炮台旋转 (检测/无敌) ----
        {
            uintptr_t 存值地址 = (uintptr_t)&g_炮台检测存值;

            std::vector<BYTE> 补丁代码;

            // xorps xmm4,xmm4 (原始指令1)
            补丁代码.insert(补丁代码.end(), { 0x0F, 0x57, 0xE4 });

            // push rbx; push rcx; pushfq
            补丁代码.insert(补丁代码.end(), { 0x53, 0x51, 0x9C });

            // mov rbx, &g_炮台检测存值
            补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);
            for (int i = 0; i < 8; i++)
                补丁代码.push_back(((uint8_t*)&存值地址)[i]);

            // mov ecx, [rax+04]
            补丁代码.insert(补丁代码.end(), { 0x8B, 0x48, 0x04 });

            // cmp ecx, BF800000 (-1.0f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xF9, 0x00, 0x00, 0x80, 0xBF });

            // jne +5 (跳至check_flag)
            补丁代码.insert(补丁代码.end(), { 0x75, 0x05 });

            // mov [rbx], rax (保存实体指针)
            补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });

            // jmp +15 (跳至restore块)
            补丁代码.insert(补丁代码.end(), { 0xEB, 0x0F });

            // check_flag: mov cl, [rbx+08]
            补丁代码.insert(补丁代码.end(), { 0x8A, 0x4B, 0x08 });

            // test cl, cl
            补丁代码.insert(补丁代码.end(), { 0x84, 0xC9 });

            // je +8 (跳至restore块)
            补丁代码.insert(补丁代码.end(), { 0x74, 0x08 });

            // popfq; pop rcx; pop rbx; xorps xmm0,xmm0; jmp +7 (跳过mulss)
            补丁代码.insert(补丁代码.end(), { 0x9D, 0x59, 0x5B, 0x0F, 0x57, 0xC0, 0xEB, 0x07 });

            // restore块: popfq; pop rcx; pop rbx
            补丁代码.insert(补丁代码.end(), { 0x9D, 0x59, 0x5B });

            // mulss xmm0, [rax] (原始指令2)
            补丁代码.insert(补丁代码.end(), { 0xF3, 0x0F, 0x59, 0x00 });

            炮台属性Hook->安装(补丁代码地址, 补丁代码);
        }

        // ---- Hook 2: SIG_炮台检测 (保存 rax) ----
        {
            uintptr_t 存值地址 = (uintptr_t)&g_炮台旋转存值;
            std::vector<BYTE> 补丁代码;

            // push rbx
            补丁代码.push_back(0x53);
            // mov rbx, &g_炮台旋转存值
            补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);
            for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&存值地址)[i]);
            // mov [rbx], rax
            补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });
            // pop rbx
            补丁代码.push_back(0x5B);

            // mov eax,[rax+08] (原始指令1)
            补丁代码.insert(补丁代码.end(), { 0x8B, 0x40, 0x08 });

            // mov [rcx+rbx*8+0C],eax (原始指令2)
            补丁代码.insert(补丁代码.end(), { 0x89, 0x44, 0xD9, 0x0C });

            炮台检测Hook->安装(补丁代码地址 + 0x100, 补丁代码);
        }
    }
    else
    {
        炮台属性Hook->卸载();
        炮台检测Hook->卸载();
    }
}

// ========== 护盾修改 (用于函数护盾修改) ==========
void 护盾修改(bool 开关)
{
    static uintptr_t 护盾1地址 = 0;
    static uintptr_t 护盾2地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 护盾1Hook = nullptr;
    static AOBHook* 护盾2Hook = nullptr;

    if (护盾1地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        护盾1地址 = PatternScan(mod.base, mod.size, SIG_护盾修改1);
        {
            auto hits = PatternScanAllMatches(mod.base, mod.size, SIG_护盾修改2, 8);
            for (uintptr_t h : hits)
            {
                uint8_t b[3] = {};
                if (安全读内存(b, h, 3) && b[0] == 0x8B && b[1] == 0x40 && b[2] == 0x4C)
                { 护盾2地址 = h; break; }
            }
            if (!护盾2地址 && hits.size() > (size_t)SIG_护盾修改2_索引)
                护盾2地址 = hits[SIG_护盾修改2_索引];
        }
        g_护盾修改1地址 = 护盾1地址;
        g_护盾修改2地址 = 护盾2地址;
        if (护盾1地址 == 0 || 护盾2地址 == 0)
        {
            Log("[护盾修改] 特征码未找到");
            return;
        }

        补丁代码地址 = 申请内存(0x300, 护盾1地址);

        g_护盾修改补丁地址 = 补丁代码地址;
        护盾1Hook = new AOBHook(护盾1地址, 6);
        护盾2Hook = new AOBHook(护盾2地址, 8);
        Log("[护盾修改] 1:0x%llX 2:0x%llX 补丁:0x%llX", 护盾1地址, 护盾2地址, 补丁代码地址);
    }

    if (护盾1地址 == 0 || 护盾2地址 == 0 || !护盾1Hook || !护盾2Hook) return;

    if (开关)
    {
        uintptr_t 存值地址 = (uintptr_t)&g_护盾修改存值;

        // ---- Hook 1: SIG_护盾修改1 ----
        {
            std::vector<BYTE> 补丁代码;

            // push rax
            补丁代码.push_back(0x50);
            // push rbx
            补丁代码.push_back(0x53);
            // pushfq
            补丁代码.push_back(0x9C);

            // mov rax, &g_护盾修改存值
            补丁代码.push_back(0x48); 补丁代码.push_back(0xB8);
            for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&存值地址)[i]);

            // mov ebx,[r13+00]
            补丁代码.insert(补丁代码.end(), { 0x41, 0x8B, 0x5D, 0x00 });

            // cmp ebx,41000000 (8.0f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xFB, 0x00, 0x00, 0x00, 0x41 });
            // je +12
            补丁代码.push_back(0x74); 补丁代码.push_back(0x12);

            // cmp ebx,3FA66666 (1.3f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xFB, 0x66, 0x66, 0xA6, 0x3F });
            // je +13
            补丁代码.push_back(0x74); 补丁代码.push_back(0x13);

            // cmp ebx,41700000 (15.0f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xFB, 0x00, 0x00, 0x70, 0x41 });
            // je +14
            补丁代码.push_back(0x74); 补丁代码.push_back(0x14);

            // jmp +1C (跳至restore)
            补丁代码.push_back(0xEB); 补丁代码.push_back(0x1C);

            // lea rbx,[r13-0x668]
            补丁代码.insert(补丁代码.end(), { 0x49, 0x8D, 0x9D, 0x98, 0xF9, 0xFF, 0xFF });
            // jmp +10
            补丁代码.push_back(0xEB); 补丁代码.push_back(0x10);

            // lea rbx,[r13-0x8F8]
            补丁代码.insert(补丁代码.end(), { 0x49, 0x8D, 0x9D, 0x08, 0xF7, 0xFF, 0xFF });
            // jmp +07
            补丁代码.push_back(0xEB); 补丁代码.push_back(0x07);

            // lea rbx,[r13-0xA40]
            补丁代码.insert(补丁代码.end(), { 0x49, 0x8D, 0x9D, 0xC0, 0xF5, 0xFF, 0xFF });

            // mov [rax],rbx
            补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x18 });

            // popfq; pop rbx; pop rax
            补丁代码.insert(补丁代码.end(), { 0x9D, 0x5B, 0x58 });

            // movss xmm6,[r13+00] (原始指令)
            补丁代码.insert(补丁代码.end(), { 0xF3, 0x41, 0x0F, 0x10, 0x75, 0x00 });

            护盾1Hook->安装(补丁代码地址, 补丁代码);
        }

        // ---- Hook 2: SIG_护盾修改2 ----
        {
            std::vector<BYTE> 补丁代码;

            // push rax
            补丁代码.push_back(0x50);
            // push rbx
            补丁代码.push_back(0x53);
            // push rcx
            补丁代码.push_back(0x51);
            // pushfq
            补丁代码.push_back(0x9C);

            // mov rbx, &g_护盾修改存值
            补丁代码.push_back(0x48); 补丁代码.push_back(0xBB);
            for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&存值地址)[i]);

            // mov ecx,[rax+4C]
            补丁代码.insert(补丁代码.end(), { 0x8B, 0x48, 0x4C });

            // cmp ecx,447A0000 (1000.0f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xF9, 0x00, 0x00, 0x7A, 0x44 });
            // je +1B
            补丁代码.push_back(0x74); 补丁代码.push_back(0x1B);

            // cmp ecx,451C4000 (2500.0f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xF9, 0x00, 0x40, 0x1C, 0x45 });
            // je +1A
            补丁代码.push_back(0x74); 补丁代码.push_back(0x1A);

            // cmp ecx,461C4000 (10000.0f)
            补丁代码.insert(补丁代码.end(), { 0x81, 0xF9, 0x00, 0x40, 0x1C, 0x46 });
            // je +02
            补丁代码.push_back(0x74); 补丁代码.push_back(0x02);

            // jmp +13
            补丁代码.push_back(0xEB); 补丁代码.push_back(0x13);

            // lea rax,[rax-0x7B0]
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x80, 0x50, 0xF8, 0xFF, 0xFF });
            // jmp +07
            补丁代码.push_back(0xEB); 补丁代码.push_back(0x07);

            // lea rax,[rax-0x520]
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x80, 0xE0, 0xFA, 0xFF, 0xFF });

            // mov [rbx],rax
            补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });

            // popfq; pop rcx; pop rbx; pop rax
            补丁代码.insert(补丁代码.end(), { 0x9D, 0x59, 0x5B, 0x58 });

            // mov eax,[rax+4C] (原始指令1)
            补丁代码.insert(补丁代码.end(), { 0x8B, 0x40, 0x4C });

            // mov [rcx+r15*4+04],eax (原始指令2)
            // 注意 SIB 是 B9 不是 F9: scale 位为 10(×4), 旧版本是 11(×8)。
            // 写错会在卸载时把 64EB23 改坏。
            补丁代码.insert(补丁代码.end(), { 0x42, 0x89, 0x44, 0xB9, 0x04 });

            护盾2Hook->安装(补丁代码地址 + 0x200, 补丁代码);
        }
    }
    else
    {
        护盾1Hook->卸载();
        护盾2Hook->卸载();
    }
}
// ========== 传送背包 (用于函数传送背包) ==========
void 传送背包(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        // 尾锚命中后向上回溯找入口序言 (实测距离 0xA0, 最多找 0x200)
        uintptr_t 尾锚 = PatternScan(mod.base, mod.size, SIG_传送背包);
        if (尾锚 == 0) { Log("[传送背包] 特征码未找到"); Menu::传送背包 = false; return; }
        {
            static const BYTE 序言[7] = { 0x48, 0x83, 0xEC, 0x28, 0x4C, 0x8B, 0xD1 };
            for (uintptr_t p = 尾锚; p > 尾锚 - 0x200; p--)
            {
                std::vector<BYTE> b = 读字节数组(p, 7);
                if (b.size() == 7 && memcmp(b.data(), 序言, 7) == 0) { 原始地址 = p; break; }
            }
        }
        if (原始地址 == 0) { Log("[传送背包] 入口回溯失败"); Menu::传送背包 = false; return; }

        补丁代码地址 = 申请内存(0x100, Game模块);
        if (!补丁代码地址) { Log("[传送背包] alloc failed"); Menu::传送背包 = false; return; }

        // 原指令 sub rsp,28; mov r10,rcx = 7 字节
        原始字节 = 读字节数组(原始地址, 7);
        Log("[传送背包] hook:0x%llX 补丁:0x%llX 存值:0x%llX",
            原始地址, 补丁代码地址, (uintptr_t)&g_传送背包存值);
    }

    if (原始地址 == 0 || !补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // 数据槽放在 sc+0x40, g_传送背包存值 指向它
        uintptr_t 槽地址 = 补丁代码地址 + 0x40;
        g_传送背包存值 = 槽地址;
        { uint64_t z = 0; 写字节数组(槽地址, std::vector<BYTE>((BYTE*)&z, (BYTE*)&z + 8)); }

        std::vector<BYTE> sc;
        // 0x00: lea rsp,[rsp-18]
        sc.insert(sc.end(), { 0x48, 0x8D, 0x64, 0x24, 0xE8 });
        // 0x05: call short @f (+0x1B -> 0x25)
        sc.insert(sc.end(), { 0xE8, 0x1B, 0x00, 0x00, 0x00 });
        // 0x0A: lea rsp,[rsp+18]
        sc.insert(sc.end(), { 0x48, 0x8D, 0x64, 0x24, 0x18 });
        // 0x0F: push rax
        sc.push_back(0x50);
        // 0x10: push rbx
        sc.push_back(0x53);
        // 0x11: lea rax,[rax-20]
        sc.insert(sc.end(), { 0x48, 0x8D, 0x40, 0xE0 });
        // 0x15: mov rbx, 槽地址
        sc.push_back(0x48); sc.push_back(0xBB);
        for (int i = 0; i < 8; i++) sc.push_back(((uint8_t*)&槽地址)[i]);
        // 0x1F: mov [rbx],rax
        sc.insert(sc.end(), { 0x48, 0x89, 0x03 });
        // 0x22: pop rbx
        sc.push_back(0x5B);
        // 0x23: pop rax
        sc.push_back(0x58);
        // 0x24: ret
        sc.push_back(0xC3);
        // 0x25: @@ 子过程: sub rsp,28
        sc.insert(sc.end(), { 0x48, 0x83, 0xEC, 0x28 });
        // 0x29: mov r10,rcx
        sc.insert(sc.end(), { 0x4C, 0x8B, 0xD1 });
        // 0x2C: jmp scriptreturn (原址+7)
        {
            uintptr_t 跳回 = 原始地址 + 7;
            int32_t rel = (int32_t)(跳回 - (补丁代码地址 + (int)sc.size() + 5));
            sc.push_back(0xE9);
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        写字节数组(补丁代码地址, sc);

        // patch 原址: jmp scriptmem + 补 2 NOP (原指令7字节)
        std::vector<BYTE> patch(7, 0x90);
        int32_t rel_jmp = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 传送背包添加状态(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_传送背包添加状态);
        if (原始地址 == 0) { Log("[传送背包添加状态] 特征码未找到"); return; }

        补丁代码地址 = 申请内存(0x100, Game模块);
        if (!补丁代码地址) { Log("[传送背包添加状态] alloc failed"); return; }

        // 原指令 mov r8d,[r15+rsi*8+160] = 8 字节
        原始字节 = 读字节数组(原始地址, 8);

        // 数据槽 sc+0x80 = 状态ID (默认 -1 表示不修改)
        g_传送背包状态 = 补丁代码地址 + 0x80;
        { int32_t neg1 = -1; 写字节数组(g_传送背包状态, std::vector<BYTE>((BYTE*)&neg1, (BYTE*)&neg1 + 4)); }

        Log("[传送背包添加状态] hook:0x%llX sc:0x%llX 状态槽:0x%llX", 原始地址, 补丁代码地址, g_传送背包状态);
    }

    if (原始地址 == 0 || !补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t 状态槽 = g_传送背包状态;
        std::vector<BYTE> sc;

        // push rax
        sc.push_back(0x50);
        // pushfq
        sc.push_back(0x9C);
        // mov rax, 状态槽
        sc.push_back(0x48); sc.push_back(0xB8);
        for (int i = 0; i < 8; i++) sc.push_back(((uint8_t*)&状态槽)[i]);
        // mov eax,[rax]
        sc.insert(sc.end(), { 0x8B, 0x00 });
        // cmp eax,-01
        sc.insert(sc.end(), { 0x83, 0xF8, 0xFF });
        // je +0A (跳到 popfq 处, 走原指令)
        sc.insert(sc.end(), { 0x74, 0x0A });
        // mov r8d,eax
        sc.insert(sc.end(), { 0x44, 0x8B, 0xC0 });
        // popfq
        sc.push_back(0x9D);
        // pop rax
        sc.push_back(0x58);
        // jmp 原址+8 (用了状态值, 跳过原指令)
        {
            uintptr_t 跳回 = 原始地址 + 8;
            int32_t rel = (int32_t)(跳回 - (补丁代码地址 + (int)sc.size() + 5));
            sc.push_back(0xE9);
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // -- je 落点: popfq; pop rax --
        sc.push_back(0x9D);
        sc.push_back(0x58);
        // 原指令 mov r8d,[r15+rsi*8+160]
        sc.insert(sc.end(), { 0x45, 0x8B, 0x84, 0xF7, 0x60, 0x01, 0x00, 0x00 });
        // jmp 原址+8
        {
            uintptr_t 跳回 = 原始地址 + 8;
            int32_t rel = (int32_t)(跳回 - (补丁代码地址 + (int)sc.size() + 5));
            sc.push_back(0xE9);
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        写字节数组(补丁代码地址, sc);

        // patch 原址: jmp scriptmem + 补 3 NOP (原指令8字节)
        std::vector<BYTE> patch(8, 0x90);
        int32_t rel_jmp = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

// ========== 背包修改 (用于函数背包修改) ==========
void 背包修改(bool 开关)
{
    static uintptr_t 背包1地址 = 0;
    static uintptr_t 背包2地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节1;
    static std::vector<BYTE> 原始字节2;
    static bool 已开启 = false;

    if (背包1地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        // 两个SIG相同，用index区分：第11个(index=10)和第8个(index=7)
        // 匹配位置是 "48 8B ..."，目标地址在 +0x19 处（跳过7+6+1+15字节到 sub rsp,28）
        uintptr_t sig1 = PatternScan(mod.base, mod.size, SIG_背包属性1, 10);
        uintptr_t sig2 = PatternScan(mod.base, mod.size, SIG_背包属性2, 7);
        if (!sig1 || !sig2) { Log("[背包修改] sig not found 1:0x%llX 2:0x%llX", sig1, sig2); Menu::背包修改 = false; return; }

        背包1地址 = sig1 + 0x19;
        背包2地址 = sig2 + 0x19;
        Log("[背包修改] 1:0x%llX 2:0x%llX", 背包1地址, 背包2地址);

        原始字节1 = 读字节数组(背包1地址, 7);
        原始字节2 = 读字节数组(背包2地址, 7);

        // 统一用 Game模块 作为申请基址(与项目其它 hook 一致), 在 game.dll 附近分配
        补丁代码地址 = 申请内存(0x400, Game模块);
        if (!补丁代码地址) { Log("[背包修改] alloc failed"); Menu::背包修改 = false; return; }

        // 校验跳板到两个目标的距离都在 ±2GB 内, 否则 jmp rel32 会溢出导致游戏崩溃
        {
            int64_t d1 = (int64_t)补丁代码地址 - (int64_t)背包1地址;
            int64_t d2 = (int64_t)补丁代码地址 - (int64_t)背包2地址;
            if (d1 > 0x7FFF0000LL || d1 < -0x7FFF0000LL ||
                d2 > 0x7FFF0000LL || d2 < -0x7FFF0000LL)
            {
                Log("[背包修改] 跳板距离超 2GB d1:0x%llX d2:0x%llX, 放弃 hook", d1, d2);
                补丁代码地址 = 0;
                Menu::背包修改 = false;
                return;
            }
        }

        g_背包属性存值 = 补丁代码地址 + 0x100;
        uintptr_t 存值区 = g_背包属性存值;

        Log("[背包修改] 补丁:0x%llX 存值:0x%llX", 补丁代码地址, 存值区);

        // 背包1 shellcode @ 补丁代码地址 + 0x000
        {
            std::vector<BYTE> 补丁代码;
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x64, 0x24, 0xE8 });  // lea rsp,[rsp-18]
            补丁代码.insert(补丁代码.end(), { 0xE8, 0x1F, 0x00, 0x00, 0x00 });  // call +0x1F
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x64, 0x24, 0x18 });  // lea rsp,[rsp+18]
            补丁代码.push_back(0x50);                                            // push rax
            补丁代码.push_back(0x53);                                            // push rbx
            补丁代码.push_back(0x48); 补丁代码.push_back(0xB8);                 // mov rax, 存值区
            for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&存值区)[i]);
            补丁代码.insert(补丁代码.end(), { 0x49, 0x8D, 0x5A, 0x60 });        // lea rbx,[r10+60]
            补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x18 });              // mov [rax],rbx
            补丁代码.insert(补丁代码.end(), { 0x4C, 0x89, 0x50, 0x08 });        // mov [rax+08],r10
            补丁代码.push_back(0x5B); 补丁代码.push_back(0x58);                 // pop rbx; pop rax
            补丁代码.push_back(0xC3);                                            // ret
            // 子程序 @+0x29
            补丁代码.insert(补丁代码.end(), { 0x48, 0x83, 0xEC, 0x28 });        // sub rsp,28
            补丁代码.insert(补丁代码.end(), { 0x4C, 0x8B, 0xD1 });              // mov r10,rcx

            uintptr_t 跳回1 = 背包1地址 + 7;
            int32_t 偏移1 = (int32_t)(跳回1 - (补丁代码地址 + 补丁代码.size() + 5));
            补丁代码.push_back(0xE9);
            for (int i = 0; i < 4; i++) 补丁代码.push_back(((BYTE*)&偏移1)[i]);
            写字节数组(补丁代码地址 + 0x000, 补丁代码);
        }

        // 背包2 shellcode @ 补丁代码地址 + 0x300
        {
            std::vector<BYTE> 补丁代码;
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x64, 0x24, 0xE8 });  // lea rsp,[rsp-18]
            补丁代码.insert(补丁代码.end(), { 0xE8, 0x1B, 0x00, 0x00, 0x00 });  // call +0x1B
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x64, 0x24, 0x18 });  // lea rsp,[rsp+18]
            补丁代码.push_back(0x50);                                            // push rax
            补丁代码.push_back(0x53);                                            // push rbx
            补丁代码.insert(补丁代码.end(), { 0x48, 0x8D, 0x40, 0xE0 });        // lea rax,[rax-20]
            补丁代码.push_back(0x48); 补丁代码.push_back(0xB8);                 // mov rax, 存值区
            for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&存值区)[i]);
            补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x03 });              // mov [rbx],rax
            补丁代码.push_back(0x5B); 补丁代码.push_back(0x58);                 // pop rbx; pop rax
            补丁代码.push_back(0xC3);                                            // ret
            // 子程序 @+0x25
            补丁代码.insert(补丁代码.end(), { 0x48, 0x83, 0xEC, 0x28 });        // sub rsp,28
            补丁代码.insert(补丁代码.end(), { 0x4C, 0x8B, 0xD1 });              // mov r10,rcx

            uintptr_t 跳回2 = 背包2地址 + 7;
            int32_t 偏移2 = (int32_t)(跳回2 - (补丁代码地址 + 0x300 + 补丁代码.size() + 5));
            补丁代码.push_back(0xE9);
            for (int i = 0; i < 4; i++) 补丁代码.push_back(((BYTE*)&偏移2)[i]);
            写字节数组(补丁代码地址 + 0x300, 补丁代码);
        }
    }

    if (!补丁代码地址 || 原始字节1.empty() || 原始字节2.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        auto 写跳转 = [](uintptr_t 目标, uintptr_t 跳板, int 长度) {
            std::vector<BYTE> patch(长度, 0x90);
            int32_t 偏移 = (int32_t)(跳板 - (目标 + 5));
            patch[0] = 0xE9;
            memcpy(&patch[1], &偏移, 4);
            写字节数组(目标, patch);
        };
        写跳转(背包1地址, 补丁代码地址 + 0x000, 7);
        写跳转(背包2地址, 补丁代码地址 + 0x300, 7);
    }
    else
    {
        写字节数组(背包1地址, 原始字节1);
        写字节数组(背包2地址, 原始字节2);
    }
    已开启 = 开关;
}


void 星球修改(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    // 只初始化一次
    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            原始地址 = PatternScan(mod.base, mod.size, SIG_星球修改);
        }
        if (原始地址 == 0)
        {
            Menu::星球修改 = false;
            return;
        }

        // 原指令 5 字节: 2026 版是 game.dll+15D3A8C
        //   44 8B 44 01 18   mov r8d,[rcx+rax+18]
        //   44=REX.R  8B=mov  44=ModRM(disp8+SIB)  01=SIB  18=disp8
        // 旧版是 [rax+rcx+14](SIB=08, disp=14), 位移差 4 字节。
        原始字节 = 读字节数组(原始地址, 5);
        if (原始字节.size() != 5 || 原始字节[0] != 0x44 || 原始字节[1] != 0x8B || 原始字节[2] != 0x44)
        {
            Log("[星球修改] 原指令不是 mov r8d,[reg+reg+disp8] @0x%llX", 原始地址);
            原始地址 = 0; Menu::星球修改 = false; return;
        }
        BYTE sib = 原始字节[3], disp = 原始字节[4];   // 跟着游戏走, 不写死

        跳板地址 = 申请内存(0x100, Game模块);
        if (!跳板地址)
        {
            Log("[星球修改] 内存分配失败");
            原始地址 = 0; Menu::星球修改 = false; return;
        }
        Log("[星球修改] addr=0x%llX sib=%02X disp=%02X", 原始地址, sib, disp);

        // 拼装 shellcode
        std::vector<BYTE> 字节集;

        // lea r8,[同样的 reg+reg+disp8]   计算地形数据地址
        // SIB/位移从原指令抄, 保证跟游戏读的是同一个地址 —— 旧版写死 08/14 已经错了 4 字节
        字节集.insert(字节集.end(), { 0x4C, 0x8D, 0x44, sib, disp });
        // push rax
        字节集.push_back(0x50);
        // mov rax, &g_星球修改存值
        uintptr_t 存值地址 = (uintptr_t)&g_星球修改存值;
        字节集.push_back(0x48); 字节集.push_back(0xB8);
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&存值地址)[i]);
        // mov [rax],r8   把地址写入全局存值
        字节集.insert(字节集.end(), { 0x4C, 0x89, 0x00 });
        // pop rax
        字节集.push_back(0x58);
        // 还原原始指令: 直接回填抓到的 5 字节, 不手写
        // 这条是还给游戏执行的, 位移写错游戏自己就读错字段 —— 旧版写死 0x14 是真 bug
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.end());

        // jmp 原始地址+5 (跳回原始指令之后)
        uintptr_t 跳回 = 原始地址 + 5;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        int32_t 跳偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> 跳转 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转.push_back(((uint8_t*)&跳偏移)[i]);
        // 原指令正好 5 字节，jmp rel32 也是 5 字节，无需补 NOP
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

void 星球任务修改(bool 开关)
{
    static uintptr_t 读取地址 = 0;
    static uintptr_t 写入地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 读取原始字节;
    static std::vector<uint8_t> 写入原始字节;
    static bool 已开启 = false;

    // 只初始化一次
    if (读取地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            读取地址 = PatternScan(mod.base, mod.size, SIG_星球任务修改1);

            uintptr_t 扫描地址 = PatternScan(mod.base, mod.size, SIG_星球任务修改2);
            if (扫描地址 != 0)
            {
                写入地址 = 扫描地址 - 0x1BC;
            }
        }

        if (读取地址 == 0 || 写入地址 == 0)
        {
            Menu::星球任务修改 = false;
            return;
        }

        读取原始字节 = 读字节数组(读取地址, 8);
        // 偷 11 字节: mov [r8+disp32],imm32 整条, 刚好收在指令边界。
        // 不能偷 13: 后面紧跟的 41 C7 02 imm32 (mov [r10],FFFFFFFF) 是 7 字节,
        // 偷 13 会切掉它的前 2 字节, 跳回 +13 就落在半条指令上。
        写入原始字节 = 读字节数组(写入地址, 11);
        跳板地址 = 申请内存(0x400, 读取地址);

        // 写入点必须是 mov [r8+disp32], imm32 (41 C7 80 disp32 imm32)。
        // 位移不再硬编码, 从实际字节里取, 版本变了自动跟着变。
        if (写入原始字节.size() < 11 ||
            写入原始字节[0] != 0x41 || 写入原始字节[1] != 0xC7 || 写入原始字节[2] != 0x80)
        {
            读取地址 = 0;
            写入地址 = 0;
            Menu::星球任务修改 = false;
            return;
        }
        int32_t 写入位移 = *(int32_t*)&写入原始字节[3];

        // ========== 构建 Hook1 shellcode (读取地址) ==========
        uintptr_t 跳板1地址 = 跳板地址;
        std::vector<BYTE> 字节集1;
        // AMSwap1mem - mov r15d,[rsp+000000A8] (原始指令)
        字节集1.insert(字节集1.end(), { 0x44, 0x8B, 0xBC, 0x24, 0xA8, 0x00, 0x00, 0x00 });
        // push rbx
        字节集1.push_back(0x53);
        // pushfq
        字节集1.push_back(0x9C);

        // mov rbx, &g_星球任务存值
        uintptr_t 存值地址 = (uintptr_t)&g_星球任务存值;
        字节集1.push_back(0x48); 字节集1.push_back(0xBB);
        for (int i = 0; i < 8; i++)
            字节集1.push_back(((uint8_t*)&存值地址)[i]);

        // mov [rbx], r15d
        字节集1.insert(字节集1.end(), { 0x44, 0x89, 0x3B });

        // mov ebx, [rbx+04]
        字节集1.insert(字节集1.end(), { 0x8B, 0x5B, 0x04 });

        // test ebx, ebx
        字节集1.insert(字节集1.end(), { 0x85, 0xDB });

        // je +0x10
        字节集1.insert(字节集1.end(), { 0x74, 0x10 });

        // mov r15d, ebx
        字节集1.insert(字节集1.end(), { 0x44, 0x8B, 0xFB });
        // mov eax, ebx
        字节集1.insert(字节集1.end(), { 0x8B, 0xC3 });
        // mov r14d, ebx
        字节集1.insert(字节集1.end(), { 0x44, 0x8B, 0xF3 });
        // mov r8d, ebx
        字节集1.insert(字节集1.end(), { 0x44, 0x8B, 0xC3 });
        // mov r9d, ebx
        字节集1.insert(字节集1.end(), { 0x44, 0x8B, 0xCB });
        // mov ebp, ebx
        字节集1.insert(字节集1.end(), { 0x8B, 0xEB });

        // popfq
        字节集1.push_back(0x9D);
        // pop rbx
        字节集1.push_back(0x5B);

        // jmp 读取地址+8
        uintptr_t 跳回1 = 读取地址 + 8;
        int32_t 回偏移1 = (int32_t)(跳回1 - (跳板1地址 + (int)字节集1.size() + 5));
        字节集1.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集1.push_back(((uint8_t*)&回偏移1)[i]);

        写字节数组(跳板1地址, 字节集1);

        // ========== 构建 Hook2 shellcode (写入地址) ==========
        uintptr_t 跳板2地址 = 跳板地址 + 0x200;
        std::vector<BYTE> 字节集2;

        // push rax
        字节集2.push_back(0x50);
        // pushfq
        字节集2.push_back(0x9C);

        // mov rax, &g_星球任务存值
        字节集2.push_back(0x48); 字节集2.push_back(0xB8);
        for (int i = 0; i < 8; i++)
            字节集2.push_back(((uint8_t*)&存值地址)[i]);

        // mov eax, [rax+04]
        字节集2.insert(字节集2.end(), { 0x8B, 0x40, 0x04 });

        // test eax, eax
        字节集2.insert(字节集2.end(), { 0x85, 0xC0 });

        // je 跳转到不修改分支
        字节集2.insert(字节集2.end(), { 0x74, 0x0E });

        // 修改分支: mov [r8+写入位移], eax
        字节集2.insert(字节集2.end(), { 0x41, 0x89, 0x80 });
        for (int i = 0; i < 4; i++)
            字节集2.push_back(((uint8_t*)&写入位移)[i]);

        // popfq
        字节集2.push_back(0x9D);
        // pop rax
        字节集2.push_back(0x58);

        // jmp 写入地址+11
        uintptr_t 跳回2 = 写入地址 + 11;
        int32_t 回偏移2 = (int32_t)(跳回2 - (跳板2地址 + (int)字节集2.size() + 5));
        字节集2.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集2.push_back(((uint8_t*)&回偏移2)[i]);

        // popfq
        字节集2.push_back(0x9D);
        // pop rax
        字节集2.push_back(0x58);
        // ========== 不修改分支 ==========
// AMSwap2code - 搬迁原始指令 mov [r8+写入位移], imm32 (原字节前 11 个, 位移与立即数都取自实机)
        字节集2.insert(字节集2.end(), 写入原始字节.begin(), 写入原始字节.begin() + 11);
        // jmp 写入地址+11
        int32_t 回偏移3 = (int32_t)(跳回2 - (跳板2地址 + (int)字节集2.size() + 5));
        字节集2.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集2.push_back(((uint8_t*)&回偏移3)[i]);

        写字节数组(跳板2地址, 字节集2);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // 安装 Hook1 (读取地址)
        uintptr_t 跳板1地址 = 跳板地址;
        int32_t 跳偏移1 = (int32_t)(跳板1地址 - (读取地址 + 5));
        std::vector<BYTE> 跳转1 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转1.push_back(((uint8_t*)&跳偏移1)[i]);
        for (int i = 0; i < 3; i++)
            跳转1.push_back(0x90);
        写字节数组(读取地址, 跳转1);

        // 安装 Hook2 (写入地址)
        uintptr_t 跳板2地址 = 跳板地址 + 0x200;
        int32_t 跳偏移2 = (int32_t)(跳板2地址 - (写入地址 + 5));
        std::vector<BYTE> 跳转2 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转2.push_back(((uint8_t*)&跳偏移2)[i]);
        for (int i = 0; i < 6; i++)   // 11 - 5 = 6
            跳转2.push_back(0x90);
        写字节数组(写入地址, 跳转2);
    }
    else
    {
        if (!读取原始字节.empty())
            写字节数组(读取地址, 读取原始字节);
        if (!写入原始字节.empty())
            写字节数组(写入地址, 写入原始字节);
    }

    已开启 = 开关;
}

void 人物名称颜色(bool 开关) {}

void 地图编辑(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t sc地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_地图编辑);
        if (!原始地址) { Log("[地图编辑] 特征码未找到"); Menu::地图编辑 = false; return; }

        // 原指令 movsd [rbx+000C9698],xmm7 = 8 字节
        原始字节 = 读字节数组(原始地址, 8);
        // 从原指令第 4 字节起取 disp32 偏移 (这里应为 0x000C9698)
        int32_t disp = *(int32_t*)&原始字节[4];

        sc地址 = 申请内存(0x100, 原始地址);
        if (!sc地址) { Log("[地图编辑] 内存分配失败"); Menu::地图编辑 = false; return; }

        // 数据槽: sc+0x30 = planetAPIData 指针, sc+0x38 = 偏移调整值(默认0)
        g_地图编辑存值 = sc地址 + 0x30;
        g_地图编辑基址 = sc地址 + 0x38;
        // 初始化数据槽为 0
        { uint64_t z = 0; 写字节数组(g_地图编辑存值, std::vector<BYTE>((BYTE*)&z, (BYTE*)&z + 8)); }
        { uint64_t z = 0; 写字节数组(g_地图编辑基址, std::vector<BYTE>((BYTE*)&z, (BYTE*)&z + 8)); }

        Log("[地图编辑] hook:0x%llX sc:0x%llX disp:0x%X", 原始地址, sc地址, disp);
    }

    if (!sc地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        int32_t disp = *(int32_t*)&原始字节[4];
        std::vector<BYTE> sc;

        // push rax
        sc.push_back(0x50);
        // lea rax,[rbx+disp32]   48 8D 83 <disp32>
        sc.insert(sc.end(), { 0x48, 0x8D, 0x83 });
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&disp)[i]);
        // add rax,[sc+0x38]   48 03 05 <rel32>   (rel 相对下条指令)
        sc.push_back(0x48); sc.push_back(0x03); sc.push_back(0x05);
        {
            uintptr_t 目标 = sc地址 + 0x38;
            int32_t rel = (int32_t)(目标 - (sc地址 + (int)sc.size() + 4));
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // mov [sc+0x30],rax   48 89 05 <rel32>
        sc.push_back(0x48); sc.push_back(0x89); sc.push_back(0x05);
        {
            uintptr_t 目标 = sc地址 + 0x30;
            int32_t rel = (int32_t)(目标 - (sc地址 + (int)sc.size() + 4));
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // pop rax
        sc.push_back(0x58);
        // 原始指令 movsd [rbx+disp32],xmm7   F2 0F 11 BB <disp32>
        sc.insert(sc.end(), { 0xF2, 0x0F, 0x11, 0xBB });
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&disp)[i]);

        // jmp 原始地址+8
        uintptr_t 跳回 = 原始地址 + 8;
        int32_t rel_ret = (int32_t)(跳回 - (sc地址 + (int)sc.size() + 5));
        sc.push_back(0xE9);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel_ret)[i]);

        写字节数组(sc地址, sc);

        // patch 原始地址: E9 跳到 sc, 余下补 NOP (原指令8字节, jmp占5, 补3个NOP)
        std::vector<BYTE> patch(8, 0x90);
        int32_t rel_jmp = (int32_t)(sc地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 活动编辑(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t sc地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_活动编辑器);
        if (!原始地址) { Log("[活动编辑] 特征码未找到"); Menu::活动编辑 = false; return; }

        // 原指令 mov r8d,[rsi+000423A8] = 7 字节
        原始字节 = 读字节数组(原始地址, 7);
        // 从原指令第 3 字节起取 disp32 (这里应为 0x000423A8)
        int32_t disp = *(int32_t*)&原始字节[3];

        sc地址 = 申请内存(0x100, 原始地址);
        if (!sc地址) { Log("[活动编辑] 内存分配失败"); Menu::活动编辑 = false; return; }

        // 数据槽: sc+0x30 = campaignPTR 指针
        g_活动编辑存值 = sc地址 + 0x30;
        { uint64_t z = 0; 写字节数组(g_活动编辑存值, std::vector<BYTE>((BYTE*)&z, (BYTE*)&z + 8)); }

        Log("[活动编辑] hook:0x%llX sc:0x%llX disp:0x%X", 原始地址, sc地址, disp);
    }

    if (!sc地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        int32_t disp = *(int32_t*)&原始字节[3];
        std::vector<BYTE> sc;

        // push rbx
        sc.push_back(0x53);
        // lea rbx,[rsi+disp32]   48 8D 9E <disp32>
        sc.insert(sc.end(), { 0x48, 0x8D, 0x9E });
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&disp)[i]);
        // mov [sc+0x30],rbx   48 89 1D <rel32>
        sc.push_back(0x48); sc.push_back(0x89); sc.push_back(0x1D);
        {
            uintptr_t 目标 = sc地址 + 0x30;
            int32_t rel = (int32_t)(目标 - (sc地址 + (int)sc.size() + 4));
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // pop rbx
        sc.push_back(0x5B);
        // mov [rsi+disp32],0000012C   C7 86 <disp32> 2C 01 00 00
        sc.push_back(0xC7); sc.push_back(0x86);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&disp)[i]);
        sc.insert(sc.end(), { 0x2C, 0x01, 0x00, 0x00 });
        // 原始指令 mov r8d,[rsi+disp32]   44 8B 86 <disp32>
        sc.insert(sc.end(), { 0x44, 0x8B, 0x86 });
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&disp)[i]);

        // jmp 原始地址+7
        uintptr_t 跳回 = 原始地址 + 7;
        int32_t rel_ret = (int32_t)(跳回 - (sc地址 + (int)sc.size() + 5));
        sc.push_back(0xE9);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel_ret)[i]);

        写字节数组(sc地址, sc);

        // patch 原始地址: E9 跳到 sc, 余下补 NOP (原指令7字节, jmp占5, 补2个NOP)
        std::vector<BYTE> patch(7, 0x90);
        int32_t rel_jmp = (int32_t)(sc地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 操作编辑(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t sc地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_操作编辑);
        if (!原始地址) { Log("[操作编辑] 特征码未找到"); Menu::操作编辑 = false; return; }

        // 原指令 mov eax,[r14+1C] (4B) + mov [rbp-19],rdx (4B) = 8 字节
        原始字节 = 读字节数组(原始地址, 8);

        sc地址 = 申请内存(0x200, 原始地址);
        if (!sc地址) { Log("[操作编辑] 内存分配失败"); Menu::操作编辑 = false; return; }

        // 数据槽: sc+0x100 = operationPTR 指针
        g_操作编辑存值 = sc地址 + 0x100;
        { uint64_t z = 0; 写字节数组(g_操作编辑存值, std::vector<BYTE>((BYTE*)&z, (BYTE*)&z + 8)); }

        Log("[操作编辑] hook:0x%llX sc:0x%llX", 原始地址, sc地址);
    }

    if (!sc地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> sc;

        // push rbx
        sc.push_back(0x53);
        // lea rbx,[r14+38]   49 8D 5E 38
        sc.insert(sc.end(), { 0x49, 0x8D, 0x5E, 0x38 });
        // mov [sc+0x100],rbx   48 89 1D <rel32>
        sc.push_back(0x48); sc.push_back(0x89); sc.push_back(0x1D);
        {
            uintptr_t 目标 = sc地址 + 0x100;
            int32_t rel = (int32_t)(目标 - (sc地址 + (int)sc.size() + 4));
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // pop rbx
        sc.push_back(0x5B);
        // 还原被偷的 8 字节: 直接回填抓到的原始字节, 不手写
        //   2026 版 game.dll+15CCCBE:
        //     41 8B 46 1C   mov eax,[r14+1C]
        //     48 89 55 E7   mov [rbp-19],rdx
        //   旧版写死的第二条是 48 89 55 F7 (rbp-09), 差 16 字节 —— 这是还给游戏执行的指令,
        //   位移错了 rdx 会存到错栈槽, 游戏再从 rbp-19 读到垃圾。写死就是这个下场, 不再写死。
        sc.insert(sc.end(), 原始字节.begin(), 原始字节.end());

        // jmp 原始地址+8
        uintptr_t 跳回 = 原始地址 + 8;
        int32_t rel_ret = (int32_t)(跳回 - (sc地址 + (int)sc.size() + 5));
        sc.push_back(0xE9);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel_ret)[i]);

        写字节数组(sc地址, sc);

        // patch 原始地址: E9 跳到 sc, 余下补 NOP (原指令8字节, jmp占5, 补3个NOP)
        std::vector<BYTE> patch(8, 0x90);
        int32_t rel_jmp = (int32_t)(sc地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 操作修饰符(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t sc地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_操作修饰符);
        if (!原始地址) { Log("[操作修饰符] 特征码未找到"); Menu::操作修饰符 = false; return; }

        // 原指令 mov eax,[rsi+rdi*4+3C] (4B) + xor ecx,ecx (2B) = 6 字节
        原始字节 = 读字节数组(原始地址, 6);

        sc地址 = 申请内存(0x200, 原始地址);
        if (!sc地址) { Log("[操作修饰符] 内存分配失败"); Menu::操作修饰符 = false; return; }

        // 数据区: sc+0x64 = 12 个 modifier (DWORD)
        g_操作修饰符数据 = sc地址 + 0x64;
        // 初始化 12 个 modifier 为 0
        { std::vector<BYTE> z(12 * 4, 0); 写字节数组(g_操作修饰符数据, z); }

        Log("[操作修饰符] hook:0x%llX sc:0x%llX 数据:0x%llX", 原始地址, sc地址, g_操作修饰符数据);
    }

    if (!sc地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> sc;

        // push rbx
        sc.push_back(0x53);
        // push rsi
        sc.push_back(0x56);
        // mov rbx,[&g_操作编辑存值]   48 8B 1D <rel32>  (得到 操作编辑sc+0x100 这个地址)
        sc.push_back(0x48); sc.push_back(0x8B); sc.push_back(0x1D);
        {
            uintptr_t 目标 = (uintptr_t)&g_操作编辑存值;
            int32_t rel = (int32_t)(目标 - (sc地址 + (int)sc.size() + 4));
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // mov rbx,[rbx]   48 8B 1B   (再解引用一次 -> operationPTR)
        sc.insert(sc.end(), { 0x48, 0x8B, 0x1B });
        // mov [rbx+0C],0000000C   C7 43 0C 0C 00 00 00
        sc.insert(sc.end(), { 0xC7, 0x43, 0x0C, 0x0C, 0x00, 0x00, 0x00 });
        // mov rsi, sc+0x64   48 BE <8字节绝对地址>
        sc.push_back(0x48); sc.push_back(0xBE);
        {
            uintptr_t 数据区 = sc地址 + 0x64;
            for (int i = 0; i < 8; i++) sc.push_back(((uint8_t*)&数据区)[i]);
        }
        // mov eax,[rsi+rdi*4]   8B 04 BE
        sc.insert(sc.end(), { 0x8B, 0x04, 0xBE });
        // xor ecx,ecx   31 C9
        sc.insert(sc.end(), { 0x31, 0xC9 });
        // pop rsi
        sc.push_back(0x5E);
        // pop rbx
        sc.push_back(0x5B);

        // jmp 原始地址+6
        uintptr_t 跳回 = 原始地址 + 6;
        int32_t rel_ret = (int32_t)(跳回 - (sc地址 + (int)sc.size() + 5));
        sc.push_back(0xE9);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel_ret)[i]);

        写字节数组(sc地址, sc);

        // patch 原始地址: E9 跳到 sc, 余下补 NOP (原指令6字节, jmp占5, 补1个NOP)
        std::vector<BYTE> patch(6, 0x90);
        int32_t rel_jmp = (int32_t)(sc地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 任务操作修改(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t sc地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_任务操作修改);
        if (!原始地址) { Log("[任务操作修改] 特征码未找到"); Menu::任务操作修改 = false; return; }

        // 原指令 mov eax,[r8+30] (4B) + mov rsi,rcx (3B) = 7 字节
        原始字节 = 读字节数组(原始地址, 7);
        // 2026版特征码命中处已不是 mov eax,[r8+30]; mov rsi,rcx (而是 UI 绘制循环 mov eax,r8d; inc r8d; ...),
        // 盲打 7 字节会截断 88 94 04 A8000000 并跳回指令中间 → 崩溃。字节不符直接放弃。
        {
            static const BYTE 期望[7] = { 0x41, 0x8B, 0x40, 0x30, 0x48, 0x8B, 0xF1 };
            if (原始字节.size() != 7 || memcmp(原始字节.data(), 期望, 7) != 0)
            {
                Log("[任务操作修改] 命中处字节与补丁不符, 需新 hook 点");
                原始地址 = 0; 原始字节.clear(); Menu::任务操作修改 = false; return;
            }
        }

        sc地址 = 申请内存(0x200, 原始地址);
        if (!sc地址) { Log("[任务操作修改] 内存分配失败"); Menu::任务操作修改 = false; return; }

        // 数据槽: sc+0x30 = missionEditorPTR 指针
        g_任务操作存值 = sc地址 + 0x30;
        { uint64_t z = 0; 写字节数组(g_任务操作存值, std::vector<BYTE>((BYTE*)&z, (BYTE*)&z + 8)); }

        Log("[任务操作修改] hook:0x%llX sc:0x%llX", 原始地址, sc地址);
    }

    if (!sc地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> sc;

        // push rbx
        sc.push_back(0x53);
        // cmp byte ptr [r8+44],01   41 80 78 44 01
        sc.insert(sc.end(), { 0x41, 0x80, 0x78, 0x44, 0x01 });
        // jne +0B (跳到下面原指令处, 跳过存指针)   0F 85 0B 00 00 00
        sc.insert(sc.end(), { 0x0F, 0x85, 0x0B, 0x00, 0x00, 0x00 });
        // lea rbx,[r8+30]   49 8D 58 30
        sc.insert(sc.end(), { 0x49, 0x8D, 0x58, 0x30 });
        // mov [sc+0x30],rbx   48 89 1D <rel32>
        sc.push_back(0x48); sc.push_back(0x89); sc.push_back(0x1D);
        {
            uintptr_t 目标 = sc地址 + 0x30;
            int32_t rel = (int32_t)(目标 - (sc地址 + (int)sc.size() + 4));
            for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel)[i]);
        }
        // 原始指令1 mov eax,[r8+30]   41 8B 40 30   (jne 落点)
        sc.insert(sc.end(), { 0x41, 0x8B, 0x40, 0x30 });
        // 原始指令2 mov rsi,rcx   48 8B F1
        sc.insert(sc.end(), { 0x48, 0x8B, 0xF1 });
        // pop rbx
        sc.push_back(0x5B);

        // jmp 原始地址+7
        uintptr_t 跳回 = 原始地址 + 7;
        int32_t rel_ret = (int32_t)(跳回 - (sc地址 + (int)sc.size() + 5));
        sc.push_back(0xE9);
        for (int i = 0; i < 4; i++) sc.push_back(((uint8_t*)&rel_ret)[i]);

        写字节数组(sc地址, sc);

        // patch 原始地址: E9 跳到 sc, 余下补 NOP (原指令7字节, jmp占5, 补2个NOP)
        std::vector<BYTE> patch(7, 0x90);
        int32_t rel_jmp = (int32_t)(sc地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &rel_jmp, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 任务修改(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    // 只初始化一次
    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            原始地址 = PatternScan(mod.base, mod.size, SIG_任务修改);
        }
        if (原始地址 == 0)
        {
            Menu::任务修改 = false;
            return;
        }

        // SIG 直接命中 hook 点(不再 +0x0B): 该点紧跟在 call(返回结构基址) 之后,
        // 此处 rax = 结构基址(= CE 表里 [hd.dll+6832F0] 的 base)。要搬迁的是这 3 条:
        //   4A 8B 9C 23 80 37 77 03  mov rbx,[rbx+r12+3773780h]  (8)
        //   F3 0F 10 50 74           movss xmm2,[rax+74h]        (5)
        //   48 85 DB                 test rbx,rbx                (3)  = 16 字节
        BYTE buf[16] = {};
        if (!安全读内存(buf, 原始地址, 16) || buf[0] != 0x4A || buf[1] != 0x8B)
        {
            原始地址 = 0;
            Menu::任务修改 = false;
            return;
        }
        原始字节.assign(buf, buf + 16);
        跳板地址 = 申请内存(0x200, 原始地址);
        if (跳板地址 == 0)
        {
            原始地址 = 0;
            原始字节.clear();
            Menu::任务修改 = false;
            return;
        }

        // 三个存值槽(间隔8字节), 菜单 Render任务编辑 读的就是这三个指针
        g_任务修改存值1 = 跳板地址 + 0x100;
        g_任务修改存值2 = 跳板地址 + 0x108;
        g_任务修改存值3 = 跳板地址 + 0x110;

        std::vector<BYTE> 字节集;
        std::vector<size_t> 补STORE, 补END;      // 短跳转 rel8 待回填位置
        auto 短跳 = [&](BYTE op, std::vector<size_t>& 表)
        {
            字节集.push_back(op);
            表.push_back(字节集.size());          // 占位字节下标
            字节集.push_back(0x00);
        };
        auto 存槽 = [&](uintptr_t slot)           // mov rcx, imm64
        {
            字节集.insert(字节集.end(), { 0x48, 0xB9 });
            for (int i = 0; i < 8; i++) 字节集.push_back(((uint8_t*)&slot)[i]);
        };

        // 58  pop rax —— 抵消站点补丁开头那个 push rax, 此后 rax = 结构基址
        字节集.push_back(0x58);

        // ---- 保存现场 ----
        字节集.push_back(0x50);                   // push rax
        字节集.push_back(0x51);                   // push rcx
        字节集.push_back(0x9C);                   // pushfq

        // ---- 抓变量: rax 已是结构基址 ----
        // CE 里是 mov rcx,rax; call hd.dll+177FF0, 那个函数只是把 rax 存进 hd.dll
        // 全局 [hd.dll+6832F0](给 CE 一个固定显示地址)。我们直接留住活指针, 无需
        // hd.dll, 也无需任何 +/- 修正(CE 表所有 RealAddress-偏移 都落在 rax 上)。
        // 于是 CE 那一堆 push/pop 十个寄存器 + sub rsp,58 也一并省掉。

        // ---- 三槽去重填充: 已有同指针则跳过, 有空槽则填, 全满且都不同则丢弃 ----
        for (uintptr_t slot : { g_任务修改存值1, g_任务修改存值2, g_任务修改存值3 })
        {
            存槽(slot);
            字节集.insert(字节集.end(), { 0x48, 0x39, 0x01 });        // cmp [rcx],rax
            短跳(0x74, 补END);                                        // je  END
            字节集.insert(字节集.end(), { 0x48, 0x83, 0x39, 0x00 });  // cmp qword [rcx],0
            短跳(0x74, 补STORE);                                      // je  STORE
        }
        短跳(0xEB, 补END);                                            // jmp END

        // ---- STORE: 此时 rcx = 刚找到的空槽 ----
        for (size_t p : 补STORE) 字节集[p] = (BYTE)(字节集.size() - (p + 1));
        字节集.insert(字节集.end(), { 0x48, 0x89, 0x01 });   // mov [rcx],rax

        // ---- END: 恢复现场 ----
        for (size_t p : 补END) 字节集[p] = (BYTE)(字节集.size() - (p + 1));
        字节集.push_back(0x9D);                             // popfq
        字节集.push_back(0x59);                             // pop rcx
        字节集.push_back(0x58);                             // pop rax

        // ---- 搬迁原始 16 字节 ----
        // mov rbx,[rbx+r12+3773780h] / movss xmm2,[rax+74h] / test rbx,rbx
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.end());

        // ---- 回跳: 落到站点尾部那个 pop rax (原始地址+0x0F), 平掉下面这个 push ----
        uintptr_t 跳回 = 原始地址 + 0x0F;
        字节集.push_back(0x50);                              // push rax
        字节集.insert(字节集.end(), { 0x48, 0xB8 });          // mov rax, 跳回
        for (int i = 0; i < 8; i++) 字节集.push_back(((uint8_t*)&跳回)[i]);
        字节集.insert(字节集.end(), { 0xFF, 0xE0 });          // jmp rax

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // 换关卡后旧指针会失效, 每次开启清空三个槽重新抓
        *(uintptr_t*)g_任务修改存值1 = 0;
        *(uintptr_t*)g_任务修改存值2 = 0;
        *(uintptr_t*)g_任务修改存值3 = 0;

        // 站点补丁 16 字节(按 CE 一比一): push rax(1) + mov rax,imm64(10) +
        // jmp rax(2) + nop nop(2) + pop rax(1) = 16。pop 落在 原始地址+0x0F。
        std::vector<BYTE> 跳转 = { 0x50, 0x48, 0xB8 };
        for (int i = 0; i < 8; i++) 跳转.push_back(((uint8_t*)&跳板地址)[i]);
        跳转.insert(跳转.end(), { 0xFF, 0xE0 });
        跳转.insert(跳转.end(), { 0x90, 0x90 });
        跳转.push_back(0x58);        // 跳板的回跳落点
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

void 添加样本(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_添加样本);
        if (原始地址 == 0)
        {
            Menu::添加样本 = false;
            return;
        }

        原始字节 = 读字节数组(原始地址, 11);
        跳板地址 = 申请内存(0x200, 原始地址);

        // g_sample_instant = 跳板内存 + 0x100，存 3 个 int32（各 4 字节）
        g_sample_instant = 跳板地址 + 0x100;

        // 预置默认值：样本1=34(0x22), 样本2=33(0x21), 样本3=33(0x21)
        uint32_t v1 = 0x22, v2 = 0x21, v3 = 0x21;
        memcpy((void*)(g_sample_instant + 0), &v1, 4);
        memcpy((void*)(g_sample_instant + 4), &v2, 4);
        memcpy((void*)(g_sample_instant + 8), &v3, 4);

        std::vector<BYTE> 字节集;

        // push rax / push rcx / push rdx / pushfq
        字节集.insert(字节集.end(), { 0x50, 0x51, 0x52, 0x9C });

        // mov rcx, g_sample_instant (绝对地址, 10字节)
        字节集.push_back(0x48); 字节集.push_back(0xB9);
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&g_sample_instant)[i]);

        // mov eax,[rcx]       → mov [rbx+04],eax
        字节集.insert(字节集.end(), { 0x8B, 0x01, 0x89, 0x43, 0x04 });
        // mov eax,[rcx+04]    → mov [rbx+08],eax
        字节集.insert(字节集.end(), { 0x8B, 0x41, 0x04, 0x89, 0x43, 0x08 });
        // mov eax,[rcx+08]    → mov [rbx+0C],eax
        字节集.insert(字节集.end(), { 0x8B, 0x41, 0x08, 0x89, 0x43, 0x0C });

        // 读取修改后 [rbx+04]+[rbx+08]+[rbx+0C]，若 > 100 则均摊到 34/33/33
        // eax = [rbx+04] + [rbx+08] + [rbx+0C]
        字节集.insert(字节集.end(), { 0x8B, 0x43, 0x04 });           // mov eax,[rbx+04]
        字节集.insert(字节集.end(), { 0x03, 0x43, 0x08 });           // add eax,[rbx+08]
        字节集.insert(字节集.end(), { 0x03, 0x43, 0x0C });           // add eax,[rbx+0C]
        字节集.insert(字节集.end(), { 0xBA, 0x64, 0x00, 0x00, 0x00 }); // mov edx,100
        字节集.insert(字节集.end(), { 0x39, 0xD0 });                  // cmp eax,edx
        字节集.insert(字节集.end(), { 0x76, 0x20 });                  // jna → skip校正
        // 校正：写固定值 34/33/33 回 [rbx] 和 rcx
        字节集.insert(字节集.end(), { 0xBA, 0x22, 0x00, 0x00, 0x00 }); // mov edx,34
        字节集.insert(字节集.end(), { 0x89, 0x11 });                   // mov [rcx],edx
        字节集.insert(字节集.end(), { 0x8B, 0x01 });                   // mov eax,[rcx]
        字节集.insert(字节集.end(), { 0x89, 0x43, 0x04 });             // mov [rbx+04],eax
        字节集.insert(字节集.end(), { 0xFF, 0xCA });                   // dec edx  (→33)
        字节集.insert(字节集.end(), { 0x89, 0x51, 0x04 });             // mov [rcx+04],edx
        字节集.insert(字节集.end(), { 0x8B, 0x41, 0x04 });             // mov eax,[rcx+04]
        字节集.insert(字节集.end(), { 0x89, 0x43, 0x08 });             // mov [rbx+08],eax
        字节集.insert(字节集.end(), { 0x89, 0x51, 0x08 });             // mov [rcx+08],edx
        字节集.insert(字节集.end(), { 0x8B, 0x41, 0x08 });             // mov eax,[rcx+08]
        字节集.insert(字节集.end(), { 0x89, 0x43, 0x0C });             // mov [rbx+0C],eax

        // popfq / pop rdx / pop rcx / pop rax
        字节集.insert(字节集.end(), { 0x9D, 0x5A, 0x59, 0x58 });

        // 原始11字节: 8B 4B 04 | 48 8D 04 6D 00 00 00 00
        字节集.insert(字节集.end(), { 0x8B, 0x4B, 0x04, 0x48, 0x8D, 0x04, 0x6D, 0x00, 0x00, 0x00, 0x00 });

        // jmp 原始地址+11
        uintptr_t 跳回 = 原始地址 + 11;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // jmp(5) + nop*6 = 11字节
        int32_t 跳偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> 跳转 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转.push_back(((uint8_t*)&跳偏移)[i]);
        for (int i = 0; i < 6; i++)
            跳转.push_back(0x90);
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 样本限制(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_样本限制);
        if (原始地址 == 0)
        {
            Menu::样本限制 = false;
            return;
        }

        原始字节 = 读字节数组(原始地址, 10);
        跳板地址 = 申请内存(0x80, 原始地址);
        g_maxsamples_l = 跳板地址 + 0x100;  // 不再使用，仅占位避免空指针

        std::vector<BYTE> 字节集;

        // mov rbp, 0000000000000064  (10字节)
        字节集.insert(字节集.end(), { 0x48, 0xBD, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 });

        // 原始10字节: 44 8B C5 | 4C 8B 89 28 01 00 00
        字节集.insert(字节集.end(), { 0x44, 0x8B, 0xC5, 0x4C, 0x8B, 0x89, 0x28, 0x01, 0x00, 0x00 });

        // jmp 原始地址+10
        uintptr_t 跳回 = 原始地址 + 10;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // jmp(5) + nop*5 = 10字节
        int32_t 跳偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> 跳转 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转.push_back(((uint8_t*)&跳偏移)[i]);
        for (int i = 0; i < 5; i++)
            跳转.push_back(0x90);
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 超级结算(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_超级结算);
        if (原始地址 == 0)
        {
            Menu::超级结算 = false;
            return;
        }

        原始字节 = 读字节数组(原始地址, 10);
        if (原始字节.size() != 10)
        {
            原始地址 = 0;
            Menu::超级结算 = false;
            return;
        }

        // 位移量从实际指令里取, 不写死 0x14CC。
        // 特征码把 disp32 通配掉了, 游戏更新后位移一变, 特征码照样命中,
        // 但跳板里的 lea 会算到错误地址, 尾部还原的原指令也会是错的 —— 静默写坏内存。
        const uint8_t* 位移 = 原始字节.data() + 6;
        跳板地址 = 申请内存(0x200, 原始地址);

        // RewardMultsM = 跳板+0x100
        // +0: 奖章倍数(float)  +4: 经验倍数(float)  +8: 奖章负数标志(byte)  +9: 经验负数标志(byte)
        g_reward_mults = 跳板地址 + 0x100;

        // 预置默认值 1.0f
        float def = 1.0f;
        memcpy((void*)(g_reward_mults + 0), &def, 4);
        memcpy((void*)(g_reward_mults + 4), &def, 4);
        uint16_t flags = 0;
        memcpy((void*)(g_reward_mults + 8), &flags, 2);

        std::vector<BYTE> 字节集;

        // push rax/rbx/rcx/rdx/rsi / pushfq
        字节集.insert(字节集.end(), { 0x50, 0x53, 0x51, 0x52, 0x56, 0x9C });

        // sub rsp,10
        字节集.insert(字节集.end(), { 0x48, 0x83, 0xEC, 0x10 });
        // movups [rsp],xmm0  （hook 处 rsp 对齐不可保证，用 movups 避免 #GP）
        字节集.insert(字节集.end(), { 0x0F, 0x11, 0x04, 0x24 });

        // test rsi,rsi / jne iteration_end（偏移待定，先占位）
        字节集.insert(字节集.end(), { 0x48, 0x85, 0xF6 });
        size_t jne_pos = 字节集.size();
        字节集.insert(字节集.end(), { 0x0F, 0x85, 0x00, 0x00, 0x00, 0x00 }); // jne rel32（偏移后填）

        // lea rax,[r12+rsi*8+disp32]
        字节集.insert(字节集.end(), { 0x49, 0x8D, 0x84, 0xF4 });
        字节集.insert(字节集.end(), 位移, 位移 + 4);

        // mov rbx, g_reward_mults (10字节)
        字节集.push_back(0x48); 字节集.push_back(0xBB);
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&g_reward_mults)[i]);

        // mov ecx,[rbx]
        字节集.insert(字节集.end(), { 0x8B, 0x0B });
        // xor dx,dx / mov [rbx+08],dx
        字节集.insert(字节集.end(), { 0x66, 0x31, 0xD2, 0x66, 0x89, 0x53, 0x08 });
        // inc dl
        字节集.push_back(0xFE); 字节集.push_back(0xC2);
        // mov esi,BF800000
        字节集.insert(字节集.end(), { 0xBE, 0x00, 0x00, 0x80, 0xBF });
        // cmp ecx,esi / jne +3 / mov [rbx+08],dl
        字节集.insert(字节集.end(), { 0x39, 0xF1, 0x75, 0x03, 0x88, 0x53, 0x08 });

        // mov ecx,[rbx+04]
        字节集.insert(字节集.end(), { 0x8B, 0x4B, 0x04 });
        // cmp ecx,esi / jne +3 / mov [rbx+09],dl
        字节集.insert(字节集.end(), { 0x39, 0xF1, 0x75, 0x03, 0x88, 0x53, 0x09 });

        // mov edx,42C80000 / movd xmm0,edx
        字节集.insert(字节集.end(), { 0xBA, 0x00, 0x00, 0xC8, 0x42 });
        字节集.insert(字节集.end(), { 0x66, 0x0F, 0x6E, 0xC2 });

        // comiss xmm0,[rbx] / jae +4 / movss [rbx],xmm0
        字节集.insert(字节集.end(), { 0x0F, 0x2F, 0x03, 0x73, 0x04, 0xF3, 0x0F, 0x11, 0x03 });
        // comiss xmm0,[rbx+04] / jae +5 / movss [rbx+04],xmm0
        字节集.insert(字节集.end(), { 0x0F, 0x2F, 0x43, 0x04, 0x73, 0x05, 0xF3, 0x0F, 0x11, 0x43, 0x04 });

        // xorps xmm0,xmm0
        字节集.insert(字节集.end(), { 0x0F, 0x57, 0xC0 });
        // comiss xmm0,[rbx] / jna +4 / movss [rbx],xmm0
        字节集.insert(字节集.end(), { 0x0F, 0x2F, 0x03, 0x76, 0x04, 0xF3, 0x0F, 0x11, 0x03 });
        // comiss xmm0,[rbx+04] / jna +5 / movss [rbx+04],xmm0
        字节集.insert(字节集.end(), { 0x0F, 0x2F, 0x43, 0x04, 0x76, 0x05, 0xF3, 0x0F, 0x11, 0x43, 0x04 });

        // mov cl,[rbx+08] / test cl,cl / je +2 / mov [rbx],esi
        字节集.insert(字节集.end(), { 0x8A, 0x4B, 0x08, 0x84, 0xC9, 0x74, 0x02, 0x89, 0x33 });
        // mov cl,[rbx+09] / test cl,cl / je +3 / mov [rbx+04],esi
        字节集.insert(字节集.end(), { 0x8A, 0x4B, 0x09, 0x84, 0xC9, 0x74, 0x03, 0x89, 0x73, 0x04 });

        // mov ecx,[rbx] / cmp ecx,esi / je +2 / mov [rax],ecx
        字节集.insert(字节集.end(), { 0x8B, 0x0B, 0x39, 0xF1, 0x74, 0x02, 0x89, 0x08 });
        // mov ecx,[rbx+04] / cmp ecx,esi / je +15(iteration_end)
        字节集.insert(字节集.end(), { 0x8B, 0x4B, 0x04, 0x39, 0xF1 });
        size_t je2_pos = 字节集.size();
        字节集.insert(字节集.end(), { 0x74, 0x00 }); // je rel8（偏移后填）

        // mov [rax+08/10/18/20/28/30/38],ecx
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x08 });
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x10 });
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x18 });
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x20 });
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x28 });
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x30 });
        字节集.insert(字节集.end(), { 0x89, 0x48, 0x38 });

        // iteration_end 标签，回填 jne 和 je 偏移
        size_t 迭代结束 = 字节集.size();

        // 回填 jne rel32（jne_pos+2 是偏移存放位置，目标=迭代结束）
        int32_t jne_rel = (int32_t)(迭代结束 - (jne_pos + 6));
        memcpy(字节集.data() + jne_pos + 2, &jne_rel, 4);

        // 回填 je rel8
        int8_t je2_rel = (int8_t)(迭代结束 - (je2_pos + 2));
        字节集[je2_pos + 1] = (uint8_t)je2_rel;

        // movups xmm0,[rsp] / add rsp,10
        字节集.insert(字节集.end(), { 0x0F, 0x10, 0x04, 0x24 });
        字节集.insert(字节集.end(), { 0x48, 0x83, 0xC4, 0x10 });

        // popfq / pop rsi/rdx/rcx/rbx/rax
        字节集.insert(字节集.end(), { 0x9D, 0x5E, 0x5A, 0x59, 0x5B, 0x58 });

        // 原始10字节: F3 41 0F 10 94 F4 <disp32>  —— 直接搬运真实字节
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.end());

        // jmp 原始地址+10
        uintptr_t 跳回 = 原始地址 + 10;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // jmp(5) + nop*5 = 10字节
        int32_t 跳偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> 跳转 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转.push_back(((uint8_t*)&跳偏移)[i]);
        for (int i = 0; i < 5; i++)
            跳转.push_back(0x90);
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 主线任务(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_主线任务);
        if (原始地址 == 0)
            return;

        g_主线任务地址 = 原始地址;

        // 原始14字节:
        //   45 8B 4A 18          mov r9d,[r10+18]
        //   49 8D 8E 58010000    lea rcx,[r14+00000158]
        //   41 8B D4             mov edx,r12d
        原始字节 = 读字节数组(原始地址, 14);
        跳板地址 = 申请内存(0x80, 原始地址);
        g_主线任务跳板 = 跳板地址;
        if (跳板地址 == 0) { g_主线任务地址 = 0; 原始地址 = 0; 原始字节.clear(); return; }

        std::vector<BYTE> 字节集;

        字节集.push_back(0x58);                                 // pop rax
        字节集.push_back(0x50);                                 // push rax
        字节集.push_back(0x51);                                 // push rcx
        字节集.insert(字节集.end(), { 0x48, 0x83, 0xEC, 0x00 }); // sub rsp,00

        // mov rax,00000001 / mov [r10+18],rax
        字节集.insert(字节集.end(), { 0x48, 0xC7, 0xC0, 0x01, 0x00, 0x00, 0x00 });
        字节集.insert(字节集.end(), { 0x49, 0x89, 0x42, 0x18 });

        // mov rax,00000002 / mov [r10+20],rax
        字节集.insert(字节集.end(), { 0x48, 0xC7, 0xC0, 0x02, 0x00, 0x00, 0x00 });
        字节集.insert(字节集.end(), { 0x49, 0x89, 0x42, 0x20 });

        字节集.insert(字节集.end(), { 0x48, 0x83, 0xC4, 0x00 }); // add rsp,00
        字节集.push_back(0x59);                                 // pop rcx
        字节集.push_back(0x58);                                 // pop rax

        // 原始14字节
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.end());

        // push rax / mov rax,原始地址+13 / jmp rax
        uintptr_t 跳回 = 原始地址 + 13;
        字节集.push_back(0x50);
        字节集.insert(字节集.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&跳回)[i]);
        字节集.insert(字节集.end(), { 0xFF, 0xE0 });

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // push rax(1) + mov rax,imm64(10) + jmp rax(2) + pop rax(1) = 14字节
        // 跳板可能被分配到 ±2GB 外，所以用绝对跳转而非 E9
        std::vector<BYTE> 跳转 = { 0x50, 0x48, 0xB8 };
        for (int i = 0; i < 8; i++)
            跳转.push_back(((uint8_t*)&跳板地址)[i]);
        跳转.insert(跳转.end(), { 0xFF, 0xE0 });
        跳转.push_back(0x58);        // 跳板的回跳落点
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

void 支线任务(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_支线任务);
        if (原始地址 == 0)
            return;

        // 原始14字节:
        //   48 89 5C 24 20       mov [rsp+20],rbx
        //   48 89 7C 24 28       mov [rsp+28],rdi
        //   39 44 3B 04          cmp [rbx+rdi+04],eax
        原始字节 = 读字节数组(原始地址, 14);
        跳板地址 = 申请内存(0x80, 原始地址);
        if (跳板地址 == 0) { 原始地址 = 0; 原始字节.clear(); return; }

        std::vector<BYTE> 字节集;

        字节集.push_back(0x58);                                 // pop rax

        // 原始14字节
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.end());

        // mov [rdi+rbx+04],00000009
        字节集.insert(字节集.end(), { 0xC7, 0x44, 0x1F, 0x04, 0x09, 0x00, 0x00, 0x00 });
        // mov [rdi+rbx+08],00000001
        字节集.insert(字节集.end(), { 0xC7, 0x44, 0x1F, 0x08, 0x01, 0x00, 0x00, 0x00 });

        // push rax / mov rax,原始地址+13 / jmp rax
        uintptr_t 跳回 = 原始地址 + 13;
        字节集.push_back(0x50);
        字节集.insert(字节集.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&跳回)[i]);
        字节集.insert(字节集.end(), { 0xFF, 0xE0 });

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // push rax(1) + mov rax,imm64(10) + jmp rax(2) + pop rax(1) = 14字节
        std::vector<BYTE> 跳转 = { 0x50, 0x48, 0xB8 };
        for (int i = 0; i < 8; i++)
            跳转.push_back(((uint8_t*)&跳板地址)[i]);
        跳转.insert(跳转.end(), { 0xFF, 0xE0 });
        跳转.push_back(0x58);        // 跳板的回跳落点
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

void 呼叫飞机(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_呼叫飞机);
        if (原始地址 == 0)
            return;

        // 原始14字节:
        //   BA 66F70961          mov edx,6109F766
        //   F3 0F11 04 01        movss [rcx+rax],xmm0
        //   48 8B 46 60          mov rax,[rsi+60]
        原始字节 = 读字节数组(原始地址, 14);
        跳板地址 = 申请内存(0x100, 原始地址);
        if (跳板地址 == 0) { 原始地址 = 0; 原始字节.clear(); return; }

        std::vector<BYTE> 字节集;

        字节集.push_back(0x58);                                 // pop rax
        字节集.push_back(0x50);                                 // push rax
        字节集.push_back(0x51);                                 // push rcx
        字节集.insert(字节集.end(), { 0x48, 0x83, 0xEC, 0x00 }); // sub rsp,00

        字节集.insert(字节集.end(), { 0x0F, 0x57, 0xDB });       // xorps xmm3,xmm3
        字节集.insert(字节集.end(), { 0x0F, 0x2E, 0xC3 });       // ucomiss xmm0,xmm3
        字节集.insert(字节集.end(), { 0x76, 0x03 });             // jna +3 (跳过下面的 xorps)
        字节集.insert(字节集.end(), { 0x0F, 0x57, 0xC0 });       // xorps xmm0,xmm0

        字节集.insert(字节集.end(), { 0x48, 0x83, 0xC4, 0x00 }); // add rsp,00
        字节集.push_back(0x59);                                 // pop rcx
        字节集.push_back(0x58);                                 // pop rax

        // 原始14字节
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.end());

        // push rax / mov rax,原始地址+13 / jmp rax
        uintptr_t 跳回 = 原始地址 + 13;
        字节集.push_back(0x50);
        字节集.insert(字节集.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&跳回)[i]);
        字节集.insert(字节集.end(), { 0xFF, 0xE0 });

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // push rax(1) + mov rax,imm64(10) + jmp rax(2) + pop rax(1) = 14字节
        std::vector<BYTE> 跳转 = { 0x50, 0x48, 0xB8 };
        for (int i = 0; i < 8; i++)
            跳转.push_back(((uint8_t*)&跳板地址)[i]);
        跳转.insert(跳转.end(), { 0xFF, 0xE0 });
        跳转.push_back(0x58);        // 跳板的回跳落点
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}

void 修改空投(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
            原始地址 = PatternScan(mod.base, mod.size, SIG_修改空投);
        if (原始地址 == 0)
        {
            Menu::修改空投 = false;
            return;
        }

        原始字节 = 读字节数组(原始地址, 7);
        跳板地址 = 申请内存(0x80, 原始地址);

        std::vector<BYTE> 字节集;

        // 原始第一条: lea r9,[rbp+disp8]  — 4字节，从原始字节原样复制
        字节集.insert(字节集.end(), 原始字节.begin(), 原始字节.begin() + 4);

        // push rax / push rcx  保护寄存器
        字节集.push_back(0x50);  // push rax
        字节集.push_back(0x51);  // push rcx

        // mov rax, &g_修改空投选择
        uintptr_t 选择地址 = (uintptr_t)&g_修改空投选择;
        字节集.push_back(0x48); 字节集.push_back(0xB8);
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&选择地址)[i]);

        // movsxd rax, dword ptr [rax]  → rax = index (0/1/2)
        字节集.insert(字节集.end(), { 0x48, 0x63, 0x00 });

        // mov rcx, &g_修改空投哈希[0]
        uintptr_t 哈希地址 = (uintptr_t)&g_修改空投哈希[0];
        字节集.push_back(0x48); 字节集.push_back(0xB9);
        for (int i = 0; i < 8; i++)
            字节集.push_back(((uint8_t*)&哈希地址)[i]);

        // mov r8, [rcx + rax*8]  (4C 8B 04 C1)
        字节集.insert(字节集.end(), { 0x4C, 0x8B, 0x04, 0xC1 });

        // pop rcx / pop rax  恢复寄存器
        字节集.push_back(0x59);  // pop rcx
        字节集.push_back(0x58);  // pop rax

        // jmp 原始地址+7
        uintptr_t 跳回 = 原始地址 + 7;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++)
            字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // jmp(5) + nop*2 = 7字节
        int32_t 跳偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> 跳转 = { 0xE9 };
        for (int i = 0; i < 4; i++)
            跳转.push_back(((uint8_t*)&跳偏移)[i]);
        跳转.push_back(0x90);
        跳转.push_back(0x90);
        写字节数组(原始地址, 跳转);
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(原始地址, 原始字节);
    }

    已开启 = 开关;
}
void 蓝币上限(bool 开关)
{
    static HANDLE 线程句柄 = nullptr;
    static volatile bool 运行中 = false;

    if (开关)
    {
        if (运行中) return;
        运行中 = true;
        线程句柄 = CreateThread(nullptr, 0, [](LPVOID) -> DWORD
        {
            ModuleInfo mod = GetGameModule();
            uintptr_t 对比地址 = 0;
            uintptr_t 拾取地址 = 0;

            if (mod.base && mod.size)
            {
                // 对比地址: 偏移保持原样 0x9BED4 (这条没报失效, 不动)
                uintptr_t sig1 = PatternScan(mod.base, mod.size, SIG_蓝币上限对比);
                if (sig1)
                {
                    int32_t rel = *(int32_t*)(sig1 + 3);
                    uintptr_t obj = *(uintptr_t*)(sig1 + 7 + rel);
                    对比地址 = obj + 0x9BED4;
                    Log("[蓝币上限] sig1=%llX obj=%llX 对比地址=%llX",
                        (unsigned long long)sig1, (unsigned long long)obj,
                        (unsigned long long)对比地址);
                }

                // 拾取地址(missionId 字符串): 2026 版偏移 = 0x41546C
                //   旧值 0x33A574 已失效(差 897272 字节), 写进了无关内存 → 功能没反应。
                //   IDA 反编译该函数可见游戏自己就是这么取的:
                //     v9 = (_BYTE*)(qword_7FF9617CFF28 + 4281452);   // 4281452 = 0x41546C
                //     if (... && *v9) memcpy(v24, v9, 37);           // v24 → "missionId"
                //   偏移就编码在紧跟特征码的 add rdx,imm32 (48 81 C2 imm32) @ sig2+30 里,
                //   所以优先从指令读(下个版本变了能自动跟上), 读不到再退回下面这个常量。
                const uint32_t 拾取偏移_默认 = 0x41546C;
                uintptr_t sig2 = PatternScan(mod.base, mod.size, SIG_蓝币拾取上限);
                if (sig2)
                {
                    int32_t rel = *(int32_t*)(sig2 + 3);
                    uintptr_t obj = *(uintptr_t*)(sig2 + 7 + rel);
                    uint32_t 字符串偏移 = 拾取偏移_默认;
                    const uint8_t* p = (const uint8_t*)(sig2 + 30);
                    if (p[0] == 0x48 && p[1] == 0x81 && p[2] == 0xC2)   // add rdx,imm32
                        字符串偏移 = *(uint32_t*)(sig2 + 33);
                    else
                        Log("[蓝币上限] sig2+30 不是 add rdx,imm32 (%02X %02X %02X), 用默认 %X",
                            p[0], p[1], p[2], 拾取偏移_默认);
                    拾取地址 = obj + 字符串偏移;
                    Log("[蓝币上限] sig2=%llX obj=%llX 字符串偏移=%X 拾取地址=%llX",
                        (unsigned long long)sig2, (unsigned long long)obj,
                        字符串偏移, (unsigned long long)拾取地址);
                }
            }

            srand((unsigned)GetTickCount());

            while (运行中)
            {
                // 对比地址：循环写 0
                if (对比地址 && !IsBadWritePtr((void*)对比地址, 4))
                {
                    int32_t zero = 0;
                    写字节数组(对比地址, std::vector<BYTE>((uint8_t*)&zero, (uint8_t*)&zero + 4));
                }

                // 拾取地址：读36字节，替换第28位起4字节为随机数ASCII串，写回
                if (拾取地址 && !IsBadReadPtr((void*)拾取地址, 36) && !IsBadWritePtr((void*)拾取地址, 36))
                {
                    uint8_t buf[36];
                    memcpy(buf, (void*)拾取地址, 36);
                    int rnd = 1000 + rand() % 9000;
                    char str[5];
                    snprintf(str, sizeof(str), "%04d", rnd);
                    // 易语言位置28(1-based) = C++偏移27(0-based)
                    memcpy(buf + 27, str, 4);
                    写字节数组(拾取地址, std::vector<BYTE>(buf, buf + 36));
                }

                Sleep(1000);
            }
            return 0;
        }, nullptr, 0, nullptr);
    }
    else
    {
        运行中 = false;
        if (线程句柄)
        {
            WaitForSingleObject(线程句柄, 2000);
            CloseHandle(线程句柄);
            线程句柄 = nullptr;
        }
    }
}

// ============================================================
// 策略交换前置
// SIG_策略交换前置1: MissionStratsSwap (8B 4B 08 E8...)
// SIG_策略交换前置2: HellpodRackCall_scan (E8 ... 48 8B F8...)
// calloriginstruction = MissionStratsSwap+8 + rel32[+4]
// HellpodRackCall     = HellpodRackCall_scan+5 + rel32[+1]
// ============================================================
void 策略交换前置(bool 开关)
{
    static bool 已初始化 = false;

    if (已初始化) return;

    ModuleInfo mod = GetGameModule();
    if (!mod.base || !mod.size) return;

    uintptr_t sig1 = PatternScan(mod.base, mod.size, SIG_策略交换前置1);
    uintptr_t sig2 = PatternScan(mod.base, mod.size, SIG_策略交换前置2);
    if (!sig1 || !sig2) return;

    // calloriginstruction = MissionStratsSwap+8 + rel32 at [MissionStratsSwap+4]
    g_calloriginstruction = sig1 + 8 + *(int32_t*)(sig1 + 4);

    // HellpodRackCall = HellpodRackCall_scan+5 + rel32 at [HellpodRackCall_scan+1]
    g_HellpodRackCall = sig2 + 5 + *(int32_t*)(sig2 + 1);

    已初始化 = true;
}

// ============================================================
// 策略选择交换
// SIG_策略选择交换: 45 8B CD 45 85 D2 74 ? 49 8B D3
// hook 6字节，跳板存储 stratEdit_Val 指针 (g_stratEdit_Val)
// CE逻辑: 若 r10==4 → mov [stratEdit_Val], r11
// ============================================================
void 策略选择交换(bool 开关)
{
    static uintptr_t 原始地址 = 0, 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        if (g_calloriginstruction == 0) return;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_策略选择交换);
        if (!原始地址) return;

        原始字节 = 读字节数组(原始地址, 6);
        跳板地址 = 申请内存(0xC0, 原始地址);
        if (!跳板地址) return;

        // stratEdit_Val 存在 跳板+0x80
        g_stratEdit_Val = 跳板地址 + 0x80;
        memset((void*)g_stratEdit_Val, 0, 0x40);

        uintptr_t dataAddr = g_stratEdit_Val;
        std::vector<BYTE> c;
        c.insert(c.end(), { 0x50, 0x9C });                         // push rax; pushfq
        // cmp r10, 4
        c.insert(c.end(), { 0x49, 0x83, 0xFA, 0x04 });
        size_t jne = c.size(); c.insert(c.end(), { 0x75, 0x00 });   // jne skip
        // mov rax, dataAddr
        c.push_back(0x48); c.push_back(0xB8);
        for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&dataAddr)[i]);
        // mov [rax], r11
        c.insert(c.end(), { 0x4C, 0x89, 0x18 });
        size_t skip = c.size();
        c[jne + 1] = (uint8_t)(skip - (jne + 2));
        c.insert(c.end(), { 0x9D, 0x58 });                         // popfq; pop rax
        // 原始6字节: 45 8B CD 45 85 D2
        c.insert(c.end(), { 0x45, 0x8B, 0xCD, 0x45, 0x85, 0xD2 });
        uintptr_t 跳回 = 原始地址 + 6;
        int32_t ro = (int32_t)(跳回 - (跳板地址 + (int)c.size() + 5));
        c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
        写字节数组(跳板地址, c);
    }

    if (开关 == 已开启) return;
    if (开关)
    {
        int32_t r = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> p = { 0xE9 };
        for (int i = 0; i < 4; i++) p.push_back(((uint8_t*)&r)[i]);
        p.push_back(0x90);
        写字节数组(原始地址, p);
    }
    else { 写字节数组(原始地址, 原始字节); }
    已开启 = 开关;
}

// ============================================================
// 任务策略ID (Get Mission Stratagem ID)
// SIG_策略任务ID1: getmissionstratslots (48 8B DA 48 8B D1...)  hook 6字节
// SIG_策略任务ID2: loadmissionstratID   (44 8B C2 4C 8B CE)     hook 6字节
// ============================================================
void 任务策略ID(bool 开关)
{
    static uintptr_t 原始地址1 = 0, 跳板地址1 = 0;
    static uintptr_t 原始地址2 = 0, 跳板地址2 = 0;
    static std::vector<uint8_t> 原始字节1, 原始字节2;
    static bool 已开启 = false;

    if (原始地址1 == 0)
    {
        if (g_calloriginstruction == 0) return;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址1 = PatternScan(mod.base, mod.size, SIG_策略任务ID1);
        原始地址2 = PatternScan(mod.base, mod.size, SIG_策略任务ID2);
        if (!原始地址1 || !原始地址2) return;

        原始字节1 = 读字节数组(原始地址1, 6);
        原始字节2 = 读字节数组(原始地址2, 6);

        跳板地址1 = 申请内存(0xC0, 原始地址1);
        跳板地址2 = 申请内存(0x180, 原始地址2);
        if (!跳板地址1 || !跳板地址2) return;

        // missionstratslots 存在跳板1+0x80 (8槽*4字节=32字节 + slot id dword at +0)
        g_missionstratslots = 跳板地址1 + 0x80;
        memset((void*)g_missionstratslots, 0, 0x30);

        // ── 跳板1: getmissionstratslots ──
        // CE: push rbx; mov rbx,missionstratslots; mov [rbx],eax; pop rbx
        //     mov rbx,rdx; mov rdx,rcx; jmp return
        {
            uintptr_t slotsAddr = g_missionstratslots;
            std::vector<BYTE> c;
            c.push_back(0x53);                                      // push rbx
            c.push_back(0x48); c.push_back(0xBB);                   // mov rbx, slotsAddr
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&slotsAddr)[i]);
            c.insert(c.end(), { 0x89, 0x03 });                      // mov [rbx], eax
            c.push_back(0x5B);                                      // pop rbx
            // 原始6字节: 48 8B DA 48 8B D1
            c.insert(c.end(), { 0x48, 0x8B, 0xDA, 0x48, 0x8B, 0xD1 });
            uintptr_t 跳回 = 原始地址1 + 6;
            int32_t ro = (int32_t)(跳回 - (跳板地址1 + (int)c.size() + 5));
            c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
            写字节数组(跳板地址1, c);
        }

        // ── 跳板2: loadmissionstratID ──
        // CE: 读[missionstratslots]得slot id → 按slot偏移写 [slotsAddr+offset+4]=edx
        //     还原 44 8B C2 4C 8B CE，jmp back
        {
            uintptr_t slotsAddr = g_missionstratslots;
            std::vector<BYTE> c;
            c.insert(c.end(), { 0x50, 0x53, 0x51, 0x9C });         // push rax/rbx/rcx; pushfq
            c.push_back(0x48); c.push_back(0xB8);                   // mov rax, slotsAddr
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&slotsAddr)[i]);
            c.insert(c.end(), { 0x8B, 0x18 });                      // mov ebx, [rax]  (slot id)
            // cmp ebx,5 → offset=4; 6→8; 7→C; 8→10; 9→14; 10→18; 11→1C; 12→20
            // 用一条公式: offset = (ebx-5)*4+4
            c.insert(c.end(), { 0x83, 0xFB, 0x05 });                // cmp ebx, 5
            size_t jb = c.size(); c.insert(c.end(), { 0x72, 0x00 }); // jb skip (slot<5)
            c.insert(c.end(), { 0x83, 0xFB, 0x0C });                // cmp ebx, 12
            size_t ja = c.size(); c.insert(c.end(), { 0x77, 0x00 }); // ja skip (slot>12)
            // ecx = (ebx-5)*4 + 4
            c.insert(c.end(), { 0x8D, 0x4B, 0xFB });                // lea ecx,[rbx-5]
            c.insert(c.end(), { 0xC1, 0xE1, 0x02 });                // shl ecx, 2
            c.insert(c.end(), { 0x83, 0xC1, 0x04 });                // add ecx, 4
            // mov [rax+rcx], edx
            c.insert(c.end(), { 0x89, 0x14, 0x08 });                // mov [rax+rcx], edx
            size_t skipPos = c.size();
            c[jb + 1] = (uint8_t)(skipPos - (jb + 2));
            c[ja + 1] = (uint8_t)(skipPos - (ja + 2));
            c.insert(c.end(), { 0x9D, 0x59, 0x5B, 0x58 });         // popfq; pop rcx/rbx/rax
            // 原始6字节: 44 8B C2 4C 8B CE
            c.insert(c.end(), { 0x44, 0x8B, 0xC2, 0x4C, 0x8B, 0xCE });
            uintptr_t 跳回 = 原始地址2 + 6;
            int32_t ro = (int32_t)(跳回 - (跳板地址2 + (int)c.size() + 5));
            c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
            写字节数组(跳板地址2, c);
        }
    }

    if (开关 == 已开启) return;
    if (开关)
    {
        { int32_t r=(int32_t)(跳板地址1-(原始地址1+5)); std::vector<BYTE> p={0xE9}; for(int i=0;i<4;i++) p.push_back(((uint8_t*)&r)[i]); p.push_back(0x90); 写字节数组(原始地址1,p); }
        { int32_t r=(int32_t)(跳板地址2-(原始地址2+5)); std::vector<BYTE> p={0xE9}; for(int i=0;i<4;i++) p.push_back(((uint8_t*)&r)[i]); p.push_back(0x90); 写字节数组(原始地址2,p); }
    }
    else
    {
        写字节数组(原始地址1, 原始字节1);
        写字节数组(原始地址2, 原始字节2);
    }
    已开启 = 开关;
}

// ============================================================
// 任务策略交换 (Mission Stratagem Swap)
// 依赖：策略交换前置已初始化 (g_calloriginstruction != 0)
// SIG_策略交换前置1 地址 = MissionStratsSwap，hook 7字节
// ============================================================
void 任务策略交换(bool 开关)
{
    static uintptr_t 原始地址 = 0, 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        if (g_calloriginstruction == 0) return;

        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_策略交换前置1);
        if (!原始地址) return;

        原始字节 = 读字节数组(原始地址, 7);
        跳板地址 = 申请内存(0x100, 原始地址);
        if (!跳板地址) return;

        // missionstrat_label 存在 跳板+0xC0 (两个qword: hash1, hash2)
        g_missionstrat_label = 跳板地址 + 0xC0;
        memset((void*)g_missionstrat_label, 0, 0x20);

        uintptr_t labelAddr = g_missionstrat_label;
        uintptr_t callOrig  = g_calloriginstruction;

        // CE newmem:
        // push rax/rbx/rcx; pushfq
        // mov eax,[rbx+8]; cmp eax,119EF38F(fake mech); je missionStratEnd
        // mov rax,missionstrat_label
        // lea rbx,[rbx+8]; mov ecx,[rbx]; mov ecx,[rdi+10]
        // cmp ecx,(float)65.25 (0x42829999) → slot1 check
        // je @@; lea rax,[rax+8]
        // @@: mov [rax],rbx
        // missionStratEnd: popfq; pop rcx/rbx/rax
        // mov ecx,[rbx+08]; call calloriginstruction; jmp back
        std::vector<BYTE> c;
        c.insert(c.end(), { 0x50, 0x53, 0x51, 0x9C });
        // mov eax,[rbx+8]
        c.insert(c.end(), { 0x8B, 0x43, 0x08 });
        // cmp eax, 0x119EF38F
        c.insert(c.end(), { 0x3D, 0x8F, 0xF3, 0x9E, 0x11 });
        size_t je_end = c.size(); c.insert(c.end(), { 0x74, 0x00 }); // je missionStratEnd
        // mov rax, labelAddr
        c.push_back(0x48); c.push_back(0xB8);
        for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&labelAddr)[i]);
        // lea rbx,[rbx+8]
        c.insert(c.end(), { 0x48, 0x8D, 0x5B, 0x08 });
        // mov ecx,[rdi+10]
        c.insert(c.end(), { 0x8B, 0x4F, 0x10 });
        // cmp ecx, 0x42829999 (float 65.25 as int)
        c.insert(c.end(), { 0x81, 0xF9, 0x99, 0x99, 0x82, 0x42 });
        size_t je_slot1 = c.size(); c.insert(c.end(), { 0x74, 0x00 }); // je slot1
        // lea rax,[rax+8]
        c.insert(c.end(), { 0x48, 0x8D, 0x40, 0x08 });
        size_t slot1_tgt = c.size();
        c[je_slot1 + 1] = (uint8_t)(slot1_tgt - (je_slot1 + 2));
        // mov [rax], rbx
        c.insert(c.end(), { 0x48, 0x89, 0x18 });
        size_t end_tgt = c.size();
        c[je_end + 1] = (uint8_t)(end_tgt - (je_end + 2));
        // popfq; pop rcx/rbx/rax
        c.insert(c.end(), { 0x9D, 0x59, 0x5B, 0x58 });
        // mov ecx,[rbx+08] (原始3字节)
        c.insert(c.end(), { 0x8B, 0x4B, 0x08 });
        // call calloriginstruction (相对call)
        size_t call_pos = c.size();
        c.push_back(0xE8);
        uintptr_t call_rip = 跳板地址 + call_pos + 5;
        int32_t call_rel = (int32_t)(callOrig - call_rip);
        for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&call_rel)[i]);
        // jmp back (原始地址+7)
        uintptr_t 跳回 = 原始地址 + 7;
        int32_t ro = (int32_t)(跳回 - (跳板地址 + (int)c.size() + 5));
        c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
        写字节数组(跳板地址, c);
    }

    if (开关 == 已开启) return;
    if (开关)
    {
        int32_t r = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> p = { 0xE9 };
        for (int i = 0; i < 4; i++) p.push_back(((uint8_t*)&r)[i]);
        p.push_back(0x90); p.push_back(0x90);
        写字节数组(原始地址, p);
    }
    else { 写字节数组(原始地址, 原始字节); }
    已开启 = 开关;
}

// ============================================================
// 空投舱交换 (Hellpod Rack Swap)
// SIG_空投舱交换1: racks           hook 7字节
// SIG_空投舱交换2: hellpod_rack_select hook 8字节
// ============================================================
void 空投舱交换(bool 开关)
{
    static uintptr_t 原始地址1 = 0, 跳板地址1 = 0;
    static uintptr_t 原始地址2 = 0, 跳板地址2 = 0;
    static std::vector<uint8_t> 原始字节1, 原始字节2;
    static bool 已开启 = false;

    if (原始地址1 == 0)
    {
        if (g_HellpodRackCall == 0) return;

        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址1 = PatternScan(mod.base, mod.size, SIG_空投舱交换1);
        原始地址2 = PatternScan(mod.base, mod.size, SIG_空投舱交换2);
        if (!原始地址1 || !原始地址2) return;

        原始字节1 = 读字节数组(原始地址1, 7);
        原始字节2 = 读字节数组(原始地址2, 8);

        跳板地址1 = 申请内存(0x100, 原始地址1);
        跳板地址2 = 申请内存(0x80,  原始地址2);
        if (!跳板地址1 || !跳板地址2) return;

        // rackValue 存在跳板1+0xC0
        g_rackValue = 跳板地址1 + 0xC0;
        memset((void*)g_rackValue, 0, 8);

        uintptr_t rvAddr      = g_rackValue;
        uintptr_t rackCallAddr = g_HellpodRackCall;

        // ── 跳板1: racks ──
        // CE: pushfq; test rcx,rcx; jnz skip; mov [rackValue],rbx; skip: popfq; 原始7字节; jmp back
        {
            std::vector<BYTE> c;
            c.push_back(0x9C);                                      // pushfq
            c.insert(c.end(), { 0x48, 0x85, 0xC9 });               // test rcx,rcx
            size_t jnz = c.size(); c.insert(c.end(), { 0x75, 0x00 }); // jnz skip
            // mov rax, rvAddr; mov [rax], rbx
            c.push_back(0x48); c.push_back(0xB8);
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&rvAddr)[i]);
            c.insert(c.end(), { 0x48, 0x89, 0x18 });               // mov [rax], rbx
            size_t skip = c.size();
            c[jnz + 1] = (uint8_t)(skip - (jnz + 2));
            c.push_back(0x9D);                                      // popfq
            // 原始7字节
            c.insert(c.end(), 原始字节1.begin(), 原始字节1.end());
            uintptr_t 跳回 = 原始地址1 + 7;
            int32_t ro = (int32_t)(跳回 - (跳板地址1 + (int)c.size() + 5));
            c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
            写字节数组(跳板地址1, c);
        }

        // ── 跳板2: hellpod_rack_select ──
        // CE: mov [rackValue],rax; mov rcx,[rax]; call HellpodRackCall; jmp back
        {
            std::vector<BYTE> c;
            // mov [rvAddr], rax
            c.push_back(0x48); c.push_back(0xB9);
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&rvAddr)[i]);
            c.insert(c.end(), { 0x48, 0x89, 0x01 });               // mov [rcx], rax (rcx=rvAddr)
            // 原始3字节: 48 8B 08 (mov rcx,[rax])
            c.insert(c.end(), { 0x48, 0x8B, 0x08 });
            // call HellpodRackCall
            size_t call_pos = c.size();
            c.push_back(0xE8);
            uintptr_t call_rip = 跳板地址2 + call_pos + 5;
            int32_t call_rel = (int32_t)(rackCallAddr - call_rip);
            for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&call_rel)[i]);
            uintptr_t 跳回 = 原始地址2 + 8;
            int32_t ro = (int32_t)(跳回 - (跳板地址2 + (int)c.size() + 5));
            c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
            写字节数组(跳板地址2, c);
        }
    }

    if (开关 == 已开启) return;
    if (开关)
    {
        { int32_t r=(int32_t)(跳板地址1-(原始地址1+5)); std::vector<BYTE> p={0xE9}; for(int i=0;i<4;i++) p.push_back(((uint8_t*)&r)[i]); p.push_back(0x90); p.push_back(0x90); 写字节数组(原始地址1,p); }
        { int32_t r=(int32_t)(跳板地址2-(原始地址2+5)); std::vector<BYTE> p={0xE9}; for(int i=0;i<4;i++) p.push_back(((uint8_t*)&r)[i]); p.push_back(0x90); p.push_back(0x90); p.push_back(0x90); 写字节数组(原始地址2,p); }
    }
    else
    {
        写字节数组(原始地址1, 原始字节1);
        写字节数组(原始地址2, 原始字节2);
    }
    已开启 = 开关;
}

// ============================================================
// 空投舱高度 (Hellpod Spawn Height)
// SIG_空投舱高度: hellpodsettings (F2 0F 11 44 24 ...)  hook 6字节
// ============================================================
void 空投舱高度(bool 开关)
{
    static uintptr_t 原始地址 = 0, 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        if (g_calloriginstruction == 0) return;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_空投舱高度);
        if (!原始地址) return;

        原始字节 = 读字节数组(原始地址, 6);
        跳板地址 = 申请内存(0x100, 原始地址);
        if (!跳板地址) return;

        // podHeight 存在 跳板+0xC0
        g_podHeight = 跳板地址 + 0xC0;
        memset((void*)g_podHeight, 0, 8);

        uintptr_t phAddr = g_podHeight;

        // CE逻辑:
        // push rax/rbx; pushfq
        // mov rax, podHeight
        // mov rbx, 0x73F8498BFFDCF415  (on mission hellpod hash)
        // cmp rdx, rbx
        // jne @@
        //   lea rbx,[rcx-0x108]; jmp code
        // @@: lea rbx,[rcx-0xB0]
        // code: mov [rax],rbx; popfq; pop rbx/rax; movsd [rsp+20],xmm0; jmp back
        std::vector<BYTE> c;
        c.insert(c.end(), { 0x50, 0x53, 0x9C });                   // push rax/rbx; pushfq
        c.push_back(0x48); c.push_back(0xB8);                       // mov rax, phAddr
        for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&phAddr)[i]);
        // mov rbx, 0x73F8498BFFDCF415
        c.push_back(0x48); c.push_back(0xBB);
        uint64_t hash1 = 0x73F8498BFFDCf415ULL;
        for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&hash1)[i]);
        // cmp rdx,rbx
        c.insert(c.end(), { 0x48, 0x3B, 0xD3 });
        size_t jne = c.size(); c.insert(c.end(), { 0x75, 0x00 });   // jne @@
        // lea rbx,[rcx-0x108]
        c.insert(c.end(), { 0x48, 0x8D, 0x99, 0xF8, 0xFE, 0xFF, 0xFF });
        size_t jmp_code = c.size(); c.insert(c.end(), { 0xEB, 0x00 }); // jmp code
        size_t at = c.size();
        c[jne + 1] = (uint8_t)(at - (jne + 2));
        // lea rbx,[rcx-0xB0]
        c.insert(c.end(), { 0x48, 0x8D, 0x99, 0x50, 0xFF, 0xFF, 0xFF });
        size_t code = c.size();
        c[jmp_code + 1] = (uint8_t)(code - (jmp_code + 2));
        // mov [rax],rbx
        c.insert(c.end(), { 0x48, 0x89, 0x18 });
        // popfq; pop rbx/rax
        c.insert(c.end(), { 0x9D, 0x5B, 0x58 });
        // 原始6字节: F2 0F 11 44 24 20
        c.insert(c.end(), { 0xF2, 0x0F, 0x11, 0x44, 0x24, 0x20 });
        uintptr_t 跳回 = 原始地址 + 6;
        int32_t ro = (int32_t)(跳回 - (跳板地址 + (int)c.size() + 5));
        c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
        写字节数组(跳板地址, c);
    }

    if (开关 == 已开启) return;
    if (开关)
    {
        int32_t r = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> p = { 0xE9 };
        for (int i = 0; i < 4; i++) p.push_back(((uint8_t*)&r)[i]);
        p.push_back(0x90);
        写字节数组(原始地址, p);
    }
    else { 写字节数组(原始地址, 原始字节); }
    已开启 = 开关;
}

void 支援射速(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_支援射速);
        if (!addr) { Log("[支援射速] 特征码未找到"); return; }
        Log("[支援射速] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(512, addr);
        if (!sc地址) { Log("[支援射速] 内存分配失败"); return; }

        hook = new AOBHook(addr, 5);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t dataAddr = (uintptr_t)&g_支援射速数据;
        uintptr_t retAddr  = hook->地址 + 5;
        uint32_t  f5       = 0x40A00000; // (float)5.0

        std::vector<BYTE> code;

        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };
        auto push4 = [&](uint32_t v) {
            for (int i = 0; i < 4; i++) code.push_back(((uint8_t*)&v)[i]);
        };
        auto emit_jcc8 = [&](uint8_t op) -> size_t {
            code.push_back(op); size_t p = code.size(); code.push_back(0); return p;
        };
        auto fill8 = [&](size_t p, size_t target) {
            code[p] = (BYTE)(target - (p + 1));
        };
        // E9 rel32，目标地址是运行时绝对地址
        auto emit_e9_abs = [&](uintptr_t target) {
            // 当前指令结束后的位置 = sc地址 + code.size() + 5
            uintptr_t instr_end = sc地址 + code.size() + 5;
            int32_t rel = (int32_t)(target - instr_end);
            code.push_back(0xE9);
            for (int i = 0; i < 4; i++) code.push_back(((uint8_t*)&rel)[i]);
        };

        // ---- 入口 ----
        code.push_back(0x53); code.push_back(0x51); code.push_back(0x9C); // push rbx; push rcx; pushfq
        code.push_back(0x48); code.push_back(0xBB); push8(dataAddr);      // mov rbx, dataAddr
        code.push_back(0x8A); code.push_back(0x4B); code.push_back(0x18); // mov cl,[rbx+18]
        code.push_back(0x84); code.push_back(0xC9);                        // test cl,cl
        size_t jz_player = emit_jcc8(0x74);                                // jz apllyplayeronlyFR
        code.push_back(0x80); code.push_back(0xF9); code.push_back(0x01); // cmp cl,1
        size_t je_enemy  = emit_jcc8(0x74);                                // je apllenemyonlyFR
        code.push_back(0x80); code.push_back(0xF9); code.push_back(0x02); // cmp cl,2
        size_t je_force  = emit_jcc8(0x74);                                // je forcefirerate
        size_t jmp_code0 = emit_jcc8(0xEB);                                // jmp codeFireRate

        // ---- apllyplayeronlyFR ----
        size_t lbl_player = code.size(); fill8(jz_player, lbl_player);
        code.push_back(0x8B); code.push_back(0x48); code.push_back(0x64); // mov ecx,[rax+64]
        code.push_back(0x81); code.push_back(0xF9); push4(f5);             // cmp ecx,5.0
        size_t je_p1 = emit_jcc8(0x74);                                    // je codeFireRate
        code.push_back(0x8B); code.push_back(0x48); code.push_back(0x30); // mov ecx,[rax+30]
        code.push_back(0x81); code.push_back(0xF9); push4(f5);             // cmp ecx,5.0
        size_t je_p2 = emit_jcc8(0x74);                                    // je codeFireRate
        code.push_back(0x8B); code.push_back(0x48); code.push_back(0x0C); // mov ecx,[rax+0C]
        code.push_back(0x85); code.push_back(0xC9);                        // test ecx,ecx
        code.push_back(0x48); code.push_back(0x8D); code.push_back(0x48); code.push_back(0x08); // lea rcx,[rax+8]
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x4B); code.push_back(0x08); // mov [rbx+8],rcx
        size_t je_clr = emit_jcc8(0x74);                                   // je clear_inline
        // ecx != 0 分支: add rcx,4; mov [rbx+10],rcx; sub rcx,8; mov [rbx],rcx
        code.push_back(0x48); code.push_back(0x83); code.push_back(0xC1); code.push_back(0x04);
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x4B); code.push_back(0x10);
        code.push_back(0x48); code.push_back(0x83); code.push_back(0xE9); code.push_back(0x08);
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x0B);
        size_t jmp_p3 = emit_jcc8(0xEB);                                   // jmp codeFireRate
        // clear_inline (内联 clearfireratelabels): xor rcx,rcx; mov [rbx],rcx; mov [rbx+10],rcx
        size_t lbl_clr = code.size(); fill8(je_clr, lbl_clr);
        code.push_back(0x48); code.push_back(0x31); code.push_back(0xC9); // xor rcx,rcx
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x0B); // mov [rbx],rcx
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x4B); code.push_back(0x10); // mov [rbx+10],rcx
        size_t jmp_p4 = emit_jcc8(0xEB);                                   // jmp codeFireRate

        // ---- apllenemyonlyFR ----
        size_t lbl_enemy = code.size(); fill8(je_enemy, lbl_enemy);
        code.push_back(0x8B); code.push_back(0x48); code.push_back(0x64); // mov ecx,[rax+64]
        code.push_back(0x81); code.push_back(0xF9); push4(f5);             // cmp ecx,5.0
        size_t je_e1 = emit_jcc8(0x74);                                    // je applyCustomRate
        code.push_back(0x8B); code.push_back(0x48); code.push_back(0x30); // mov ecx,[rax+30]
        code.push_back(0x81); code.push_back(0xF9); push4(f5);             // cmp ecx,5.0
        size_t je_e2 = emit_jcc8(0x74);                                    // je applyCustomRate
        // 不是敌人: lea rcx,[rax+8]; mov [rbx+8],rcx; jmp codeFireRate
        code.push_back(0x48); code.push_back(0x8D); code.push_back(0x48); code.push_back(0x08);
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x4B); code.push_back(0x08);
        size_t jmp_e3 = emit_jcc8(0xEB);                                   // jmp codeFireRate

        // ---- applyCustomRate (enemy hit) ----
        size_t lbl_custom = code.size();
        fill8(je_e1, lbl_custom); fill8(je_e2, lbl_custom);
        code.push_back(0xF3); code.push_back(0x0F); code.push_back(0x59); code.push_back(0x43); code.push_back(0x19); // mulss xmm0,[rbx+19]
        code.push_back(0x9D); code.push_back(0x59); code.push_back(0x5B); // popfq; pop rcx; pop rbx
        emit_e9_abs(retAddr);                                               // E9 → retAddr

        // ---- forcefirerate (mode=2) ----
        size_t lbl_force = code.size(); fill8(je_force, lbl_force);
        code.push_back(0xF3); code.push_back(0x0F); code.push_back(0x59); code.push_back(0x43); code.push_back(0x19); // mulss xmm0,[rbx+19]
        code.push_back(0x9D); code.push_back(0x59); code.push_back(0x5B); // popfq; pop rcx; pop rbx
        emit_e9_abs(retAddr);                                               // E9 → retAddr

        // ---- codeFireRate（必须放最后，AOBHook 在此追加 E9 跳回）----
        size_t lbl_code = code.size();
        fill8(jmp_code0, lbl_code); fill8(je_p1, lbl_code); fill8(je_p2, lbl_code);
        fill8(jmp_p3,    lbl_code); fill8(jmp_p4, lbl_code); fill8(jmp_e3, lbl_code);
        code.push_back(0x9D); code.push_back(0x59); code.push_back(0x5B); // popfq; pop rcx; pop rbx
        code.push_back(0xF3); code.push_back(0x0F); code.push_back(0x59); code.push_back(0x40); code.push_back(0x08); // mulss xmm0,[rax+08]
        // AOBHook 自动追加 E9 → retAddr

        hook->安装(sc地址, code);
    }
    else
    {
        hook->卸载();
        g_支援射速数据 = { 0, 0, 0, 0, 9999.0f };
    }
    已开启 = 开关;
}
void 当前弹夹(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_当前弹夹);
        if (!addr) { Log("[当前弹夹] 特征码未找到"); return; }
        Log("[当前弹夹] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[当前弹夹] 内存分配失败"); return; }

        hook = new AOBHook(addr, 6);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t ptrAddr = (uintptr_t)&g_当前弹夹指针;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rax; push rbx
        code.push_back(0x50); code.push_back(0x53);
        // lea rax,[rax+00000088]
        code.push_back(0x48); code.push_back(0x8D); code.push_back(0x80);
        code.push_back(0x88); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
        // mov rbx, ptrAddr
        code.push_back(0x48); code.push_back(0xBB); push8(ptrAddr);
        // mov [rbx], rax
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x03);
        // pop rbx; pop rax
        code.push_back(0x5B); code.push_back(0x58);
        // 原始指令: mov edx,[rax+00000098]
        code.push_back(0x8B); code.push_back(0x90);
        code.push_back(0x98); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
        // test edx,edx  → 若 [rax+0x98] 为 0, 改读 [rax+0x88] (兼容部分武器)
        code.push_back(0x85); code.push_back(0xD2);
        // jne +6 (skip mov edx,[rax+0x88])
        code.push_back(0x75); code.push_back(0x06);
        // mov edx,[rax+00000088]
        code.push_back(0x8B); code.push_back(0x90);
        code.push_back(0x88); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        Log("[当前弹夹] 已开启");
    }
    else
    {
        hook->卸载();
        g_当前弹夹指针 = 0;
        已开启 = false;
        Log("[当前弹夹] 已关闭");
    }
}

void 当前模式换弹(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_当前换弹模式);
        if (!addr) { Log("[当前模式换弹] 特征码未找到"); return; }
        Log("[当前模式换弹] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[当前模式换弹] 内存分配失败"); return; }

        hook = new AOBHook(addr, 5);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t ptrAddr = (uintptr_t)&g_当前换弹模式指针;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rbx
        code.push_back(0x53);
        // mov rbx, ptrAddr
        code.push_back(0x48); code.push_back(0xBB); push8(ptrAddr);
        // cmp [rbx], rax
        code.push_back(0x48); code.push_back(0x39); code.push_back(0x03);
        // je +3 (skip mov)
        code.push_back(0x74); code.push_back(0x03);
        // mov [rbx], rax
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x03);
        // pop rbx
        code.push_back(0x5B);
        // 原始指令: mov [rsp+40],rax
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x44);
        code.push_back(0x24); code.push_back(0x40);
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        Log("[当前模式换弹] 已开启");
    }
    else
    {
        hook->卸载();
        g_当前换弹模式指针 = 0;
        已开启 = false;
        Log("[当前模式换弹] 已关闭");
    }
}

// ===== 策略哈希捕捉 (CT: item32bit) =====
// hook 44 8B 48 04 45 85 C9 (7字节), shellcode 把 [rax+04] 的8字节存到跳板内存
void 策略哈希捕捉(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_策略哈希捕捉);
        if (!addr) { Log("[策略哈希捕捉] 特征码未找到"); return; }
        Log("[策略哈希捕捉] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[策略哈希捕捉] 内存分配失败"); return; }
        // 跳板尾部留 8 字节存哈希值
        g_策略哈希存值地址 = sc地址 + 0x60;

        hook = new AOBHook(addr, 7);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t 存值 = g_策略哈希存值地址;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rax
        code.push_back(0x50);
        // push rcx
        code.push_back(0x51);
        // mov rcx,[rax+04]  (64位读, 取完整8字节哈希)
        code.push_back(0x48); code.push_back(0x8B); code.push_back(0x48); code.push_back(0x04);
        // mov rax, 存值地址
        code.push_back(0x48); code.push_back(0xB8); push8(存值);
        // mov [rax], rcx  (写8字节)
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x08);
        // pop rcx
        code.push_back(0x59);
        // pop rax
        code.push_back(0x58);
        // 原指令: mov r9d,[rax+04]
        code.push_back(0x44); code.push_back(0x8B); code.push_back(0x48); code.push_back(0x04);
        // 原指令: test r9d,r9d
        code.push_back(0x45); code.push_back(0x85); code.push_back(0xC9);
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        g_策略哈希捕捉开关 = true;
        Log("[策略哈希捕捉] 已开启");
    }
    else
    {
        hook->卸载();
        已开启 = false;
        g_策略哈希捕捉开关 = false;
        Log("[策略哈希捕捉] 已关闭");
    }
}

// ===== 武器哈希捕捉 (CT: HashSlot) =====
// hook 8B 80 ?? ?? ?? ?? (mov eax,[rax+disp32]) 6字节, disp32通配 → 原指令用AOBHook备份动态拷贝
// shellcode: 先存 rdx 的8字节, 再跑原指令 (CT顺序)。取特征码第一个命中。
void 武器哈希捕捉(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        // 取第一个命中 (index=0)
        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_武器哈希捕捉, 0);
        if (!addr) { Log("[武器哈希捕捉] 特征码未找到"); return; }
        Log("[武器哈希捕捉] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[武器哈希捕捉] 内存分配失败"); return; }
        g_武器哈希存值地址 = sc地址 + 0x60;

        hook = new AOBHook(addr, 6);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t 存值 = g_武器哈希存值地址;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rax
        code.push_back(0x50);
        // mov rax, 存值地址
        code.push_back(0x48); code.push_back(0xB8); push8(存值);
        // mov [rax], rdx  (写8字节)
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x10);
        // pop rax
        code.push_back(0x58);
        // 原指令: mov eax,[rax+disp32] (disp32通配, 用AOBHook备份的6字节)
        code.insert(code.end(), hook->原始字节.begin(), hook->原始字节.end());
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        g_武器哈希捕捉开关 = true;
        Log("[武器哈希捕捉] 已开启");
    }
    else
    {
        hook->卸载();
        已开启 = false;
        g_武器哈希捕捉开关 = false;
        Log("[武器哈希捕捉] 已关闭");
    }
}

// ===== 伤害ID捕捉 (CT: finddamageID) =====
// hook 0F 57 C9 8B 41 1C (6字节: xorps xmm1,xmm1 + mov eax,[rcx+1C])
// shellcode 先把 [rcx] 的4字节存到跳板内存, 再跑原指令 (CT顺序)
void 伤害ID捕捉(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_伤害ID捕捉);
        if (!addr) { Log("[伤害ID捕捉] 特征码未找到"); return; }
        Log("[伤害ID捕捉] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[伤害ID捕捉] 内存分配失败"); return; }
        // 跳板尾部留空间存4字节伤害ID
        g_伤害ID存值地址 = sc地址 + 0x60;

        hook = new AOBHook(addr, 6);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t 存值 = g_伤害ID存值地址;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rax
        code.push_back(0x50);
        // push rbx
        code.push_back(0x53);
        // mov eax,[rcx]
        code.push_back(0x8B); code.push_back(0x01);
        // mov rbx, 存值地址
        code.push_back(0x48); code.push_back(0xBB); push8(存值);
        // mov [rbx],eax  (写4字节)
        code.push_back(0x89); code.push_back(0x03);
        // pop rbx
        code.push_back(0x5B);
        // pop rax
        code.push_back(0x58);
        // 原指令: 0F 57 C9 8B 41 1C (用AOBHook备份的6字节)
        code.insert(code.end(), hook->原始字节.begin(), hook->原始字节.end());
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        g_伤害ID捕捉开关 = true;
        Log("[伤害ID捕捉] 已开启");
    }
    else
    {
        hook->卸载();
        已开启 = false;
        g_伤害ID捕捉开关 = false;
        Log("[伤害ID捕捉] 已关闭");
    }
}

// ===== 爆炸ID捕捉 (CT: expfinder) =====
// hook 8B 56 ?? 41 B8 ?? ?? ?? ?? ... (9字节: mov edx,[rsi+10] + mov r8d,4)
// disp/立即数通配, 原指令用AOBHook备份动态拷贝
// shellcode 先把 [r14] 的4字节存到跳板内存, 再跑原指令 (CT顺序)
void 爆炸ID捕捉(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_爆炸ID捕捉);
        if (!addr) { Log("[爆炸ID捕捉] 特征码未找到"); return; }
        Log("[爆炸ID捕捉] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[爆炸ID捕捉] 内存分配失败"); return; }
        // 跳板尾部留空间存4字节爆炸ID
        g_爆炸ID存值地址 = sc地址 + 0x60;

        // 覆盖9字节 (CT DISABLE: db 8B 56 10 41 B8 04 00 00 00)
        hook = new AOBHook(addr, 9);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t 存值 = g_爆炸ID存值地址;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rax
        code.push_back(0x50);
        // push rbx
        code.push_back(0x53);
        // mov eax,[r14]  (r14需REX.B前缀)
        code.push_back(0x41); code.push_back(0x8B); code.push_back(0x06);
        // mov rbx, 存值地址
        code.push_back(0x48); code.push_back(0xBB); push8(存值);
        // mov [rbx],eax  (写4字节)
        code.push_back(0x89); code.push_back(0x03);
        // pop rbx
        code.push_back(0x5B);
        // pop rax
        code.push_back(0x58);
        // 原指令: 9字节 (disp/立即数通配, 用AOBHook备份)
        code.insert(code.end(), hook->原始字节.begin(), hook->原始字节.end());
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        g_爆炸ID捕捉开关 = true;
        Log("[爆炸ID捕捉] 已开启");
    }
    else
    {
        hook->卸载();
        已开启 = false;
        g_爆炸ID捕捉开关 = false;
        Log("[爆炸ID捕捉] 已关闭");
    }
}
// 弹道ID捕捉: 挂在 game.dll+1108498 处, 抓 ecx (刚从 [rax] 读出来的弹道ID)
//   原始:  0F 29 45 30    movaps [rbp+30],xmm0
//          8B 08          mov ecx,[rax]          ← ID 落到 ecx
//   偷 6 字节(≥5 够放 E9), shellcode 先执行原指令再存 ecx —— 顺序不能反,
//   ecx 是被 mov 那条填上的, 放前面存到的是上一轮的值。
void 弹道ID捕捉(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_弹道ID捕捉);
        if (!addr) { Log("[弹道ID捕捉] 特征码未找到"); return; }
        Log("[弹道ID捕捉] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[弹道ID捕捉] 内存分配失败"); return; }
        // 跳板尾部留空间存4字节弹道ID
        g_弹道ID存值地址 = sc地址 + 0x60;

        // 覆盖6字节: movaps [rbp+30],xmm0 (4) + mov ecx,[rax] (2)
        hook = new AOBHook(addr, 6);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t 存值 = g_弹道ID存值地址;

        std::vector<BYTE> code;
        // 原指令先走 (disp 通配, 用 AOBHook 备份的字节, 版本变了自动跟上)
        code.insert(code.end(), hook->原始字节.begin(), hook->原始字节.end());
        // push rax
        code.push_back(0x50);
        // mov rax, 存值地址
        code.push_back(0x48); code.push_back(0xB8);
        for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&存值)[i]);
        // mov [rax],ecx  (写4字节)
        code.push_back(0x89); code.push_back(0x08);
        // pop rax
        code.push_back(0x58);
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        g_弹道ID捕捉开关 = true;
        Log("[弹道ID捕捉] 已开启");
    }
    else
    {
        hook->卸载();
        已开启 = false;
        g_弹道ID捕捉开关 = false;
        Log("[弹道ID捕捉] 已关闭");
    }
}


void 移除弹夹上限(bool 开关)
{
    static uintptr_t addr = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        if (!游戏主模块) { Log("[移除弹夹上限] 游戏主模块未初始化"); return; }

        HMODULE hExe = (HMODULE)游戏主模块;
        MODULEINFO mi{};
        if (!GetModuleInformation(GetCurrentProcess(), hExe, &mi, sizeof(mi)))
        { Log("[移除弹夹上限] 获取模块信息失败"); return; }

        uintptr_t base = (uintptr_t)mi.lpBaseOfDll;
        size_t size = mi.SizeOfImage;
        addr = PatternScan(base, size, SIG_移除弹夹上限);
        if (!addr) { Log("[移除弹夹上限] 特征码未找到"); return; }
        Log("[移除弹夹上限] 特征码地址: 0x%llX", addr);

        // 备份原始6字节
        原始字节.resize(6);
        memcpy(原始字节.data(), (void*)addr, 6);
        已初始化 = true;
    }

    if (!addr) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        写字节数组(addr, { 0x8B, 0x06, 0x90, 0x90, 0x90, 0x90 });
        已开启 = true;
        Log("[移除弹夹上限] 已开启");
    }
    else
    {
        写字节数组(addr, 原始字节);
        已开启 = false;
        Log("[移除弹夹上限] 已关闭");
    }
}
void 充能武器属性(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_充能武器属性);
        if (!addr) { Log("[充能武器属性] 特征码未找到"); return; }
        Log("[充能武器属性] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(256, addr);
        if (!sc地址) { Log("[充能武器属性] 内存分配失败"); return; }

        hook = new AOBHook(addr, 6);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t ptrAddr = (uintptr_t)&g_充能武器指针;
        std::vector<BYTE> code;

        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };
        auto push4s = [&](int32_t v) {
            for (int i = 0; i < 4; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rax; push rbx; pushfq
        code.push_back(0x50); code.push_back(0x53); code.push_back(0x9C);
        // mov rax, ptrAddr
        code.push_back(0x48); code.push_back(0xB8); push8(ptrAddr);
        // mov ebx,[r13+78]
        code.push_back(0x41); code.push_back(0x8B); code.push_back(0x5D); code.push_back(0x78);

        // 每个 cmp + je 的 je 目标需要在写完所有 cmp 后才知道，
        // 用固定布局：7个 cmp/je 块，每块 10 字节，共 70 字节
        // 然后是 test + je + jmp noload，再是7个 lea + jmp basecode，再是 basecode + noload
        // 直接按汇编字节码硬编码，je/jmp 用相对偏移手动计算

        // 布局（相对 code 当前 size，即 push/mov/mov 之后）：
        // offset 0:  cmp ebx,94CE4994  je +rel -> accelrator  (10B)
        // offset 10: cmp ebx,AE576543  je +rel -> purifier    (10B)
        // offset 20: cmp ebx,92AFC812  je +rel -> loyalist    (10B)
        // offset 30: cmp ebx,532F3A8A  je +rel -> arcthrower  (10B)
        // offset 40: cmp ebx,7427C982  je +rel -> arcthrower  (10B)
        // offset 50: cmp ebx,5153C277  je +rel -> railgun     (10B)
        // offset 60: cmp ebx,AE3E86E5  je +rel -> epoch       (10B)
        // offset 70: test ebx,ebx      je +rel -> polaroid    (4B)
        //            jmp noload                               (2B)  offset 76
        // offset 78: polaroid: lea rbx,[r13+0]               (4B)
        //            jmp basecode                             (2B)  offset 7E
        // offset 80: accelrator: lea rbx,[r13-D8]            (7B)
        //            jmp basecode                             (2B)  offset 89
        // offset 8B: purifier: lea rbx,[r13-288]             (7B)
        //            jmp basecode                             (2B)  offset 94
        // offset 96: loyalist: lea rbx,[r13-360]             (7B)
        //            jmp basecode                             (2B)  offset 9F
        // offset A1: arcthrower: lea rbx,[r13-438]           (7B)
        //            jmp basecode                             (2B)  offset AA
        // offset AC: epoch: lea rbx,[r13-510]                (7B)
        //            jmp basecode                             (2B)  offset B5
        // offset B7: railgun: lea rbx,[r13-5E8]              (7B)
        // offset BE: basecode: mov [rax],rbx                 (3B)
        // offset C1: noload: popfq; pop rbx; pop rax         (3B)
        // offset C4: movss xmm12,[r13+00]                    (6B)  原始指令
        // 跳回由 安装() 追加

        // 各目标相对于 cmp 块起始的偏移（je 指令末尾 = cmp块起始+10）
        // je 偏移 = 目标offset - (cmp块起始 + 10)
        // accelrator=0x80, purifier=0x8B, loyalist=0x96, arcthrower=0xA1,
        // railgun=0xB7, epoch=0xAC, polaroid=0x78, noload=0xC1, basecode=0xBE

        // 按正确汇编逐字节硬编码，偏移与 CT 输出完全一致
        // 0x0000: push rax; push rbx; pushfq; mov rax,ptrAddr; mov ebx,[r13+78]  (已写入)
        // 0x0011: cmp ebx,94CE4994  je 0x0055
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0x94CE4994);
        code.push_back(0x74); code.push_back(0x3C);
        // 0x0019: cmp ebx,AE576543  je 0x005E
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0xAE576543);
        code.push_back(0x74); code.push_back(0x3D);
        // 0x0021: cmp ebx,92AFC812  je 0x0067
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0x92AFC812);
        code.push_back(0x74); code.push_back(0x3E);
        // 0x0029: cmp ebx,532F3A8A  je 0x0070
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0x532F3A8A);
        code.push_back(0x74); code.push_back(0x3F);
        // 0x0031: cmp ebx,7427C982  je 0x0070
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0x7427C982);
        code.push_back(0x74); code.push_back(0x37);
        // 0x0039: cmp ebx,5153C277  je 0x0082
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0x5153C277);
        code.push_back(0x74); code.push_back(0x41);
        // 0x0041: cmp ebx,AE3E86E5  je 0x0079
        code.push_back(0x81); code.push_back(0xFB); push4s((int32_t)0xAE3E86E5);
        code.push_back(0x74); code.push_back(0x30);
        // 0x0049: test ebx,ebx
        code.push_back(0x85); code.push_back(0xDB);
        // 0x004B: je 0x004F (rel=0x02)
        code.push_back(0x74); code.push_back(0x02);
        // 0x004D: jmp 0x008C (rel=0x3D)
        code.push_back(0xEB); code.push_back(0x3D);
        // 0x004F: polaroid: lea rbx,[r13+00]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x5D); code.push_back(0x00);
        // 0x0053: jmp 0x0089 (rel=0x34)
        code.push_back(0xEB); code.push_back(0x34);
        // 0x0055: accelrator: lea rbx,[r13-000000D8]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x9D); push4s(-0xD8);
        // 0x005C: jmp 0x0089 (rel=0x2B)
        code.push_back(0xEB); code.push_back(0x2B);
        // 0x005E: purifier: lea rbx,[r13-00000288]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x9D); push4s(-0x288);
        // 0x0065: jmp 0x0089 (rel=0x22)
        code.push_back(0xEB); code.push_back(0x22);
        // 0x0067: loyalist: lea rbx,[r13-00000360]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x9D); push4s(-0x360);
        // 0x006E: jmp 0x0089 (rel=0x19)
        code.push_back(0xEB); code.push_back(0x19);
        // 0x0070: arcthrower: lea rbx,[r13-00000438]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x9D); push4s(-0x438);
        // 0x0077: jmp 0x0089 (rel=0x10)
        code.push_back(0xEB); code.push_back(0x10);
        // 0x0079: epoch: lea rbx,[r13-00000510]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x9D); push4s(-0x510);
        // 0x0080: jmp 0x0089 (rel=0x07)
        code.push_back(0xEB); code.push_back(0x07);
        // 0x0082: railgun: lea rbx,[r13-000005E8]
        code.push_back(0x49); code.push_back(0x8D); code.push_back(0x9D); push4s(-0x5E8);
        // 0x0089: basecode: mov [rax],rbx
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x18);
        // 0x008C: noload: popfq; pop rbx; pop rax
        code.push_back(0x9D); code.push_back(0x5B); code.push_back(0x58);
        // 0x008F: 原始指令: movss xmm12,[r13+00]
        code.push_back(0xF3); code.push_back(0x45); code.push_back(0x0F);
        code.push_back(0x10); code.push_back(0x65); code.push_back(0x00);

        // 跳回由 安装() 自动追加
        hook->安装(sc地址, code);
        已开启 = true;
        Log("[充能武器属性] 已开启");
    }
    else
    {
        hook->卸载();
        g_充能武器指针 = 0;
        已开启 = false;
        Log("[充能武器属性] 已关闭");
    }
}
void 支援武器属性(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_支援武器属性);
        if (!addr) { Log("[支援武器属性] 特征码未找到"); return; }
        Log("[支援武器属性] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, addr);
        if (!sc地址) { Log("[支援武器属性] 内存分配失败"); return; }

        hook = new AOBHook(addr, 7);
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t ptrAddr = (uintptr_t)&g_支援武器指针;
        std::vector<BYTE> code;

        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // push rbx; pushfq
        code.push_back(0x53); code.push_back(0x9C);
        // cmp rdx,09
        code.push_back(0x48); code.push_back(0x83); code.push_back(0xFA); code.push_back(0x09);
        // jne +0D (skip mov rbx+mov[rbx] = 13 bytes, land on popfq)
        code.push_back(0x75); code.push_back(0x0D);
        // mov rbx, ptrAddr (10B)
        code.push_back(0x48); code.push_back(0xBB); push8(ptrAddr);
        // mov [rbx], rax (3B)
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x03);
        // popfq; pop rbx
        code.push_back(0x9D); code.push_back(0x5B);
        // 原始指令: movups xmm0,[rax]
        code.push_back(0x0F); code.push_back(0x10); code.push_back(0x00);
        // 原始指令: movups xmm1,[rax+10]
        code.push_back(0x0F); code.push_back(0x10); code.push_back(0x48); code.push_back(0x10);
        // 跳回由 安装() 自动追加

        hook->安装(sc地址, code);
        已开启 = true;
        Log("[支援武器属性] 已开启");
    }
    else
    {
        hook->卸载();
        g_支援武器指针 = 0;
        已开启 = false;
        Log("[支援武器属性] 已关闭");
    }
}
void FOV设置(bool 开关)
{
    static AOBHook* hook = nullptr;

    if (开关)
    {
        if (hook && hook->已安装) return;

        auto mod = GetGameModule();
        if (!mod.base) { Log("[FOV] game.dll not found"); return; }

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_FOV);
        if (!addr) { Log("[FOV] sig not found"); return; }
        Log("[FOV] sig at 0x%llX", addr);

        uintptr_t sc = 申请内存(0x100, mod.base);
        if (!sc) { Log("[FOV] alloc failed"); return; }

        // fov_value 存在 sc+0x30，初始化为 110.0f
        g_fov_value = sc + 0x30;
        float initVal = 110.0f;
        memcpy((void*)g_fov_value, &initVal, 4);

        // 读取原始指令中 [rax+offset] 的4字节偏移（addr+4 处）
        uint32_t raxOff = *(uint32_t*)(addr + 4);

        std::vector<BYTE> code;

        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back((uint8_t)(v >> (i * 8)));
        };
        auto push4u = [&](uint32_t v) {
            for (int i = 0; i < 4; i++) code.push_back((uint8_t)(v >> (i * 8)));
        };
        // push rbx
        code.push_back(0x53);
        // mov rbx, fov_value (abs64)
        code.push_back(0x48); code.push_back(0xBB); push8(g_fov_value);
        // mov ebx, [rbx]
        code.push_back(0x8B); code.push_back(0x1B);
        // mov [rax+raxOff], ebx  (89 98 xx xx xx xx)
        code.push_back(0x89); code.push_back(0x98); push4u(raxOff);
        // pop rbx
        code.push_back(0x5B);
        // 原始指令: divss xmm0,[rax+raxOff]  (F3 0F 5E 80 xx xx xx xx)
        code.push_back(0xF3); code.push_back(0x0F); code.push_back(0x5E); code.push_back(0x80);
        push4u(raxOff);

        if (!hook) hook = new AOBHook(addr, 8);
        hook->安装(sc, code);
    }
}

void 策略数量(bool 开关)
{
    static AOBHook* hook = nullptr;

    if (开关)
    {
        if (hook && hook->已安装) return;

        auto mod = GetGameModule();
        if (!mod.base) { Log("[策略数量] game.dll not found"); return; }

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_策略数量);
        if (!addr) { Log("[策略数量] sig not found"); return; }

        // 原始指令是 lea r8,[rbp+disp32] (4C 8D 85 <disp32>)。
        // disp32 每个版本都会变 (旧版 0x220, 新版 game.dll+6A6578 是 0x80),
        // 所以从命中的字节里现读, 不再写死 —— 写死会把错的栈偏移写回游戏。
        uint32_t rbpOff = *(uint32_t*)(addr + 3);
        Log("[策略数量] sig at 0x%llX (rbp+0x%X)", addr, rbpOff);

        uintptr_t sc = 申请内存(0x200, mod.base);
        if (!sc) { Log("[策略数量] alloc failed"); return; }

        // 数据区在 sc+0x100: [+0]=策略数量(int32), [+4]=计数器(int32)
        g_策略数量数据 = sc + 0x100;
        int32_t initVal = 1;
        memcpy((void*)(g_策略数量数据 + 0), &initVal, 4);
        memcpy((void*)(g_策略数量数据 + 4), &initVal, 4);

        uintptr_t dataAddr = g_策略数量数据;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back((uint8_t)(v >> (i * 8)));
        };
        auto push4u = [&](uint32_t v) {
            for (int i = 0; i < 4; i++) code.push_back((uint8_t)(v >> (i * 8)));
        };

        // push rax; push rbx; push rcx; pushfq
        code.push_back(0x50); code.push_back(0x53);
        code.push_back(0x51); code.push_back(0x9C);
        // mov rbx, dataAddr
        code.push_back(0x48); code.push_back(0xBB); push8(dataAddr);
        // mov ecx,[rbx]
        code.push_back(0x8B); code.push_back(0x0B);
        // mov eax,[rbx+04]
        code.push_back(0x8B); code.push_back(0x43); code.push_back(0x04);
        // dec ecx
        code.push_back(0xFF); code.push_back(0xC9);
        // cmp ecx,eax
        code.push_back(0x39); code.push_back(0xC1);
        // jna +0x11 (到 xor eax,eax 分支)
        code.push_back(0x76); code.push_back(0x11);
        // mov rdi, -1 (FFFFFFFFFFFFFFFF)
        code.push_back(0x48); code.push_back(0xBF);
        push8((uintptr_t)0xFFFFFFFFFFFFFFFFull);
        // inc eax
        code.push_back(0xFF); code.push_back(0xC0);
        // mov [rbx+04],eax
        code.push_back(0x89); code.push_back(0x43); code.push_back(0x04);
        // jmp +0x05 (跳过 xor/mov)
        code.push_back(0xEB); code.push_back(0x05);
        // xor eax,eax
        code.push_back(0x31); code.push_back(0xC0);
        // mov [rbx+04],eax
        code.push_back(0x89); code.push_back(0x43); code.push_back(0x04);
        // popfq; pop rcx; pop rbx; pop rax
        code.push_back(0x9D); code.push_back(0x59);
        code.push_back(0x5B); code.push_back(0x58);
        // 原始指令: lea r8,[rbp+disp32]  (4C 8D 85 <disp32>), disp32 用实际读到的
        code.push_back(0x4C); code.push_back(0x8D); code.push_back(0x85);
        push4u(rbpOff);

        if (!hook) hook = new AOBHook(addr, 7);
        hook->安装(sc, code);
    }
    else
    {
        if (hook) { hook->卸载(); g_策略数量数据 = 0; }
    }
}
void 加强难度(bool 开关)
{
    static AOBHook* hook = nullptr;

    if (开关)
    {
        if (hook && hook->已安装) return;

        auto mod = GetGameModule();
        if (!mod.base) { Log("[加强难度] game.dll not found"); return; }

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_加强难度);
        if (!addr) { Log("[加强难度] sig not found"); return; }
        Log("[加强难度] sig at 0x%llX", addr);

        uintptr_t sc = 申请内存(0x100, addr);  // 以 hook 目标地址为参考, 优先在附近(±2GB内)分配, 确保 E9 相对跳转够得着
        if (!sc) { Log("[加强难度] alloc failed"); return; }

        // 数据区在 sc+0x50，存 int32，初始值 6（100%）
        g_加强难度数据 = sc + 0x50;
        int32_t initVal = 6;
        memcpy((void*)g_加强难度数据, &initVal, 4);

        uintptr_t dataAddr = g_加强难度数据;

        std::vector<BYTE> code;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back((uint8_t)(v >> (i * 8)));
        };

        // 原始第一条指令: mov r12,r8  (4D 8B E0)
        code.push_back(0x4D); code.push_back(0x8B); code.push_back(0xE0);
        // push rax; push rbx; push rcx; pushfq
        code.push_back(0x50); code.push_back(0x53);
        code.push_back(0x51); code.push_back(0x9C);
        // mov rax, dataAddr
        code.push_back(0x48); code.push_back(0xB8); push8(dataAddr);
        // mov ebx,[rax]
        code.push_back(0x8B); code.push_back(0x18);
        // mov ecx,1  ;  cmp ebx,ecx  ;  cmovl ebx,ecx
        code.push_back(0xB9); code.push_back(0x01); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
        code.push_back(0x39); code.push_back(0xCB);
        code.push_back(0x0F); code.push_back(0x4C); code.push_back(0xD9);
        // mov ecx,0C  ;  cmp ebx,ecx  ;  cmova ebx,ecx
        code.push_back(0xB9); code.push_back(0x0C); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
        code.push_back(0x39); code.push_back(0xCB);
        code.push_back(0x0F); code.push_back(0x47); code.push_back(0xD9);
        // mov [rax],ebx
        code.push_back(0x89); code.push_back(0x18);
        // mov [r12+54],ebx  (41 89 5C 24 54)
        code.push_back(0x41); code.push_back(0x89); code.push_back(0x5C);
        code.push_back(0x24); code.push_back(0x54);
        // popfq; pop rcx; pop rbx; pop rax
        code.push_back(0x9D); code.push_back(0x59);
        code.push_back(0x5B); code.push_back(0x58);
        // 原始第二条指令: mov [rsp+38],r8  (4C 89 44 24 38)
        code.push_back(0x4C); code.push_back(0x89); code.push_back(0x44);
        code.push_back(0x24); code.push_back(0x38);

        if (!hook) hook = new AOBHook(addr, 8);
        hook->安装(sc, code);
    }
    else
    {
        if (hook) { hook->卸载(); g_加强难度数据 = 0; }
    }
}

void 生命恢复(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        auto mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_生命恢复);
        if (!原始地址) { Log("[生命恢复] sig not found"); Menu::生命恢复 = false; return; }
        Log("[生命恢复] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 6);
        跳板地址 = 申请内存(0x200, 原始地址);  // 以 hook 地址为参考，优先近端分配
        if (!跳板地址) { Log("[生命恢复] alloc failed"); return; }

        // 数据区 跳板地址+0x89
        g_生命恢复指针 = 跳板地址 + 0x89;
        memset((void*)g_生命恢复指针, 0, 0x20);
        int32_t initThresh = 1, initRate = 1, initMax = 150;
        memcpy((void*)(g_生命恢复指针 + 0x08), &initThresh, 4);
        memcpy((void*)(g_生命恢复指针 + 0x0C), &initRate,   4);
        memcpy((void*)(g_生命恢复指针 + 0x14), &initMax,    4);

        uintptr_t dataAddr = g_生命恢复指针;

        std::vector<BYTE> 字节集;
        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) 字节集.push_back((uint8_t)(v >> (i * 8)));
        };

        // 原始第一条: add rcx,rcx (48 01 C9)
        字节集.push_back(0x48); 字节集.push_back(0x01); 字节集.push_back(0xC9);
        // push rax; push rbx; push rcx; push rdx; push r8; pushfq
        字节集.push_back(0x50); 字节集.push_back(0x53); 字节集.push_back(0x51);
        字节集.push_back(0x52); 字节集.push_back(0x41); 字节集.push_back(0x50);
        字节集.push_back(0x9C);
        // lea rax,[rax+rcx*8]
        字节集.push_back(0x48); 字节集.push_back(0x8D); 字节集.push_back(0x04); 字节集.push_back(0xC8);
        // mov rbx, dataAddr
        字节集.push_back(0x48); 字节集.push_back(0xBB); push8(dataAddr);
        // mov [rbx],rax
        字节集.push_back(0x48); 字节集.push_back(0x89); 字节集.push_back(0x03);
        // mov ecx,[rbx+0C]; mov edx,1; cmp ecx,edx; cmovl ecx,edx; mov [rbx+0C],ecx
        字节集.push_back(0x8B); 字节集.push_back(0x4B); 字节集.push_back(0x0C);
        字节集.push_back(0xBA); 字节集.push_back(0x01); 字节集.push_back(0x00); 字节集.push_back(0x00); 字节集.push_back(0x00);
        字节集.push_back(0x39); 字节集.push_back(0xD1);
        字节集.push_back(0x0F); 字节集.push_back(0x4C); 字节集.push_back(0xCA);
        字节集.push_back(0x89); 字节集.push_back(0x4B); 字节集.push_back(0x0C);
        // mov ecx,[rax]; test ecx,ecx; jle +2C
        字节集.push_back(0x8B); 字节集.push_back(0x08);
        字节集.push_back(0x85); 字节集.push_back(0xC9);
        字节集.push_back(0x7E); 字节集.push_back(0x2C);
        // mov edx,[rbx+14]; cmp ecx,edx; jae +25
        字节集.push_back(0x8B); 字节集.push_back(0x53); 字节集.push_back(0x14);
        字节集.push_back(0x39); 字节集.push_back(0xD1);
        字节集.push_back(0x73); 字节集.push_back(0x25);
        // mov edx,[rbx+08]; cmp ecx,edx; jae +1E
        字节集.push_back(0x8B); 字节集.push_back(0x53); 字节集.push_back(0x08);
        字节集.push_back(0x39); 字节集.push_back(0xD1);
        字节集.push_back(0x73); 字节集.push_back(0x1E);
        // mov edx,[rbx+0C]
        字节集.push_back(0x8B); 字节集.push_back(0x53); 字节集.push_back(0x0C);
        // mov r8d,[rbx+10]; inc r8d; mov [rbx+10],r8d
        字节集.push_back(0x44); 字节集.push_back(0x8B); 字节集.push_back(0x43); 字节集.push_back(0x10);
        字节集.push_back(0x41); 字节集.push_back(0xFF); 字节集.push_back(0xC0);
        字节集.push_back(0x44); 字节集.push_back(0x89); 字节集.push_back(0x43); 字节集.push_back(0x10);
        // cmp r8d,edx; jb +0B
        字节集.push_back(0x41); 字节集.push_back(0x39); 字节集.push_back(0xD0);
        字节集.push_back(0x72); 字节集.push_back(0x0B);
        // inc ecx; xor r8d,r8d; mov [rbx+10],r8d; mov [rax],ecx
        字节集.push_back(0xFF); 字节集.push_back(0xC1);
        字节集.push_back(0x45); 字节集.push_back(0x31); 字节集.push_back(0xC0);
        字节集.push_back(0x44); 字节集.push_back(0x89); 字节集.push_back(0x43); 字节集.push_back(0x10);
        字节集.push_back(0x89); 字节集.push_back(0x08);
        // popfq; pop r8; pop rdx; pop rcx; pop rbx; pop rax
        字节集.push_back(0x9D);
        字节集.push_back(0x41); 字节集.push_back(0x58);
        字节集.push_back(0x5A); 字节集.push_back(0x59);
        字节集.push_back(0x5B); 字节集.push_back(0x58);
        // 原始第二条: mov edx,[rax+rcx*8]
        字节集.push_back(0x8B); 字节集.push_back(0x14); 字节集.push_back(0xC8);

        // E9 回跳到 原始地址+6
        uintptr_t 跳回 = 原始地址 + 6;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++) 字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
        Log("[生命恢复] shellcode written to 0x%llX (%zu bytes)", 跳板地址, 字节集.size());
    }

    if (开关 && !已开启)
    {
        if (!跳板地址) return;
        int32_t 前偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> patch = {0xE9};
        for (int i = 0; i < 4; i++) patch.push_back(((uint8_t*)&前偏移)[i]);
        patch.push_back(0x90);  // NOP 补第6字节
        挂起其他线程();
        写字节数组(原始地址, patch);
        恢复其他线程();
        已开启 = true;
        Log("[生命恢复] hook installed");
    }
    else if (!开关 && 已开启)
    {
        挂起其他线程();
        写字节数组(原始地址, 原始字节);
        恢复其他线程();
        已开启 = false;
        g_生命恢复指针 = 0;
        Log("[生命恢复] uninstalled");
    }
}

void 强化怪物(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        auto mod = GetGameModule();
        if (!mod.base) return;
        原始地址 = PatternScan(mod.base, mod.size, SIG_强化怪物);
        if (!原始地址) { Log("[强化怪物] sig not found"); Menu::强化怪物 = false; return; }
        Log("[强化怪物] sig at 0x%llX", 原始地址);

        原始字节 = 读字节数组(原始地址, 5);
        跳板地址 = 申请内存(0x200, 原始地址);
        if (!跳板地址) { Log("[强化怪物] alloc failed"); return; }

        // 数据区 sc+0x50: int32 怪物hash（0=不替换）
        uintptr_t dataAddr = 跳板地址 + 0x50;
        g_强化怪物数据 = dataAddr;
        memset((void*)dataAddr, 0, 4);

        auto push8 = [&](std::vector<BYTE>& v, uintptr_t val) {
            for (int i = 0; i < 8; i++) v.push_back((uint8_t)(val >> (i * 8)));
        };

        std::vector<BYTE> 字节集;
        // push rax
        字节集.push_back(0x50);
        // pushfq
        字节集.push_back(0x9C);
        // mov rax, dataAddr (48 B8 imm64)
        字节集.push_back(0x48); 字节集.push_back(0xB8); push8(字节集, dataAddr);
        // mov eax,[rax]
        字节集.push_back(0x8B); 字节集.push_back(0x00);
        // test eax,eax
        字节集.push_back(0x85); 字节集.push_back(0xC0);
        // cmovne edx,eax (0F 45 D0)
        字节集.push_back(0x0F); 字节集.push_back(0x45); 字节集.push_back(0xD0);
        // popfq
        字节集.push_back(0x9D);
        // pop rax
        字节集.push_back(0x58);
        // 原始指令: mov [rsp+08],rbx (48 89 5C 24 08)
        字节集.push_back(0x48); 字节集.push_back(0x89); 字节集.push_back(0x5C);
        字节集.push_back(0x24); 字节集.push_back(0x08);
        // E9 回跳到 原始地址+5
        uintptr_t 跳回 = 原始地址 + 5;
        int32_t 回偏移 = (int32_t)(跳回 - (跳板地址 + (int)字节集.size() + 5));
        字节集.push_back(0xE9);
        for (int i = 0; i < 4; i++) 字节集.push_back(((uint8_t*)&回偏移)[i]);

        写字节数组(跳板地址, 字节集);
        Log("[强化怪物] shellcode written to 0x%llX (%zu bytes)", 跳板地址, 字节集.size());
    }

    if (开关 && !已开启)
    {
        if (!跳板地址) return;
        int32_t 前偏移 = (int32_t)(跳板地址 - (原始地址 + 5));
        std::vector<BYTE> patch = { 0xE9 };
        for (int i = 0; i < 4; i++) patch.push_back(((uint8_t*)&前偏移)[i]);
        挂起其他线程();
        写字节数组(原始地址, patch);
        恢复其他线程();
        已开启 = true;
        Log("[强化怪物] hook installed");
    }
    else if (!开关 && 已开启)
    {
        挂起其他线程();
        写字节数组(原始地址, 原始字节);
        恢复其他线程();
        已开启 = false;
        Log("[强化怪物] uninstalled");
    }
}
void 超级无敌(bool 开关)
{
    static uintptr_t 原始地址1 = 0, 原始地址2 = 0;
    static uintptr_t 跳板地址 = 0;
    static std::vector<uint8_t> 原始字节1, 原始字节2;
    static bool 已开启 = false;

    if (原始地址1 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) { Log("[超级无敌] 模块无效"); return; }

        原始地址1 = PatternScan(mod.base, mod.size, SIG_人物无敌1);
        原始地址2 = PatternScan(mod.base, mod.size, SIG_人物无敌2);
        Log("[超级无敌] addr1=0x%llX addr2=0x%llX", (unsigned long long)原始地址1, (unsigned long long)原始地址2);
        if (!原始地址1 || !原始地址2) { Log("[超级无敌] 特征码未命中"); 原始地址1 = 0; return; }

        原始字节1 = 读字节数组(原始地址1, 9);   // 41 8B 47 18 + 4C 8B 7C 24 20
        // 2026版实测(game.dll+6ABDEF): 45 89 24 06 (mov [r14+rax],r12d) + 48 8B 45 38
        // 旧版是 45 89 34 01 (mov [rcx+rax*1],r14d) —— 血量寄存器由 r14d 换成了 r12d,
        // 地址算式由 rcx+rax*1 换成 r14+rax, 下面 cave2 的字节已按新版重写。
        原始字节2 = 读字节数组(原始地址2, 8);   // 45 89 24 06 + 48 8B 45 38

        // 只申请一次，两个 cave 共用，存储指针放在 +0x2D 处
        跳板地址 = 申请内存(0x200, Game模块);
        if (!跳板地址) { Log("[超级无敌] 申请内存失败"); 原始地址1 = 0; return; }
        Log("[超级无敌] cave=0x%llX", (unsigned long long)跳板地址);

        uintptr_t cave1  = 跳板地址;
        uintptr_t cave2  = 跳板地址 + 0x100;
        uintptr_t 存储地址 = 跳板地址 + 0x2D;   // 与 CE 脚本一致
        memset((void*)存储地址, 0, 8);

        // ── cave1: 读血量 hook (9字节) ──
        // lea rax,[rax+rcx*8]; mov [存储地址],rax; mov [rax],0x270F; 原始9字节; jmp back
        {
            std::vector<BYTE> c;
            // lea rax,[rax+rcx*8]  48 8D 04 C8
            c.insert(c.end(), { 0x48, 0x8D, 0x04, 0xC8 });
            // mov [存储地址], rax  → 48 A3 <addr8>
            c.insert(c.end(), { 0x48, 0xA3 });
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&存储地址)[i]);
            // mov dword ptr [rax], 0x270F  C7 00 0F 27 00 00
            c.insert(c.end(), { 0xC7, 0x00, 0x0F, 0x27, 0x00, 0x00 });
            // 原始9字节
            c.insert(c.end(), 原始字节1.begin(), 原始字节1.end());
            // jmp back
            uintptr_t 跳回 = 原始地址1 + 9;
            int32_t ro = (int32_t)(跳回 - (cave1 + (int)c.size() + 5));
            c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
            写字节数组(cave1, c);
        }

        // ── cave2: 写血量 hook (8字节) ──
        // 原始指令 mov [r14+rax],r12d —— 目标地址 = r14+rax, 血量值在 r12d。
        // 逻辑: 如果本次要写的地址正是 cave1 记下的"我方血量"地址, 就把 r12d 顶成
        //       0x270F(9999) 再让原始指令写下去; 不是则原样放过。
        // push rbx; push rcx; mov rbx,存储地址; mov rbx,[rbx]; lea rcx,[r14+rax];
        // cmp rbx,rcx; jne skip; mov r12d,0x270F; skip: pop rcx; pop rbx;
        // 原始8字节; jmp back
        {
            std::vector<BYTE> c;
            c.push_back(0x53);                                          // push rbx
            c.push_back(0x51);                                          // push rcx
            // mov rbx, 存储地址  48 BB <addr8>
            c.insert(c.end(), { 0x48, 0xBB });
            for (int i = 0; i < 8; i++) c.push_back(((uint8_t*)&存储地址)[i]);
            c.insert(c.end(), { 0x48, 0x8B, 0x1B });                   // mov rbx,[rbx]
            c.insert(c.end(), { 0x49, 0x8D, 0x0C, 0x06 });             // lea rcx,[r14+rax]
            c.insert(c.end(), { 0x48, 0x39, 0xCB });                   // cmp rbx,rcx
            size_t jne_pos = c.size();
            c.insert(c.end(), { 0x75, 0x00 });                         // jne skip (patch below)
            c.insert(c.end(), { 0x41, 0xBC, 0x0F, 0x27, 0x00, 0x00 }); // mov r12d,0x270F
            c[jne_pos + 1] = (uint8_t)(c.size() - (jne_pos + 2));      // patch jne offset
            c.push_back(0x59);                                          // pop rcx
            c.push_back(0x5B);                                          // pop rbx
            // 原始8字节
            c.insert(c.end(), 原始字节2.begin(), 原始字节2.end());
            // jmp back
            uintptr_t 跳回 = 原始地址2 + 8;
            int32_t ro = (int32_t)(跳回 - (cave2 + (int)c.size() + 5));
            c.push_back(0xE9); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&ro)[i]);
            写字节数组(cave2, c);
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        // hook1: jmp cave1 + 4x nop (9字节)
        { int32_t r = (int32_t)(跳板地址 - (原始地址1 + 5)); std::vector<BYTE> p = { 0xE9 }; for (int i = 0; i < 4; i++) p.push_back(((uint8_t*)&r)[i]); p.insert(p.end(), { 0x90, 0x90, 0x90, 0x90 }); 写字节数组(原始地址1, p); }
        // hook2: jmp cave2 + 3x nop (8字节)
        { uintptr_t cave2 = 跳板地址 + 0x100; int32_t r = (int32_t)(cave2 - (原始地址2 + 5)); std::vector<BYTE> p = { 0xE9 }; for (int i = 0; i < 4; i++) p.push_back(((uint8_t*)&r)[i]); p.insert(p.end(), { 0x90, 0x90, 0x90 }); 写字节数组(原始地址2, p); }
        Log("[超级无敌] 已开启");
    }
    else
    {
        写字节数组(原始地址1, 原始字节1);
        写字节数组(原始地址2, 原始字节2);
        Log("[超级无敌] 已关闭");
    }

    已开启 = 开关;
}
void 无限电锯(bool 开关)
{
    static uintptr_t 地址1 = 0;
    static uintptr_t 地址2 = 0;
    static std::vector<uint8_t> 原始字节1;
    static std::vector<uint8_t> 原始字节2;
    static bool 已开启 = false;

    if (地址1 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            地址1 = PatternScan(mod.base, mod.size, SIG_无限电锯1);
            地址2 = PatternScan(mod.base, mod.size, SIG_无限电锯2);
        }
        if (地址1 == 0)
        {
            Menu::无限电锯 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节1.empty()) 原始字节1 = 读字节数组(地址1, 2);
        if (原始字节2.empty()) 原始字节2 = 读字节数组(地址2, 2);
        写字节数组(地址1, { 0x90, 0x90 });
        写字节数组(地址2, { 0xEB, 0x12 });
    }
    else
    {
        if (!原始字节1.empty()) 写字节数组(地址1, 原始字节1);
        if (!原始字节2.empty()) 写字节数组(地址2, 原始字节2);
    }

    已开启 = 开关;
}
void 无限G50(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_无限G50);
        if (!原始地址) { Menu::无限G50 = false; return; }

        原始字节 = 读字节数组(原始地址, 2);
    }

    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0xEB, 0x0F });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 无限时间(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_无限时间);
        if (!原始地址) { Menu::无限时间 = false; return; }

        原始字节 = 读字节数组(原始地址, 10);
    }

    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90  });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}

void 哨站任务(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_哨站任务);
        if (!原始地址) { Menu::哨站任务 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);
    }

    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0xC6, 0x44, 0x08, 0x39, 0x01 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 显示哨站(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_显示哨站);
        if (!原始地址) { Menu::显示哨站 = false; return; }

        原始字节 = 读字节数组(原始地址, 8);
    }

    // ✅ 只申请一次
    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(100, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 跳回地址 = 原始地址 + 8;

        std::vector<BYTE> cave = {
            0x48, 0xC1, 0xE0, 0x06,                                    // shl rax,06
            0x48, 0x03, 0x43, 0x50,                                    // add rax,[rbx+50]
            0x50,                                                       // push rax
            0xB0, 0x04,                                                 // mov al,04
            0x41, 0x88, 0x83, 0x80, 0x02, 0x00, 0x00,                  // mov [r11+280],al
            0x41, 0x88, 0x83, 0xA8, 0x02, 0x00, 0x00,                  // mov [r11+2A8],al
            0xB0, 0x01,                                                 // mov al,01
            0x41, 0x88, 0x83, 0xAA, 0x02, 0x00, 0x00,                  // mov [r11+2AA],al
            0x41, 0x88, 0x83, 0xAB, 0x02, 0x00, 0x00,                  // mov [r11+2AB],al
            0x58,                                                       // pop rax
        };
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(8, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 击杀任务(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_击杀任务);
        if (!原始地址)
            原始地址 = PatternScan(mod.base, mod.size, SIG_击杀任务2);
        if (!原始地址) { Menu::击杀任务 = false; return; }
        {
            uint8_t op[3] = {};
            安全读内存(op, 原始地址, 3);
            // SIG2 是 movss 读, 现有 cave 按写指令写的, 对不上就不用这条命中
            if (op[0] == 0xF3 && op[1] == 0x42)
            {
                Log("[击杀任务] hd_dump 读点已找到, 写点特征未命中, 暂不挂钩");
                原始地址 = 0;
                Menu::击杀任务 = false;
                return;
            }
        }

        原始字节 = 读字节数组(原始地址, 6);
    }

    // ✅ 只申请一次
    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        // Eradication_Setup 放在 cave+0x30: qword 地址指针 + byte 开关
        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_击杀任务地址指针 = 数据区;        // +0x00: Kill Count 地址
        g_击杀任务开关地址 = 数据区 + 0x08; // +0x08: Infinite Hoard Mode 开关字节
        memset((void*)数据区, 0, 0x10);

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        // push rax
        cave.push_back(0x50);
        // push rbx
        cave.push_back(0x53);
        // pushfq
        cave.push_back(0x9C);
        // lea rax,[rcx+rax+24]  48 8D 44 08 24
        cave.insert(cave.end(), { 0x48, 0x8D, 0x44, 0x08, 0x24 });
        // mov rbx, 数据区  48 BB <addr8>
        cave.insert(cave.end(), { 0x48, 0xBB });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // mov [rbx],rax  48 89 03
        cave.insert(cave.end(), { 0x48, 0x89, 0x03 });
        // mov al,[rbx+08]  8A 43 08
        cave.insert(cave.end(), { 0x8A, 0x43, 0x08 });
        // test al,al  84 C0
        cave.insert(cave.end(), { 0x84, 0xC0 });
        // je +3 (跳过 xorps)  74 03
        cave.insert(cave.end(), { 0x74, 0x03 });
        // xorps xmm2,xmm2  0F 57 D2
        cave.insert(cave.end(), { 0x0F, 0x57, 0xD2 });
        // popfq  9D
        cave.push_back(0x9D);
        // pop rbx  5B
        cave.push_back(0x5B);
        // pop rax  58
        cave.push_back(0x58);
        // movss [rcx+rax+24],xmm2  F3 0F 11 54 08 24
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x11, 0x54, 0x08, 0x24 });
        // jmp back
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        // 关闭时清除开关字节，还原原始指令
        if (g_击杀任务开关地址) *(BYTE*)g_击杀任务开关地址 = 0;
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 入侵模式(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_入侵模式);
        if (!原始地址) { Menu::入侵模式 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    // ✅ 只申请一次
    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        // invasionlabel 放在 cave+0x30: int32 入侵数量，默认50
        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_入侵模式数据 = 数据区;
        int32_t 默认值 = 50;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        // push rax  50
        cave.push_back(0x50);
        // mov rax, 数据区  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // mov eax,[rax]  8B 00
        cave.insert(cave.end(), { 0x8B, 0x00 });
        // mov r13d,eax  41 89 C5
        cave.insert(cave.end(), { 0x41, 0x89, 0xC5 });
        // pop rax  58
        cave.push_back(0x58);
        // add r8,r12  4D 03 C4  (原始前3字节)
        cave.insert(cave.end(), { 0x4D, 0x03, 0xC4 });
        // mov [r8],r13d  45 89 28  (原始后3字节)
        cave.insert(cave.end(), { 0x45, 0x89, 0x28 });
        // jmp back
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 连杀奖励(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_连杀奖励);
        if (!原始地址) { Menu::连杀奖励 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_连杀奖励数据 = 数据区;
        int32_t 默认值 = 5;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        cave.push_back(0x50);                                          // push rax
        cave.push_back(0x9C);                                          // pushfq
        cave.insert(cave.end(), { 0x48, 0xB8 });                       // mov rax, imm64
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        cave.insert(cave.end(), { 0x8B, 0x00 });                       // mov eax,[rax]
        cave.insert(cave.end(), { 0x01, 0xC6 });                       // add esi,eax
        cave.push_back(0x9D);                                          // popfq
        cave.push_back(0x58);                                          // pop rax
        cave.insert(cave.end(), 原始字节.begin(), 原始字节.end());
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 撤离模组(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_撤离模组);
        if (!原始地址) { Menu::撤离模组 = false; return; }

        原始字节 = 读字节数组(原始地址, 8);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_撤离模组数据 = 数据区;
        int32_t 默认值 = 1;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 8;

        std::vector<BYTE> cave;
        cave.push_back(0x53);                                          // push rbx
        cave.push_back(0x9C);                                          // pushfq
        cave.insert(cave.end(), { 0x48, 0xBB });                       // mov rbx, imm64
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        cave.insert(cave.end(), { 0x8B, 0x1B });                       // mov ebx,[rbx]
        cave.insert(cave.end(), { 0x01, 0x5C, 0x01, 0x44 });           // add [rcx+rax+44],ebx
        cave.push_back(0x9D);                                          // popfq
        cave.push_back(0x5B);                                          // pop rbx
        cave.insert(cave.end(), 原始字节.begin(), 原始字节.end());
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(8, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

void 高价值资产(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_高价值资产);
        if (!原始地址) { Menu::高价值资产 = false; return; }

        // jmp 覆盖9字节: 4字节(addss xmm0,xmm1) + 5字节(reassemble EvacAsset+4)
        原始字节 = 读字节数组(原始地址, 9);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_高价值资产数据 = 数据区;
        float 默认值 = 1.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 9;

        std::vector<BYTE> cave;
        cave.push_back(0x50);                                          // push rax
        cave.insert(cave.end(), { 0x48, 0xB8 });                       // mov rax, imm64
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x58, 0x08 });           // addss xmm1,[rax]
        cave.push_back(0x58);                                          // pop rax
        cave.insert(cave.end(), 原始字节.begin(), 原始字节.end());
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(9, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 策略呼叫时间(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_策略呼叫时间);
        if (!原始地址) { Menu::策略呼叫时间 = false; return; }

        原始字节 = 读字节数组(原始地址, 9);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_策略呼叫时间数据 = 数据区;
        float 默认值 = 0.5f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 9;

        std::vector<BYTE> cave;
        cave.push_back(0x50);                                          // push rax
        cave.push_back(0x9C);                                          // pushfq
        cave.insert(cave.end(), { 0x48, 0xB8 });                       // mov rax, imm64
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        cave.insert(cave.end(), { 0x0F, 0x2F, 0x00 });                 // comiss xmm0,[rax]
        cave.insert(cave.end(), { 0x76, 0x04 });                       // jbe short +4 (skip movss)
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0x00 });           // movss xmm0,[rax]
        cave.push_back(0x9D);                                          // popfq
        cave.push_back(0x58);                                          // pop rax
        cave.insert(cave.end(), 原始字节.begin(), 原始字节.end());
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(9, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}

void 无视干扰(bool 开关)
{
    // 机器人干扰: SIG+0xE 处 0F 84 -> 90 E9 (2字节直接patch)
    // 对应 CT: JammerBypass = JammerBypassFind+E; [ENABLE] db 90 E9 / [DISABLE] db 0F 84
    // 原 je rel32 (6字节) 变成 nop + jmp rel32 (1+5字节), rel32 不动, 目标地址不变 -> 无条件跳过干扰判定
    static uintptr_t 机器人干扰地址 = 0;
    static std::vector<BYTE> 机器人原始字节;

    // 光能干扰: SIG+4 处5字节, cave 先写零再 cmp
    static uintptr_t 光能干扰地址 = 0;
    static uintptr_t 光能cave地址 = 0;
    static std::vector<BYTE> 光能原始字节;

    static bool 已开启 = false;

    if (机器人干扰地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t sig1 = PatternScan(mod.base, mod.size, SIG_机器人干扰);
        if (!sig1) { Menu::无视干扰 = false; return; }
        uintptr_t 候选 = sig1 + 0xE;

        // 自校验: +0xE 必须是 0F 84 (je rel32), 否则命中位置不对, 不 patch 以免写坏内存。
        // 必须用 安全读内存 (带 __try): 读字节数组 是裸 memcpy, 命中点若靠近区块尾部,
        // 越界读会直接崩掉整个线程 —— 本函数会被配置加载(APPLY_SW)在装 hook 之前调用,
        // 崩在这里的症状是菜单完全不出现且毫无提示。
        BYTE 校验[2] = {};
        if (!安全读内存(校验, 候选, 2) || 校验[0] != 0x0F || 校验[1] != 0x84)
        {
            Menu::无视干扰 = false;
            return;
        }
        机器人干扰地址 = 候选;
        机器人原始字节.assign(校验, 校验 + 2);

        uintptr_t sig2 = PatternScan(mod.base, mod.size, SIG_光能干扰);
        if (!sig2) { Menu::无视干扰 = false; return; }
        // 同样用 安全读内存: 命中点靠近区块尾部时裸 memcpy 会崩线程
        BYTE 光能校验[5] = {};
        if (!安全读内存(光能校验, sig2 + 4, 5))
        {
            机器人干扰地址 = 0;            // 机器人那半也不要装, 保持两半一致
            机器人原始字节.clear();
            Menu::无视干扰 = false;
            return;
        }
        光能干扰地址 = sig2 + 4;
        光能原始字节.assign(光能校验, 光能校验 + 5);
    }

    if (光能cave地址 == 0)
    {
        光能cave地址 = 申请内存(0x1000, Game模块);
        if (!光能cave地址) return;

        uintptr_t 跳回地址 = 光能干扰地址 + 5;

        std::vector<BYTE> cave;
        // mov byte ptr [r15+rax],00  41 C6 04 07 00  (新版基址r15; 旧版r14为 42 C6 04 30 00)
        cave.insert(cave.end(), { 0x41, 0xC6, 0x04, 0x07, 0x00 });
        // 原始5字节 cmp byte ptr [r15+rax],00
        cave.insert(cave.end(), 光能原始字节.begin(), 光能原始字节.end());
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (光能cave地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(光能cave地址, cave);
    }

    if (!光能cave地址 || 机器人原始字节.empty() || 光能原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // 机器人干扰: nop + jmp short
        写字节数组(机器人干扰地址, { 0x90, 0xE9 });

        // 光能干扰: jmp cave + nop
        std::vector<BYTE> patch(5, 0x90);
        int32_t 跳偏移 = (int32_t)(光能cave地址 - (光能干扰地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(光能干扰地址, patch);
    }
    else
    {
        写字节数组(机器人干扰地址, 机器人原始字节);
        写字节数组(光能干扰地址, 光能原始字节);
    }
    已开启 = 开关;
}
void 提取时间(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_提取时间);
        if (!原始地址) { Menu::提取时间 = false; return; }

        原始字节 = 读字节数组(原始地址, 9);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_提取时间数据 = 数据区;
        float 默认值 = 0.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 9;

        std::vector<BYTE> cave;
        // subss xmm0,xmm3  F3 0F 5C C3
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x5C, 0xC3 });
        // push rax  50
        cave.push_back(0x50);
        // pushfq  9C
        cave.push_back(0x9C);
        // mov rax, imm64  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // comiss xmm0,[rax]  0F 2F 00
        cave.insert(cave.end(), { 0x0F, 0x2F, 0x00 });
        // jbe short +4  76 04
        cave.insert(cave.end(), { 0x76, 0x04 });
        // movss xmm0,[rax]  F3 0F 10 00
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0x00 });
        // popfq  9D
        cave.push_back(0x9D);
        // pop rax  58
        cave.push_back(0x58);
        // mov edx,6109F766  BA 66 F7 09 61
        cave.insert(cave.end(), { 0xBA, 0x66, 0xF7, 0x09, 0x61 });
        // jmp return
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(9, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 近战攻速(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_近战攻速);
        if (!原始地址) { Menu::近战攻速 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_近战攻速数据 = 数据区;
        float 默认值 = 1.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        // push rax  50
        cave.push_back(0x50);
        // pushfq  9C
        cave.push_back(0x9C);
        // mov eax,[r15+0x68]  41 8B 87 68 00 00 00
        cave.insert(cave.end(), { 0x41, 0x8B, 0x87, 0x68, 0x00, 0x00, 0x00 });
        // test eax,eax  85 C0
        cave.insert(cave.end(), { 0x85, 0xC0 });
        // jnz short +19 (跳到 popfq)  75 13
        cave.insert(cave.end(), { 0x75, 0x13 });
        // mov rax, imm64  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // comiss xmm0,[rax]  0F 2F 00
        cave.insert(cave.end(), { 0x0F, 0x2F, 0x00 });
        // jae short +4  73 04
        cave.insert(cave.end(), { 0x73, 0x04 });
        // movss xmm0,[rax]  F3 0F 10 00
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0x00 });
        // popfq  9D
        cave.push_back(0x9D);
        // pop rax  58
        cave.push_back(0x58);
        // 原始6字节
        cave.insert(cave.end(), 原始字节.begin(), 原始字节.end());
        // jmp return
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 快速卧倒(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_快速卧倒);
        if (!原始地址) { Menu::快速卧倒 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_快速卧倒数据 = 数据区;
        float 默认值 = 1.5f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        // push rax  50
        cave.push_back(0x50);
        // mov rax, imm64  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // movss xmm11,[rax]  F3 44 0F 10 18
        cave.insert(cave.end(), { 0xF3, 0x44, 0x0F, 0x10, 0x18 });
        // pop rax  58
        cave.push_back(0x58);
        // 原始6字节 movss [r14+8],xmm11
        cave.insert(cave.end(), 原始字节.begin(), 原始字节.end());
        // jmp return
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
    {
        写字节数组(原始地址, 原始字节);
    }
    已开启 = 开关;
}
void 地图边界(bool 开关)
{
    // 一比一移植用户 2026-08-24 的新 CT 表:
    //   define(notraitor, notraitor_scan+3)
    //   [ENABLE] db 90 E9 / [DISABLE] db 0F 84
    // je rel32 (6字节) 改成 nop + jmp rel32 (1+5字节): 后面 4 字节 rel32 不动,
    // jmp 与 je 的位移基准相同, 所以跳转目标不变, 只是从条件跳变成无条件跳。
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t sig = PatternScan(mod.base, mod.size, SIG_地图边界);
        if (!sig) { Menu::地图边界 = false; return; }
        uintptr_t 候选 = sig + 3;      // CT: notraitor_scan+3

        // 备份 + 自校验。必须用 安全读内存 (带 __try): 读字节数组 是裸 memcpy, 命中点靠近
        // 内存区块尾部时越界读会直接崩线程, 而本函数会被配置加载(APPLY_SW)在装 hook 之前
        // 调用 —— 崩在这里的症状是菜单完全不出现且毫无提示。
        // +3 处必须是 0F 84 (je rel32), 对应 CT 的 [DISABLE] db 0F 84。
        BYTE buf[2] = {};
        if (!安全读内存(buf, 候选, 2) || buf[0] != 0x0F || buf[1] != 0x84)
        {
            Menu::地图边界 = false;
            return;
        }

        原始字节.assign(buf, buf + 2);
        原始地址 = 候选;
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0x90, 0xE9 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 跳跃背包时间(bool 开关)
{
    static uintptr_t 原始地址1 = 0;
    static uintptr_t 原始地址2 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static std::vector<BYTE> 原始字节1;
    static std::vector<BYTE> 原始字节2;
    static bool 已开启 = false;

    if (原始地址1 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址1 = PatternScan(mod.base, mod.size, SIG_跳跃背包时间1);
        if (!原始地址1) { Menu::跳跃背包时间 = false; return; }
        原始字节1 = 读字节数组(原始地址1, 6);

        原始地址2 = PatternScan(mod.base, mod.size, SIG_跳跃背包时间2);
        if (!原始地址2) { Menu::跳跃背包时间 = false; return; }
        原始字节2 = 读字节数组(原始地址2, 5);
    }

    if (补丁代码地址 == 0)
    {
        补丁代码地址 = 申请内存(0x1000, Game模块);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_跳跃背包时间数据 = 数据区;
        float 默认值 = 3.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址1 + 6;

        std::vector<BYTE> cave;
        // mov rax, imm64  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // mov eax,[rax]  8B 00
        cave.insert(cave.end(), { 0x8B, 0x00 });
        // mov [rcx+rdi*4],eax  89 04 B9
        cave.insert(cave.end(), { 0x89, 0x04, 0xB9 });
        // cmp ebp,01  83 FD 01
        cave.insert(cave.end(), { 0x83, 0xFD, 0x01 });
        // jmp return
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节1.empty() || 原始字节2.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // noCDjumppack: jmp cave + nop
        std::vector<BYTE> patch1(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址1 + 5));
        patch1[0] = 0xE9;
        memcpy(&patch1[1], &跳偏移, 4);
        写字节数组(原始地址1, patch1);

        // HoverNoCD: nop 5
        写字节数组(原始地址2, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    }
    else
    {
        写字节数组(原始地址1, 原始字节1);
        写字节数组(原始地址2, 原始字节2);
    }
    已开启 = 开关;
}

void 跳跃背包无限(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_跳跃背包无限时间);
        if (!原始地址) { Menu::跳跃背包无限 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 降落悬浮(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_强制降落悬浮背包);
        if (!原始地址) { Menu::降落悬浮 = false; return; }

        原始字节 = 读字节数组(原始地址, 2);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0x90, 0x90 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 手动悬浮(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_强制降落悬浮背包);
        if (!原始地址) { Menu::手动悬浮 = false; return; }

        原始字节 = 读字节数组(原始地址, 1);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0xEB });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 无限传送(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_无限传送);
        if (!原始地址) { Menu::无限传送 = false; return; }

        原始字节 = 读字节数组(原始地址, 4);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        // xorps xmm1, xmm1 (0F 57 C9) + nop，替换 subss xmm1, xmm0 (F3 0F 5C C8)，使传送包消耗归零
        写字节数组(原始地址, { 0x0F, 0x57, 0xC9, 0x90 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 传送包距离(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_传送包距离);
        if (!原始地址) { Menu::传送包距离 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x100, mod.base);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_传送包距离数据 = 数据区;
        float 默认值 = 10.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        // push rax  50
        cave.push_back(0x50);
        // mov rax, imm64  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // movss xmm8, [rax]  F3 44 0F 10 00
        cave.insert(cave.end(), { 0xF3, 0x44, 0x0F, 0x10, 0x00 });
        // pop rax  58
        cave.push_back(0x58);
        // jmp return  E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (!补丁代码地址 || 原始字节.empty()) return;
    if (开关 == (g_传送包距离数据 != 0 && 原始字节[0] == 0xE9)) return;

    static bool 已开启 = false;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 地狱炸弹时间(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_地狱炸弹时间);
        if (!原始地址) { Menu::地狱炸弹时间 = false; return; }

        原始字节 = 读字节数组(原始地址, 6);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x100, mod.base);
        if (!补丁代码地址) return;

        uintptr_t pHellbomb区 = 补丁代码地址 + 0x40;
        g_地狱炸弹指针 = pHellbomb区;
        *(uintptr_t*)pHellbomb区 = 0;

        uintptr_t 跳回地址 = 原始地址 + 6;

        std::vector<BYTE> cave;
        // push rax  50
        cave.push_back(0x50);
        // push rbx  53
        cave.push_back(0x53);
        // mov rax, imm64(pHellbomb区)  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&pHellbomb区)[i]);
        // lea rbx, [rsi+04]  48 8D 5E 04
        cave.insert(cave.end(), { 0x48, 0x8D, 0x5E, 0x04 });
        // mov [rax], rbx  48 89 18
        cave.insert(cave.end(), { 0x48, 0x89, 0x18 });
        // pop rbx  5B
        cave.push_back(0x5B);
        // pop rax  58
        cave.push_back(0x58);
        // movaps xmm1, xmm2  0F 28 CA
        cave.insert(cave.end(), { 0x0F, 0x28, 0xCA });
        // movaps xmm4, xmm2  0F 28 E2
        cave.insert(cave.end(), { 0x0F, 0x28, 0xE2 });
        // jmp return  E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(6, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 瞬间引爆(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_瞬间引爆);
        if (!原始地址) { Menu::瞬间引爆 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        // xorps xmm2, xmm2 (0F 57 D2) + nop 2，替换 movss [rsi+4], xmm2 (F3 0F 11 56 04)，使写入计时值强制为 0
        写字节数组(原始地址, { 0x0F, 0x57, 0xD2, 0x90, 0x90 });
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 护罩冷却时间(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_护罩冷却时间);
        if (!原始地址) { Menu::护罩冷却时间 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x80, mod.base);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x50;
        g_护罩冷却时间数据 = 数据区;
        float 默认值 = 3.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 5;

        std::vector<BYTE> cave;

        auto push_imm64 = [&](uintptr_t addr) {
            cave.insert(cave.end(), { 0x48, 0xB8 });
            for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&addr)[i]);
        };

        // push rax  50
        cave.push_back(0x50);
        // pushfq  9C
        cave.push_back(0x9C);
        // sub rsp, 10  48 83 EC 10
        cave.insert(cave.end(), { 0x48, 0x83, 0xEC, 0x10 });
        // movaps [rsp], xmm0  0F 29 04 24
        cave.insert(cave.end(), { 0x0F, 0x29, 0x04, 0x24 });
        // 2026版 game.dll+651608: movss xmm1,[r15+r12+4C] (剩余冷却) ; subss xmm1,xmm14 (dt)
        // 旧版的 mov eax,[rdi+0C] / cmp eax,1500.0f 过滤已删除: 新版 rdi 是循环序号
        // (mov edi,eax; imul r15,rdi,88), 不是指针, 读 [rdi+0C] 直接访问违例。

        // mov rax, imm64(数据区)
        push_imm64(数据区);
        // movss xmm0, [rax]  F3 0F 10 00
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0x00 });
        // comiss xmm1, xmm0  0F 2F C8
        cave.insert(cave.end(), { 0x0F, 0x2F, 0xC8 });
        // jbe short +4 (跳过 movss xmm1,xmm0 共 4 字节; 旧版写成 +3 会落进指令中间)  76 04
        cave.insert(cave.end(), { 0x76, 0x04 });
        // movss xmm1, xmm0  F3 0F 10 C8
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0xC8 });

        // movaps xmm0, [rsp]  0F 28 04 24
        cave.insert(cave.end(), { 0x0F, 0x28, 0x04, 0x24 });
        // add rsp, 10  48 83 C4 10
        cave.insert(cave.end(), { 0x48, 0x83, 0xC4, 0x10 });
        // popfq  9D
        cave.push_back(0x9D);
        // pop rax  58
        cave.push_back(0x58);
        // subss xmm1, xmm14  F3 41 0F 5C CE
        cave.insert(cave.end(), { 0xF3, 0x41, 0x0F, 0x5C, 0xCE });
        // jmp return  E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        std::vector<BYTE> patch = { 0xE9,
            ((BYTE*)&跳偏移)[0], ((BYTE*)&跳偏移)[1],
            ((BYTE*)&跳偏移)[2], ((BYTE*)&跳偏移)[3] };
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 护盾能量(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_护盾能量);
        if (!原始地址) { Menu::护盾能量 = false; return; }

        原始字节 = 读字节数组(原始地址, 7);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x80, mod.base);
        if (!补丁代码地址) return;

        uintptr_t 数据区 = 补丁代码地址 + 0x40;
        g_护盾能量数据 = 数据区;
        float 默认值 = 1000.0f;
        memcpy((void*)数据区, &默认值, 4);

        uintptr_t 跳回地址 = 原始地址 + 7;

        std::vector<BYTE> cave;

        // push rax  50
        cave.push_back(0x50);
        // pushfq  9C
        cave.push_back(0x9C);
        // cmp r8, 6  49 83 F8 06
        cave.insert(cave.end(), { 0x49, 0x83, 0xF8, 0x06 });
        // je short +12 (skip to popfq)  74 12
        size_t je_pos = cave.size();
        cave.insert(cave.end(), { 0x74, 0x00 }); // placeholder
        // mov rax, imm64(数据区)  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // movss xmm2, [rax]  F3 0F 10 10
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0x10 });
        // patch je offset
        cave[je_pos + 1] = (BYTE)(cave.size() - je_pos - 2);
        // popfq  9D
        cave.push_back(0x9D);
        // pop rax  58
        cave.push_back(0x58);
        // movss [rax+r14*4], xmm2  F3 42 0F 11 54 B0 00
        for (BYTE b : 原始字节) cave.push_back(b);
        // jmp return  E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(7, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 耐力设置(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_耐力设置);
        if (!原始地址) { Menu::耐力设置 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x80, mod.base);
        if (!补丁代码地址) return;

        // staminaSetUp 区：+0=r8指针(qword，仅内部用), +8=最小阈值(float 0.15), +C=覆盖值(float 0.25), +10=缓存当前xmm1值(float，UI读此处)
        uintptr_t 数据区 = 补丁代码地址 + 0x30;
        g_耐力设置数据 = 数据区;
        *(uintptr_t*)数据区 = 0;
        float 最小值 = 0.15f, 覆盖值 = 0.25f;
        memcpy((void*)(数据区 + 8),  &最小值, 4);
        memcpy((void*)(数据区 + 12), &覆盖值, 4);
        *(float*)(数据区 + 16) = 0.0f;

        uintptr_t 跳回地址 = 原始地址 + 5;

        std::vector<BYTE> cave;

        // push rax  50
        cave.push_back(0x50);
        // pushfq  9C
        cave.push_back(0x9C);
        // mov rax, imm64(数据区)  48 B8 <addr8>
        cave.insert(cave.end(), { 0x48, 0xB8 });
        for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&数据区)[i]);
        // mov [rax], r8  4C 89 00
        cave.insert(cave.end(), { 0x4C, 0x89, 0x00 });
        // comiss xmm1, [rax+8]  0F 2F 48 08
        cave.insert(cave.end(), { 0x0F, 0x2F, 0x48, 0x08 });
        // jae short +5 (skip movss xmm1)  73 05
        cave.insert(cave.end(), { 0x73, 0x05 });
        // movss xmm1, [rax+C]  F3 0F 10 48 0C
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x10, 0x48, 0x0C });
        // movss [rax+10], xmm1  F3 0F 11 48 10  (缓存当前耐力值供UI读取，避免解引用游戏指针)
        cave.insert(cave.end(), { 0xF3, 0x0F, 0x11, 0x48, 0x10 });
        // popfq  9D
        cave.push_back(0x9D);
        // pop rax  58
        cave.push_back(0x58);
        // movss [r8], xmm1  F3 41 0F 11 08
        cave.insert(cave.end(), { 0xF3, 0x41, 0x0F, 0x11, 0x08 });
        // jmp return  E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        std::vector<BYTE> patch = { 0xE9,
            ((BYTE*)&跳偏移)[0], ((BYTE*)&跳偏移)[1],
            ((BYTE*)&跳偏移)[2], ((BYTE*)&跳偏移)[3] };
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 无限刺激(bool 开关)
{
    // 一比一移植用户 2026-08-26 的新 CT 表:
    //   InfStim = aobscanmodule 命中点本身(偏移 0)
    //   [ENABLE] nop 5   [DISABLE] db 45 89 7C C4 04
    // 45 89 7C C4 04 = mov [r12+rax*8+04],r15d —— 写回刺激剂数量, nop 5 掉就不再扣减。
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t 候选 = PatternScan(mod.base, mod.size, SIG_无限刺激);
        if (!候选) { Menu::无限刺激 = false; return; }

        // 备份 + 自校验。必须用 安全读内存 (带 __try): 读字节数组 是裸 memcpy, 命中点靠近
        // 内存区块尾部时越界读会直接崩线程, 而本函数会被配置加载(APPLY_SW)在装 hook 之前
        // 调用 —— 崩在这里的症状是菜单完全不出现且毫无提示。
        // 5 字节必须等于 CT 的 [DISABLE] 还原字节 45 89 7C C4 04。
        const BYTE 期望[5] = { 0x45, 0x89, 0x7C, 0xC4, 0x04 };
        BYTE buf[5] = {};
        if (!安全读内存(buf, 候选, 5) || memcmp(buf, 期望, 5) != 0)
        {
            Menu::无限刺激 = false;
            return;
        }

        原始字节.assign(buf, buf + 5);
        原始地址 = 候选;
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
        写字节数组(原始地址, { 0x90, 0x90, 0x90, 0x90, 0x90 });   // nop 5
    else
        写字节数组(原始地址, 原始字节);                            // db 45 89 7C C4 04

    已开启 = 开关;
}
// 单人载具: hook +5850AB 处对 [r12+08] 的写入
// 原指令(17字节): mov ecx,[r12+08]; mov r13d,edx; mov [rsp+34],ecx; mov [r12+08],eax
// 逻辑(等价 hd.dll+160CA0): 当 r12!=0 && eax(==r8d)!=0 && r9∈{0x1A,0x29} 时, 把写入值强制为 4
void 单人载具(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_单人载具);
        if (!原始地址) { Menu::单人载具 = false; return; }

        原始字节 = 读字节数组(原始地址, 5);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x100, mod.base);
        if (!补丁代码地址) return;

        uintptr_t 跳回地址 = 原始地址 + 5; // 只覆盖第一条 mov ecx,[r12+08] (5字节), 后 3 条原地保留

        std::vector<BYTE> cave;

        // pushfq  (保存标志位, 因为下面 test/cmp 会破坏)
        cave.push_back(0x9C);
        // mov eax, r8d  (默认值 = r8d)
        cave.insert(cave.end(), { 0x44, 0x89, 0xC0 });
        // test r12,r12 ; je done
        cave.insert(cave.end(), { 0x4D, 0x85, 0xE4 });
        size_t je1 = cave.size(); cave.insert(cave.end(), { 0x74, 0x00 });
        // test r8d,r8d ; je done
        cave.insert(cave.end(), { 0x45, 0x85, 0xC0 });
        size_t je2 = cave.size(); cave.insert(cave.end(), { 0x74, 0x00 });
        // hd_dump SeaterState: bit 0x1A/0x1C/0x2B, 以及 0x2C (新坦克)
        auto emitCmpJe = [&](uint8_t id) {
            cave.insert(cave.end(), { 0x49, 0x83, 0xF9, id });
            size_t p = cave.size(); cave.insert(cave.end(), { 0x74, 0x00 });
            return p;
        };
        size_t je3 = emitCmpJe(0x1A);
        size_t je4 = emitCmpJe(0x1C);
        size_t je5 = emitCmpJe(0x2B);
        size_t je6 = emitCmpJe(0x2C);
        size_t jne1 = cave.size(); cave.insert(cave.end(), { 0xEB, 0x00 }); // jmp done
        size_t set4_pos = cave.size();
        cave.insert(cave.end(), { 0xB8, 0x04, 0x00, 0x00, 0x00 });
        size_t done_pos = cave.size();
        cave[je1 + 1]  = (BYTE)(done_pos - (je1 + 2));
        cave[je2 + 1]  = (BYTE)(done_pos - (je2 + 2));
        cave[jne1 + 1] = (BYTE)(done_pos - (jne1 + 2));
        cave[je3 + 1]  = (BYTE)(set4_pos - (je3 + 2));
        cave[je4 + 1]  = (BYTE)(set4_pos - (je4 + 2));
        cave[je5 + 1]  = (BYTE)(set4_pos - (je5 + 2));
        cave[je6 + 1]  = (BYTE)(set4_pos - (je6 + 2));
        // popfq  (恢复标志位)
        cave.push_back(0x9D);
        // 补回被覆盖的原指令: mov ecx,[r12+08]  (后续 mov [r12+8],eax 会把上面算的 eax 写回)
        cave.insert(cave.end(), { 0x41, 0x8B, 0x4C, 0x24, 0x08 });
        // jmp 跳回 E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // E9 rel32 (5字节) 刚好覆盖 mov ecx,[r12+08], 无需 nop 填充
        std::vector<BYTE> patch(5);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
void 修改子弹(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始字节;
    static uintptr_t 补丁代码地址 = 0;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_修改子弹);
        if (!原始地址) { Menu::修改子弹 = false; return; }

        原始字节 = 读字节数组(原始地址, 8);
    }

    if (补丁代码地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        补丁代码地址 = 申请内存(0x100, mod.base);
        if (!补丁代码地址) return;

        // 数据区：+0=当前eax(uint32), +4=覆盖ID(uint32,0不覆盖), +8=rcx指针(qword)
        uintptr_t 数据区 = 补丁代码地址 + 0x80;
        g_修改子弹数据 = 数据区;
        memset((void*)数据区, 0, 16);

        uintptr_t 跳回地址 = 原始地址 + 8;

        std::vector<BYTE> cave;

        auto emit_imm64 = [&](uintptr_t addr) {
            cave.insert(cave.end(), { 0x48, 0xBB });
            for (int i = 0; i < 8; i++) cave.push_back(((BYTE*)&addr)[i]);
        };

        // push rbx  53
        cave.push_back(0x53);
        // push rdx  52
        cave.push_back(0x52);
        // push rsi  56
        cave.push_back(0x56);
        // pushfq  9C
        cave.push_back(0x9C);
        // mov rbx, imm64(数据区)
        emit_imm64(数据区);
        // mov [rbx], eax  89 03
        cave.insert(cave.end(), { 0x89, 0x03 });
        // mov edx, [rbx+4]  8B 53 04
        cave.insert(cave.end(), { 0x8B, 0x53, 0x04 });
        // test edx, edx  85 D2
        cave.insert(cave.end(), { 0x85, 0xD2 });
        // je short skip  74 XX
        size_t je_pos = cave.size();
        cave.insert(cave.end(), { 0x74, 0x00 });
        // mov esi, 1  BE 01000000
        cave.insert(cave.end(), { 0xBE, 0x01, 0x00, 0x00, 0x00 });
        // cmp edx, esi; cmovl edx, esi  39 F2  0F4C D6
        cave.insert(cave.end(), { 0x39, 0xF2, 0x0F, 0x4C, 0xD6 });
        // mov esi, 0x12A  BE 2A010000
        cave.insert(cave.end(), { 0xBE, 0x2A, 0x01, 0x00, 0x00 });
        // cmp edx, esi; cmova edx, esi  39 F2  0F47 D6
        cave.insert(cave.end(), { 0x39, 0xF2, 0x0F, 0x47, 0xD6 });
        // xor esi, esi  31 F6
        cave.insert(cave.end(), { 0x31, 0xF6 });
        // cmp edx, eax; cmove edx, esi  39 C2  0F44 D6
        cave.insert(cave.end(), { 0x39, 0xC2, 0x0F, 0x44, 0xD6 });
        // mov [rbx+4], edx  89 53 04
        cave.insert(cave.end(), { 0x89, 0x53, 0x04 });
        // je short +2 (skip mov eax,edx)  74 02
        cave.insert(cave.end(), { 0x74, 0x02 });
        // mov eax, edx  8B C2
        cave.insert(cave.end(), { 0x8B, 0xC2 });
        // patch je offset
        cave[je_pos + 1] = (BYTE)(cave.size() - je_pos - 2);
        // mov rcx,[rcx+rax*8]  48 8B 0C C1
        cave.insert(cave.end(), { 0x48, 0x8B, 0x0C, 0xC1 });
        // mov [rbx+8], rcx  48 89 4B 08
        cave.insert(cave.end(), { 0x48, 0x89, 0x4B, 0x08 });
        // popfq  9D
        cave.push_back(0x9D);
        // pop rsi  5E
        cave.push_back(0x5E);
        // pop rdx  5A
        cave.push_back(0x5A);
        // pop rbx  5B
        cave.push_back(0x5B);
        // lea rax,[rbp-10]  48 8D 45 F0
        cave.insert(cave.end(), { 0x48, 0x8D, 0x45, 0xF0 });
        // jmp return  E9 <rel32>
        int32_t 跳回偏移 = (int32_t)(跳回地址 - (补丁代码地址 + cave.size() + 5));
        cave.push_back(0xE9);
        for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&跳回偏移)[i]);

        写字节数组(补丁代码地址, cave);
    }

    if (原始字节.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> patch(8, 0x90);
        int32_t 跳偏移 = (int32_t)(补丁代码地址 - (原始地址 + 5));
        patch[0] = 0xE9;
        memcpy(&patch[1], &跳偏移, 4);
        写字节数组(原始地址, patch);
    }
    else
        写字节数组(原始地址, 原始字节);

    已开启 = 开关;
}
static uintptr_t g_任务合并地址1 = 0;
static uintptr_t g_任务合并地址2 = 0;

void 任务合并(bool 开关)
{
    static std::vector<BYTE> 原始字节1;
    static std::vector<BYTE> 原始字节2;
    static bool 已开启 = false;

    if (g_任务合并地址1 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;
        g_任务合并地址1 = PatternScan(mod.base, mod.size, SIG_合并任务1);
        g_任务合并地址2 = PatternScan(mod.base, mod.size, SIG_合并任务2);
        if (!g_任务合并地址1 || !g_任务合并地址2) { Menu::任务合并 = false; return; }
        原始字节1 = 读字节数组(g_任务合并地址1, 8);
        原始字节2 = 读字节数组(g_任务合并地址2, 25);
    }

    if (原始字节1.empty() || 原始字节2.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        // mov r13d, <seed>  nop nop  (8字节)
        std::vector<BYTE> p1 = { 0x41, 0xBD, 0,0,0,0, 0x90, 0x90 };
        memcpy(&p1[2], &g_任务合并种子, 4);
        写字节数组(g_任务合并地址1, p1);

        // mov [rdx+34],r13d | mov [rdx+38],1 | mov [rdx+48],-1 | mov ecx,<idx>  nop nop  (25字节)
        std::vector<BYTE> p2 = {
            0x44, 0x89, 0x6A, 0x34,
            0xC7, 0x42, 0x38, 0x01, 0x00, 0x00, 0x00,
            0xC7, 0x42, 0x48, 0xFF, 0xFF, 0xFF, 0xFF,
            0xB9, 0x00, 0x00, 0x00, 0x00,
            0x90, 0x90
        };
        uint32_t idx = (uint32_t)(int32_t)g_任务合并索引;
        memcpy(&p2[19], &idx, 4);
        写字节数组(g_任务合并地址2, p2);
    }
    else
    {
        写字节数组(g_任务合并地址1, 原始字节1);
        写字节数组(g_任务合并地址2, 原始字节2);
    }
    已开启 = 开关;
}

// 已开启时直接刷新补丁立即数
static void 任务合并_刷新()
{
    if (!Menu::任务合并 || !g_任务合并地址1 || !g_任务合并地址2) return;
    BYTE seed_bytes[4], idx_bytes[4];
    memcpy(seed_bytes, &g_任务合并种子, 4);
    写字节数组(g_任务合并地址1 + 2, std::vector<BYTE>(seed_bytes, seed_bytes + 4));
    uint32_t idx = (uint32_t)(int32_t)g_任务合并索引;
    memcpy(idx_bytes, &idx, 4);
    写字节数组(g_任务合并地址2 + 19, std::vector<BYTE>(idx_bytes, idx_bytes + 4));
}
void 解锁普通任务(bool 开关)
{
    struct PatchSite { uintptr_t addr; std::vector<BYTE> enable; std::vector<BYTE> orig; };
    static PatchSite sites[5] = {};
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        const char* sigs[5] = {
            SIG_解锁普通任务1, SIG_解锁普通任务2, SIG_解锁普通任务3,
            SIG_解锁普通任务4, SIG_解锁普通任务5
        };
        const int lens[5] = { 5, 2, 6, 6, 6 };

        for (int i = 0; i < 5; i++)
        {
            sites[i].addr = PatternScan(mod.base, mod.size, sigs[i]);
            if (!sites[i].addr) { Menu::解锁普通任务 = false; return; }
            sites[i].orig = 读字节数组(sites[i].addr, lens[i]);
        }

        // SIG1: 5x nop
        sites[0].enable = { 0x90, 0x90, 0x90, 0x90, 0x90 };
        // SIG2: jmp +0x1A (short jump to E284C4)
        sites[1].enable = { 0xEB, 0x1A };
        // SIG3/4/5: 6x nop
        for (int i = 2; i < 5; i++)
            sites[i].enable = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };

        已初始化 = true;
    }

    if (开关 == 已开启) return;

    for (int i = 0; i < 5; i++)
        写字节数组(sites[i].addr, 开关 ? sites[i].enable : sites[i].orig);

    已开启 = 开关;
}

void 交换所有非城市操作(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t cave = 0;
    static std::vector<BYTE> 原始;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_交换所有非城市操作);
        if (!原始地址) { Menu::交换所有非城市操作 = false; return; }

        原始 = 读字节数组(原始地址, 5);

        cave = 申请内存(0x100, 原始地址);
        if (!cave) { 原始地址 = 0; Menu::交换所有非城市操作 = false; return; }

        // cave布局:
        //   +0x00: C7 47 38        mov [rdi+38], imm32
        //   +0x03: 0B 00 00 00     立即数(默认0x0B), UI可改此4字节
        //   +0x07: 原始5字节
        //   +0x0C: E9 jmp back
        uintptr_t sc = cave + 0x00;

        std::vector<BYTE> c;
        c.insert(c.end(), { 0xC7, 0x47, 0x38 });          // +00 mov [rdi+38],imm32
        c.insert(c.end(), { 0x0B, 0x00, 0x00, 0x00 });    // +03 立即数默认0x0B
        c.insert(c.end(), 原始.begin(), 原始.end());     // +07 原始5字节
        c.push_back(0xE9);                               // +0C jmp back
        { int32_t j = (int32_t)((原始地址 + 5) - (sc + (int)c.size() + 4)); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&j)[i]); }
        写字节数组(sc, c);
        g_交换非城市cave = cave;
    }

    if (原始.empty()) return;
    if (开关 == 已开启) return;

    uintptr_t sc = cave + 0x00;

    if (开关)
    {
        std::vector<BYTE> p(5, 0x90);
        { int32_t j = (int32_t)(sc - (原始地址 + 5)); p[0] = 0xE9; memcpy(&p[1], &j, 4); }
        写字节数组(原始地址, p);
    }
    else
    {
        写字节数组(原始地址, 原始);
    }

    已开启 = 开关;
}

void 操作修改(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t cave = 0;
    static std::vector<BYTE> 原始;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_操作修改);
        if (!原始地址) { Menu::操作修改 = false; return; }

        原始 = 读字节数组(原始地址, 7);

        cave = 申请内存(0x100, 原始地址);
        if (!cave) { 原始地址 = 0; Menu::操作修改 = false; return; }

        uintptr_t sc  = cave + 0x00;
        uintptr_t ptr = cave + 0x50;
        g_操作修改指针 = ptr;

        uint64_t zero = 0;
        memcpy((void*)ptr, &zero, 8);

        // 原始指令是 RIP 相对 lea r8,[rip+imm32]，复制到 cave 后需修正 imm32
        uintptr_t origTarget = 原始地址 + 7 + (uintptr_t)(intptr_t)*(int32_t*)(原始地址 + 3);

        std::vector<BYTE> c;
        // lea r8,[r14]
        c.insert(c.end(), {0x4D, 0x8D, 0x06});
        // mov [cave+0x50], r8
        c.push_back(0x4C); c.push_back(0x89); c.push_back(0x05);
        { int32_t r = (int32_t)(ptr - (sc + (int)c.size() + 4)); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&r)[i]); }
        // 原始 lea r8,[rip+imm32]，修正 imm32 使其在 cave 位置仍指向正确目标
        uintptr_t origInCave = sc + (int)c.size();  // 原始指令在 cave 中的位置
        c.push_back(0x4C); c.push_back(0x8D); c.push_back(0x05);
        { int32_t r = (int32_t)(origTarget - (origInCave + 7)); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&r)[i]); }
        c.push_back(0xE9);
        { int32_t j = (int32_t)((原始地址 + 7) - (sc + (int)c.size() + 4)); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&j)[i]); }
        写字节数组(sc, c);
    }

    if (原始.empty()) return;
    if (开关 == 已开启) return;

    uintptr_t sc = cave + 0x00;

    if (开关)
    {
        std::vector<BYTE> p(7, 0x90);
        { int32_t j = (int32_t)(sc - (原始地址 + 5)); p[0] = 0xE9; memcpy(&p[1], &j, 4); }
        写字节数组(原始地址, p);
    }
    else
    {
        写字节数组(原始地址, 原始);
        g_操作修改指针 = 0;
    }

    已开启 = 开关;
}
void 交换所有非城市种子(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_交换所有非城市种子);
        if (!原始地址) { Menu::交换所有非城市种子 = false; return; }

        // 原始6字节: 48 C1 E8 20 89 47 0C
        原始 = 读字节数组(原始地址, 7);

        // patch: C7 47 0C 78 56 34 12  (mov [rdi+0C],imm32，默认种子0x12345678)
        std::vector<BYTE> p = { 0xC7, 0x47, 0x0C, 0x78, 0x56, 0x34, 0x12 };
        写字节数组(原始地址, p);
        g_交换非城市种子地址 = 原始地址;
    }

    if (原始.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> p = { 0xC7, 0x47, 0x0C, 0x78, 0x56, 0x34, 0x12 };
        写字节数组(原始地址, p);
        g_交换非城市种子地址 = 原始地址;
    }
    else
    {
        写字节数组(原始地址, 原始);
        g_交换非城市种子地址 = 0;
    }

    已开启 = 开关;
}
void 交换所有城市索引(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static uintptr_t cave = 0;
    static std::vector<BYTE> 原始;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_交换所有城市索引);
        if (!原始地址) { Menu::交换所有城市索引 = false; return; }

        原始 = 读字节数组(原始地址, 5);

        cave = 申请内存(0x100, 原始地址);
        if (!cave) { 原始地址 = 0; Menu::交换所有城市索引 = false; return; }

        // cave布局:
        //   +0x00: C7 47 38        mov [rdi+38], imm32
        //   +0x03: 0B 00 00 00     立即数(默认0x0B), UI可改此4字节
        //   +0x07: 原始5字节
        //   +0x0C: E9 jmp back
        uintptr_t sc = cave + 0x00;

        std::vector<BYTE> c;
        c.insert(c.end(), { 0xC7, 0x47, 0x38 });
        c.insert(c.end(), { 0x0B, 0x00, 0x00, 0x00 });
        c.insert(c.end(), 原始.begin(), 原始.end());
        c.push_back(0xE9);
        { int32_t j = (int32_t)((原始地址 + 5) - (sc + (int)c.size() + 4)); for (int i = 0; i < 4; i++) c.push_back(((uint8_t*)&j)[i]); }
        写字节数组(sc, c);
        g_交换城市索引cave = cave;
    }

    if (原始.empty()) return;
    if (开关 == 已开启) return;

    uintptr_t sc = cave + 0x00;

    if (开关)
    {
        std::vector<BYTE> p(5, 0x90);
        { int32_t j = (int32_t)(sc - (原始地址 + 5)); p[0] = 0xE9; memcpy(&p[1], &j, 4); }
        写字节数组(原始地址, p);
        g_交换城市索引cave = cave;
    }
    else
    {
        写字节数组(原始地址, 原始);
        g_交换城市索引cave = 0;
    }

    已开启 = 开关;
}
void 交换所有城市种子(bool 开关)
{
    static uintptr_t 原始地址 = 0;
    static std::vector<BYTE> 原始;
    static bool 已开启 = false;

    if (原始地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        原始地址 = PatternScan(mod.base, mod.size, SIG_交换所有城市种子);
        if (!原始地址) { Menu::交换所有城市种子 = false; return; }

        原始 = 读字节数组(原始地址, 7);

        std::vector<BYTE> p = { 0xC7, 0x47, 0x0C, 0x78, 0x56, 0x34, 0x12 };
        写字节数组(原始地址, p);
        g_交换城市种子地址 = 原始地址;
    }

    if (原始.empty()) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        std::vector<BYTE> p = { 0xC7, 0x47, 0x0C, 0x78, 0x56, 0x34, 0x12 };
        写字节数组(原始地址, p);
        g_交换城市种子地址 = 原始地址;
    }
    else
    {
        写字节数组(原始地址, 原始);
        g_交换城市种子地址 = 0;
    }

    已开启 = 开关;
}
// 解锁星球: 单点超级Hook 还原 CE codecave (game.dll+157BB8F → hd.dll+164540)
//   CE 回调逻辑(原依赖旧 mod 全局 hd.dll+635930, 此处用自建内存替代):
//     entry = rax + r12                  ; 当前星球条目地址
//     ecx   = [[635930]+0x418] + 1       ; 选中星球ID + 1
//     [entry+0x46044] = ecx              ; 抢在游戏读此字段前写入 → 非零 → 解锁 (旧版 0x28BD4)
//     [entry+0x46050] = 1                ; 置标志 (旧版 0x28BE0)
//   选中ID 存于 g_解锁星球存值+0x418(菜单写, 回调读), 偏移 0x418 与 CE 一致。
static const uintptr_t 解锁星球选中偏移 = 0x418;
void 解锁星球(bool 开关)
{
    static int hookID = -1;

    if (开关)
    {
        if (hookID >= 0) return;
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) { Menu::解锁星球 = false; return; }

        uintptr_t 原始地址 = PatternScan(mod.base, mod.size, SIG_星球解锁1);
        if (!原始地址) { Log("[解锁星球] sig not found"); Menu::解锁星球 = false; return; }
        Log("[解锁星球] sig at 0x%llX", 原始地址);

        // 自建内存当"选中值"容器, 替代旧 mod 全局 635930。菜单读写 g_解锁星球存值+0x418。
        if (g_解锁星球存值 == 0)
        {
            uintptr_t mem = 申请内存(0x500, Game模块);
            if (!mem) { Log("[解锁星球] alloc failed"); Menu::解锁星球 = false; return; }
            g_解锁星球存值 = mem;
        }

        hookID = 开始Hook_64(原始地址, [](超级Hook上下文* ctx) {
            if (g_解锁星球存值 == 0) return;
            // CE: mov rdx,rax → mov edx,edx (低32位零扩展) → add rdx,rcx(=r12)
            uintptr_t entry = (uintptr_t)(uint32_t)ctx->rax + ctx->r12;   // 星球条目地址
            if (entry == 0) return;
            int32_t 选中ID = *(volatile int32_t*)(g_解锁星球存值 + 解锁星球选中偏移);
            __try {
                // 2026版: 条目 stride 0x128→0x130, 状态字段 0x28BD4→0x46044, 标志 0x28BE0→0x46050(仍为状态+0xC)
                *(volatile uint32_t*)(entry + 0x46044) = (uint32_t)(选中ID + 1); // CE: inc ecx; mov [rdx+46044],ecx
                *(volatile uint32_t*)(entry + 0x46050) = 1;                       // CE: mov [rdx+46050],1
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
        });
        if (hookID < 0) { Log("[解锁星球] 安装失败"); Menu::解锁星球 = false; return; }
    }
    else
    {
        if (hookID < 0) return;
        结束Hook_64(hookID);
        hookID = -1;
    }
}
void 解锁城市任务(bool 开关)
{
    static uintptr_t 地址1 = 0;
    static uintptr_t 地址2 = 0;
    static uintptr_t 地址3 = 0;
    static uintptr_t 地址4 = 0;
    static uintptr_t 地址5 = 0;
    static std::vector<BYTE> 原始字节1;
    static std::vector<BYTE> 原始字节2;
    static std::vector<BYTE> 原始字节3;
    static std::vector<BYTE> 原始字节4;
    static std::vector<BYTE> 原始字节5;
    static uintptr_t cave地址 = 0;
    static bool 已开启 = false;

    if (地址1 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        地址1 = PatternScan(mod.base, mod.size, SIG_解锁城市任务1);
        地址2 = PatternScan(mod.base, mod.size, SIG_解锁城市任务2);
        地址3 = PatternScan(mod.base, mod.size, SIG_解锁城市任务3);
        地址4 = PatternScan(mod.base, mod.size, SIG_解锁城市任务4);
        地址5 = PatternScan(mod.base, mod.size, SIG_解锁城市任务5);
        if (!地址1 || !地址2 || !地址3 || !地址4 || !地址5) { 地址1 = 0; return; }

        原始字节1 = 读字节数组(地址1, 6);
        原始字节2 = 读字节数组(地址2, 6);
        原始字节3 = 读字节数组(地址3, 6);
        原始字节4 = 读字节数组(地址4, 5);
        原始字节5 = 读字节数组(地址5, 15);
    }

    if (cave地址 == 0)
    {
        cave地址 = 申请内存(0x100, Game模块);
        if (!cave地址) return;

        std::vector<BYTE> cave;
        cave.insert(cave.end(), { 0x48, 0x8B, 0x44, 0x24, 0x20 });             // mov rax,[rsp+20]
        cave.insert(cave.end(), { 0x48, 0x8B, 0x80, 0x88, 0x27, 0x00, 0x00 }); // mov rax,[rax+0x2788]
        cave.insert(cave.end(), { 0x44, 0x88, 0x6F, 0x18 });                   // mov [rdi+18],r13b
        cave.insert(cave.end(), { 0x88, 0x5F, 0x20 });                         // mov [rdi+20],bl
        cave.insert(cave.end(), { 0x44, 0x89, 0x57, 0x1C });                   // mov [rdi+1C],r10d
        cave.insert(cave.end(), { 0x44, 0x89, 0x5F, 0x2C });                   // mov [rdi+2C],r11d
        {
            uintptr_t 跳回 = 地址4 + 5;
            int32_t off = (int32_t)(跳回 - (cave地址 + cave.size() + 5));
            cave.push_back(0xE9);
            for (int i = 0; i < 4; i++) cave.push_back(((BYTE*)&off)[i]);
        }
        写字节数组(cave地址, cave);
    }

    if (!cave地址) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        写字节数组(地址1, std::vector<BYTE>(6, 0x90));
        写字节数组(地址2, std::vector<BYTE>(6, 0x90));
        写字节数组(地址3, std::vector<BYTE>(6, 0x90));
        {
            std::vector<BYTE> p(5, 0x90);
            int32_t o = (int32_t)(cave地址 - (地址4 + 5));
            p[0] = 0xE9; memcpy(&p[1], &o, 4);
            写字节数组(地址4, p);
        }
        写字节数组(地址5, std::vector<BYTE>(15, 0x90));
    }
    else
    {
        写字节数组(地址1, 原始字节1);
        写字节数组(地址2, 原始字节2);
        写字节数组(地址3, 原始字节3);
        写字节数组(地址4, 原始字节4);
        写字节数组(地址5, 原始字节5);
    }

    已开启 = 开关;
}

// 增加任务1/2 共享同一 hook 地址 (Game模块 + 偏移_增加任务)
// 必须先启用"解锁城市任务"将该处 15 字节 nop 掉,这里再注入 8 字节 jmp 到 cave
namespace 增加任务内部
{
    static uintptr_t hook地址 = 0;
    static uintptr_t cave1 = 0;
    static uintptr_t cave2 = 0;
    static int 当前模式 = 0; // 0=关 1=模式1 2=模式2

    static void 确保初始化()
    {
        if (hook地址 == 0)
        {
            if (!Game模块) return;
            hook地址 = Game模块 + 偏移_增加任务;
        }
        if (cave1 == 0 || cave2 == 0)
        {
            uintptr_t base = 申请内存(0x200, hook地址);
            if (!base) return;
            cave1 = base + 0x000;
            cave2 = base + 0x100;

            // ===== cave1 =====
            std::vector<BYTE> c;
            c.insert(c.end(), { 0x80, 0x7F, 0x18, 0x00 });   // [0] cmp byte [rdi+18],0
            c.insert(c.end(), { 0x7C, 0x0E });               // [4] jl +14 → [20] 末尾 jmp
            c.insert(c.end(), { 0x80, 0x7F, 0x20, 0x06 });   // [6] cmp byte [rdi+20],6
            c.insert(c.end(), { 0x72, 0x08 });               // [10] jb +8 → [20] 末尾 jmp
            c.insert(c.end(), { 0x80, 0x6F, 0x20, 0x05 });   // [12] sub byte [rdi+20],5
            c.insert(c.end(), { 0x80, 0x47, 0x18, 0x04 });   // [16] add byte [rdi+18],4
            {                                                // [20]
                uintptr_t 跳回 = hook地址 + 8;
                int32_t off = (int32_t)(跳回 - (cave1 + c.size() + 5));
                c.push_back(0xE9);
                for (int i = 0; i < 4; i++) c.push_back(((BYTE*)&off)[i]);
            }
            写字节数组(cave1, c);

            // ===== cave2 =====
            std::vector<BYTE> d;
            d.insert(d.end(), { 0x80, 0x7F, 0x18, 0x00 });   // [0] cmp byte [rdi+18],0
            d.insert(d.end(), { 0x7C, 0x0E });               // [4] jl +14 → [20]
            d.insert(d.end(), { 0x80, 0x7F, 0x20, 0x05 });   // [6] cmp byte [rdi+20],5
            d.insert(d.end(), { 0x77, 0x08 });               // [10] ja +8 → [20]
            d.insert(d.end(), { 0x80, 0x47, 0x20, 0x05 });   // [12] add byte [rdi+20],5
            d.insert(d.end(), { 0x80, 0x47, 0x18, 0x04 });   // [16] add byte [rdi+18],4
            {                                                // [20]
                uintptr_t 跳回 = hook地址 + 8;
                int32_t off = (int32_t)(跳回 - (cave2 + d.size() + 5));
                d.push_back(0xE9);
                for (int i = 0; i < 4; i++) d.push_back(((BYTE*)&off)[i]);
            }
            写字节数组(cave2, d);
        }
    }

    static void 应用(int 模式)
    {
        确保初始化();
        if (!hook地址 || !cave1 || !cave2) return;
        if (模式 == 当前模式) return;

        if (模式 == 0)
        {
            // 关闭 → 还原 8 字节 nop (与解锁城市任务一致)
            写字节数组(hook地址, std::vector<BYTE>(8, 0x90));
        }
        else
        {
            uintptr_t 目标cave = (模式 == 1) ? cave1 : cave2;
            std::vector<BYTE> p(8, 0x90);
            int32_t o = (int32_t)(目标cave - (hook地址 + 5));
            p[0] = 0xE9; memcpy(&p[1], &o, 4);
            写字节数组(hook地址, p);
        }
        当前模式 = 模式;
    }
}

void 增加任务1(bool 开关)
{
    if (开关)
    {
        Menu::增加任务2 = false;
        增加任务内部::应用(1);
    }
    else
    {
        if (增加任务内部::当前模式 == 1) 增加任务内部::应用(0);
    }
}

void 增加任务2(bool 开关)
{
    if (开关)
    {
        Menu::增加任务1 = false;
        增加任务内部::应用(2);
    }
    else
    {
        if (增加任务内部::当前模式 == 2) 增加任务内部::应用(0);
    }
}

// ========== 武器编辑 (移植自 HD2WeaponEditor) ==========
// 通过 DataManager 的开放寻址哈希表, 用 HashId 查 弹丸/武器 数据地址
namespace 武器编辑 {
    struct 弹丸数据 { int32_t bulletId; int32_t damageId; float fireRate; int32_t entityType; int32_t explosionId; int64_t hashId; };
    struct 弹匣数据 { int32_t capacity; int32_t initialClips; int32_t refillClips; int32_t maxClips; int32_t reloadThreshold; };

    struct 哈希条目 { uint64_t key; int32_t index; int32_t padding; };

    // 取 DataManager 指针 (失败返回 0)
    // 优先用"与武器表偏移同源"的那个全局指针 —— 单独扫 SIG_DataManager 会命中别的函数,
    // 解出的 mgr 跟表偏移不配对, [mgr+表偏移] 就是个未对齐的垃圾值。
    inline uintptr_t 取DataManager() {
        武器编辑Off::表解析& r = 武器编辑Off::武器表解析();
        if (r.mgr全局) {
            uintptr_t p = 安全读指针(r.mgr全局);
            if (p >= 0x10000 && !(p & 7)) return p;
        }
        uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll");
        if (!base) return 0;
        static uintptr_t s_off = 0;          // 缓存 DataManager 偏移, 避免每帧全模块扫描
        if (s_off == 0) s_off = 偏移_DataManager;
        return 安全读指针(base + s_off);
    }

    // 仅供逆向 dump: 不看 ProjLayoutOk, 用指定的桶数/条目大小/DataStart 算地址。
    // 只读不写 —— 布局未确认时写入会踩坏相邻条目, 所以写路径仍走 查弹丸地址。
    inline uintptr_t 查弹丸地址_原始(uint64_t hashId, int hashSize, int entrySize, uintptr_t dataStart) {
        if (!hashId || hashSize <= 0 || entrySize <= 0) return 0;
        uintptr_t mgr = 取DataManager();
        if (!mgr) return 0;
        uintptr_t tableBase = 安全读指针(mgr + 武器编辑Off::ProjectileTableOff());
        if (!tableBase) return 0;
        uint32_t bucket = (uint32_t)(hashId % (uint64_t)hashSize);
        for (int i = 0; i < hashSize; i++) {
            哈希条目 e{};
            if (!安全读内存(&e, tableBase + (uintptr_t)bucket * 16, sizeof(e))) return 0;
            if (e.key == hashId) {
                if (e.index < 0 || e.index >= hashSize) return 0;
                return tableBase + dataStart + (uintptr_t)e.index * (uintptr_t)entrySize;
            }
            if (e.key == 0) return 0;
            bucket = (bucket + 1) % (uint32_t)hashSize;
        }
        return 0;
    }

    // 在弹丸哈希表中定位数据地址
    inline uintptr_t 查弹丸地址(uint64_t hashId) {
        if (!hashId) return 0;
        if (!武器编辑Off::ProjLayoutOk()) return 0;   // 桶数/字段布局未确认: 不读不写
        uintptr_t mgr = 取DataManager();
        if (!mgr) return 0;
        uintptr_t tableBase = 安全读指针(mgr + 武器编辑Off::ProjectileTableOff());
        if (!tableBase) return 0;
        uint32_t bucket = (uint32_t)(hashId % 武器编辑Off::ProjHashSize);
        for (int i = 0; i < 武器编辑Off::ProjHashSize; i++) {
            哈希条目 e{};
            if (!安全读内存(&e, tableBase + (uintptr_t)bucket * 16, sizeof(e))) return 0;
            if (e.key == hashId) {
                // index 越界 = 表布局对不上; 不加这层, 野 index 会算出远离表基址的地址,
                // 读被 SEH 吞掉看不出问题, 写却会实打实踩坏内存。
                if (e.index < 0 || e.index >= 武器编辑Off::ProjHashSize) return 0;
                return tableBase + 武器编辑Off::ProjDataStart + (uintptr_t)e.index * 武器编辑Off::ProjEntrySize;
            }
            if (e.key == 0) return 0;
            bucket = (bucket + 1) % 武器编辑Off::ProjHashSize;
        }
        return 0;
    }

    // 在武器哈希表中定位数据地址
    inline uintptr_t 查武器地址(uint64_t hashId) {
        if (!hashId) return 0;
        uintptr_t mgr = 取DataManager();
        if (!mgr) return 0;
        uintptr_t tableBase = 安全读指针(mgr + 武器编辑Off::WeaponTableOff());
        if (!tableBase) return 0;
        uint32_t bucket = (uint32_t)(hashId % 武器编辑Off::WeapHashSize);
        for (int i = 0; i < 武器编辑Off::WeapHashSize; i++) {
            哈希条目 e{};
            if (!安全读内存(&e, tableBase + (uintptr_t)bucket * 16, sizeof(e))) return 0;
            if (e.key == hashId) {
                if (e.index < 0 || e.index >= 武器编辑Off::WeapHashSize) return 0;
                uintptr_t off = (uintptr_t)e.index * 武器编辑Off::WeapEntrySize;
                uintptr_t& ds = 武器编辑Off::WeapDataStart实际();
                if (ds == 0) {
                    // 首次命中: 用两个候选 DataStart 各试读一次弹匣, 取值合理的那个定稿。
                    for (uintptr_t c : 武器编辑Off::WeapDataStart候选) {
                        int32_t v[5]{};
                        if (!安全读内存(v, tableBase + c + off + 武器编辑Off::MagazineOffset, sizeof(v))) continue;
                        if (武器编辑Off::弹匣值合理(v)) { ds = c; break; }
                    }
                    if (ds == 0) return 0;   // 两个都不合理: 表布局变了, 不猜也不写
                }
                return tableBase + ds + off;
            }
            if (e.key == 0) return 0;
            bucket = (bucket + 1) % 武器编辑Off::WeapHashSize;
        }
        return 0;
    }

    // 两个读函数以前无论读到没读到都 return true, 于是 g_we_有弹丸/有弹匣 被置真,
    // 界面把未初始化的值画出来, 用户一改就往那个坏地址写 —— 这才是"一改就崩"。
    // 现在: 任一字段读失败即整体失败, 界面显示"无数据", 写入路径也就进不去。
    inline bool 读弹丸(uint64_t hashId, 弹丸数据& out) {
        uintptr_t a = 查弹丸地址(hashId);
        if (!a) return false;
        bool ok = true;
        ok &= SafeReadInt(a + 武器编辑Off::Proj_BulletId, out.bulletId);
        ok &= SafeReadInt(a + 武器编辑Off::Proj_DamageId, out.damageId);
        ok &= SafeReadFloat(a + 武器编辑Off::Proj_FireRate, out.fireRate);
        ok &= SafeReadInt(a + 武器编辑Off::Proj_EntityType, out.entityType);
        ok &= SafeReadInt(a + 武器编辑Off::Proj_ExplosionId, out.explosionId);
        ok &= 安全读内存(&out.hashId, a + 武器编辑Off::Proj_HashId, sizeof(int64_t));
        return ok;
    }

    inline bool 读弹匣(uint64_t hashId, 弹匣数据& out) {
        uintptr_t a = 查武器地址(hashId);
        if (!a) return false;
        uintptr_t m = a + 武器编辑Off::MagazineOffset;
        bool ok = true;
        ok &= SafeReadInt(m + 武器编辑Off::Mag_Capacity, out.capacity);
        ok &= SafeReadInt(m + 武器编辑Off::Mag_InitialClips, out.initialClips);
        ok &= SafeReadInt(m + 武器编辑Off::Mag_RefillClips, out.refillClips);
        ok &= SafeReadInt(m + 武器编辑Off::Mag_MaxClips, out.maxClips);
        ok &= SafeReadInt(m + 武器编辑Off::Mag_ReloadThreshold, out.reloadThreshold);
        return ok;
    }

    inline bool 写弹丸(uint64_t hashId, const 弹丸数据& d) {
        uintptr_t a = 查弹丸地址(hashId);
        if (!a) return false;
        bool ok = true;
        ok &= WriteGameMemory((void*)(a + 武器编辑Off::Proj_BulletId), &d.bulletId, sizeof(int32_t));
        ok &= WriteGameMemory((void*)(a + 武器编辑Off::Proj_FireRate), &d.fireRate, sizeof(float));
        ok &= WriteGameMemory((void*)(a + 武器编辑Off::Proj_EntityType), &d.entityType, sizeof(int32_t));
        ok &= WriteGameMemory((void*)(a + 武器编辑Off::Proj_HashId), &d.hashId, sizeof(int64_t));
        // 实体弹头物理常量 (与 HD2WeaponEditor 跑通版一致): 改实体弹头类型/哈希后,
        // 这几个物理参数必须一并写入, 否则实体弹丸行为异常。
        const float 物理[4] = { 1.0f, 1.0f, 1.0f, 35.0f }; // +0x10..+0x1C
        ok &= WriteGameMemory((void*)(a + 0x10), 物理, sizeof(物理));
        const float 存活 = 180.0f;                           // +0x30 生命周期/额外参数
        ok &= WriteGameMemory((void*)(a + 0x30), &存活, sizeof(float));
        return ok;
    }

    inline bool 写弹匣(uint64_t hashId, const 弹匣数据& d) {
        uintptr_t a = 查武器地址(hashId);
        if (!a) return false;
        uintptr_t m = a + 武器编辑Off::MagazineOffset;
        bool ok = true;
        ok &= WriteGameMemory((void*)(m + 武器编辑Off::Mag_Capacity), &d.capacity, sizeof(int32_t));
        ok &= WriteGameMemory((void*)(m + 武器编辑Off::Mag_InitialClips), &d.initialClips, sizeof(int32_t));
        ok &= WriteGameMemory((void*)(m + 武器编辑Off::Mag_RefillClips), &d.refillClips, sizeof(int32_t));
        ok &= WriteGameMemory((void*)(m + 武器编辑Off::Mag_MaxClips), &d.maxClips, sizeof(int32_t));
        ok &= WriteGameMemory((void*)(m + 武器编辑Off::Mag_ReloadThreshold), &d.reloadThreshold, sizeof(int32_t));
        return ok;
    }
}

// 刷怪函数签名: RCX=刷怪管理器, RDX=模版, R8=坐标, R9=flag, 栈[0]=28, 栈[1-5]=0
typedef void (*刷怪函数指针)(uintptr_t, uintptr_t, float*, uint32_t,
    uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

static void 安装准星Hook()
{
    if (g_准星跳板地址) return;
    ModuleInfo mod = GetGameModule();
    if (!mod.base || !mod.size) return;
    uintptr_t 原始地址 = PatternScan(mod.base, mod.size, SIG_游戏准星地址);
    if (!原始地址) return;

    // 保存原始5字节用于卸载时恢复
    g_准星原始地址 = 原始地址;
    memcpy(g_准星原始字节, (void*)原始地址, 5);

    uintptr_t 跳板 = 申请内存(0x100, mod.base);
    if (!跳板) return;

    // 跳板布局: 原指令运行后, 把 [r8..r8+11] 实时拷贝到 跳板+0x28, 把 r8 指针存到 跳板+0x38
    //   +0x00: F2 41 0F 11 30           movsd [r8], xmm6        (原指令, 5)
    //   +0x05: 50                       push rax                (1)
    //   +0x06: 49 8B 00                 mov rax, [r8]           (3)  ; x,y
    //   +0x09: 48 89 05 18 00 00 00     mov [rip+0x18], rax     (7)  ; -> +0x28
    //   +0x10: 41 8B 40 08              mov eax, [r8+8]         (4)  ; z
    //   +0x14: 89 05 16 00 00 00        mov [rip+0x16], eax     (6)  ; -> +0x30
    //   +0x1A: 4C 89 05 17 00 00 00     mov [rip+0x17], r8      (7)  ; -> +0x38 (指针副本)
    //   +0x21: 58                       pop rax                 (1)
    //   +0x22: E9 ?? ?? ?? ??           jmp 原始地址+5          (5)
    //   +0x28: 12 字节 vec3 (x, y, z)  -- 我们自己的内存, 永远有效
    //   +0x38: 8 字节 r8 指针副本       -- 写回游戏内存(瞬移)用
    std::vector<BYTE> 字节集 = {
        0xF2, 0x41, 0x0F, 0x11, 0x30,
        0x50,
        0x49, 0x8B, 0x00,
        0x48, 0x89, 0x05, 0x18, 0x00, 0x00, 0x00,
        0x41, 0x8B, 0x40, 0x08,
        0x89, 0x05, 0x16, 0x00, 0x00, 0x00,
        0x4C, 0x89, 0x05, 0x17, 0x00, 0x00, 0x00,
        0x58
    };
    uintptr_t 跳回 = 原始地址 + 5;
    int32_t 回偏移 = (int32_t)(跳回 - (跳板 + 字节集.size() + 5));
    字节集.push_back(0xE9);
    for (int i = 0; i < 4; i++) 字节集.push_back(((BYTE*)&回偏移)[i]);
    写字节数组(跳板, 字节集);

    g_准星跳板地址 = 跳板;
    g_准星存值地址 = 跳板 + 0x28;   // 直接指向 vec3 实时拷贝, 不再是二级指针

    int32_t 跳偏移 = (int32_t)(跳板 - (原始地址 + 5));
    std::vector<BYTE> 跳转 = { 0xE9 };
    for (int i = 0; i < 4; i++) 跳转.push_back(((BYTE*)&跳偏移)[i]);
    写字节数组(原始地址, 跳转);
}

// 卸载准星Hook - 恢复原始5字节代码
static void 卸载准星Hook()
{
    if (!g_准星原始地址 || !g_准星跳板地址) return;
    std::vector<BYTE> tmp(g_准星原始字节, g_准星原始字节 + 5);
    写字节数组(g_准星原始地址, tmp);
    g_准星原始地址 = 0;
    g_准星跳板地址 = 0;
    g_准星存值地址 = 0;
    Log("[准星Hook] uninstalled");
}

// 人物坐标 hook - 特征码在 helldivers2.exe 模块
// 原始指令: 44 0F 58 00 (addps xmm8,[rax]) + 0F 59 D3 (mulps xmm2,xmm3) = 7 字节
static void 安装人物Hook()
{
    if (g_人物跳板地址) return;
    if (!游戏主模块) return;

    HMODULE hExe = (HMODULE)游戏主模块;
    MODULEINFO mi{};
    if (!GetModuleInformation(GetCurrentProcess(), hExe, &mi, sizeof(mi))) return;
    uintptr_t 原始地址 = PatternScan((uintptr_t)hExe, mi.SizeOfImage, SIG_游戏人物地址);
    if (!原始地址) return;

    // 保存原始7字节用于卸载时恢复
    g_人物原始地址 = 原始地址;
    memcpy(g_人物原始字节, (void*)原始地址, 7);

    uintptr_t 跳板 = 申请内存(0x100, (uintptr_t)游戏主模块);
    if (!跳板) return;

    // 跳板布局: 在原指令前, 把 [rax..rax+11] 实时拷贝到 跳板+0x28, rax 副本到 +0x38
    //   +0x00: 51                       push rcx                (1)
    //   +0x01: 48 8B 08                 mov rcx, [rax]          (3)  ; x,y
    //   +0x04: 48 89 0D 1D 00 00 00     mov [rip+0x1D], rcx     (7)  ; -> +0x28
    //   +0x0B: 8B 48 08                 mov ecx, [rax+8]        (3)  ; z
    //   +0x0E: 89 0D 1C 00 00 00        mov [rip+0x1C], ecx     (6)  ; -> +0x30
    //   +0x14: 48 89 05 1D 00 00 00     mov [rip+0x1D], rax     (7)  ; -> +0x38 (指针副本)
    //   +0x1B: 59                       pop rcx                 (1)
    //   +0x1C: 44 0F 58 00              addps xmm8, [rax]       (4)  原指令1
    //   +0x20: 0F 59 D3                 mulps xmm2, xmm3        (3)  原指令2
    //   +0x23: E9 ?? ?? ?? ??           jmp 原始地址+7          (5)
    //   +0x28: 12 字节 vec3 (x, y, z)
    //   +0x38: 8 字节 rax 指针副本(写入瞬移用)
    std::vector<BYTE> 字节集 = {
        0x51,
        0x48, 0x8B, 0x08,
        0x48, 0x89, 0x0D, 0x1D, 0x00, 0x00, 0x00,
        0x8B, 0x48, 0x08,
        0x89, 0x0D, 0x1C, 0x00, 0x00, 0x00,
        0x48, 0x89, 0x05, 0x1D, 0x00, 0x00, 0x00,
        0x59,
        0x44, 0x0F, 0x58, 0x00,
        0x0F, 0x59, 0xD3
    };
    uintptr_t 跳回 = 原始地址 + 7;
    int32_t 回偏移 = (int32_t)(跳回 - (跳板 + 字节集.size() + 5));
    字节集.push_back(0xE9);
    for (int i = 0; i < 4; i++) 字节集.push_back(((BYTE*)&回偏移)[i]);
    写字节数组(跳板, 字节集);

    g_人物跳板地址 = 跳板;
    g_人物存值地址 = 跳板 + 0x28;   // 直接指向 vec3 实时拷贝, 不再是二级指针

    // 原 7 字节 = 5 字节 JMP + 2 字节 NOP
    int32_t 跳偏移 = (int32_t)(跳板 - (原始地址 + 5));
    std::vector<BYTE> 跳转 = { 0xE9 };
    for (int i = 0; i < 4; i++) 跳转.push_back(((BYTE*)&跳偏移)[i]);
    跳转.push_back(0x90);
    跳转.push_back(0x90);
    写字节数组(原始地址, 跳转);
}

// 卸载人物Hook - 恢复原始7字节代码
static void 卸载人物Hook()
{
    if (!g_人物原始地址 || !g_人物跳板地址) return;
    std::vector<BYTE> tmp(g_人物原始字节, g_人物原始字节 + 7);
    写字节数组(g_人物原始地址, tmp);
    g_人物原始地址 = 0;
    g_人物跳板地址 = 0;
    g_人物存值地址 = 0;
    Log("[人物Hook] uninstalled");
}

struct 刷怪线程参数
{
    uintptr_t spawnMgr;
    uintptr_t pTemplate;
    uintptr_t pCoordBuf;
    uintptr_t spawnFnAddr;
};

static DWORD WINAPI 刷怪线程入口(LPVOID p)
{
    刷怪线程参数* a = (刷怪线程参数*)p;
    __try
    {
        刷怪函数指针 fn = (刷怪函数指针)a->spawnFnAddr;
        // 易语言原版参数: rcx=上下文, rdx=模版, r8=坐标, r9=1, 栈[0]=28, 其余0
        fn(a->spawnMgr, a->pTemplate, (float*)a->pCoordBuf, 1, 28, 0, 0, 0, 0, 0);
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { Log("[刷怪] 调用刷怪函数异常(SEH捕获)"); }
    delete a;
    return 0;
}

static void 执行刷怪(int 怪物索引, int 坐标模式, int 数量)
{
    ULONG64 gameBase = Game模块;
    if (!gameBase) { Log("[刷怪] gameBase=0, 退出"); return; }
    Log("[刷怪] === 开始 === gameBase=%llX 怪物索引=%d 坐标模式=%d 数量=%d", (unsigned long long)gameBase, 怪物索引, 坐标模式, 数量);

    // a1(上下文) = *(game.dll + 0x26CC2C8)  ← CE实测 [game.dll+26CC2C8]==rcx
    uintptr_t spawnMgr = *(uintptr_t*)(gameBase + 刷怪_上下文偏移);
    Log("[刷怪] a1上下文 = *(%llX) = %llX", (unsigned long long)(gameBase + 刷怪_上下文偏移), (unsigned long long)spawnMgr);
    if (!spawnMgr) { Log("[刷怪] 上下文=0, 退出"); return; }

    if (怪物索引 < 0 || 怪物索引 >= (int)全种族刷怪ID.size()) { Log("[刷怪] 怪物索引越界, 退出"); return; }
    uint32_t monsterHash = (uint32_t)全种族刷怪ID[怪物索引].hash;
    Log("[刷怪] monsterHash=%X", monsterHash);
    if (monsterHash == 0) { Log("[刷怪] monsterHash=0, 退出"); return; }

    // a2(模版) = 上下文 + 怪物偏移, 往条目+0 写目标怪哈希
    uintptr_t pTemplate = spawnMgr + 刷怪_怪物偏移;
    Log("[刷怪] a2模版 = %llX + %llX = %llX", (unsigned long long)spawnMgr,
        (unsigned long long)(uintptr_t)刷怪_怪物偏移, (unsigned long long)pTemplate);
    WriteGameMemory((void*)(pTemplate + 0), &monsterHash, sizeof(uint32_t));

    // a3(坐标) 用自分配 16 字节缓冲, 不占用游戏内部缓冲
    static uintptr_t pCoordBuf = 0;
    if (!pCoordBuf) pCoordBuf = (uintptr_t)VirtualAlloc(NULL, 16, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!pCoordBuf) { Log("[刷怪] 坐标缓冲分配失败, 退出"); return; }
    Log("[刷怪] pCoordBuf=%llX", (unsigned long long)pCoordBuf);

    float coord[3] = { 0.0f, 0.0f, 0.0f };
    if (坐标模式 == 0)
    {
        // 准星位置 - hook跳板已实时拷贝12字节vec3, 直接读
        if (!g_准星存值地址) { Log("[刷怪] 准星存值地址=0, 退出"); return; }
        memcpy(coord, (void*)g_准星存值地址, sizeof(coord));
        // hook从未触发过(等待画面/菜单)时全为0, 不刷
        if (coord[0] == 0.0f && coord[1] == 0.0f && coord[2] == 0.0f) { Log("[刷怪] 准星坐标全0, 退出"); return; }
    }
    else if (坐标模式 == 1)
    {
        // 人物位置 - hook跳板已实时拷贝12字节vec3, 直接读
        if (!g_人物存值地址) { Log("[刷怪] 人物存值地址=0, 退出"); return; }
        memcpy(coord, (void*)g_人物存值地址, sizeof(coord));
        if (coord[0] == 0.0f && coord[1] == 0.0f && coord[2] == 0.0f) { Log("[刷怪] 人物坐标全0, 退出"); return; }
    }
    else
    {
        // 人物周围: 在水平面绕人物随机角度偏移, 不再固定减 X (西)
        if (!g_人物存值地址) { Log("[刷怪] 人物存值地址=0, 退出"); return; }
        memcpy(coord, (void*)g_人物存值地址, sizeof(coord));
        if (coord[0] == 0.0f && coord[1] == 0.0f && coord[2] == 0.0f) { Log("[刷怪] 人物坐标全0, 退出"); return; }

        static uint32_t rng = 1;
        rng = rng * 1103515245u + 12345u;
        float ang = (float)(rng % 360) * 3.14159265f / 180.0f;
        float r = g_刷怪周围半径;
        coord[0] += cosf(ang) * r;
        coord[2] += sinf(ang) * r;
    }
    Log("[刷怪] coord = (%.2f, %.2f, %.2f)", coord[0], coord[1], coord[2]);
    WriteGameMemory((void*)(pCoordBuf + 0), &coord[0], sizeof(float));
    WriteGameMemory((void*)(pCoordBuf + 4), &coord[1], sizeof(float));
    WriteGameMemory((void*)(pCoordBuf + 8), &coord[2], sizeof(float));
    Log("[刷怪] 坐标已写入");

    // 数量: 写进模版条目 +4
    uint32_t 数量值 = (uint32_t)(数量 > 0 ? 数量 : 1);
    WriteGameMemory((void*)(pTemplate + 4), &数量值, sizeof(uint32_t));
    Log("[刷怪] 数量已写入 模版+4 = %u", 数量值);

    uintptr_t fnOff = 刷怪_Call偏移;
    if (!fnOff) { Log("[刷怪] SIG_刷怪入口 没命中, 退出"); return; }

    刷怪线程参数* a = new 刷怪线程参数;
    a->spawnMgr = spawnMgr;
    a->pTemplate = pTemplate;
    a->pCoordBuf = pCoordBuf;
    a->spawnFnAddr = gameBase + fnOff;
    Log("[刷怪] 准备调用刷怪函数 fnAddr=%llX (game.dll+%llX), 启动线程...",
        (unsigned long long)a->spawnFnAddr, (unsigned long long)fnOff);
    HANDLE h = CreateThread(NULL, 0, 刷怪线程入口, a, 0, NULL);
    if (h) CloseHandle(h);
    else { Log("[刷怪] CreateThread失败"); delete a; }
}

// ========== 刷怪功能开关 (用于DXHOOK开关调用) ==========
void 刷怪启用(bool 开关)
{
    Menu::刷怪启用 = 开关;
    if (!开关)
    {
        Menu::刷怪连续 = false;
        g_刷怪计时器 = 0.0f;
    }
}

void 刷怪连续(bool 开关)
{
    Menu::刷怪连续 = 开关;
    if (!开关) g_刷怪计时器 = 0.0f;
}
void 移除怪物上限(bool 开关)
{
    static uintptr_t 移除怪物上限地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (移除怪物上限地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            移除怪物上限地址 = PatternScan(mod.base, mod.size, SIG_移除怪物上限);
        }
        if (移除怪物上限地址 == 0)
        {
            Menu::移除怪物上限 = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(移除怪物上限地址, 5);
        // mov al,01 ; ret ; nop ; nop
        写字节数组(移除怪物上限地址, { 0xB0, 0x01, 0xC3, 0x90, 0x90 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(移除怪物上限地址, 原始字节);
    }

    已开启 = 开关;
}
void 移除敌人技能CD(bool 开关)
{
    static uintptr_t 地址 = 0;
    static std::vector<uint8_t> 原始字节;
    static bool 已开启 = false;

    if (地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            地址 = PatternScan(mod.base, mod.size, SIG_敌人支援技能无CD);
        }
        if (地址 == 0)
        {
            Menu::移除敌人技能CD = false;
            return;
        }
    }

    if (开关 == 已开启) return;

    if (开关)
    {
        if (原始字节.empty())
            原始字节 = 读字节数组(地址, 4);
        // xorps xmm0,xmm0 ; ret  (原: mov r11,rsp ; push rbp)
        写字节数组(地址, { 0x0F, 0x57, 0xC0, 0xC3 });
    }
    else
    {
        if (!原始字节.empty())
            写字节数组(地址, 原始字节);
    }

    已开启 = 开关;
}

// ========== 装备改装 hook (军械/头盔/盔甲/披风) ==========
// 4 个 hook 共享同一个布局: 原指令都是 5 字节 mov eax, [r12+disp8] (41 8B 44 24 ??)
// 跳板在原指令前用 lea r8, [r12+disp8] (4D 8D 44 24 ??) 把目标字段地址抓到 r8,
// 写到跳板内部的存值槽, 再原样跑一次 mov 保留游戏自身行为, 最后跳回.
// 披风的签名首字节是 41 8B 4F ??, 要 hook 的 mov eax 在 +4 位置.
//
// 跳板布局 (共 0x48 字节, +0x40 处放捕获到的指针):
//   +0x00: 50                    push rax              (1)
//   +0x01: 51                    push rcx              (1)
//   +0x02: 4D 8D 44 24 [disp8]   lea r8, [r12+disp8]   (5)  ; disp8 来自原指令第 4 字节
//   +0x07: 48 8D 0D 32 00 00 00  lea rcx, [rip+0x32]   (7)  ; -> +0x40 (rip = 0x0E, 0x40-0x0E=0x32)
//   +0x0E: 4C 89 01              mov [rcx], r8         (3)
//   +0x11: 59                    pop rcx               (1)
//   +0x12: 58                    pop rax               (1)
//   +0x13: 41 8B 44 24 [disp8]   原 mov eax 还原        (5)
//   +0x18: E9 ?? ?? ?? ??        jmp 原始地址+5         (5)
//   +0x40: 8 字节捕获指针
static bool 安装捕获Hook(const char* 标签, const char* 签名, int 签名内偏移, 装备Hook状态& st)
{
    if (st.跳板) return true;
    if (!Game模块) { Log("[%s] game.dll not loaded", 标签); return false; }

    MODULEINFO mi{};
    if (!GetModuleInformation(GetCurrentProcess(), (HMODULE)Game模块, &mi, sizeof(mi)))
    { Log("[%s] GetModuleInformation fail", 标签); return false; }

    uintptr_t 命中 = PatternScan((uintptr_t)Game模块, mi.SizeOfImage, 签名);
    if (!命中) { Log("[%s] sig miss in game.dll", 标签); return false; }

    uintptr_t 原始地址 = 命中 + 签名内偏移;
    BYTE disp8 = *(BYTE*)(原始地址 + 4);

    uintptr_t 跳板 = 申请内存(0x80, (uintptr_t)Game模块);
    if (!跳板) { Log("[%s] alloc fail", 标签); return false; }
    int64_t 跳板距离 = (int64_t)跳板 - (int64_t)原始地址;
    if (跳板距离 > 0x7FFFFFFFLL || 跳板距离 < -0x7FFFFFFFLL)
    {
        Log("[%s] trampoline out of ±2GB, dist=0x%llX", 标签, (uint64_t)跳板距离);
        return false;
    }

    std::vector<BYTE> 字节集 = {
        0x50,
        0x51,
        0x4D, 0x8D, 0x44, 0x24, disp8,
        0x48, 0x8D, 0x0D, 0x32, 0x00, 0x00, 0x00,
        0x4C, 0x89, 0x01,
        0x59,
        0x58,
        0x41, 0x8B, 0x44, 0x24, disp8
    };
    uintptr_t 跳回 = 原始地址 + 5;
    int32_t 回偏移 = (int32_t)(跳回 - (跳板 + 字节集.size() + 5));
    字节集.push_back(0xE9);
    for (int i = 0; i < 4; i++) 字节集.push_back(((BYTE*)&回偏移)[i]);
    while (字节集.size() < 0x40) 字节集.push_back(0x90);
    for (int i = 0; i < 8; i++) 字节集.push_back(0x00);
    写字节数组(跳板, 字节集);

    // 保存原 5 字节用于卸载
    st.原始字节 = 读字节数组(原始地址, 5);
    st.原始地址 = 原始地址;
    st.跳板 = 跳板;
    st.存值地址 = 跳板 + 0x40;

    int32_t 跳偏移 = (int32_t)(跳板 - (原始地址 + 5));
    std::vector<BYTE> 跳转 = { 0xE9 };
    for (int i = 0; i < 4; i++) 跳转.push_back(((BYTE*)&跳偏移)[i]);
    写字节数组(原始地址, 跳转);
    Log("[%s] hook installed: orig=0x%llX trampoline=0x%llX disp=0x%02X",
        标签, (uint64_t)原始地址, (uint64_t)跳板, disp8);
    return true;
}

static void 卸载捕获Hook(const char* 标签, 装备Hook状态& st)
{
    if (!st.跳板 || !st.原始地址) return;
    if (st.原始字节.size() == 5)
    {
        写字节数组(st.原始地址, st.原始字节);
        Log("[%s] hook removed at 0x%llX", 标签, (uint64_t)st.原始地址);
    }
    // 跳板内存留着不释放: 万一有线程正好停在跳板里(即将 ret 回原地址), 释放会崩
    // 下次开启时 if (st.跳板) return true 会复用, 不重复申请
    // 这里只重置原始地址让安装路径可重入
    st.原始地址 = 0;
    st.跳板 = 0;
    st.存值地址 = 0;
    st.原始字节.clear();
}

void 军械修改(bool 开关)
{
    Menu::军械修改 = 开关;
    if (开关) {
        if (!安装捕获Hook("军械", SIG_军械修改, 0, g_军械Hook)) Menu::军械修改 = false;
    } else {
        卸载捕获Hook("军械", g_军械Hook);
    }
}
void 头盔修改(bool 开关)
{
    Menu::头盔修改 = 开关;
    if (开关) {
        if (!安装捕获Hook("头盔", SIG_头盔修改, 0, g_头盔Hook)) Menu::头盔修改 = false;
    } else {
        卸载捕获Hook("头盔", g_头盔Hook);
    }
}
void 盔甲修改(bool 开关)
{
    Menu::盔甲修改 = 开关;
    if (开关) {
        if (!安装捕获Hook("盔甲", SIG_盔甲修改, 0, g_盔甲Hook)) Menu::盔甲修改 = false;
    } else {
        卸载捕获Hook("盔甲", g_盔甲Hook);
    }
}
void 披风修改(bool 开关)
{
    Menu::披风修改 = 开关;
    if (开关) {
        // 披风签名首条是 41 8B 4F ??, 真正要 hook 的 mov eax 在 +4
        if (!安装捕获Hook("披风", SIG_披风修改, 4, g_披风Hook)) Menu::披风修改 = false;
    } else {
        卸载捕获Hook("披风", g_披风Hook);
    }
}
// ========== 当前武器属性 hook ==========
// 原始指令: F3 44 0F 10 48 5C   movss xmm9, [rax+5C]   (6 字节)
// rax 就是当前武器的属性结构基址 (currweapstat). 命中点把 rax 抓到 g_当前武器指针.
// 字段布局 (用户提供):
//   currweapstat + 0x00..0x40   主武器后坐力/摆动 (Drift/Climb/RecoilModifier)
//   currweapstat + 0x10 + ...   机甲第二副炮的同套字段
//   currweapstat + 0x08 + ...   瞄准与噪声 (Aim & Noise)
//
// 本 hook 跟"支援武器属性"同一种模式: AOBHook 改造原指令成 jmp 跳板, 跳板里把 rax 写到
// 全局指针, 再原样跑一次原指令, 最后跳回. 跳板内存通过 申请内存(size, Game模块) 在
// game.dll 附近分配, 保证 5 字节 rel32 JMP 可达.
void 当前武器属性(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_当前武器属性);
        if (!addr) { Log("[当前武器属性] 特征码未找到"); return; }
        Log("[当前武器属性] 特征码地址: 0x%llX", addr);

        // 申请 Game 模块附近的可执行内存, 保证 5 字节 rel32 JMP 可达
        sc地址 = 申请内存(128, (uintptr_t)Game模块);
        if (!sc地址) { Log("[当前武器属性] 内存分配失败"); return; }

        hook = new AOBHook(addr, 6);  // 原指令 6 字节
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t ptrAddr = (uintptr_t)&g_当前武器指针;
        std::vector<BYTE> code;

        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // 跳板布局:
        //   push rbx; pushfq                    保存上下文
        //   mov rbx, &g_当前武器指针             10 字节
        //   mov [rbx], rax                      3 字节 (rax 就是 currweapstat)
        //   popfq; pop rbx                      还原
        //   F3 44 0F 10 48 5C                   原指令 movss xmm9,[rax+5C]
        //   E9 ?? ?? ?? ??                      跳回 (由 AOBHook::安装 自动追加)
        code.push_back(0x53); code.push_back(0x9C);
        code.push_back(0x48); code.push_back(0xBB); push8(ptrAddr);
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x03);
        code.push_back(0x9D); code.push_back(0x5B);
        code.push_back(0xF3); code.push_back(0x44); code.push_back(0x0F);
        code.push_back(0x10); code.push_back(0x48); code.push_back(0x5C);

        hook->安装(sc地址, code);
        已开启 = true;
        Log("[当前武器属性] 已开启");
    }
    else
    {
        hook->卸载();
        g_当前武器指针 = 0;
        已开启 = false;
        Log("[当前武器属性] 已关闭");
    }
}
void 地图生成设置(bool 开关)
{
    static AOBHook* hook = nullptr;
    static uintptr_t sc地址 = 0;
    static bool 已初始化 = false;
    static bool 已开启 = false;

    if (!已初始化)
    {
        ModuleInfo mod = GetGameModule();
        if (!mod.base || !mod.size) return;

        uintptr_t addr = PatternScan(mod.base, mod.size, SIG_地图生成设置);
        if (!addr) { Log("[地图生成设置] 特征码未找到"); return; }
        Log("[地图生成设置] 特征码地址: 0x%llX", addr);

        sc地址 = 申请内存(128, (uintptr_t)Game模块);
        if (!sc地址) { Log("[地图生成设置] 内存分配失败"); return; }

        hook = new AOBHook(addr, 5);  // 原指令 F3 0F 10 4E 50 = 5 字节
        已初始化 = true;
    }

    if (!hook) return;
    if (开关 == 已开启) return;

    if (开关)
    {
        uintptr_t ptrAddr = (uintptr_t)&g_地图生成设置;
        std::vector<BYTE> code;

        auto push8 = [&](uintptr_t v) {
            for (int i = 0; i < 8; i++) code.push_back(((uint8_t*)&v)[i]);
        };

        // 跳板布局:
        //   push rax; push rbx                  保存上下文
        //   mov rax, &g_地图生成设置             10 字节
        //   lea rbx, [rsi+50]                    4 字节  → generation_settings 基址
        //   mov [rax], rbx                       3 字节
        //   pop rbx; pop rax                     还原
        //   F3 0F 10 4E 50                       原指令 movss xmm1,[rsi+50]
        //   E9 ?? ?? ?? ??                       跳回 (由 AOBHook::安装 自动追加)
        code.push_back(0x50); code.push_back(0x53);
        code.push_back(0x48); code.push_back(0xB8); push8(ptrAddr);
        code.push_back(0x48); code.push_back(0x8D); code.push_back(0x5E); code.push_back(0x50);
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x18);
        code.push_back(0x5B); code.push_back(0x58);
        code.push_back(0xF3); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4E); code.push_back(0x50);

        hook->安装(sc地址, code);
        已开启 = true;
        Log("[地图生成设置] 已开启");
    }
    else
    {
        hook->卸载();
        g_地图生成设置 = 0;
        已开启 = false;
        Log("[地图生成设置] 已关闭");
    }
}
// 预加载
// 还原自 loader.lua: load_package thunk + unload_package freeze
// - 调用 load_package(rcx=package_id) → 资源包加载到内存
// - 把 unload_package 入口首字节改成 C3 → 冻结所有解卸载, 恢复即解冻

typedef int64_t (__fastcall* LoadPackageFn)(int64_t package_id);
typedef int64_t (__fastcall* RealLoadFn)(uintptr_t ctx, int64_t package_id);

// 从 Lua thunk 的 E9 JMP 追到引擎内部真正的 load 函数
static uintptr_t 预加载_ResolveRealLoad()
{
    if (!g_预加载Loader) return 0;
    // thunk 偏移 +0x11 处是 E9 ?? ?? ?? ?? (jmp rel32)
    uint8_t* jmpAt = (uint8_t*)g_预加载Loader + 0x11;
    if (*jmpAt != 0xE9) { Log("[预加载] RealLoad: +0x11 处不是 E9 JMP"); return 0; }
    int32_t rel = *(int32_t*)(jmpAt + 1);
    uintptr_t target = g_预加载Loader + 0x11 + 5 + (intptr_t)rel;
    Log("[预加载] RealLoad 解析: 0x%llX", (uint64_t)target);
    return target;
}

static bool 预加载_初始化()
{
    if (g_预加载Loader && g_预加载Unload) return true;

    // lua 是扫 helldivers2.exe 主模块, 不是 game.dll
    HMODULE hMod = GetModuleHandleA("helldivers2.exe");
    if (!hMod) hMod = GetModuleHandleA(nullptr);
    if (!hMod) { Log("[预加载] 主模块未找到"); return false; }
    MODULEINFO mi{};
    if (!GetModuleInformation(GetCurrentProcess(), hMod, &mi, sizeof(mi))) { Log("[预加载] GetModuleInformation 失败"); return false; }
    uintptr_t base = (uintptr_t)mi.lpBaseOfDll;
    size_t size = mi.SizeOfImage;

    if (!g_预加载Loader) {
        uintptr_t addr = PatternScan(base, size, SIG_预加载Loader);
        if (!addr) { Log("[预加载] Loader 特征码未找到 (base=0x%llX size=0x%llX)", base, (uint64_t)size); return false; }
        g_预加载Loader = addr;
        Log("[预加载] Loader 地址: 0x%llX", addr);
    }
    if (!g_预加载Unload) {
        uintptr_t addr = PatternScan(base, size, SIG_预加载Unload);
        if (!addr) { Log("[预加载] Unload 特征码未找到"); return false; }
        g_预加载Unload = addr;
        g_预加载Unload原字节 = 读字节数组(addr, 5);
        Log("[预加载] Unload 地址: 0x%llX", addr);
    }
    if (!g_预加载RealLoad) {
        g_预加载RealLoad = 预加载_ResolveRealLoad();
    }
    return true;
}

static int 预加载_LoadList(const std::vector<int64_t>& ids)
{
    if (!预加载_初始化() || !g_预加载Loader) return 0;
    LoadPackageFn fn = (LoadPackageFn)g_预加载Loader;
    int loaded = 0;
    for (int64_t id : ids) {
        if (id == 0) continue;
        __try {
            fn(id);
            loaded++;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            Log("[预加载] 加载失败 id=0x%llX", (uint64_t)id);
        }
    }
    return loaded;
}

static void 预加载_Freeze(bool 开关)
{
    if (!预加载_初始化() || !g_预加载Unload || g_预加载Unload原字节.size() < 5) return;
    if (开关) {
        // C3 (ret) + 4 个 NOP, 直接让 unload 函数立刻返回
        std::vector<BYTE> patch = { 0xC3, 0x90, 0x90, 0x90, 0x90 };
        写字节数组(g_预加载Unload, patch);
        Log("[预加载] 已冻结 unload");
    } else {
        写字节数组(g_预加载Unload, g_预加载Unload原字节);
        Log("[预加载] 已解冻 unload");
    }
}

// ==== 运行时 ID 捕获 (MinHook 实现) ====
// 直接 detour loader 入口, 在 detour 里把 rcx append 到 buffer, 再调原函数
typedef int64_t (__fastcall* PkgLoaderFn)(int64_t package_id);
static PkgLoaderFn g_oPkgLoader = nullptr;

static int64_t __fastcall hk预加载Loader(int64_t package_id)
{
    if (g_pkgCaptureBuf) {
        uint64_t* pCnt = (uint64_t*)g_pkgCaptureBuf;
        uint64_t cnt = *pCnt;
        if (cnt < g_pkgCaptureMax) {
            uintptr_t entry = g_pkgCaptureBuf + 8 + cnt * 16;
            *(uint64_t*)entry = (uint64_t)g_pkgCurrentScene;
            *(uint64_t*)(entry + 8) = (uint64_t)package_id;
            *pCnt = cnt + 1;
        }
    }
    return g_oPkgLoader ? g_oPkgLoader(package_id) : 0;
}

static bool 预加载_StartCapture()
{
    if (g_pkgCaptureActive) return true;
    if (!预加载_初始化() || !g_预加载Loader) { Log("[预加载捕获] 未初始化"); return false; }

    if (!g_pkgCaptureBuf) {
        // buffer 不需要近距离, 用 malloc 分配的堆内存即可
        size_t bufSize = 0x20000;
        g_pkgCaptureBuf = (uintptr_t)VirtualAlloc(nullptr, bufSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (!g_pkgCaptureBuf) { Log("[预加载捕获] buffer 分配失败"); return false; }
    }
    *(uint64_t*)g_pkgCaptureBuf = 0;

    MH_STATUS s = MH_CreateHook((LPVOID)g_预加载Loader, (LPVOID)&hk预加载Loader, (LPVOID*)&g_oPkgLoader);
    if (s != MH_OK && s != MH_ERROR_ALREADY_CREATED) {
        Log("[预加载捕获] MH_CreateHook 失败: %d", (int)s);
        return false;
    }
    s = MH_EnableHook((LPVOID)g_预加载Loader);
    if (s != MH_OK && s != MH_ERROR_ENABLED) {
        Log("[预加载捕获] MH_EnableHook 失败: %d", (int)s);
        return false;
    }

    g_pkgCaptureActive = true;
    Log("[预加载捕获] 已开启 buf=0x%llX loader=0x%llX", (uint64_t)g_pkgCaptureBuf, (uint64_t)g_预加载Loader);
    return true;
}

static void 预加载_StopCapture()
{
    if (!g_pkgCaptureActive) return;
    if (g_预加载Loader) MH_DisableHook((LPVOID)g_预加载Loader);
    g_pkgCaptureActive = false;
    Log("[预加载捕获] 已停止");
}

// ==== 内部 RealLoad 捕获 (引擎直接调用, 包含模型/纹理等) ====
static RealLoadFn g_oPkgRealLoader = nullptr;

static int64_t __fastcall hk预加载RealLoad(uintptr_t ctx, int64_t package_id)
{
    if (g_pkgCaptureBuf) {
        uint64_t* pCnt = (uint64_t*)g_pkgCaptureBuf;
        uint64_t cnt = *pCnt;
        if (cnt < g_pkgCaptureMax) {
            uintptr_t entry = g_pkgCaptureBuf + 8 + cnt * 16;
            *(uint64_t*)entry = (uint64_t)g_pkgCurrentScene;
            *(uint64_t*)(entry + 8) = (uint64_t)package_id;
            *pCnt = cnt + 1;
        }
    }
    return g_oPkgRealLoader ? g_oPkgRealLoader(ctx, package_id) : 0;
}

static bool 预加载_StartRealCapture()
{
    if (g_pkgRealCaptureActive) return true;
    if (!预加载_初始化() || !g_预加载RealLoad) { Log("[预加载内部捕获] RealLoad 未解析"); return false; }

    // 先停掉 Lua thunk 捕获 (避免重复记录)
    if (g_pkgCaptureActive) 预加载_StopCapture();

    if (!g_pkgCaptureBuf) {
        size_t bufSize = 0x40000; // 内部调用更频繁, 给双倍缓冲区
        g_pkgCaptureBuf = (uintptr_t)VirtualAlloc(nullptr, bufSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (!g_pkgCaptureBuf) { Log("[预加载内部捕获] buffer 分配失败"); return false; }
    }
    *(uint64_t*)g_pkgCaptureBuf = 0;

    MH_STATUS s = MH_CreateHook((LPVOID)g_预加载RealLoad, (LPVOID)&hk预加载RealLoad, (LPVOID*)&g_oPkgRealLoader);
    if (s != MH_OK && s != MH_ERROR_ALREADY_CREATED) {
        Log("[预加载内部捕获] MH_CreateHook 失败: %d", (int)s);
        return false;
    }
    s = MH_EnableHook((LPVOID)g_预加载RealLoad);
    if (s != MH_OK && s != MH_ERROR_ENABLED) {
        Log("[预加载内部捕获] MH_EnableHook 失败: %d", (int)s);
        return false;
    }

    g_pkgRealCaptureActive = true;
    Log("[预加载内部捕获] 已开启 RealLoad=0x%llX", (uint64_t)g_预加载RealLoad);
    return true;
}

static void 预加载_StopRealCapture()
{
    if (!g_pkgRealCaptureActive) return;
    if (g_预加载RealLoad) MH_DisableHook((LPVOID)g_预加载RealLoad);
    g_pkgRealCaptureActive = false;
    Log("[预加载内部捕获] 已停止");
}

static uint64_t 预加载_CaptureCount()
{
    if (!g_pkgCaptureBuf) return 0;
    return *(uint64_t*)g_pkgCaptureBuf;
}

static bool 预加载_DumpCapture(const std::string& path)
{
    if (!g_pkgCaptureBuf) return false;
    uint64_t n = *(uint64_t*)g_pkgCaptureBuf;
    if (n > g_pkgCaptureMax) n = g_pkgCaptureMax;

    // 已知 ID 集合 (来自 预加载包ID.h), 标注分类
    auto findCategory = [](uint64_t v) -> const char* {
        for (auto x : 预加载_虫族包)     if ((uint64_t)x == v) return "虫族";
        for (auto x : 预加载_机械包)     if ((uint64_t)x == v) return "机械";
        for (auto x : 预加载_光能包)     if ((uint64_t)x == v) return "光能";
        for (auto x : 预加载_通用敌人包) if ((uint64_t)x == v) return "通用敌人";
        for (auto x : 预加载_策略包)     if ((uint64_t)x == v) return "策略";
        for (auto x : 预加载_其他包)     if ((uint64_t)x == v) return "其他";
        return nullptr;
    };

    FILE* f = nullptr;
    if (fopen_s(&f, path.c_str(), "w") != 0 || !f) {
        Log("[预加载捕获] 无法写入 %s", path.c_str());
        return false;
    }
    fprintf(f, "// 捕获到 %llu 个调用 (含重复)\n\n", (unsigned long long)n);

    // 按场景分段, 每段内去重
    int totalNew = 0, totalKnown = 0;
    for (int s = 0; s < g_pkgSceneCount; s++) {
        std::vector<uint64_t> sceneUniq;
        for (uint64_t i = 0; i < n; i++) {
            uint64_t tag  = *(uint64_t*)(g_pkgCaptureBuf + 8 + i * 16);
            uint64_t hash = *(uint64_t*)(g_pkgCaptureBuf + 8 + i * 16 + 8);
            if ((int)tag != s || hash == 0) continue;
            bool dup = false;
            for (uint64_t u : sceneUniq) if (u == hash) { dup = true; break; }
            if (!dup) sceneUniq.push_back(hash);
        }
        if (sceneUniq.empty()) continue;

        fprintf(f, "// === %s (%s) — %zu 个 ===\n", g_pkgSceneNamesZh[s], g_pkgSceneNames[s], sceneUniq.size());

        // 先列新发现
        std::vector<uint64_t> newOnes, knownOnes;
        for (uint64_t v : sceneUniq) {
            if (findCategory(v)) knownOnes.push_back(v);
            else newOnes.push_back(v);
        }

        if (!newOnes.empty()) {
            fprintf(f, "// --- 新发现 (lua 漏掉的, 直接复制到 预加载包ID.h) ---\n");
            for (uint64_t v : newOnes) {
                fprintf(f, "    %lldLL,  // 0x%016llX\n", (long long)v, (unsigned long long)v);
            }
            totalNew += (int)newOnes.size();
        }
        if (!knownOnes.empty()) {
            fprintf(f, "// --- 已知 (供参考) ---\n");
            for (uint64_t v : knownOnes) {
                fprintf(f, "//  0x%016llX  [%s]\n", (unsigned long long)v, findCategory(v));
            }
            totalKnown += (int)knownOnes.size();
        }
        fprintf(f, "\n");
    }

    fprintf(f, "// === 汇总: 新发现 %d 个, 已知 %d 个 ===\n", totalNew, totalKnown);
    fclose(f);
    Log("[预加载捕获] 已写入 %s (新 %d / 已知 %d)", path.c_str(), totalNew, totalKnown);
    return true;
}
void 轨道激光(bool 开关)
{
    static uintptr_t 轨道激光地址 = 0;
    static uintptr_t 补丁代码地址 = 0;
    static AOBHook* 轨道激光Hook = nullptr;

    if (轨道激光地址 == 0)
    {
        ModuleInfo mod = GetGameModule();
        if (mod.base && mod.size)
        {
            uintptr_t hit = PatternScan(mod.base, mod.size, SIG_轨道激光);
            if (hit)
            {
                // SIG 命中的是 mov ebx,imm / call, 不是要 hook 的 mov eax,[r14+disp]。
                // 在附近找 41 8B 86 xx xx 00 00, 否则丢出激光会执行错指令崩溃。
                for (int i = 0; i < 0xC0; i++)
                {
                    uint8_t b[7] = {};
                    if (!安全读内存(b, hit + i, 7)) break;
                    if (b[0] == 0x41 && b[1] == 0x8B && b[2] == 0x86 && b[5] == 0x00 && b[6] == 0x00)
                    {
                        轨道激光地址 = hit + i;
                        break;
                    }
                }
            }
        }
        if (轨道激光地址 == 0)
        {
            Log("[轨道激光] 特征码未找到");
            Menu::轨道激光 = false;
            return;
        }
        Log("[轨道激光] 特征码地址: 0x%llX", 轨道激光地址);

        补丁代码地址 = 申请内存(128, 轨道激光地址);
        if (!补丁代码地址) { Log("[轨道激光] 内存分配失败"); Menu::轨道激光 = false; return; }
        轨道激光Hook = new AOBHook(轨道激光地址, 7);
    }

    if (轨道激光地址 == 0 || 补丁代码地址 == 0 || !轨道激光Hook) return;

    if (开关)
    {
        uintptr_t dataAddr = (uintptr_t)&g_轨道激光指针;
        uint32_t disp = 0;
        安全读内存(&disp, 轨道激光地址 + 3, 4);
        uint32_t structDisp = disp >= 4 ? disp - 4 : disp;

        std::vector<BYTE> 补丁代码;
        补丁代码.push_back(0x50);                                      // push rax
        补丁代码.push_back(0x53);                                      // push rbx
        补丁代码.push_back(0x48); 补丁代码.push_back(0xB8);           // mov rax, dataAddr
        for (int i = 0; i < 8; i++) 补丁代码.push_back(((uint8_t*)&dataAddr)[i]);
        // lea rbx,[r14+structDisp]
        补丁代码.insert(补丁代码.end(), { 0x49, 0x8D, 0x9E });
        for (int i = 0; i < 4; i++) 补丁代码.push_back(((uint8_t*)&structDisp)[i]);
        补丁代码.insert(补丁代码.end(), { 0x48, 0x89, 0x18 });        // mov [rax], rbx
        补丁代码.push_back(0x5B);                                      // pop rbx
        补丁代码.push_back(0x58);                                      // pop rax
        // 原始指令 mov eax,[r14+disp]
        补丁代码.insert(补丁代码.end(), { 0x41, 0x8B, 0x86 });
        for (int i = 0; i < 4; i++) 补丁代码.push_back(((uint8_t*)&disp)[i]);
        // 跳回由 安装() 自动追加

        轨道激光Hook->安装(补丁代码地址, 补丁代码);
        Log("[轨道激光] 已开启");
    }
    else
    {
        轨道激光Hook->卸载();
        g_轨道激光指针 = 0;
        Log("[轨道激光] 已关闭");
    }
}
