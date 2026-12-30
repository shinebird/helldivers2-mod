#pragma once

// 游戏模块基址定位特征码 (供 工具函数.h 的 FindGameBasePtr 使用)
// 注: 工具函数.h 用 extern 前置声明引用它, 实体定义在此处。
//48 8B 1D ?? ?? ?? ?? 0F 10 48 ?? 0F 11 ?? 48 8B 9B ?? ?? ?? ?? 0F 10 40 ??
const char* SIG_GAME_BASE = "48 8B 1D ?? ?? ?? ?? 0F 10 00";

// ========== 无限手雷(用于函数无限手雷) ==========
#define SIG_无限手雷 "42 FF 0C E0 49 8B 46 58 4E 8D 04 E0 49 8B 46 40"
// ========== 无限针管(用于函数无限针管) ==========
#define SIG_无限针管 "45 89 ?? ?? ?? 48 8B 84 24 ?? ?? ?? ?? 8B 0D ?? ?? ?? ??"
// ========== 无限子弹(共6个特征码, 用于函数无限子弹) ==========
#define SIG_无限子弹 "44 89 74 01 04 4D 8B 42 50"
#define SIG_无限子弹2 "45 89 74 10 08 41 BA 95 5B EC 04 4D 8B 41 58"
#define SIG_无限弹药3 "2B 5D ?? 89 1C ?? 48"
#define SIG_无限弹药4 "42 83 2C 81 ?? 49"
#define SIG_无限弹药5 "42 83 2C 81 ?? 48"
#define SIG_加特林子弹 "42 89 0C ?? 49 8B 57 48"
// ========== 无限耐力(用于函数无限耐力) ==========
#define SIG_无限耐力 "F3 41 0F 11 08 48 8B 84"
#define SIG_耐力设置 "F3 41 0F 11 08 48 8B 84 ?? ?? ?? ?? ?? 8B 48 ?? E8 ?? ?? ?? ?? 41"
// ========== 单人开门(用于函数单人开门) ==========
#define SIG_单人开门 "41 B8 ?? ?? ?? ?? 4C 8B 11 8B CA 49 D3 E0 44 8B 88 ?? ?? ?? ?? 45 0B C1"
// ========== 无限背包(用于函数无限背包) ==========
#define SIG_无限背包 "42 89 0C E8 49 8B 47 ?? 4E 8D 04 E8 49 8B 47 ?? 4A 8B 0C E8 8B 49 ?? E8 ?? ?? ?? ?? E9 ?? ?? ?? ??"
// ========== 箭头正确(用于函数箭头正确) ==========
// 2026-08-24 按用户新 CT 表更新 (correctcombo, 标注 Unique):
//   aobscanmodule(correctcombo, game.dll, 75 ? 41 8D 44 24 01 89 06 EB ? C7 06)
// 旧特征码是 "75 ?? 41 8D 45 ?? 89 06" —— 寄存器已从 r13 (8D 45) 变成 r12 (8D 44 24 01),
// 且新表尾部多了 EB ? C7 06, 命中更唯一。
// 2026-09-29 再次失效: 寄存器又变了 (r12/[rsi] → r15/[rdi]), 真实点 game.dll+989906:
//   cmp ecx,[rdi+r15*4+4] / jne +8 / lea eax,[r15+1] / mov [rdi],eax / jmp +6 / mov dword [rdi],-1
// 寄存器字节全部通配, 只保留 "+1 / 写回 / 失败写 -1" 结构, dump 实测全模块唯一。
// 注意 "75 ?? 41 8D 44 24 01" 命中的 5 处都是哈希表插入 (lea eax,[r12+1] 是计数+1), 不是这里。
#define SIG_箭头正确 "75 ?? 41 8D ?? 01 89 ?? EB ?? C7 ?? FF FF FF FF"
// ========== 武器无后(用于函数武器无后) ==========
// 对方工作实现 NotRecoil:
//   AOB  48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC 30 0F 29 74 24 20
//   命中处写 5 字节: C3 90 90 90 90  (ret + nop*4)
// 特征码是后坐力函数序言:
//   48 89 5C 24 ??        mov [rsp+??], rbx
//   48 89 74 24 ??        mov [rsp+??], rsi
//   57                    push rdi
//   48 83 EC 30           sub rsp, 30h
//   0F 29 74 24 20        movaps [rsp+20h], xmm6
#define SIG_武器无后 "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC 30 0F 29 74 24 20"
// ========== 准星不晃(用于函数准星不晃) ==========
#define SIG_准星不晃 "F3 0F 51 C2 EB ?? 0F 28 C2 E8 ?? ?? ?? ?? 80 7C 24"
// ========== 两枪秒杀(用于函数两枪秒杀) ==========
#define SIG_两枪秒杀 "44 3B E8 41 0F 4F C5"
// ========== 怪物跟随(用于函数怪物跟随) ==========
#define SIG_怪物跟随 "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 3B 15 ?? ?? ?? ?? 4D 8B F0"
// ========== 无限兴奋(用于函数无限兴奋) ==========
#define SIG_无限兴奋 "89 54 CF ?? 89 0C D7 41 C7 40 04 FF FF FF FF 48 8D"
// ========== 街机连击(用于函数街机连击) ==========
#define SIG_街机连击 "75 ?? 8D 42 ?? BA ?? ?? ?? ?? 89 81 ?? ?? ?? ??"
// ========== 街机回合(用于函数街机回合) ==========
#define SIG_街机回合 "74 ?? 32 ?? EB ?? B0 ?? 45 ?? ?? 44 38 AC ?? ?? ?? ?? ??"
// ========== 街机时间(用于函数街机时间) ==========
#define SIG_街机时间 "F3 41 0F ?? ?? 49 8B 84 CE ?? ?? ?? ?? 8B ?? ??"
// ========== 坐标游戏(用于函数坐标游戏) ==========
#define SIG_坐标游戏 "0F 82 ?? ?? ?? ?? F3 44 0F ?? ?? ?? F3 0F 10 ?? ?? 41 0F 28 C0 F3 0F 5C C7"
// ========== 迷你游戏(用于函数迷你游戏) ==========
#define SIG_迷你游戏 "0F 82 ?? ?? ?? ?? F3 44 0F ?? ?? ?? F3 0F ?? ?? ?? 41 0F ?? ??"
// ========== 管道游戏(用于函数管道游戏) ==========
#define SIG_管道游戏 "0F 2F ?? 48 89 44 ?? ?? 76 ?? F3"
// ========== 消除伤害(用于函数消除伤害) ==========
#define SIG_消除伤害 "4C 8B DC 55 53 41 54 41 55 41 56 49 8D 6B 88"
// ========== 地图资源(共6个特征码, 用于函数地图资源) ==========
#define SIG_地图1 "45 0F ?? ?? ?? F3 41 0F 59 ?? ?? ?? ?? ?? 41 80 BC 24 ?? ?? ?? ?? ?? F2 45 0F 10 24 24"
#define SIG_地图2 "0F 85 ?? ?? ?? ?? F3 41 0F 10 ?? ?? ?? ?? ?? 4C 8B ?? ?? ??"
#define SIG_地图3 "0F 84 ?? ?? ?? ?? 83 7C 24 ?? ?? 0F 83"
#define SIG_地图4 "75 ?? 41 80 BF ?? ?? ?? ?? ?? 0F 85"
#define SIG_地图5 "0F 85 ?? ?? ?? ?? 48 8B 44 24 ?? 80 ?? ?? 0F"
#define SIG_地图6 "0F 85 ?? ?? ?? ?? 48 8D BE ?? ?? ?? ?? 41 0F 28 CE"
// ========== 无限弹夹(共3个特征码, 用于函数无限弹夹) ==========
#define SIG_榴弹手枪弹夹 "89 1C 88 48 8B 46 ?? 4C 8D ?? 88"
#define SIG_主武器弹夹 "42 83 2C 81 01 48 8B 45 ?? 48 8B 0C D0 48 8B 45 ?? 8B 49 ?? 4E 8D 04 80"
#define SIG_镰刀激光弹夹 "42 83 2C 81 01 49 8B 46 ?? 48 8B 0C D0 49 8B 46 ?? "
// ========== 无限补给(用于函数无限补给) ==========
#define SIG_无限补给 "0F 86 ?? ?? ?? ?? 0F 29 ?? ?? F3 0F 10 3D ?? ?? ?? ??"
// ========== 超级霸体(用于函数超级霸体) ==========
// 对方工作实现 NotRagdoll (UI「人物霸体」):
//   AOB  40 57 48 83 EC ?? 3B 15 ?? ?? ?? ?? 41 8B F8 4C 89 7C 24
//   命中处写 6 字节: B8 01 00 00 00 C3  (mov eax,1; ret)
// 特征码是受击/布娃娃判定函数序言, 直接返回 1 跳过击倒。
#define SIG_超级霸体 "40 57 48 83 EC ?? 3B 15 ?? ?? ?? ?? 41 8B F8 4C 89 7C 24"
// ========== 移除减速(用于函数移除减速) ==========
#define SIG_移除减速 "45 0F B6 F0 4C 8B 15 ?? ?? ?? ?? 75 07 B8 FF FF FF FF EB 7D 45 8B 8A ?? ?? ?? ?? 45 33 C0 48 89 5C 24 10 41 8B 9A ?? ?? ?? ?? 48 89 6C 24 18 0F AF DA 41 8D 69 FF 48 89 74 24 20 48 89 7C 24 28 45 85 C9 74 33 49 8B BA ?? ?? ?? ?? 41 8B B2 ?? ?? ?? ?? 0F 1F 44 00 00 8B C5 41 8D 0C 18 48 23 C8 8B 04 CF 4C 8D 1C CF 3B C6 74 39 3B C2 74 39 41 FF C0 45 3B C1 72 E0"
// ========== 移动射击(用于函数移动射击) ==========
// ShootState (hd_dump): bts rax,37; and rax,-2  — NOP 前 5 字节
#define SIG_移动射击 "48 0F BA E8 37 48 83 E0 FE"
// ========== 坠落无伤(用于函数坠落无伤) ==========
// 坠落无伤: lea rbp,[r11+disp]; sub rsp,imm32; xor cookie。disp/栈大小随版本变, 从指令现读。
#define SIG_坠落无伤 "49 8D AB ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4"
#define SIG_超级射速 "E8 ?? ?? ?? ?? 41 BE ?? ?? ?? ?? 45 3B ??"
// ========== 无限增援(用于函数无限增援) ==========
#define SIG_无限增援 "F3 0F 10 ?? ?? BA ?? ?? ?? ?? E8 ?? ?? ?? ?? 84 C0 74 08 F3 0F 59 ?? ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 0F 28 C1"
// ========== 无限策略(用于函数无限策略) ==========
// 对方工作实现 StrategyCd:
//   AOB  EB ?? F3 0F 59 0D ?? ?? ?? ?? F3 48 0F 2C C1 48
//   命中 +0x0F 起写 8 字节: 48 31 C0 90 90 90 90 90  (xor rax,rax + nop*5)
// 特征码逐字节:
//   0x00  EB ??                         jmp short
//   0x02  F3 0F 59 0D ?? ?? ?? ??       mulss xmm1,[rip+disp32]
//   0x0A  F3 48 0F 2C C1                cvttss2si rax,xmm1   ; 冷却 float -> int
//   0x0F  48 ...                        下一条(REX.W)        ; patch 点, 清 rax
#define SIG_无限策略 "EB ?? F3 0F 59 0D ?? ?? ?? ?? F3 48 0F 2C C1 48"
// 无次数限制 (hd_dump StrategyNumber):
//   AOB  41 FF C8 44 89 84 DE ?? ?? ?? ?? 41 8B 17
//   命中处 3 字节: 41 FF C8 = dec r8d  (写回使用次数前先减 1)
//   开 = nop * 3, 次数不再递减
#define SIG_无次数限制 "41 FF C8 44 89 84 DE ?? ?? ?? ?? 41 8B 17"
// 指令球无碰撞 (hd_dump StrategyCollision):
//   AOB  0F B6 80 ?? ?? ?? ?? 88 44 24 41
//   原指令 7 字节: movzx eax, byte [rax+disp32]  (读碰撞类型)
//   开 = 48 31 C0 90 90 90 90  (xor rax,rax + nop*4, 碰撞类型强制 0)
#define SIG_指令球无碰撞 "0F B6 80 ?? ?? ?? ?? 88 44 24 41"
// ========== 解锁装备(用于函数解锁装备) ==========
#define SIG_解锁装备 "48 83 EC 08 44 8B 49 04 45 33 C0 8B 01"
// ========== 解锁武器(用于函数解锁武器) ==========
#define SIG_解锁武器 "83 B9 ?? ?? ?? ?? 07 76 2B 85 D2 74 27 44 8B 89 ?? ?? ?? ?? 45 33 C0 45 85 C9 74 18 48 8D 81 ?? ?? ?? ?? 39 50 04 74 0F 41 FF C0 48 83 C0 18 45 3B C1 72 EF 32 C0 C3 8B 00 48 69 C8"
// ========== 解锁策略(用于函数解锁策略) ==========
#define SIG_解锁策略 "48 89 5C 24 08 48 8B D9 85"
// ========== 解锁其他(用于函数解锁其他) ==========
#define SIG_解锁其他1 "42 8B 84 11 ?? ?? ?? ?? 85 ?? 74 ?? 83 C0 ??"
#define SIG_解锁其他2 "8B 8C 01 ?? ?? ?? ?? 83 C1 ?? F7 C1 ?? ?? ?? ?? 75"
#define SIG_解锁其他3 "8B 84 19 ?? ?? ?? ?? 83 C0 ?? A9 ?? ?? ?? ?? 75 ?? FF 87 ?? ?? ?? ??"
// ========== 无需换弹(共3个特征码, 用于函数无需换弹) ==========
// 2026-08-24 按用户新 CT 表更新: aobscanmodule(ReloadDDFind, ...) + define(ReloadDD, ReloadDDFind+$16)
// 末尾补上 44 89 74 01, 让 patch 点落在特征码之内、自带校验锚点;
// 原特征码只到 "49 8B 42 ?? 44" 为止, patch 点在特征码之外。
// 注: 实测 patch 点是 +0x10 而非 CT 写的 +$16 —— 逐字节解码:
//   0x00 48 8D 04 52 / 0x04 48 8D 0C 85+disp32 / 0x0C 49 8B 42+disp8
//   0x10 44 89 74 01+disp8 = mov [rcx+rax+disp8],r14d  <- 要 nop 5 的写入指令
// 特征码总长 20 字节(0x00~0x13), 0x16 已越过尾部。详见 游戏功能函数.h 无需换弹()。
#define SIG_换弹重载 "48 8D 04 52 48 8D 0C 85 ?? ?? ?? ?? 49 8B 42 ?? 44 89 74 01"
#define SIG_换弹跳过 "48 89 4C 24 ?? 53 55 56 57 41 55 41 57 48 83 EC"
#define SIG_换弹去减 "FF 0F 83 FE ?? 0F"
// ========== 策略固定(用于函数策略固定) ==========
#define SIG_策略固定 "44 8B 6F ?? 48 89 7C 24 ??"
// ========== 炮台常在(用于函数炮台常在) ==========
#define SIG_炮台常在 "F3 0F 11 44 C8 04 0F 82 ?? ?? ?? ?? 8B 5A 08 8B 3D ?? ?? ?? ?? 3B DF"
// ========== 无限机炮(用于函数无限机炮) ==========
#define SIG_无限机炮 "45 89 74 10 ?? 41 BA ?? ?? ?? ?? 4D 8B 41 ?? 49 83 C0 ?? EB ??"
// ========== 破解地堡(用于函数破解地堡) ==========
#define SIG_破解地堡 "41 B8 01 00 00 00 4C 8B 11 8B CA 49 D3 E0"
// ========== 天气变好1(用于函数天气变好) ==========
#define SIG_天气变好1 "4C 8B DC 55 56 49 8D AB ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 45 0F 29 A3 ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4"
// ========== 天气变好2(用于函数天气变好) ==========//特征码未搜到
#define SIG_天气变好2 "48 89 5C 24 08 48 89 7C 24 10 4C 89"
// ========== 无需策略(用于函数无需策略) ==========
#define SIG_无需策略 "0F 84 ?? ?? ?? ?? 8B 1D ?? ?? ?? ?? 48 89 B4 24"
// ========== 无限强化(用于函数无限强化, 取第一个匹配) ==========
#define SIG_无限强化 "F3 0F 10 ?? ?? BA ?? ?? ?? ?? E8 ?? ?? ?? ?? 84 ?? 74 ?? F3 0F 59 ?? ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 0F 28 ??"
// ========== 减少仇恨(用于函数减少仇恨) ==========
#define SIG_减少仇恨 "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 48 89 7C 24 ?? 41 56 3B 15 ?? ?? ?? ?? 4D 8B F0"
// ========== 敌人感知(用于函数敌人感知) ==========
#define SIG_敌人感知 "F3 0F 59 00 F3 0F 11 44 DF ?? F3"
// ========== 喷射背包(用于函数喷射背包) ==========
#define SIG_喷射背包1 "89 ?? B9 83 FD ?? 75 ?? 8B"
#define SIG_喷射背包2 "F3 0F 11 14 BB"
// ========== 喷气背包(用于函数喷气背包) ==========
#define SIG_喷气背包 "F3 0F 5F C1 F3 0F 11 04 8A FF C0"
// ========== 无限护罩(用于函数无限护罩) ==========
#define SIG_无限护罩 "F3 41 0F 5C CE F3 43 0F 11 4C"
#define SIG_护罩冷却时间 "F3 41 0F 5C CE F3 43"
#define SIG_护盾能量 "F3 42 0F 11 54 B0"
// ========== 轨道炮台(用于函数轨道炮台) ==========
#define SIG_轨道炮台 "F3 0F 11 04 F7"
// ========== 永不过热(用于函数永不过热) ==========
// 由旧的「镰刀不热」+「激光不热」合并而来。手法也换了: 旧版 NOP 掉 6 字节的
// movss 写热量指令; 新版只改 1 字节, 把过热判定的 jb(72) 改成 jmp(EB) —— 不破坏
// 数据流, 更稳。两条各自的 72 在特征码里的位置见下方注释。
//   长枪(镰刀等): 0F 2F 77 60 | 72 ?? | ...   → +4 处那个 72
#define SIG_永不过热_长枪 "0F 2F 77 60 72 ?? 48 8B 46 58 C6 44 A8 08 01"
//   短枪(激光手枪等): F3 0F 10 44 F8 04 0F 2F 01 | 72 ?? | ... → +9 处那个 72
#define SIG_永不过热_短枪 "F3 0F 10 44 F8 04 0F 2F 01 72 ?? 48 8B 43 38 48 8B CE"
#define OFF_永不过热_长枪 4
#define OFF_永不过热_短枪 9
// ========== 炮台不热(用于函数炮台不热) ==========
#define SIG_炮台不热 "F3 0F 11 ?? ?? ?? 0F 82 ?? ?? ?? ?? 8B 5A ?? 8B 3D ?? ?? ?? ?? 3B DF"
// ========== 榴弹手枪(用于函数榴弹手枪) ==========
// DeputyGernadeMagazine (hd_dump): lea rcx,[rdx+rdx*4]; mov ebx,[rax+rcx*4]; sub ebx,[rbp+5C]; mov [rax+rcx*4],ebx
// patch 点 = 命中+7 的 2B 5D 5C (sub ebx,[rbp+5C]), 4 NOP, 次数不再减
#define SIG_榴弹手枪 "48 8D 0C 92 8B 1C 88 2B 5D 5C 89 1C 88"
// ========== 无需蓄力(用于函数榴弹手枪) ==========
#define SIG_无需蓄力 "F3 43 0F 10 44 F7 04 41 0F 2F C2"
// ========== 人物信息(用于状态信息手枪) ==========
// 2026-09 活体核实: mulss xmm0,[rbp+4] ; addss xmm7,xmm0 ; xorps xmm0,xmm0 ; psrldq xmm0,8
// 旧 SIG "F3 0F 59 ?? ?? F3 0F ?? ?? 0F 57 ?? 66" 会扫到别的 mulss, 新版固定 rbp+4。
// 命中后 trampoline 把 rbp 写入 g_人物状态存值 (结构基址在 rbp)。
#define SIG_人物状态 "F3 0F 59 45 04 F3 0F 58 F8 0F 57 C0 66"
// ========== 健康组件(用于函数健康组件) ==========
// FindHealthComponentByHashId。调用: __fastcall(void* param={u64 hash,i32 pad}) -> 组件地址
// 函数头随版本变, 整段旧 AOB 会失效。条目大小 imul rax,rax,0x5650 在 game.dll 唯一
// (game.dll+507920 一带), 扫到后再往回找 sub rsp,28 / mov r10,rcx 作为入口。
// 区内布局见 生命区域基址(): 默认区 +0x40, 数组 +0x208 步长 0x228, 元素伤害 +0x53FC。
#define SIG_健康组件 "48 69 C0 50 56 00 00"
#define SIG_添加样本 "8B 4B ?? 48 8D 04 ?? ?? ?? ?? ?? 48"
#define SIG_样本限制 "44 8B C5 4C 8B 89 ?? ?? ?? ?? 48 8B CB 41 FF 91 ?? ?? ?? ?? 41 FF C7"
#define SIG_超级结算 "F3 41 0F 10 94 F4 ?? ?? ?? ?? 4C 8B 81"
#define SIG_主线任务 "45 8B 4A ?? 49 8D 8E ?? ?? ?? ?? 41 8B D4"
#define SIG_支线任务 "48 89 5C 24 ?? 48 89 7C 24 ?? 39 44 3B ??"
#define SIG_呼叫飞机 "BA ?? ?? ?? ?? F3 0F 11 04 01 48 8B 46 ?? 4C 8B 46 ??"
#define SIG_修改空投 "4C 8D ?? ??  4C 8B ?? 8B ?? 48 ?? ?? 8B ?? E8 ?? ?? ?? ?? 8B CB E8 ?? ?? ?? ?? 48 8B 75 C8"
#define SIG_策略呼叫时间 "F3 0F 11 04 06 "
// 无视干扰(机器人) — 用户 2026-08-24 新 CT 表 JammerBypassFind, 一比一移植:
//   aobscanmodule(JammerBypassFind, game.dll, 4D 8B 3C C7 4C 89 7C 24 ? 41 F6 47 ? ? 0F 84)
// 16 字节, +0xE 落在 pattern 自带的 0F 84 上(je rel32), 自带校验锚点; 旧特征码只有 14 字节,
// +0xE 已超出 pattern 尾部, 且前缀 4D 8B ?? ?? 过于宽松, 容易命中错误位置。
#define SIG_机器人干扰 "4D 8B 3C C7 4C 89 7C 24 ?? 41 F6 47 ?? ?? 0F 84"
#define SIG_光能干扰 "48 ?? ?? ?? 41 80 ?? ?? ?? 0F 84 ?? ?? ?? ?? 48 ?? ?? E8 ?? ?? ?? ?? 83 7C ?? ?? ??"

