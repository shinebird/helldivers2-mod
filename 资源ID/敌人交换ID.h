#pragma once
#pragma once
#pragma once
#include <string>
#include <vector>

// 坐骑哈希值数据
static std::vector<HashEntry> 敌人交换 = {
    // 空条目（可选）
    {0, "[None] None", "[无] 无"},
    {12300518439027380185, "[Terminid] Pouncer (Seed dependent)", "[终结族] 跳跃虫 (种子依赖)"},
    {16121421951002036444, "[Terminid] Scavenger (D10 not loaded)", "[终结族]  scavenger (D10未加载)"},
    {5903841343181520462, "[Terminid] Scavenger MK2 (D10 loaded | Seed Dependent)", "[终结族]  scavenger MK2 (D10已加载 | 种子依赖)"},
    {11135777548304851724, "[Terminid] Scavenger MK3 (D10 loaded | Seed Dependent)", "[终结族]  scavenger MK3 (D10已加载 | 种子依赖)"},
    {10371974906799355538, "[Terminid] Scavenger MK4 (D10 loaded | Seed Dependent)", "[终结族]  scavenger MK4 (D10已加载 | 种子依赖)"},
    {6676641717166653626, "[Terminid] Hunter (D10 loaded)", "[终结族] 猎人 (D10已加载)"},
    {4399458158766252490, "[Terminid] Hunter MK2 (D10 loaded)", "[终结族] 猎人 MK2 (D10已加载)"},
    {15659331049401757247, "[Terminid] Hunter MK3 (D10 loaded)", "[终结族] 猎人 MK3 (D10已加载)"},
    {13707236614338800569, "[Terminid] Warrior (D10 loaded)", "[终结族] 战士 (D10已加载)"},
    {16919711124802745493, "[Terminid] Warrior MK2 (D10 loaded)", "[终结族] 战士 MK2 (D10已加载)"},
    {3626558530581732572, "[Terminid] Warrior MK3 (D10 loaded)", "[终结族] 战士 MK3 (D10已加载)"},
    {5663271064929335883, "[Terminid] Warrior MK4 (D10 loaded)", "[终结族] 战士 MK4 (D10已加载)"},
    {12873251592757102566, "[Terminid] Alpha Warrior (D10 loaded)", "[终结族] 阿尔法战士 (D10已加载)"},
    {11669807341511884260, "[Terminid] Hive Guard (D10 loaded)", "[终结族] 巢穴守卫 (D10已加载)"},
    {8261922003134896957, "[Terminid] Bile Spitter (Seed dependent)", "[终结族] 胆汁喷吐者 (种子依赖)"},
    {1155202780614770422, "[Terminid] Bile Warrior (Seed dependent)", "[终结族] 胆汁战士 (种子依赖)"},
    {3939129929398354246, "[Terminid] Bile Spewer (Seed dependent)", "[终结族] 胆汁喷吐者 (种子依赖)"},
    {14748816422034837943, "[Terminid] Bile Spewer MK2 (Seed dependent)", "[终结族] 胆汁喷吐者 MK2 (种子依赖)"},
    {6927066342767148424, "[Terminid] Nursing Spewer (Low diff)", "[终结族] 护理喷吐者 (低难度)"},
    {14731312854664874139, "[Terminid] Nursing Spewer MK2 (D10 loaded)", "[终结族] 护理喷吐者 MK2 (D10已加载)"},
    {15358116161893188517, "[Terminid] Brood Commander (D7 loaded)", "[终结族]  brood指挥官 (D7已加载)"},
    {17842374123104475103, "[Terminid] Alpha Commander (D10 loaded)", "[终结族] 阿尔法指挥官 (D10已加载)"},
    {17672347716099392046, "[Terminid] Stalker (D10 loaded)", "[终结族] 潜行者 (D10已加载)"},
    {7208293264043292125, "[Terminid] Shrieker (D10 loaded)", "[终结族] 尖啸者 (D10已加载)"},
    {1909471264691872944, "[Terminid] Charger (Erad not loaded)", "[终结族] 冲锋虫 (未加载)"},
    {7719208875390099550, "[Terminid] Spore Charger (D10 loaded)", "[终结族] 孢子冲锋虫 (D10已加载)"},
    {4251221953861716889, "[Terminid] Charger Behemoth (D10 loaded)", "[终结族] 巨像冲锋虫 (D10已加载)"},
    {11555060082231454796, "[Terminid] Charger Behemoth MK2 (D10 loaded)", "[终结族] 巨像冲锋虫 MK2 (D10已加载)"},
    {15922730753540746811, "[Terminid] Impaler (D5-10 loaded)", "[终结族] 穿刺者 (D5-10已加载)"},
    {7435299642389799754, "[Terminid] Tentacle (Impaler dependent)", "[终结族] 触手 (穿刺者依赖)"},
    {11398074038506794973, "[Terminid] Bile Titan (D10 loaded)", "[终结族] 胆汁泰坦 (D10已加载)"},
    {10811815200209238698, "[Terminid] Dragonroach (Modifier dependent)", "[终结族] 龙蟑螂 ( modifier依赖)"},
    {15304878361562187723, "[Terminid] Hivelord (Modifier dependent)", "[终结族] 蜂巢领主 ( modifier依赖)"},

    // ==================== PREDATOR STRAIN (掠食者变种) ====================
    {15125779956101896786, "[Terminid] Predator Stalker (D10 loaded, pink w/o modifier)", "[终结族] 掠食者潜行者 (D10已加载)"},
    {9814471339792705014, "[Terminid] Predator Hunter (Modifier dependent)", "[终结族] 掠食者猎人 ( modifier依赖)"},

    // ==================== SPORE BURST STRAIN (孢子爆发变种) ====================
    {15822911520269726977, "[Terminid] Spore Burst Scavenger (Modifier dependent)", "[终结族] 孢子爆发 scavenger ( modifier依赖)"},
    {2236760086372418784, "[Terminid] Spore Burst Hunter (Modifier dependent)", "[终结族] 孢子爆发猎人 ( modifier依赖)"},
    {8251756929257574076, "[Terminid] Spore Burst Warrior (Modifier dependent)", "[终结族] 孢子爆发战士 ( modifier依赖)"},

    // ==================== RUPTURE STRAIN (破裂变种) ====================
    {772289455772672652, "[Terminid] Rupture Charger (Modifier dependent)", "[终结族] 破裂冲锋虫 ( modifier依赖)"},
    {11781875241940413332, "[Terminid] Rupture Spewer (Modifier dependent)", "[终结族] 破裂喷吐者 ( modifier依赖)"},
    {11768477327318910982, "[Terminid] Rupture Warrior (Modifier dependent)", "[终结族] 破裂战士 ( modifier依赖)"},

    // ==================== AUTOMATONS (机器人) ====================
    {12562787704342269592, "[Automaton] Trooper (D10 loaded)", "[机器人] 步兵 (D10已加载)"},
    {18129582262547983427, "[Automaton] Trooper MK2 (D10 loaded)", "[机器人] 步兵 MK2 (D10已加载)"},
    {4618830856548850870, "[Automaton] Trooper MK3 (D10 loaded)", "[机器人] 步兵 MK3 (D10已加载)"},
    {8883573249939290241, "[Automaton] Trooper Armored (D10 loaded)", "[机器人] 装甲步兵 (D10已加载)"},
    {15621795958426619957, "[Automaton] Brawler (D10 loaded)", "[机器人] 格斗者 (D10已加载)"},
    {12041129896721693842, "[Automaton] Commissar (D10 loaded)", "[机器人] 政委 (D10已加载)"},
    {767968035755763, "[Automaton] Marauder (D10 loaded)", "[机器人] 掠夺者 (D10已加载)"},
    {7258218216136199873, "[Automaton] Raider (D10 loaded)", "[机器人] 袭击者 (D10已加载)"},
    {3517035000518974420, "[Automaton] Scout Rider (D10 loaded)", "[机器人] 侦察骑士 (D10已加载)"},
    {3031503431338798614, "[Automaton] Rocket Raider (D10 loaded)", "[机器人] 火箭袭击者 (D10已加载)"},
    {12706617161845284909, "[Automaton] Pulse Cannon Raider (D10 loaded)", "[机器人] 脉冲炮袭击者 (D10已加载)"},
    {13037131039069521275, "[Automaton] MG Raider (D10 loaded)", "[机器人] 机枪袭击者 (D10已加载)"},
    {12008441084326179745, "[Automaton] Berserker (D10 loaded)", "[机器人] 狂战士 (D10已加载)"},
    {6116178405309884875, "[Automaton] Berserker Steel (D10 loaded)", "[机器人] 钢铁狂战士 (D10已加载)"},
    {14278331370456096813, "[Automaton] Devastator Steel (D10 loaded)", "[机器人] 钢铁毁灭者 (D10已加载)"},
    {18198461672611034237, "[Automaton] Devastator Factory Strider (D10 loaded)", "[机器人] 工厂步行者毁灭者 (D10已加载)"},
    {12566139334605762628, "[Automaton] Devastator (D10 loaded)", "[机器人] 毁灭者 (D10已加载)"},
    {10828817397904429935, "[Automaton] Rocket Devastator (D10 loaded)", "[机器人] 火箭毁灭者 (D10已加载)"},
    {17756861745706792858, "[Automaton] Rocket Devastator MK2 (D10 loaded)", "[机器人] 火箭毁灭者 MK2 (D10已加载)"},
    {14536718756304552612, "[Automaton] Rocket Devastator MK3 (D10 loaded)", "[机器人] 火箭毁灭者 MK3 (D10已加载)"},
    {17921415124075533547, "[Automaton] Heavy Devastator (D10 loaded)", "[机器人] 重型毁灭者 (D10已加载)"},
    {13340847352459495240, "[Automaton] Heavy Devastator MK2 (D10 loaded)", "[机器人] 重型毁灭者 MK2 (D10已加载)"},
    {10514734670540770044, "[Automaton] Heavy Devastator MK3 (D10 loaded)", "[机器人] 重型毁灭者 MK3 (D10已加载)"},
    {17875655752828743943, "[Automaton] Scout Strider (D1-7 loaded, D10 partially)", "[机器人] 侦察步行者 (D1-7已加载)"},
    {10409770290790592053, "[Automaton] Scout Strider (D8-10 loaded)", "[机器人] 侦察步行者 (D8-10已加载)"},
    {2190700087544369166, "[Automaton] Hulk Obliterator (D10 loaded)", "[机器人] 绿巨人歼灭者 (D10已加载)"},
    {4469039597602705386, "[Automaton] Hulk Scorcher (D10 loaded)", "[机器人] 绿巨人灼烧者 (D10已加载)"},
    {1772093692883358428, "[Automaton] Hulk Scorcher MK2 (D10 partially)", "[机器人] 绿巨人灼烧者 MK2 (D10部分)"},
    {1403303179954968823, "[Automaton] Hulk Bruiser (D10 loaded)", "[机器人] 绿巨人斗士 (D10已加载)"},
    {10861016308832836833, "[Automaton] Hulk Fusion Autocannon (D10 loaded)", "[机器人] 绿巨人融合自动炮 (D10已加载)"},
    {6041739005686103399, "[Automaton] Tank (Seed dependent)", "[机器人] 坦克 (种子依赖)"},
    {3583430772214091149, "[Automaton] Tank Crooked (Seed dependent)", "[机器人] 歪曲坦克 (种子依赖)"},
    {14286719829563111324, "[Automaton] Shredder Tank (Seed dependent)", "[机器人] 粉碎者坦克 (种子依赖)"},
    {7196537832909981064, "[Automaton] Barrager Tank (Seed dependent)", "[机器人] 弹幕坦克 (种子依赖)"},
    {17246256129031935938, "[Automaton] War Strider (D10 loaded)", "[机器人] 战争步行者 (D10已加载)"},
    {2895453262415111841, "[Automaton] Gunship (D10 loaded)", "[机器人] 炮艇 (D10已加载)"},
    {15239773297738004195, "[Automaton] Factory Strider (D10 loaded)", "[机器人] 工厂步行者 (D10已加载)"},
    {3527126521288270458, "[Automaton] Factory Strider Jammer (D10 loaded)", "[机器人] 工厂步行者干扰器 (D10已加载)"},

    // ==================== INCINERATION CORPS (焚化军团) ====================
    {711481103094352835, "[Automaton] Trooper Pulse Cannon IC (D10 loaded)", "[机器人] 脉冲炮步兵·焚化 (D10已加载)"},
    {1971339432693544677, "[Automaton] Commissar IC (D10 loaded)", "[机器人] 政委·焚化 (D10已加载)"},
    {2701456486977900736, "[Automaton] Trooper Shotgun IC (Modifier dependent)", "[机器人] 霰弹步兵·焚化 ( modifier依赖)"},
    {9414910092732904122, "[Automaton] Pyro Trooper IC (Modifier dependent)", "[机器人] 火焰步兵·焚化 ( modifier依赖)"},
    {16610351617142216522, "[Automaton] Marauder IC (D10 loaded)", "[机器人] 掠夺者·焚化 (D10已加载)"},
    {619301928082185734, "[Automaton] MG Raider IC (D10 loaded)", "[机器人] 机枪袭击者·焚化 (D10已加载)"},
    {6391373595476922945, "[Automaton] Heavy Devastator IC (Modifier dependent)", "[机器人] 重型毁灭者·焚化 ( modifier依赖)"},
    {16155873629479015795, "[Automaton] Devastator Incendiary Shotgun IC (Modifier dependent)", "[机器人] 燃烧霰弹毁灭者·焚化 ( modifier依赖)"},
    {7902461295840507538, "[Automaton] Hulk Firebomber IC (Modifier dependent)", "[机器人] 火焰轰炸绿巨人·焚化 ( modifier依赖)"},

    // ==================== JET BRIGADE (喷气旅) ====================
    {12614471755071195045, "[Automaton] Trooper JB (Modifier dependent)", "[机器人] 步兵·喷气 ( modifier依赖)"},
    {2404044106251363533, "[Automaton] Commissar JB V1 (Modifier dependent)", "[机器人] 政委·喷气 V1 ( modifier依赖)"},
    {9614788353289254415, "[Automaton] Commissar JB V2 (Modifier dependent)", "[机器人] 政委·喷气 V2 ( modifier依赖)"},
    {11841423120880866036, "[Automaton] MG Raider JB (Modifier dependent)", "[机器人] 机枪袭击者·喷气 ( modifier依赖)"},
    {15382378127438146468, "[Automaton] Berserker JB (Modifier dependent)", "[机器人] 狂战士·喷气 ( modifier依赖)"},
    {13723659040410201638, "[Automaton] Devastator JB (Modifier dependent)", "[机器人] 毁灭者·喷气 ( modifier依赖)"},
    {16451308563134815530, "[Automaton] Hulk Scorcher JB (Modifier dependent)", "[机器人] 绿巨人灼烧者·喷气 ( modifier依赖)"},
    {3660840294738278623, "[Automaton] Hulk Bruiser JB (Modifier dependent)", "[机器人] 绿巨人斗士·喷气 ( modifier依赖)"},

    // ==================== CYBORGS LEGION (生化人军团) ====================
    {11351366836276126990, "[Cyborg] Male Agitator (Modifier dependent)", "[生化人] 男性煽动者 ( modifier依赖)"},
    {8388657151297660569, "[Cyborg] Male Radical (Modifier dependent)", "[生化人] 男性激进者 ( modifier依赖)"},
    {720026069039790444, "[Cyborg] Female Agiator (Modifier dependent)", "[生化人] 女性煽动者 ( modifier依赖)"},
    {14677717390494571578, "[Cyborg] Female Radical (Modifier dependent)", "[生化人] 女性激进者 ( modifier依赖)"},
    {13557003672051169255, "[Cyborg] Vox Engine (Modifier dependent)", "[生化人] 声音引擎 ( modifier依赖)"},

    // ==================== ILLUMINATES (光明族) ====================
    {12421182327299345565, "[Illuminate] Watcher (D10 loaded)", "[光明族] 观察者 (D10已加载)"},
    {8710323923067153479, "[Illuminate] Voteless Light (D10 loaded)", "[光明族] 无魂者·轻型 (D10已加载)"},
    {782675882315451933, "[Illuminate] Voteless Medium (D10 loaded)", "[光明族] 无魂者·中型 (D10已加载)"},
    {4919490090942595835, "[Illuminate] Voteless Heavy (D10 loaded)", "[光明族] 无魂者·重型 (D10已加载)"},
    {7483912604024319283, "[Illuminate] Fleshmob (D10 loaded)", "[光明族] 血肉暴徒 (D10已加载)"},
    {15726775732878460914, "[Illuminate] Overseer (D10 loaded)", "[光明族] 监督者 (D10已加载)"},
    {641481206831155133, "[Illuminate] Overseer MK2 (D10 loaded)", "[光明族] 监督者 MK2 (D10已加载)"},
    {6938491555126425632, "[Illuminate] Elevated Overseer (D10 loaded)", "[光明族] 飞行监督者 (D10已加载)"},
    {16785366656768074861, "[Illuminate] Crescent Overseer (D10 loaded)", "[光明族] 新月监督者 (D10已加载)"},
    {10835289456440565066, "[Illuminate] Harvester (D10 loaded)", "[光明族] 收割者 (D10已加载)"},
    {15438282343866021807, "[Illuminate] Harvester MK2 (D10 loaded)", "[光明族] 收割者 MK2 (D10已加载)"},
    {1864924857437116746, "[Illuminate] Stingray (D10 loaded)", "[光明族]  stingray (D10已加载)"},
    {17450606859370033415, "[Illuminate] Leviathan (D10 loaded)", "[光明族] 利维坦 (D10已加载)"},

    // ==================== APPROPRIATORS (侵占者) ====================
    {2358135177943625061, "[Illuminate] Veracitor (Modifier dependent)", "[光明族]  veracitor ( modifier依赖)"},
    {4989955592422339343, "[Illuminate] Gatekeeper (Modifier dependent)", "[光明族]  gatekeeper ( modifier依赖)"},
    {3809994927963057822, "[Illuminate] Obtruder (D10 loaded)", "[光明族] 侵入者 (D10已加载)"},


};