#define SIG_蓝币上限对比 "48 8B 05 ?? ?? ?? ?? 83 B8 ?? ?? ?? ?? 04 75 78 39 98 ?? ?? ?? ??"
#define SIG_蓝币拾取上限 "48 8B 15 ?? ?? ?? ?? 0F 57 C0 41 88 43 AC 49 8B F9 41 8B F0 41 0F 11 43 88 41 0F 11 43 98"
#define SIG_近战攻速 "F3 0F 11 44 3B ?? F3 0F 59 C7 F3 0F 5A C0"
// 2026-08-24 按用户新 CT 表更新 (notraitor_scan, 标注 Unique):
//   aobscanmodule(notraitor_scan, game.dll, 45 84 F6 0F 84 ?? ?? ?? ?? 80 7E 02 00 0F 85 ?? ?? ?? ?? F3 0F 10 46 04)
//   define(notraitor, notraitor_scan+3)   -> patch 点在 +3 处的 0F 84
// 旧特征码 "0F 84 ?? ?? ?? ?? 80 7F ?? ?? 0F 85 ?? ?? ?? ?? 83 BF" 是从 0F 84 本身起算(偏移0),
// 且第二段基址是 rdi (80 7F); 新版已改成 rsi (80 7E 02 00), 故旧特征码在本版本命中不到。
#define SIG_地图边界 "45 84 F6 0F 84 ?? ?? ?? ?? 80 7E 02 00 0F 85 ?? ?? ?? ?? F3 0F 10 46 04"
#define SIG_无需蓄力 "F3 43 0F 10 44 F7 04 41 0F 2F C2"
#define SIG_快速卧倒 "F3 45 0F 11 5E ?? E9"
#define SIG_炮台无敌 "89 41 ?? 80 7D 81 ?? 74 06"
#define SIG_地雷编辑 "48 89 5C 24 ?? 48 89 6C 24 ?? 41 56 48 83 EC ?? 8B 41 ?? 4C"
#define SIG_跳跃背包时间1 "89 ? B9 83 FD ?? 75 ?? 8B"
#define SIG_跳跃背包时间2 "F3 0F 11 14 BB"
#define SIG_跳跃背包无限时间 "41 0F 2F 45 ?? 77 ?? 48"
#define SIG_哨站任务 "0F B6 ?? ?? ?? 38 94 ?? ?? ?? ???? 0F 84 ?? ?? ?? ?? 88 94 37 ?? ?? ?? ??"
#define SIG_强制降落悬浮背包 "77 ?? 48 8B 44 24 ? 48 8B 4C 24 ?? 44 38"
#define SIG_显示哨站 "48 C1 E? ?? 48 03 ?? ?? 41 80 BB ?? ?? ?? ?? 00 0F 84 ?? ?? ?? ?? 80 78 39 00"
#define SIG_手动控制悬浮背包 "76 ?? ?? ?? ?? ?? ?? ?? ?? 48 8B 44 ?? ?? 48 8B 4C ?? ?? 44 38"
#define SIG_入侵模式 "4D ?? ?? 45 89 28 48"
#define SIG_提取时间 "F3 0F 5C ?? BA ?? ?? ?? ?? F3 0F 11 04 01"
#define SIG_人物无敌1 "41 8B 47 ?? 4C 8B 7C ?? ?? 4C 8B 74 ?? ?? 48 8B 7C ?? ?? 48 8B 74 ?? ?? 48 8B 6C ?? ?? 48 8B 5C ?? ??"
#define SIG_人物无敌2 "45 89 24 06 48 8B 45 38 4C 8B 45 50 4D 03 C6"
#define SIG_无限时间 "F3 43 0F 11 84 AE ?? ?? ?? ?? 75 2E"
#define SIG_军械修改 "41 8B 44 24 ?? 41 3B 47 ?? 0F 84 ?? ?? ?? ?? 41 89 47 ??"
#define SIG_头盔修改 "41 8B 44 24 ?? 3B C1 0F 84 ?? ?? ?? ?? 48 8B 1D ?? ?? ?? ??"
#define SIG_盔甲修改 "41 8B 44 24 ?? 3B C1 0F 84 ?? ?? ?? ?? 45 8B 4A ??"
#define SIG_披风修改 "41 8B 4F ?? 41 8B 44 24 ?? 48 89 BC 24 ?? ?? ?? ?? 3B C1"
//F3 0F 11 04 ? ? 48 8B 47 ? ? 4C 8B 47 ? ? 4C 03 ? ? 4A 8B ? ? ? ?
#define SIG_策略秒到 "BA ?? ?? ?? ?? F3 0F 11 04 07 48 8B 46 60 4C 8B 46 ??"
#define SIG_策略秒到2 "48 03 48 ?? 48 89 8C DE ?? ?? ?? ?? 8B 8C DE ?? ?? ?? ??"
#define SIG_清空炮台 "0F 82 ?? ?? ?? ?? 8B 5A ?? 8B 3D"
#define SIG_生命恢复 "48 03 ?? 8B 14 ?? E9 ?? ?? ?? ?? C1 EA ?? 66 0F 6E ?? 0F 5B C0"
#define SIG_护甲穿透 "0F B7 40 0C 66 89 47"
// 2026版: 命中 game.dll+6A70D6, 寄存器由 xmm13 变为 xmm11 (ModRM AC→9C); 带尾部 mov [rsp+68],eax 保证唯一
//   (通配版 "F2 44 0F 10 ?? 02 ?? ?? ?? ?? 8B 84 02" 有 3 处命中, +7ED657/+AA8267 是实体位置解析/追踪状态机, 不是落点)
#define SIG_策略移位 "F2 44 0F 10 9C 02 E0 02 00 00 8B 84 02 E8 02 00 00 89 44 24"
#define SIG_连杀奖励 "89 B7 ?? ?? ?? ?? C7 87 ?? ?? ?? ?? ?? ?? ?? ?? 83 FE ?? 7C ?? BA"
#define SIG_FOV "F3 0F 5E 80 ?? ?? ?? ?? F3 0F 59 D8 F3 0F 59 D0 F3 0F 59 C8 F3"
#define SIG_撤离模组 "FF 44 01 ?? 4D 8B 43 ?? 49"
#define SIG_高价值资产 "F3 0F 58 C1 F3 41 0F 11 ?? ?? ?? ?? ?? 81 78 ?? ?? ?? ?? 00 0F 84 ?? ?? ?? ?? 48 8B 05"
#define SIG_修改子弹 "48 8B ?? ?? 48 8D ?? ?? F3 0F 10 85 ?? ?? ?? ?? F3 0F 10 8D ?? ?? ?? ??"


#define SIG_武器舒适 "F3 0F 10 ?? ?? ?? ?? ?? 48 ?? ?? 0F 29 B4 ?? ?? ?? ?? ?? ??"
#define SIG_无限电锯1 "73 ?? F3 0F ?? ?? 41 0F ?? ?? 76 ??"
#define SIG_无限电锯2 "76 ?? 41 FF ?? 48 83 ?? ?? 44 3B"
// 2026版命中 game.dll+77EDB0: movss xmm0,[rbx+rdi*8+0C]; comiss xmm0,[rax+94]; setae al (补丁点 +0x0D)
#define SIG_星体蓄力 "F3 0F 10 44 FB ?? 0F 2F 80 ?? ?? ?? ?? 0F 93 C0"
#define SIG_击杀任务 "F3 0F 11 54 01 ?? 48 83 C1"
// AnnihilateTask (hd_dump): movss xmm6,[rdx+r8+24]
#define SIG_击杀任务2 "F3 42 0F 10 74 02 24"
#define SIG_强化怪物 "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 48 89 7C 24 ?? 41 54 41 56 41 57 48 83 EC ?? 45 0F ?? ?? 41 8B D8 8B FA"

#define SIG_合并任务1 "44 8B AC 24 ?? ?? ?? ?? 74 ?? FF C0 48 83 C1 ??"
#define SIG_合并任务2 "41 8B C7 44 89 6A ?? C7 42 38 ?? ?? ?? ?? C7 42 48 ?? ?? ?? ??"       
#define SIG_合并任务ID "90 00 00 00 90 ?? ?? ?? ?? A8 00 00 00 89 42 ?? 8B 84 24 ?? ?? ?? ?? 89 42 ??"
#define SIG_合并任务种子 "78 56 34 ?? 90 90 74 ?? FF ?? 48 83 C1 ?? 83 F8 ?? 72 ?? EB ??"


//背包 1   48 8B ? ? ? ? ? ? ? ? ? ? 48 ? ? ? ? ? ? ? ? ? ? C3 CC CC CC CC CC CC CC CC CC CC CC 48 83 EC 28 4C 8B D1 48 85 C9 75 ? ? 33 C0 48 83 C4 28 C3 8B 41 08 3B ? ? ? ? ? ? ? ? ? ? 0F 84 ? ? ? ? ? ? ? ? 4C 8B ? ? ? ? ? ? ? ? ? ? 45 33 C0 48 89 5C 24 30 48 89 6C 24 38 48 89 74 24 40 45 8B 4B 68 41 8B 5B 70 0F AF D8 48 89 7C 24 20 41 8D 69 FF 45 85 C9 74 ? ? 49 8B 7B 60 41 8B 73 6C 0F 1F 40 00 8B CD 41 8D 14 18 48 23 D1 48 8D 0C D7 8B 14 D7 3B D6    第 11 个 CCCCCCCCCCCCCCCCCCCC 下面
//背包 2   48 8B ? ? ? ? ? ? ? ? ? ? 48 ? ? ? ? ? ? ? ? ? ? C3 CC CC CC CC CC CC CC CC CC CC CC 48 83 EC 28 4C 8B D1 48 85 C9 75 ? ? 33 C0 48 83 C4 28 C3 8B 41 08 3B ? ? ? ? ? ? ? ? ? ? 0F 84 ? ? ? ? ? ? ? ? 4C 8B ? ? ? ? ? ? ? ? ? ? 45 33 C0 48 89 5C 24 30 48 89 6C 24 38 48 89 74 24 40 45 8B 4B 68 41 8B 5B 70 0F AF D8 48 89 7C 24 20 41 8D 69 FF 45 85 C9 74 ? ? 49 8B 7B 60 41 8B 73 6C 0F 1F 40 00 8B CD 41 8D 14 18 48 23 D1 48 8D 0C D7 8B 14 D7 3B D6    第 8 个 CCCCCCCCCCCCCCCCCCCC 下面

#define SIG_背包属性1 "48 8B ?? ?? ?? ?? ?? 48 ?? ?? ?? ?? ?? C3 CC CC CC CC CC CC CC CC CC CC CC 48 83 EC 28 4C 8B D1 48 85 C9 75 ?? 33 C0 48 83 C4 28 C3 8B 41 08 3B ?? ?? ?? ?? ?? 0F 84 ?? ?? ?? ?? 4C 8B ?? ?? ?? ?? ?? 45 33 C0 48 89 5C 24 30 48 89 6C 24 38 48 89 74 24 40 45 8B 4B 68 41 8B 5B 70 0F AF D8 48 89 7C 24 20 41 8D 69 FF 45 85 C9 74 ?? 49 8B 7B 60 41 8B 73 6C 0F 1F 40 00 8B CD 41 8D 14 18 48 23 D1 48 8D 0C D7 8B 14 D7 3B D6"
#define SIG_背包属性2 "48 8B ?? ?? ?? ?? ?? 48 ?? ?? ?? ?? ?? C3 CC CC CC CC CC CC CC CC CC CC CC 48 83 EC 28 4C 8B D1 48 85 C9 75 ?? 33 C0 48 83 C4 28 C3 8B 41 08 3B ?? ?? ?? ?? ?? 0F 84 ?? ?? ?? ?? 4C 8B ?? ?? ?? ?? ?? 45 33 C0 48 89 5C 24 30 48 89 6C 24 38 48 89 74 24 40 45 8B 4B 68 41 8B 5B 70 0F AF D8 48 89 7C 24 20 41 8D 69 FF 45 85 C9 74 ?? 49 8B 7B 60 41 8B 73 6C 0F 1F 40 00 8B CD 41 8D 14 18 48 23 D1 48 8D 0C D7 8B 14 D7 3B D6"


#define SIG_支援射速 "F3 0F 59 40 08 48 8B 86 ?? ?? ?? ?? F3 0F 11 44 A8 04"

#define SIG_无限G50 "77 0F BA ?? ?? ?? ?? E8 ?? ?? ?? ?? E9 ?? ?? ?? ?? F3 0F 10 1D ?? ?? ?? ??"
#define SIG_策略数量 "4C 8D 85 ?? ?? ?? ?? 0F 29 85 ?? ?? ?? ?? 48 8D ?? ?? 0F 10 "
#define SIG_地狱炸弹时间 "0F 28 CA 0F 28 E2 0F 2F F9"
#define SIG_瞬间引爆 "F3 0F 11 56 ?? ?? ?? ?? ?? ?? ?? 0F 2F"
#define SIG_当前弹夹 "8B 90 ?? ?? ?? ?? 85 D2 75 06 8B 90 ?? ?? ?? ?? 44 0F B6 88 ?? ?? ?? ?? 41 83 FF FF 41 0F 45 D7 45"
#define SIG_当前换弹模式 "48 89 44 ?? ?? 44 38 ?? ?? 0F 85 ?? ?? ?? ?? 3B ?? 74 ?? 45 8B ?? ??"
#define SIG_移除弹夹上限 "8B ?? 3B ?? 7F ?? 41 ?? ?? 8B ?? 41 ?? ?? ?? 89 3E"
#define SIG_充能武器属性 "F3 45 0F ?? ?? ?? F3 45 0F ?? ?? ?? F3 45 0F ?? ?? ?? 76 ?? 48 8B 74 ?? ??"
#define SIG_支援武器属性 "0F 10 00 0F ?? 48 10 48 8D 80 ?? ?? ?? ?? 0F 11 41 ?? 0F 10 40 ?? 0F 11 49 ?? 0F 10 48 ?? 0F 11 41 ?? 0F 10 40 ?? 0F 11 49 ?? 0F 10 48 ?? 0F 11 41 ?? 0F 10 40 ?? 0F 11 49 ?? 0F 10 48 ?? 0F 11 41 ?? 0F 11 49 ?? 48 83 EA ?? 75 ?? 0F 10 00 48 8B BE"
#define SIG_加强难度 "4D 8B ?? 4C 89 44 ?? ?? 48 8B ?? 48 8B ?? ?? ?? ?? ?? 48 8B ?? ?? ?? ?? ?? 48 39 ?? ?? ?? ?? ?? "
#define SIG_无限传送 "F3 0F 5C C8 0F 28 C7 F3 0F 5F C1"
#define SIG_传送包距离 "F3 45 0F 10 ?? ?? 8B 40 ?? F2 0F 11 44 24 ??"
// ========== 玩家投掷 ==========
#define SIG_玩家投掷 "8B 58 68 BA 26 96 FA F6"
#define 偏移_玩家投掷 0x9A2E6E

// 无限刺激 — 用户 2026-08-26 新 CT 表 InfStim, 一比一移植:
//   aobscanmodule(InfStim, game.dll, 45 89 7C C4 04 48 8B 84 24 B0 00 00 00 8B 0D)  //unique
//   [ENABLE] nop 5 / [DISABLE] db 45 89 7C C4 04
// patch 点就是特征码起点(偏移0), 前 5 字节 45 89 7C C4 04 = mov [r12+rax*8+04],r15d,
// 即写回刺激剂计数的指令, nop 掉它计数就不减。
// 旧特征码 "FF CA 41 89 54 ?? ?? 41" (dec edx; mov [r9+..],edx) 是完全不同的指令序列,
// 且只备份/nop 2 字节; 新版编译成 r12+rax*8 寻址的 5 字节指令, 旧特征码在本版本命中不到。
#define SIG_无限刺激 "45 89 7C C4 04 48 8B 84 24 B0 00 00 00 8B 0D"

// 单人载具: mov ecx,[r12+08]; mov r13d,edx; mov [rsp+34],ecx; mov [r12+08],eax
// hook 点 = +5850AB, 拦截写入 [r12+08], 当类型(r9)∈{0x1A,0x29}时强制为4
// SeaterState (hd_dump): mov ecx,[r12+8]; mov r13d,edx
#define SIG_单人载具 "41 8B 4C 24 08 44 8B EA 89 4C 24 ?? 41 89 44 24"

uintptr_t base;
DWORD size;


#define SIG_地址 "85 C9 75 ? 48 8D 05 ? ? ? ? C3 8B C1 48 8D 0D ? ? ? ? 48 8B 04 C1 C3"

#define 偏移_策略修改地址 ([]() -> uintptr_t { uintptr_t a = PatternScan((uintptr_t)GetModuleHandleA("game.dll"), 0xFFFFFF, SIG_地址, 0); if (!a) return 0; uintptr_t lea_ins = a + 0xE; int32_t offset = *(int32_t*)(lea_ins + 3); uintptr_t abs_addr = lea_ins + 7 + offset; return abs_addr - (uintptr_t)GetModuleHandleA("game.dll"); }())

// 子弹编辑各表: 不再用 SIG_地址 的第 N 次命中 (更新后顺序会漂)。
// 对方 DLL 用调用点唯一 AOB, lea rcx/rdx/r9/r15,[rip+table]; mov r?,[r?+idx*8]
// 这里按标准 RIP 相对算出表头 (lea+7+disp), 保持 table[id] 索引, 不加对方内部的 +8。
#define SIG_伤害表 "48 8D 0D ?? ?? ?? ?? 48 8B 0C ?? 8B 41 ?? 0F 57 C0"
#define SIG_弹道表 "41 8B C4 48 8D 0D ?? ?? ?? ?? 48 8B 0C C1 48"
#define SIG_弹道表宽 "48 8D 0D ?? ?? ?? ?? 48 8B 0C C1"
#define SIG_爆炸表 "48 8D 15 ?? ?? ?? ?? F3 44 0F 10 25"
#define SIG_弧光表 "4C 8D 0D ?? ?? ?? ?? 4D 8B 0C C1 C6 44 24 ?? 01"
#define SIG_激光表 "4C 8D 3D ?? ?? ?? ?? 4D 8B 3C DF"

static bool 校验弹道表(uintptr_t table)
{
    // 弹道结构 +0 是自身 ID。用几把常见枪的弹道 ID 验证 table[id]->id == id
    static const int kIds[] = { 7, 44, 179, 272, 304 };
    int hits = 0;
    for (int id : kIds)
    {
        uintptr_t p = 安全读指针(table + (uintptr_t)id * 8);
        if (!p) continue;
        uint32_t stored = 0;
        if (!安全读内存(&stored, p, 4)) continue;
        if (stored == (uint32_t)id) hits++;
    }
    return hits >= 2;
}

static uintptr_t 尝试弹道表(uintptr_t table, uintptr_t modBase)
{
    if (!table || !modBase) return 0;
    if (校验弹道表(table)) return table - modBase;
    if (校验弹道表(table + 8)) return (table + 8) - modBase;
    if (校验弹道表(table - 8)) return (table - 8) - modBase;
    return 0;
}

static uintptr_t 解析弹道表RVA()
{
    static uintptr_t off = 0;
    if (off) return off;
    ModuleInfo mod = GetGameModule();
    if (!mod.base || !mod.size) return 0;

    auto 从lea = [&](uintptr_t lea) -> uintptr_t {
        int32_t rel = 0;
        if (!安全读内存(&rel, lea + 3, 4)) return 0;
        return 尝试弹道表(lea + 7 + rel, mod.base);
    };

    // 1) 对方调用点 (mov eax,r12d; lea rcx,[table]; mov rcx,[rcx+rax*8])
    uintptr_t a = PatternScan(mod.base, mod.size, SIG_弹道表, 0);
    if (a) { uintptr_t o = 从lea(a + 3); if (o) { off = o; return off; } }

    // 2) 寄存器变了时的宽特征, 逐个命中校验
    {
        std::vector<uintptr_t> hits = PatternScanAllMatches(mod.base, mod.size, SIG_弹道表宽, 24);
        for (uintptr_t h : hits)
        {
            uintptr_t o = 从lea(h);
            if (o) { off = o; return off; }
        }
    }

    // 3) 退回通用 getter, 用 ID 校验挑出弹道表 (不再写死第 5 次命中)
    for (int i = 0; i < 16; i++)
    {
        a = PatternScan(mod.base, mod.size, SIG_地址, i);
        if (!a) break;
        uintptr_t o = 从lea(a + 0xE);
        if (o) { off = o; return off; }
    }
    return 0;
}

#define 偏移_伤害修改地址 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; ModuleInfo mod = GetGameModule(); if (!mod.base) return 0; uintptr_t a = PatternScan(mod.base, mod.size, SIG_伤害表, 0); if (!a) return 0; int32_t rel = *(int32_t*)(a + 3); off = (a + 7 + rel) - mod.base; return off; }())
#define 偏移_弹道修改地址 (解析弹道表RVA())
#define 偏移_爆炸修改地址 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; ModuleInfo mod = GetGameModule(); if (!mod.base) return 0; uintptr_t a = PatternScan(mod.base, mod.size, SIG_爆炸表, 0); if (!a) return 0; int32_t rel = *(int32_t*)(a + 3); off = (a + 7 + rel) - mod.base; return off; }())
#define 偏移_弧光修改地址 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; ModuleInfo mod = GetGameModule(); if (!mod.base) return 0; uintptr_t a = PatternScan(mod.base, mod.size, SIG_弧光表, 0); if (!a) return 0; int32_t rel = *(int32_t*)(a + 3); off = (a + 7 + rel) - mod.base; return off; }())
#define 偏移_激光修改地址 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; ModuleInfo mod = GetGameModule(); if (!mod.base) return 0; uintptr_t a = PatternScan(mod.base, mod.size, SIG_激光表, 0); if (!a) return 0; int32_t rel = *(int32_t*)(a + 3); off = (a + 7 + rel) - mod.base; return off; }())
#define SIG_状态 "48 63 C1 48 8D 0D ? ? ? ? 48 8B 04 C1 C3 "
// 内联表: imul rax,rcx,0x330; lea rcx,[table]; add rcx,rax  (hd_dump 1.007)
#define SIG_状态内联 "48 69 C1 30 03 00 00 48 8D 0D ?? ?? ?? ?? 48 03 C8"

static uint32_t g_状态表步长 = 8; // 8=指针表 table[id]*8, 其它值=内联数组
// 状态ID最小/状态ID上限/状态记录大小 定义在 全局变量.h (include 顺序在前)。
// 依据: 加载器 sub_7FFB191B0F40 里 memset(table,0,576) → 72 槽; 条目步长 152=0x98。

// 条目 +0 是状态 ID(int32), 不是名字字符串。依据是加载器 sub_7FFB191B0F40 的回填语句:
//     table[*(int*)(base + 152*i)] = base + 152*i
// 它直接拿条目头 4 字节当下标, 所以 table[id] 指向的条目里 +0 必然等于 id。
// 这就是个免费的自校验: 比按名字比 "Fire"/"Blee" 可靠得多(名字根本不在 +0,
// 而且本地化/改版都会动字符串), 也不依赖游戏语言。
static bool 校验状态条目(uintptr_t entry, int 期望id)
{
    if (!合理数据指针(entry)) return false;
    int32_t id = -1;
    if (!安全读内存(&id, entry, 4)) return false;
    return id == 期望id;
}

// 多点取证: 单个条目 +0 碰巧等于下标的概率不低(小整数到处都是), 所以要求
// 1..15 里至少 4 个槽位都自洽。表里允许有空洞(NULL), 空洞不算命中也不算失败。
static bool 校验状态表(uintptr_t table, uint32_t stride)
{
    int 命中 = 0, 矛盾 = 0;
    for (int id = 状态ID最小; id < 16 && id < 状态ID上限; ++id)
    {
        uintptr_t entry = (stride == 8)
            ? 安全读指针(table + (uintptr_t)id * 8)
            : table + (uintptr_t)id * stride;
        if (!合理数据指针(entry)) continue;          // 空洞, 跳过
        if (校验状态条目(entry, id)) ++命中; else ++矛盾;
    }
    return 命中 >= 4 && 矛盾 <= 命中;
}

static uintptr_t 解析状态表RVA()
{
    static uintptr_t off = 0;
    if (off) return off;
    ModuleInfo mod = GetGameModule();
    if (!mod.base || !mod.size) return 0;

    // 失败也要节流: 本函数是 ImGui 绘制里每帧调用的。三段 SIG 都不命中时, 一帧要把
    // 整个 game.dll 全模块扫三遍(其中两段还是 AllMatches), 菜单会掉到个位数帧率,
    // 看起来就像卡死。校验条目依赖游戏资源加载完成, 所以不能一次失败就永久放弃 ——
    // 限定重试次数, 给加载留窗口, 之后停手。
    static int 失败次数 = 0;
    if (失败次数 >= 30) return 0;

    auto 从lea = [&](uintptr_t lea, uint32_t stride) -> uintptr_t {
        int32_t rel = 0;
        if (!安全读内存(&rel, lea + 3, 4)) return 0;
        uintptr_t table = lea + 7 + rel;
        if (!校验状态表(table, stride)) return 0;
        g_状态表步长 = stride;
        return table - mod.base;
    };

    {
        auto hits = PatternScanAllMatches(mod.base, mod.size, SIG_状态, 24);
        for (uintptr_t h : hits)
        {
            uintptr_t o = 从lea(h + 3, 8);
            if (o) { off = o; return off; }
        }
    }
    {
        auto hits = PatternScanAllMatches(mod.base, mod.size, SIG_地址, 24);
        for (uintptr_t h : hits)
        {
            uintptr_t o = 从lea(h + 0xE, 8);
            if (o) { off = o; return off; }
        }
    }
    {
        uintptr_t h = PatternScan(mod.base, mod.size, SIG_状态内联, 0);
        if (h)
        {
            uintptr_t o = 从lea(h + 7, 0x330);
            if (o) { off = o; return off; }
        }
    }
    // 兜底: 上面三段都是"先找访问代码, 再顺 lea 找表"。访问代码一改全都失效。
    // 表本身是 .data 里的一块固定形状: 72 个槽位, 槽 0 为 NULL, 其余非空槽的 +0
    // 等于自身下标。按形状直接扫, 不依赖任何指令编码。校验要求 4 个槽自洽,
    // 撞上无关数据的概率可以忽略。只在前三段都失败时才走到这里, 不影响常规开销。
    {
        for (uintptr_t p = mod.base; p + (uintptr_t)状态ID上限 * 8 <= mod.base + mod.size; p += 8)
        {
            if (安全读指针(p) != 0) continue;             // 槽 0 必须是 NULL
            if (!校验状态表(p, 8)) continue;
            g_状态表步长 = 8;
            off = p - mod.base;
            return off;
        }
    }
    ++失败次数;
    return 0;
}
#define 偏移_状态修改地址 (解析状态表RVA())









#define SIG_武器属性_投掷物 "66 0F 6E 40 04 0F"

#define SIG_武器属性1 "66 0F 6E 50 04"


#define SIG_武器属性2 "66 0F 6E 40 04 0F"
// ========== 武器属性偏移(用于函数武器属性) ==========

#define SIG_当前武器属性 "F3 44 0F 10 ?? ?? E9 ?? ?? ?? ?? 0F 28 ?? E8 ?? ?? ?? ?? F3 0F 10 0D ?? ?? ?? ?? 0F 2F ?? 77 ?? F3 0F 5E F8 F3 0F 5E F0"
// ========== 武器射速偏移(用于函数武器属性) ==========
//  射速1   0F 10 ?? ?? 48 8D ?? ?? ?? ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 
//射速  2   49 8B ?? 48 8D 8D ?? ?? ?? ?? 41 8B ??  下面  lea   nop下面的  lea 地址
// 三叉射速 66 41 0F ?? ?? ?? 0F 5B ?? 41 0F ?? ??
#define SIG_射速1 "0F 10 ?? ?? 48 8D ?? ?? ?? ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10 ?? ?? 0F 29 ?? ?? ?? ?? ?? 0F 10"
// 射速2 2026-09: 旧 "48 8D 4C 24 ?? 41 8D 54 24 ?? 0F 1F 44 00 00" (lea rcx,[rsp+xx] + 5B nop) 0 命中。
// 现址 game.dll: lea rcx,[rbp-80] / lea edx,[r12+2] / 11B nop / lea rcx,[rcx+80]
// 命中点 +0x14 = lea rcx,[rcx+80] (48 8D 89 80 00 00 00)
#define SIG_射速2 "48 8D 4D ?? 41 8D 54 24 02 66 66 66 0F 1F 84 00 00 00 00 00"
#define SIG_射速2_偏移 0x14
#define SIG_三叉射速 "66 41 0F ?? ?? ?? 0F 5B ?? 41 0F ?? ??"

// 射击模式 2026-09-28: 拷贝循环改成了
//   mov rcx,rsi / mov edx,9 / lea rcx,[rcx+80] / movups xmm0,[rax] / lea rax,[rax+80]
// 旧 SIG 还在找 lea rcx,[rbp+??] + nop word, 已经没命中。
// 命中点 +0x0F = movups xmm0,[rax] (后面紧跟 lea rax,[rax+80], 共 10 字节)
#define SIG_射击模式 "48 8B CE BA 09 00 00 00 48 8D 89 80 00 00 00 0F 10 00"
#define SIG_射击模式_偏移 0x0F
#define SIG_轨道编辑 "48 05 ?? ?? ?? ?? 49 03 ?? C3 CC CC 48 89 6C 24 ??"
#define SIG_轨道激光 "BB ?? ?? ?? ?? 49 8B CD E8 ?? ?? ?? ?? C7 44 24 48"
//49 8B ? 48 8B ? E8 ? ? ? ? 0F 10 00    CALL 下面地址
#define SIG_飞鹰编辑器 "49 8B ? 48 8B ? E8 ? ? ? ? 0F 10 00"


#define SIG_炮台检测 "8B 40 08 89 44 D9 0C 48 8B 45 58 8B 4C D8 0C 89 0E 8B 07 48 03 C0"
#define SIG_炮台旋转 "0F 57 E4 F3 0F 59 00 F3 0F 11 44 DF 0C F3 0F 10 48 04 0F 2F E1 76 03 0F 28 C8 F3 0F 59 CA"

// ============================================================
// AOB 特征码 (signature pattern strings, 用于 PatternScan)
// ============================================================

// 挂载改装 - 挂载表特征码
#define SIG_MOUNT_TABLE \
    "E8 ?? ?? ?? ?? 48 85 C0 75 ?? 48 8B 0D ?? ?? ?? ?? " \
    "48 8B 81 ?? ?? ?? ?? 48 05 ?? ?? ?? ?? 0F 10 00 " \
    "48 8D 4C 24 ?? 41 0F 11 03 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 40 ?? 41 0F 11 43 ?? 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 40 ?? 41 0F 11 43 ?? 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 40 ?? 41 0F 11 43 ?? F2 0F 10 48 ?? " \
    "F2 41 0F 11 4B ?? E8 ?? ?? ?? ??"

// 装备编辑 - 库存表特征码
#define SIG_INVENTORY_TABLE \
    "E8 ?? ?? ?? ?? 48 85 C0 75 ?? 48 8B 0D ?? ?? ?? ?? " \
    "48 8B 81 ?? ?? ?? ?? 48 05 ?? ?? ?? ?? 0F 10 00 " \
    "41 0F 11 03 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 40 ?? 41 0F 11 43 ?? 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 40 ?? 41 0F 11 43 ?? 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 40 ?? 41 0F 11 43 ?? 0F 10 48 ?? 41 0F 11 4B ?? " \
    "0F 10 80 ?? ?? ?? ?? 41 0F 11 83 ?? ?? ?? ?? E9"

// 阵营编辑 - overlay(hd_dump) 真正用的 AOB (长度 0x2C):
//   E8 ?? ?? ?? ??  F3 43 0F10 4C 2C ?? 0F 2F 48
//   call FindFactions; movss xmm1,[r12+r13+disp]; comiss xmm1,[rax+...]
// Query{u64 hash, u32 extra=0} (16 字节) -> rax = 84 字节 entry, 不加偏移。
// 旧 SIG 是另一处 movups 拷贝点, 会跟到别的 E8, 导致查找无效。
#define SIG_FACTION_TABLE \
    "E8 ?? ?? ?? ?? F3 43 0F 10 4C 2C ?? 0F 2F 48"
#define SIG_FACTION_TABLE_LOOSE \
    "E8 ?? ?? ?? ?? 48 8B 1D ?? ?? ?? ?? 0F 10 00 43 0F 11 84 2C"

// 轨道轰炸 - 查询函数的调用点: mov rcx,rbx; call 查询函数; test rax,rax; je ...; movups xmm0,[rax]
// 命中后跟随 +0x4 处的 call 位移(总长 0x8)得到查询函数, 再从函数体解析根指针/表偏移/桶数/间距。
// 不能直接匹配函数体的 imul: game.dll 里有一族同形解析器共用 0x438 步长, 会取到别的表。
// hd_dump 1.007: E8 DA FB FF FF; 旧版是 CA FB FF FF。短锚点优先, 再扫宽松调用点。
#define SIG_BOMBARDMENT_CALLSITE \
    "48 8B CB E8 DA FB FF FF"
#define SIG_BOMBARDMENT_CALLSITE_OLD \
    "48 8B CB E8 CA FB FF FF 48 85 C0 0F 84 ?? ?? ?? ?? 0F 10 00"
#define SIG_BOMBARDMENT_CALLSITE_LOOSE \
    "48 8B CB E8 ?? ?? ?? ?? 48 85 C0 0F 84 ?? ?? ?? ?? 0F 10 00"
// 旧: 直接匹配函数体 imul rax,rcx,0x438; add rax,0x260; add rax,r10; ret
#define SIG_BOMBARDMENT_TABLE \
    "48 69 C1 38 04 00 00 48 05 60 02 00 00 49 03 C2 C3"


// 后坐力表 (含散布/摇摆/人体工学) - 调用点: mov [rsp+..],r15; call 查询函数; mov rcx,r11
//   dispLoc=0x9, addTotal=0xD
// 弹头(弹丸)表调用点: 取第二个 E8 的目标。dispLoc=0x9, addTotal=0xD
// 结构 0x30 字节: 弹头ID +0x00 / 射击速度 +0x08 / 实体弹头(u64) +0x28
#define SIG_PROJ_CALLSITE \
    "E8 ?? ?? ?? ?? 48 8B CB E8 ?? ?? ?? ?? 48 8B CB 4C 8B D8"
// 弹夹表调用点: dispLoc=0x4, addTotal=0x8, extra=0x88 (弹夹在武器对象 +0x88)
// 弹夹结构 0x14 字节: 容量/初始/补充/最大/换弹阈值 = +0x00/04/08/0C/10
#define SIG_MAG_CALLSITE \
    "4C 8B E0 E8 ?? ?? ?? ?? 49 8B CB"
#define SIG_RECOIL_CALLSITE \
    "4C 89 BC 24 ?? ?? ?? ?? E8 ?? ?? ?? ?? 49 8B CB 48 89"
// 武器装填表 - 调用点: mov [rcx+rsi*..],edx; mov rcx,rbx; call 查询函数; test rax,rax
//   dispLoc=0x8, addTotal=0xC
#define SIG_RELOAD_CALLSITE \
    "89 54 31 ?? 48 8B CB E8 ?? ?? ?? ?? 48 85 C0"

// 飞鹰轰炸 - 查询函数的调用点: mov rbx,r11; mov rcx,rdx; call 查询函数; movups xmm0,[rax]
// 命中后跟随 +0x7 处的 call 位移(总长 0xB)得到查询函数, 再从函数体解析参数。
// 同 0x98 步长的解析器有四个, 直接匹配函数体会取到别的表。
#define SIG_EAGLE_CALLSITE \
    "49 8B D8 48 8B CA E8 ?? ?? ?? ?? 0F 10 00"
// 旧: 直接匹配函数体 imul ecx,ecx,0x98; add rax,0x120; add rax,r10; ret
#define SIG_EAGLE_TABLE \
      "48 69 C1 98 00 00 00 48 05 40 01 00 00 49 03 C2 C3"
    //"48 69 C1 98 00 00 00 48 05 20 01 00 00 49 03 C2 C3"


// DSS轰炸
// 活体 2026-09: lea r9,[r11+0x3A0]; imul rax,rcx,0x38  (58 槽 × 16 = 0x3A0, 条目仍 0x38)
// 旧 SIG 把 0x160/0x1C 写死, 命中的是鹈鹕/撤离生成表, 不是 DSS 轰炸。
// 数据区偏移从指令立即数现读; 多命中时用条目 (15~60 秒计时 + 生成实体 hash) 校验。
#define SIG_DSS_BOMB_TABLE \
    "4D 8D 8B ?? ?? ?? ?? 48 6B C1 38 4C 03 C8"
// 旧版: "4D 8D 8B 60 01 00 00 48 6B C1 1C 4C 03 C8"  (鹈鹕表)
// 更旧: "4D 8D 8B 60 02 00 00 48 6B C1 38"

// DSS飞鹰 - 函数序言: test rcx; mov rax,[DataManager]; mov r8d,ecx; and r8d,1; xor r9d,r9d; mov r10,[rax+disp32]
// disp32 每个版本都在变, 不再写死 0xF118B8。
#define SIG_DSS_EAGLE_FUNC \
    "48 85 C9 74 ?? 48 8B 05 ?? ?? ?? ?? 44 8B C1 41 83 E0 01 45 33 C9 4C 8B 90 ?? ?? ?? ??"
// DSS飞鹰 - cmp r9d,2; jb ??; resolver with stride=24 (函数尾, 用来回退定位)
#define SIG_DSS_EAGLE_TABLE \
    "41 83 F9 02 72 ?? 33 C0 C3 48 85 C0 74 F8 8B 40 08" \
    "48 8D 04 40 48 8D 40 04 49 8D 04 C2 C3"

// 敌人替换 - TemplateToHashIdFunc 函数尾 (mov rax,r13; 读 cookie; xor rcx,rsp)
#define SIG_模板转Hash "49 8B C5 48 8B 8C 24 ?? ?? ?? ?? 48 33 CC"


#define SIG_护盾修改1 "F3 41 0F ?? ?? ?? 85 ?? F3 0F ?? ?? ?? ?? 0F 57 ?? 0F"
// 该特征码命中 3 处, 必须取第 3 个 (index=2, game.dll+64EB20 的 mov eax,[rax+4C])。
// 前两处 5D8B1E / 5D8CAC 是 mov eax,[rbp+68] (8B 45 68), 与 Hook 2 补丁末尾硬编码的
// 原始指令不符, 挂上去卸载时会改坏代码。扫描处用 SIG_护盾修改2_索引。
#define SIG_护盾修改2 "8B ?? ?? 42 89 ?? ?? ?? 48 8B ?? ?? 42 8B ?? ?? ?? 89 ?? 8B ?? 48 ?? ??"
#define SIG_护盾修改2_索引 2
//48 83 EC ?? 4C 8B D1 48 85 C9 75 07 33 C0 48 83 C4 28 C3 8B 41 08 3B 05 ?? ?? ?? ?? 0F 84 ?? ?? ?? ?? 4C 8B 1D ?? ?? ?? ??  第46个
// 2026版: 函数头 "48 83 EC 28 4C 8B D1 ... 3B 05" 是组件查找模板, 全模块 59 个同款, 不能用头部定位。
// 正确的是 game.dll+50FA40 (被 传送背包添加状态 所在函数 +88DD99 直接调用)。
// 改用唯一尾锚: je; imul rax,rax,278 (背包属性步长); add rax,[r11+A0]; add rsp,28; ret — 命中 +50FAE0,
// 再向上回溯找入口序言 48 83 EC 28 4C 8B D1 (实测距离 0xA0)。
#define SIG_传送背包 "74 ?? 48 69 C0 78 02 00 00 49 03 83 A0 00 00 00 48 83 C4 28 C3"
#define SIG_传送背包添加状态 "45 8B 84 F7 ?? ?? ?? ?? 45 85 ??"
// 星球标签 — 2026-08-26 按用户新 CE 表更新 (示例版本命中 game.dll+103DA7C):
//   +0x00  FF C6                  inc esi
//   +0x02  41 3B B5 148D0700      cmp esi,[r13+00078D14]
//   +0x09  72 A9                  jb  ...                 (循环回边)
//   +0x0B  48 69 FD 30010000      imul rdi,rbp,00000130   <- hook 起点
//   +0x12  48 69 F5 18010000      imul rsi,rbp,00000118
//   +0x19  49 03 FD               add  rdi,r13
// 变量: r13 = 星球表基址, rbp = 当前星球ID (CE 里 mov rcx,r13 / mov edx,ebp 传给
// hd.dll+1727E0, 那函数首条 test edx,edx / je 就是"ID 为 0 不管")。
// 旧特征码 "8B C6 48 6B F8 ?? 49 03 ??" 是同一循环的另一处 (mov eax,esi /
// imul rdi,rax,步长 / add rdi,r13), 本版本布局已变, 且步长/cmp偏移的动态解析
// 依赖那几条指令的字节位置, 故一并改用新 hook 点。
#define SIG_星球标签 "48 69 FD ?? ?? ?? ?? 48 69 F5 ?? ?? ?? ??"
//FF C6 41 3B B5 ?? ?? ?? ?? 72 ?? 48 69

// 操作修改 - lea r8,[r14]; mov [ptr],r8; lea r8,[game.dll+1A5E950]
#define SIG_操作修改 "4C 8D 05 ?? ?? ?? ?? 48 69 D0 ?? ?? ?? ?? 41 8B 46 ??"
#define SIG_交换所有非城市操作 "C6 44 05 ?? ?? C6 44 04 ?? ?? FF C6 83 FE ??"
#define SIG_交换所有非城市种子 "48 C1 E8 ?? 89 47 ?? 48 8B 44 24 ?? 8B 00 89 47 ??"
#define SIG_交换所有城市索引 "C6 44 04 ?? ?? C6 84 04 ?? ?? ?? ?? ?? 48 8B 44 24 ??"
#define SIG_交换所有城市种子 "48 C1 E8 ?? 89 47 0C 41 8B ?? 89 47 ??"

#define SIG_星球解锁1 "4C 89 7D ?? 42 8B 8C 20 ?? ?? ?? ?? 85 C9 75 ?? B9 ?? ?? ?? ?? 8B C1 48 6B C8 ??"
//game.dll + 157BB62 - 49 81 C4 F00A0A00 - add r12, 000A0AF0
//game.dll + 157BB69 - 4D 89 7B C8 - mov[r11 - 38], r15
//game.dll + 157BB6D - 48 69 CE 14010000 - imul rcx, rsi, 00000114
//game.dll + 157BB74 - 41 0F29 73 B8 - movaps[r11 - 48], xmm6
//game.dll + 157BB79 - 48 69 C6 28010000 - imul rax, rsi, 00000128
//game.dll + 157BB80 - 41 0F29 7B A8 - movaps[r11 - 58], xmm7
//game.dll + 157BB85 - 45 0F29 43 98 - movaps[r11 - 68], xmm8
//game.dll + 157BB8A - 45 0F29 4B 88 - movaps[r11 - 78], xmm9
//game.dll + 157BB8F - 48 89 4D 88 - mov[rbp - 78], rcx
//game.dll + 157BB93 - 42 8B 8C 20 D48B0200 - mov ecx, [rax + r12 + 00028BD4]
//game.dll + 157BB9B - 85 C9 - test ecx, ecx
//game.dll + 157BB9D - 75 15 - jne game.dll + 157BBB4
//game.dll + 157BB9F - B9 01000000 - mov ecx, 00000001
//game.dll + 157BBA4 - 8B C1 - mov eax, ecx
//game.dll + 157BBA6 - 48 6B C8 58 - imul rcx, rax, 58
//game.dll + 157BBAA - 0F10 84 11 58BC6A02 - movups xmm0, [rcx + rdx + 026ABC58]
//game.dll + 157BBB2 - EB 1C - jmp game.dll + 157BBD0
//game.dll + 157BBB4 - 83 F9 04 - cmp ecx, 04
//game.dll + 157BBB7 - 77 10 - ja game.dll + 157BBC9
//game.dll + 157BBB9 - 8B C1 - mov eax, ecx
//game.dll + 157BBBB - 48 6B C8 58 - imul rcx, rax, 58
//game.dll + 157BBBF - 0F10 84 11 58BC6A02 - movups xmm0, [rcx + rdx + 026ABC58]


#define SIG_星球解锁2 "E9 ?? ?? ?? ?? 48 89 BC ?? ?? ?? ?? ?? 48 8D 3C ?? ?? ?? ?? ?? 48 03 ??"
//game.dll + EB6892 - 0F84 D4030000 - je game.dll + EB6C6C
//game.dll + EB6898 - 49 8D 8E 94800100 - lea rcx, [r14 + 00018094]
//game.dll + EB689F - 90 - nop
//game.dll + EB68A0 - 44 39 21 - cmp[rcx], r12d
//game.dll + EB68A3 - 74 0F - je game.dll + EB68B4
//game.dll + EB68A5 - FF C0 - inc eax
//game.dll + EB68A7 - 48 83 C1 14 - add rcx, 14
//game.dll + EB68AB - 3B C2 - cmp eax, edx
//game.dll + EB68AD - 72 F1 - jb game.dll + EB68A0
//game.dll + EB68AF - E9 B8030000 - jmp game.dll + EB6C6C       // 命中地址   nop   
//game.dll + EB68B4 - 48 89 BC 24 10010000 - mov[rsp + 00000110], rdi
//game.dll + EB68BC - 48 8D 3C 85 23600000 - lea rdi, [rax * 4 + 00006023]
//game.dll + EB68C4 - 48 03 F8 - add rdi, rax
//game.dll + EB68C7 - 49 8D 3C BE - lea rdi, [r14 + rdi * 4]
//game.dll + EB68CB - 48 85 FF - test rdi, rdi
//game.dll + EB68CE - 0F84 90030000 - je game.dll + EB6C64
//game.dll + EB68D4 - 41 8B 96 10FC0100 - mov edx, [r14 + 0001FC10]
//game.dll + EB68DB - 41 8B CD - mov ecx, r13d
//game.dll + EB68DE - 85 D2 - test edx, edx
//game.dll + EB68E0 - 74 21 - je game.dll + EB6903
//game.dll + EB68E2 - 49 8D 86 14EA0100 - lea rax, [r14 + 0001EA14]
//game.dll + EB68E9 - 0F1F 80 00000000 - nop dword ptr[rax + 00000000]
//game.dll + EB68F0 - 44 39 20 - cmp[rax], r12d


#define SIG_解锁城市任务1 "0F 84 ?? ?? ?? ?? 42 8B BC 33 ?? ?? ?? ?? 3B B8 ?? ?? ?? ??"
#define SIG_解锁城市任务2 "0F 85 ?? ?? ?? ?? 8B 96 ?? ?? ?? ?? 4C 8D 8E ?? ?? ?? ??"
#define SIG_解锁城市任务3 "0F 84 ?? ?? ?? ?? 49 8B ?? 0F 1F 40 ?? 39 38"
#define SIG_解锁城市任务4 "0F B7 44 24 ?? 66 89 47 ?? 44 89 7F ??"
#define SIG_解锁城市任务5 "44 88 6F ?? 44 89 57 ?? 44 89 5F ?? 88 5F ??"
#define 偏移_增加任务 0X11E47E0 // 解锁城市5地址

#define SIG_解锁普通任务1 "E9 ?? ?? ?? ?? 41 8B 96 ?? ?? ?? ??"
#define SIG_解锁普通任务2 "74 ?? 49 8D 86 ?? ?? ?? ?? 48 39 70 ??"
#define SIG_解锁普通任务3 "0F 85 ?? ?? ?? ?? 46 38 6C 36 ?? 0F 84 ?? ?? ?? ??"
#define SIG_解锁普通任务4 "0F 84 ?? ?? ?? ?? 0F 57 C0 4C 89 6C 24 ?? "
#define SIG_解锁普通任务5 "0F 85 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 41 8B D4 E8 ?? ?? ?? ?? 48 85 C0"


#define SIG_地图生成设置 "F3 0F 10 4E ?? E8 ?? ?? ?? ?? 8B"

// 人物速度 (人物速度.CT) - mulss xmm1,[rbx+78]
#define SIG_人物速度 "F3 0F 59 4B ?? F3 0F 59 4B ?? 0F 28 D9 F3 0F 5C DC"
// ========== 武器交换 (11.CT - Entity Swapper) ==========
#define 仓库武器替换 "48 89 7B ?? 48 8B 48 ?? 48 89 4B ?? 48 8B 48 ?? E8 ?? ?? ?? ??"
//game.dll + 1486DA9 - 41 8B 8C 85 A0734801 - mov ecx, [r13 + rax * 4 + 014873A0]
//game.dll + 1486DB1 - 49 03 CD - add rcx, r13
//game.dll + 1486DB4 - FF E1 - jmp rcx
//game.dll + 1486DB6 - 8B 4A 08 - mov ecx, [rdx + 08]
//game.dll + 1486DB9 - E8 7239A3FF - call game.dll + EBA730
//game.dll + 1486DBE - 48 85 C0 - test rax, rax
//game.dll + 1486DC1 - 0F84 BB050000 - je game.dll + 1487382
//game.dll + 1486DC7 - 48 89 7B 18 - mov[rbx + 18], rdi     //  命中地址 
//game.dll + 1486DCB - 48 8B 48 08 - mov rcx, [rax + 08]    //  修改地址
//game.dll + 1486DCF - 48 89 4B 28 - mov[rbx + 28], rcx
//game.dll + 1486DD3 - 48 8B 48 08 - mov rcx, [rax + 08]
//game.dll + 1486DD7 - E8 D4B102FF - call game.dll + 4B1FB0
//game.dll + 1486DDC - 48 85 C0 - test rax, rax
//game.dll + 1486DDF - 0F84 9D050000 - je game.dll + 1487382
//game.dll + 1486DE5 - 8B 48 24 - mov ecx, [rax + 24]
//game.dll + 1486DE8 - 48 8B D5 - mov rdx, rbp
//game.dll + 1486DEB - 89 0B - mov[rbx], ecx
//game.dll + 1486DED - 8B 48 08 - mov ecx, [rax + 08]
//game.dll + 1486DF0 - 89 4B 04 - mov[rbx + 04], ecx
//game.dll + 1486DF3 - 8B 08 - mov ecx, [rax]
//game.dll + 1486DF5 - 89 4B 08 - mov[rbx + 08], ecx
//game.dll + 1486DF8 - 48 8D 4C 24 60 - lea rcx, [rsp + 60]
//game.dll + 1486DFD - 8B 40 14 - mov eax, [rax + 14]
//game.dll + 1486E00 - 89 43 0C - mov[rbx + 0C], eax
//game.dll + 1486E03 - E8 28491500 - call game.dll + 15DB730


// ========== 护甲词条 (用于函数护甲词条) ==========
#define SIG_护甲词条 "49 8B 43 ? 48 8B 34 C8 48 85 F6 0F 84"
// ========== 武器配件 (用于函数武器配件) ==========
#define SIG_武器配件 "48 8B D7 44 8D 49 02 44 8B 02 41 8D 40 FF 83 F8 08 77 1F 45 3B C8 74 0D FF C1 48 83 C2 08 83 F9 0A 72 E4 EB 0D"
// ========== 星球修改 (星球修改) ==========
#define SIG_星球修改 "44 8B 44 01 ?? 48 8B 0D ?? ?? ?? ?? 48 8B 91 ?? ?? ?? ?? 48 8B 89 ?? ?? ?? ?? E8"
#define SIG_地图编辑 "F2 0F 11 BB ?? ?? ?? ?? E8 ?? ?? ?? ?? 0F 28 ?? 0F 28 ?? F2 0F 5E 05 ?? ?? ?? ?? E8"
#define SIG_活动编辑器 "44 8B 86 ?? ?? ?? ?? 41 8B ?? 45 85 ?? 74 ?? 48 8D 86 ?? ?? ?? ?? 39 50 ?? 74 ?? FF ?? 48 83 C0 ?? 41 3B ?? 72 ??"

#define SIG_操作编辑 "41 8B 46 ?? 48 89 55 ?? 83 F8 ?? 73 ?? 48 69 C8 ?? ?? ?? ??"
#define SIG_操作修饰符 "8B 44 BE ?? 33 ?? 4D 8B ?? 0F 1F 80 ?? ?? ?? ?? 45 8B ?? 44 3B ?? 74 ??"
#define SIG_任务操作修改 "41 8B C0 41 FF C0 88 94 04 ?? ?? ?? ?? 41 83 F8 04 72 ?? 4D 69 EB ?? ?? ?? ??"

#define SIG_星球任务修改1 "44 8B BC 24 ?? ?? ?? ?? 44 89 B9"
#define SIG_星球任务修改2 "41 C7 02 ?? ?? ?? ?? 41 8B 01 48 03 C0 41 C7 04 C6 ?? ?? ?? ?? 41 C7 44 C6 ?? ?? ?? ?? ?? 4D 89 54 C6 08 41"
// 任务修改 — 2026-08-26 按用户新 CE 表更新 (示例版本命中 game.dll+1760724):
//   +0x00  4D 8D 94 24 B862A702   lea r10,[r12+02A762B8]
//   +0x08  4C 03 D1               add r10,rcx
//   +0x0B  90                     nop            <- patch 点(特征码末字节, 自带校验锚点)
//   +0x0C  41 0F B6 C0            movzx eax,r8b
//   +0x10  8B CD                  mov ecx,ebp
//   +0x12  8B 54 86 20            mov edx,[rsi+rax*4+20]
//   +0x16  49 8B C2               mov rax,r10
// 从 +0x0B 起 1+4+2+4+3 = 14 字节, 刚好够 14 字节绝对跳转超级Hook, 无需额外补 nop。
// 变量: 结构基址 = r10 - 0x28 (来自 hd.dll+172800 首条 lea rax,[rdx-28], rdx 收的就是 r10)。
// 旧特征码 "84 ?? 74 ?? 84 ?? 0F 85 ?? ?? ?? ?? 4C 8B" 是另一处 hook 点, 已废弃。
#define SIG_任务修改 "4A 8B 9C 23 ?? ?? ?? ?? F3 0F 10 50 ??"

#define SIG_策略交换前置1 "8B 4B 08 E8 ?? ?? ?? ?? 48 85 C0 74 ?? 48 8B 48 ?? E8"
#define SIG_策略交换前置2 "E8 ?? ?? ?? ?? 48 8B F8 48 85 C0 75 ?? 48 83 C3 ?? 48 3B"

#define SIG_策略选择交换 "45 8B CD 45 85 D2 74 ?? 49 8B D3"

#define SIG_策略任务ID1 "48 8B DA 48 8B D1 83 F8"
#define SIG_策略任务ID2 "44 8B C2 4C 8B CE"

#define SIG_移除怪物上限 "48 89 ?? ?? ?? 48 89 ?? ?? ?? 57 48 83 ?? ?? 4C 8B ?? ?? ?? ?? ?? 45 ?? ?? "

#define SIG_空投舱交换1 "0F 10 10 0F 10 40 ?? 0F 29 54 24"
#define SIG_空投舱交换2 "48 8B 08 E8 ?? ?? ?? ?? 48 8B F8 48 85 C0 75 ?? 48"

#define SIG_空投舱高度 "F2 0F 11 44 24 ?? 44 ?? ?? ?? ?? ?? ?? 74"

// ========== 隔空刷币 (bluecoin) ==========
// AOB 特征码 (game.dll, +0x10处为目标指令 mov rax,[game.dll+OFF_CRYPTO_CTX_PTR])
// 81 F9 ?? ?? ?? ?? 75 08 33 C0 48 83 C4 20 5F C3
// 48 8B 05 ?? ?? ?? ?? 48 89 5C 24 30 48 8B 58 40 48 8B 40 38 FF 50 08
#define SIG_BC_CRYPTO_CTX "81 F9 ?? ?? ?? ?? 75 08 33 C0 48 83 C4 20 5F C3"
#define 偏移_BC_CRYPTO_CTX ([]() -> uintptr_t { uintptr_t a = PatternScan((uintptr_t)GetModuleHandleA("game.dll"), 0xFFFFFF, SIG_BC_CRYPTO_CTX, 0); if (!a) return 0; uintptr_t ins = a + 0x10; int32_t rel = *(int32_t*)(ins + 3); return ins + 7 + rel - (uintptr_t)GetModuleHandleA("game.dll"); }())

// AOB 特征码 (game.dll, +0处为目标指令 mov rax,[game.dll+OFF_AUTH_TOKEN_PTR])
// 48 8B 05 ?? ?? ?? ?? 0F B6 80 ?? ?? ?? ?? C3 CC 48 8B 05 ?? ?? ?? ?? 0F B6 00
#define SIG_BC_AUTH_TOKEN "48 8B 05 ?? ?? ?? ?? 0F B6 80 ?? ?? ?? ?? C3 CC 48 8B 05 ?? ?? ?? ?? 0F B6 00"
#define 偏移_BC_AUTH_TOKEN ([]() -> uintptr_t { uintptr_t a = PatternScan((uintptr_t)GetModuleHandleA("game.dll"), 0xFFFFFF, SIG_BC_AUTH_TOKEN, 0); if (!a) return 0; int32_t rel = *(int32_t*)(a + 3); return a + 7 + rel - (uintptr_t)GetModuleHandleA("game.dll"); }())

// AOB 特征码 (helldivers2.exe, +0x09处为目标指令 lea rdx,[helldivers2.exe+OFF_GMISTR_BUF])
// 48 85 C9 75 04 33 C0 EB 17 48 8D 15 ?? ?? ?? ??
#define SIG_BC_GMISTR "48 85 C9 75 04 33 C0 EB 17 48 8D 15 ?? ?? ?? ??"
#define 偏移_BC_GMISTR ([]() -> uintptr_t { uintptr_t a = PatternScan((uintptr_t)GetModuleHandleA("helldivers2.exe"), 0xFFFFFF, SIG_BC_GMISTR, 0); if (!a) return 0; uintptr_t ins = a + 0x09; int32_t rel = *(int32_t*)(ins + 3); return ins + 7 + rel - (uintptr_t)GetModuleHandleA("helldivers2.exe"); }())

// AOB 特征码 (game.dll, +0处为函数入口 OFF_GAME_ROOM_SCAN)
// 48 8B 05 ?? ?? ?? ?? 0F B6 80 5C BD 10 00 C3 CC
// 48 8B 05 ?? ?? ?? ?? F3 0F 10 80 4C BD 10 00
#define SIG_BC_GAME_ROOM_SCAN "48 8B 05 ?? ?? ?? ?? 0F B6 80 5C BD 10 00 C3 CC"
#define 偏移_BC_GAME_ROOM_SCAN ([]() -> uintptr_t { uintptr_t a = PatternScan((uintptr_t)GetModuleHandleA("game.dll"), 0xFFFFFF, SIG_BC_GAME_ROOM_SCAN, 0); if (!a) return 0; return a - (uintptr_t)GetModuleHandleA("game.dll"); }())

//隔空刷币    F2 41 0F 11 ?? 41 89 78 ?? 49 8B 84 C7 ?? ?? ?? ??
#define SIG_游戏准星地址 "F2 41 0F 11 ?? 41 89 78 ?? 49 8B 84 C7 ?? ?? ?? ??"

#define SIG_游戏人物地址 "44 0F 58 00 0F 59 D3 0F 5C F0 0F C6 EB FF 0F 59 CD 0F 28 C4 0F 59 C3 0F 28 9F ?? ?? ?? ?? 0F 59 EC 0F C6 F6 C9 0F 58 F0 0F 28 C2 0F C6 C2"
#define SIG_敌人支援技能无CD "4C 8B ?? 55 49 8D AB ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 ?? 48 89 85 ?? ?? ?? ?? 33 C0"
//刷怪
// ===== 刷怪偏移 (特征码动态解析) =====
// 刷怪函数 8F4CF0 签名: fn(rcx=上下文, rdx=模版条目, r8=坐标xyz, r9=1, 栈[0]=28, ...)
// rcx 上下文 = *(game.dll + 26CC2C8), 命中 48 8B 3D [rip+disp] 取 RIP 相对地址的模块偏移
#define SIG_刷怪ID "48 8B ?? ?? ?? ?? ?? 45 ?? ?? 48 8B ?? ?? ?? 0F 10 00  48 8B ?? ?? ?? 0F 11 ?? ?? ?? ?? ??"
#define 刷怪_上下文偏移 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll"); uintptr_t a = PatternScan(base, 0xFFFFFF, SIG_刷怪ID, 0); if (!a) return 0; int32_t disp = *(int32_t*)(a + 3); off = (a + 7 + disp) - base; return off; }())
// rdx 模版条目: 遍历游戏模版数组找目标怪哈希对应的合法条目
//   表对象 tableObj = *(上下文 + 0x658), count = *(uint*)(tableObj+8), arr = *(uintptr_t*)tableObj
//   每条目 0x60 字节, 条目+0 = 怪物哈希, +4 = 数量
#define 刷怪_表对象偏移   0x658
#define 刷怪_条目步长     0x60
// 刷怪函数 = game.dll + 948470, 命中 84EA61 的 E8 call, 解析相对偏移得目标 (与旧版写法一致: a+1 读 rel32)
// 旧版(已失效): "E8 ?? ?? ?? ?? 48 ?? ?? 75 ?? 41 B8 ?? ?? ?? ?? 48 8D 15 ?? ?? ?? ??"
//   失效原因: 本版本 call 后面跟的不再是 41 B8(mov r8d,imm32)
// IDA 实测 game.dll+84EA61 起:
//   E8 ?? ?? ?? ??                 call game.dll+948470   ← 锚点
//   F3 0F 10 0D ?? ?? ?? ??        movss xmm1,[rip+disp]
//   BF 00 00 00 00                 mov edi,0
//   48 BE ?? ?? ?? ?? ?? ?? ?? ??  mov rsi,14057B7EF767814F  (哈希种子, 通配)
//   49 BA 2D 7F 95 4C 2D F4 51 58  mov r10,5851F42D4C957F2D  ← PCG随机乘子, 数学常量不会变
#define SIG_刷怪入口 "E8 ?? ?? ?? ?? F3 0F 10 0D ?? ?? ?? ?? BF 00 00 00 00 48 BE ?? ?? ?? ?? ?? ?? ?? ?? 49 BA 2D 7F 95 4C 2D F4 51 58"
#define 刷怪_Call偏移 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll"); uintptr_t a = PatternScan(base, 0xFFFFFF, SIG_刷怪入口, 0); if (!a) return 0; int32_t rel = *(int32_t*)(a + 1); off = (a + 5 + rel) - base; return off; }())
// 怪物偏移 36F30: 命中 8FAFD8 lea r14,[rcx+36F30], 直读 disp32 (a+3)
#define SIG_刷怪怪物偏移 "48 8D ?? ?? ?? ?? ?? 8B DA 44 89 ?? ?? ?? 4C 8B ??"
#define 刷怪_怪物偏移 ([]() -> uintptr_t { static uintptr_t off = 0; if (off) return off; uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll"); uintptr_t a = PatternScan(base, 0xFFFFFF, SIG_刷怪怪物偏移, 0); if (!a) return 0; off = (uintptr_t)(*(uint32_t*)(a + 3)); return off; }())

//策略哈希值捕捉
// ===== 策略哈希捕捉 (CT: item32bit) =====
// hook 点: 44 8B 48 04 (mov r9d,[rax+04]) + 45 85 C9 (test r9d,r9d), 覆盖7字节
// 捕捉 [rax+04], CT原版取4字节; 此处读8字节(qword)显示
#define SIG_策略哈希捕捉 "44 8B 48 ?? 45 85 C9 74 ?? 41 8B 92"

//武器哈希值捕捉
// ===== 武器哈希捕捉 (CT: HashSlot) =====
// hook 点: 8B 80 ?? ?? ?? ?? (mov eax,[rax+disp32]) 6字节, disp32通配故原指令动态拷贝
// shellcode 先存 rdx(8字节), 再跑原指令
// 注: 会命中两处, 取第一个 (PatternScan index=0)
#define SIG_武器哈希捕捉 "8B 80 ?? ?? ?? ?? 85 C0 74 ?? 66 0F 6E D8 0F 5B DB 48 8B 05 ?? ?? ?? ?? 4C 8D 05 ?? ?? ?? ?? ??"

//伤害ID捕捉
// ===== 伤害ID捕捉 (CT: finddamageID) =====
// hook 点: 0F 57 C9 (xorps xmm1,xmm1) + 8B 41 1C (mov eax,[rcx+1C]) 共6字节
// 捕捉 [rcx] 4字节; shellcode 先存 [rcx], 再跑原指令
#define SIG_伤害ID捕捉 "0F 57 C9 8B 41 1C"

//爆炸ID捕捉
// ===== 爆炸ID捕捉 (CT: expfinder) =====
// hook 点: 8B 56 10 (mov edx,[rsi+10]) + 41 B8 04 00 00 00 (mov r8d,4) 共9字节
// 捕捉 [r14] 4字节; shellcode 先存 [r14], 再跑原指令
#define SIG_爆炸ID捕捉 "8B 56 ?? 41 B8 ?? ?? ?? ?? 48 8B 0D ?? ?? ?? ?? 4C 89 75"

#define SIG_弹道ID捕捉 "0F 29 45 ?? 8B ?? 42 89 8C A6 ?? ?? ?? ?? 74"

//预加载
// load_package thunk: mov rdx,rcx; mov rcx,[..]; mov rcx,[rcx+..]; jmp <real_load>
// 命中后这条地址就是 loader 入口, rcx=package_id
#define SIG_预加载Loader "48 8B D1 48 8B 0D ?? ?? ?? ?? 48 8B 89 ?? ?? 00 00 E9 ?? ?? ?? ?? CC CC CC CC CC CC CC CC CC CC 85 D2 0F 84 23"
// unload_package 入口, 首字节改 C3 即冻结(freeze)所有解卸载, 还原即解冻
#define SIG_预加载Unload "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 54 24 ?? ?? ?? ?? ?? 48 83 EC ??"
#define SIG_自动搓球定位 "48 8B 05 ?? ?? ?? ?? 8B 80 ?? ?? ?? ?? C3 CC CC 48 8B 05 ?? ?? ?? ?? 8B 80 ?? ?? ?? ?? C3 CC CC 48 89 5C 24 ??"


//传感器组件
// P-92 Warrant 传感器眼组件 (命中后地址即 SECWarrant 基址, 直接+偏移)
#define SIG_传感器_P92 "00 00 70 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 5E 12 C5 AF"
// 同一特征码命中2个: 地址1=FAF-14 Spear, 地址2=StA-X3 W.A.S.P. (偏移同 P-92)
#define SIG_传感器_矛黄蜂 "00 00 96 43 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 5E 12 C5 AF"
// 无人机传感器 (命中10个, 取第3/4/5/9/10个: HotDog/DogBreath/GuardDog/Rover/K-9)
#define SIG_传感器_无人机 "00 00 48 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 5E 12 C5 AF"
// 支援传感器 (命中6个, 取第3/6个: Gatling Sentry / Machine Gun Sentry)
#define SIG_传感器_支援 "00 00 96 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 13 5D C9 25"
// 机炮传感器 (命中2个, 取第2个: Autocannon Sentry)
#define SIG_传感器_机炮 "00 00 C8 42 00 00 80 BF 00 00 80 BF 00 00 B4 43 00 00 B4 43"
// 火箭传感器 (命中1个: Rocket Sentry)
#define SIG_传感器_火箭 "00 00 C8 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 13 5D C9 25"
// 火焰传感器 (命中1个: Flame Sentry)
#define SIG_传感器_火焰 "00 00 48 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 13 5D C9 25"
// 激光哨传感器 (命中1个: Laser Sentry)
#define SIG_传感器_激光哨 "00 00 48 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 CD 86 80 05"
// 补给传感器 (命中1个: Armed Resupply Pod)
#define SIG_传感器_补给 "00 00 C8 41 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 2B CE 8E 2C"
// 迫击传感器 (命中3个, 取第1/2个: Mortar Sentry / EMS Mortar Sentry)
#define SIG_传感器_迫击 "00 00 FA 42 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 13 5D C9 25"
// 特斯拉传感器 (命中1个: Tesla Tower)
#define SIG_传感器_特斯拉 "00 00 C8 41 00 00 80 BF 00 00 80 BF 00 00 A0 41 00 00 A0 41 A3 20 F2 55"

//武器编辑
// 数据来自独立项目 HD2WeaponEditor, 通过 DataManager 哈希表查 弹丸/武器 数据
// DataManager 指针地址用特征码动态定位 (抗版本更新), 替代硬编码 0x1A83980
// 原指令: 48 8B 05 ?? ?? ?? ?? mov rax,[game.dll+1A83980]
// SIG 在 game.dll 命中多处(~93), 不能取首个匹配; 由 解析DataManager偏移() 逐个用武器表校验选出正确者。
#define SIG_DataManager "48 8B 05 ?? ?? ?? ?? 44 8B C1 4C 8B 98 ?? ?? ?? ?? 48 B8 ?? ?? ?? ??"
// 宏在展开点(取DataManager 内)求值, 此时 解析DataManager偏移() 已定义且 武器编辑Off 已可见。
#define 偏移_DataManager (解析DataManager偏移())

// 武器表/弹丸表的 "对象内偏移" 也用特征码动态解析, 防止游戏更新后失效。
// 两个查找函数 (FindWeaponMagazineByHashId / FindProjectileDataByHashId) 体内都有:
//     48 8B 05 ?? ?? ?? ??   mov rax, [DataManager]
//     44 8B C1               mov r8d, ecx
//     4C 8B 90 ?? ?? ?? 00   mov r10, [rax + <表偏移disp32>]   ← disp32 即所需偏移
//     48 B8 <8字节取模魔数>   mov rax, <魔数>                   ← 唯一锚点(辨识度极高)
// 两函数前 22 字节完全相同, 仅靠紧随其后的取模魔数区分:
//   武器表 hashId%516 -> 魔数 0xFE03F80FE03F80FF
//   弹丸表 hashId%510 -> 魔数 0x8080808080808081
// disp32 是 [rax+disp] 的对象内偏移, 直接取用, 无需 RIP 换算。
#define SIG_武器表偏移 "48 8B 05 ?? ?? ?? ?? 44 8B C1 4C 8B 90 ?? ?? ?? ?? 48 B8 FF 80 3F E0 0F F8 03 FE"
#define SIG_弹丸表偏移 "48 8B 05 ?? ?? ?? ?? 44 8B C1 4C 8B 90 ?? ?? ?? ?? 48 B8 81 80 80 80 80 80 80 80"
// 兜底: 上面的弹丸魔数写死了 %510。若游戏换了桶数(魔数随之变), 该 SIG 不再命中,
// 就扫公共前缀的全部命中, 取"魔数 != 武器魔数"的那一个 —— 与具体桶数无关。
#define SIG_表偏移公共前缀 "48 8B 05 ?? ?? ?? ?? 44 8B C1 4C 8B 90 ?? ?? ?? ?? 48 B8"
static const uint64_t 武器取模魔数 = 0xFE03F80FE03F80FFull;   // hashId % 516
static const int      表偏移_disp32 = 13;                      // 公共前缀内 disp32 偏移
static const int      表偏移_魔数   = 19;                      // 公共前缀长度 = imm64 偏移

// 扫描范围: 旧代码写死 0xFFFFFFF(268MB), 远超 game.dll 实际大小, 每次调用白扫一大片。
static inline size_t 游戏模块扫描大小()
{
    static size_t s = 0;
    if (!s) { ModuleInfo m = GetGameModule(); s = m.size ? m.size : 0x4000000; }
    return s;
}

namespace 武器编辑Off {
    // 表常量已对齐 HD2WeaponEditor (实测跑通版本)。两个项目的哈希表逻辑、字段偏移、
    // EntrySize、WeaponTableOff、MagazineOffset 完全一致, 这里只是把主项目此前没调对
    // 的弹丸/武器数据区起点改成验证过的值。
    //   弹丸表: 函数 FindProjectileDataByHashId; v=[DataManager+0xEB3A28]; bucket=hashId%510;
    //           桶16字节{u64 key,u32 idx,u32 pad}; 命中 = v + 0x1FE0 + idx*0x188。
    // 表偏移 (对象内 disp32) 用特征码动态解析, 失败回退到下面的实测值。
    static const uintptr_t ProjectileTableOff_回退 = 0xEB3A28; // DataManager + 此 = 弹丸哈希表
    static const uintptr_t WeaponTableOff_回退     = 0xEB30A8; // DataManager + 此 = 武器哈希表

    // 用 SIG_弹丸表偏移 锚点定位 FindProjectileDataByHashId 体内的 mov r10,[rax+disp32],
    // 取 disp32 (= 锚点起点 +13 处的 4 字节)。缓存; 失败回退实测值。
    // 取公共前缀命中处的 disp32 (安全读, PatternScan 命中区随时可能被改页保护)
    inline uintptr_t 取表disp32(uintptr_t a) {
        uint32_t d = 0;
        if (!a || !安全读内存(&d, a + 表偏移_disp32, sizeof(d))) return 0;
        return (uintptr_t)d;
    }

    // ── 配对解析: DataManager 与表偏移必须取自同一条指令序列 ──
    //   48 8B 05 <rip32>   mov rax,[DataManager]   ← rip32 定位全局指针
    //   44 8B C1           mov r8d,ecx
    //   4C 8B 90 <disp32>  mov r10,[rax+disp32]    ← disp32 即表偏移
    //   48 B8 <imm64>      mov rax,取模魔数        ← 区分武器表/弹丸表
    // 旧代码从 SIG_DataManager 单独解 mgr, 但那条用的是 4C 8B 98(r11), 跟这里的
    // 4C 8B 90(r10) 不是同一条指令, 命中的是别的函数 —— A 函数的 mgr 配 B 函数的表偏移,
    // 结果 [mgr+表偏移] 读出个未对齐的垃圾值(实测 ...CD0E), 后面全盘错。
    struct 表解析 { uintptr_t mgr全局 = 0; uintptr_t 表偏移 = 0; };

    inline bool 解析表(bool 要武器表, 表解析& out) {
        uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll");
        if (!base) return false;
        std::vector<uintptr_t> hits =
            PatternScanAllMatches(base, 游戏模块扫描大小(), SIG_表偏移公共前缀, 64);
        for (uintptr_t a : hits) {
            uint64_t magic = 0;
            if (!安全读内存(&magic, a + 表偏移_魔数, sizeof(magic))) continue;
            if ((magic == 武器取模魔数) != 要武器表) continue;
            int32_t rip = 0, disp = 0;
            if (!安全读内存(&rip, a + 3, sizeof(rip))) continue;
            if (!安全读内存(&disp, a + 表偏移_disp32, sizeof(disp))) continue;
            if (disp <= 0) continue;
            uintptr_t g = a + 7 + (intptr_t)rip;             // mov rax,[rip+rip32] 的目标
            uintptr_t mgr = 安全读指针(g);
            // 对齐检查是关键: 旧判据只要求 >=0x10000, 太松, 垃圾值也能过。
            if (mgr < 0x10000 || (mgr & 7)) continue;
            uintptr_t tab = 安全读指针(mgr + (uintptr_t)disp);
            if (tab < 0x10000 || (tab & 7)) continue;
            out.mgr全局 = g;
            out.表偏移 = (uintptr_t)disp;
            return true;
        }
        return false;
    }

    inline 表解析& 武器表解析() {
        static 表解析 s; static bool done = false;
        if (!done) { done = true; 解析表(true, s); }
        return s;
    }

    // 两个 Off() 都必须缓存"解析失败"这一结果(s_done), 否则每帧重扫全模块 —— 这正是
    // 输入哈希值后卡死的主因: 解析DataManager偏移() 的候选循环里每轮都会调它们。
    inline uintptr_t ProjectileTableOff() {
        static uintptr_t s = 0;
        static bool s_done = false;
        if (s_done) return s;
        s_done = true;
        s = ProjectileTableOff_回退;
        uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll");
        if (!base) return s;
        size_t sz = 游戏模块扫描大小();
        uintptr_t d = 取表disp32(PatternScan(base, sz, SIG_弹丸表偏移, 0));
        if (d) { s = d; return s; }
        // 魔数变了 -> 扫公共前缀, 取第一个非武器魔数的命中
        for (int i = 0; i < 32; i++) {
            uintptr_t a = PatternScan(base, sz, SIG_表偏移公共前缀, i);
            if (!a) break;
            uint64_t magic = 0;
            if (!安全读内存(&magic, a + 表偏移_魔数, sizeof(magic))) continue;
            if (magic == 武器取模魔数) continue;
            uintptr_t dd = 取表disp32(a);
            if (dd) { s = dd; return s; }
        }
        return s;
    }
    inline uintptr_t WeaponTableOff() {
        static uintptr_t s = 0;
        static bool s_done = false;
        if (s_done) return s;
        s_done = true;
        s = WeaponTableOff_回退;
        // 优先用配对解析(mgr 与表偏移同源, 且两级指针都验过对齐)。
        表解析& r = 武器表解析();
        if (r.表偏移) { s = r.表偏移; return s; }
        uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll");
        if (base) {
            uintptr_t d = 取表disp32(PatternScan(base, 游戏模块扫描大小(), SIG_武器表偏移, 0));
            if (d) s = d;
        }
        return s;
    }

    static const int       ProjHashSize  = 510;
    static const int       ProjEntrySize = 0x188;
    static const uintptr_t ProjDataStart = 0x1FE0;

    // 下面的弹丸三参数 + 字段偏移只在 "桶数仍为510" 时成立。若游戏改了桶数(取模魔数随之
    // 变化, SIG_弹丸表偏移 就不再命中), 则 ProjEntrySize/字段偏移全部作废 —— 此时按旧偏移
    // 写入会越过条目边界, 踩坏相邻条目(写弹丸 还会固定写 +0x10..+0x1C 和 +0x30)。
    // 所以: 魔数不在, 就把弹丸读写整体关掉, 只显示"无弹丸数据", 绝不下笔。
    inline bool ProjLayoutOk() {
        static int s = -1;
        if (s >= 0) return s != 0;
        uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll");
        s = (base && PatternScan(base, 游戏模块扫描大小(), SIG_弹丸表偏移, 0)) ? 1 : 0;
        return s != 0;
    }

    // 武器表 (弹匣编辑用): 函数 FindWeaponMagazineByHashId
    //   v = [DataManager+0xEB30A8]; bucket = hashId % 516; 桶16字节{u64 key,u32 idx,u32 pad}
    //   命中: 返回 v + 0x2040 + idx*0xA0   (0x2040 = 516*16, 即桶数组字节大小, 数据紧随其后)
    static const int       WeapHashSize  = 516;
    static const int       WeapEntrySize = 0xA0;
    static const uintptr_t WeapDataStart = 0x2040;

    // WeapDataStart 有两个互相矛盾的来源: 本文件按"铁律 DataStart=HashSize*16"取 0x2040,
    // 而 IDA 笔记记的是 0xC180 —— 取决于表里是"桶数组在前/数据在后"还是反过来。
    // 静态分析定不了, 所以两个都当候选, 运行时用读出来的弹匣值是否合理来挑, 挑中即缓存。
    static const uintptr_t WeapDataStart候选[] = { 0x2040, 0xC180 };

    // 弹匣合理性: 容量 1..2000, 各弹匣数 0..500, 换弹阈值 0..2000, 且不全为 0。
    inline bool 弹匣值合理(const int32_t v[5]) {
        if (v[0] <= 0 || v[0] > 2000) return false;
        for (int i = 1; i < 4; i++) if (v[i] < 0 || v[i] > 500) return false;
        if (v[4] < 0 || v[4] > 2000) return false;
        return true;
    }

    // 定稿后的 DataStart (0 = 还没判定)。用函数内 static 保证跨 TU 只有一份。
    inline uintptr_t& WeapDataStart实际() { static uintptr_t s = 0; return s; }

    static const uintptr_t MagazineOffset = 0x88; // 武器条目 + 此 = 弹匣数据

    // ProjectileData 字段偏移
    static const uintptr_t Proj_BulletId    = 0x00;
    static const uintptr_t Proj_DamageId    = 0x04;
    static const uintptr_t Proj_FireRate    = 0x08;
    static const uintptr_t Proj_EntityType  = 0x20;
    static const uintptr_t Proj_ExplosionId = 0x24;
    static const uintptr_t Proj_HashId      = 0x28;

    // MagazineData 字段偏移 (相对 武器条目 + 0x88)
    static const uintptr_t Mag_Capacity        = 0x00;
    static const uintptr_t Mag_InitialClips    = 0x04;
    static const uintptr_t Mag_RefillClips     = 0x08;
    static const uintptr_t Mag_MaxClips        = 0x0C;
    static const uintptr_t Mag_ReloadThreshold = 0x10;
}

// 从 SIG_DataManager 的多处匹配中, 挑出真正指向 DataManager 的那一个。
// 判据: 候选偏移 off -> mgr = [base+off]; 再 [mgr+WeaponTableOff] 与 [mgr+ProjectileTableOff]
//       都能解出合理堆指针(非0且在用户态地址范围)才算命中。
// 解析成功后缓存结果, 避免每帧重扫。失败回退旧硬编码 0x1A83980。
static uintptr_t 解析DataManager偏移()
{
    static uintptr_t s_cached = 0;
    if (s_cached) return s_cached;

    // 失败也要缓存: 否则每帧(RenderWeaponEditor 每帧调 取DataManager)重跑整轮扫描。
    static bool s_done = false;
    if (s_done) return s_cached ? s_cached : 0x1A83980;
    s_done = true;

    uintptr_t base = (uintptr_t)GetModuleHandleA("game.dll");
    if (!base) return 0x1A83980;

    auto 合理指针 = [](uintptr_t p) -> bool {
        return p >= 0x10000 && p < 0x7FFFFFFFFFFF;
    };

    // 表偏移先解析一次(各自内部已缓存), 循环里不再触发重扫。
    const uintptr_t wOff = 武器编辑Off::WeaponTableOff();

    // 旧代码 PatternScan(..., idx) 每个 idx 都从头重扫 → SIG 命中约93处即约93次全模块
    // 扫描, 且循环内还各调一次两个表 Off() 的全模块扫描, 累计数十GB, 表现为"输入哈希卡死"。
    // 改为一次扫描收集全部命中。
    std::vector<uintptr_t> hits = PatternScanAllMatches(base, 游戏模块扫描大小(), SIG_DataManager, 256);
    for (uintptr_t a : hits)
    {
        int32_t disp = 0;
        if (!安全读内存(&disp, a + 3, sizeof(disp))) continue;
        uintptr_t off = (a + 7 + disp) - base;
        uintptr_t mgr = 安全读指针(base + off);
        if (!合理指针(mgr)) continue;
        // 只用武器表校验: 弹丸表偏移在版本更新后可能仍未对, 若一并要求会让整体解析失败,
        // 回退到错误硬编码 0x1A83980 (2026版更新时就是这么坏的)。
        if (合理指针(安全读指针(mgr + wOff)))
        {
            s_cached = off;
            return off;
        }
    }
    return 0x1A83980;   // 回退
}
