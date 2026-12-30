#pragma once
#include <string>
#include <vector>

// 坐骑哈希值数据
static std::vector<HashEntry> 武器交换ID = {
    { 0, "None (Select a Weapon)", "无（选择武器）" },
    
    // ASSAULT RIFLE
    { 2852344585, "AR-23 Liberator", "解放者" },
    { 1676113140, "AR-23P Liberator Penetrator", "解放者·穿甲" },
    { 376039023, "AR-23C Liberator Concussive", "解放者·震荡" },
    { 1160920394, "AR-23A Liberator Carbine", "解放者·卡宾" },
    { 1160920394, "AR-22C Patriot", "爱国者" },
    { 2644341380, "AR-48 Truth Whisperer", "真理低语者" },
    { 1920374015, "AR-61 Tenderizer", "嫩化器" },
    { 2640366401, "BR-14 Adjudicator", "审判者" },
    { 3344526787, "StA-52 Assault Rifle", "突击步枪" },
    { 3623018063, "AR-32 Pacifier", "安抚者" },
    { 2564789309, "MA5C Assault Rifle", "突击步枪" },
    { 400301984, "AR-2 Coyote", "郊狼" },
    { 2643754746, "AR-59 Suppressor", "压制者" },
    { 3428996225, "AR/GL-21 One-Two", "一二式" },
    
    // MARKSMAN RIFLES
    { 3757606668, "R-2 Amendment", "修正案" },
    { 2307301438, "R-63 Diligence", "勤勉" },
    { 924530093, "R-63CS Diligence Counter-Sniper", "勤勉·反狙击" },
    { 4161086429, "R-2124 Constitution", "宪法" },
    { 2104346664, "R-6 Deadeye", "神枪手" },
    { 838686177, "R-72 Censor", "审查官" },
    
    // SUBMACHINE GUN
    { 2161995568, "MP-98 Knight", "骑士" },
    { 2821209932, "SMG-37 Defender", "防御者" },
    { 942049262, "SMG-72 Pummeler", "痛击者" },
    { 725205791, "SMG-32 Reprimand", "惩戒者" },
    { 1179533432, "StA-11 SMG", "冲锋枪" },
    { 1246313930, "M7S SMG", "冲锋枪" },
    
    // SHOTGUN
    { 2088854385, "SG-8 Punisher", "惩罚者" },
    { 1934208922, "SG-8F Punisher Fire of Liberty", "惩罚者·自由之火" },
    { 2246547985, "SG-8S Slugger", "重击者" },
    { 1321109120, "SG-451 Cookout", "户外烧烤" },
    { 1182300424, "SG-225 Breaker", "碎裂者" },
    { 3814689025, "SG-225SP Breaker Spray&Pray", "碎裂者·喷雾祈祷" },
    { 3068666625, "SG-225IE Breaker Incendiary", "碎裂者·燃烧" },
    { 122941246, "SG-20 Halt", "停火" },
    { 3414013062, "M90A Shotgun", "霰弹枪" },
    { 3417185725, "DBS-2 Double Freedom", "双重自由" },
    
    // EXPLOSIVE
    { 1942567317, "CB-9 Exploding Crossbow", "爆炸弩" },
    { 339272294, "R-36 Eruptor", "喷发者" },
    
    // ENERGY BASED
    { 3478892931, "PLAS-39 Accelerator Rifle", "加速步枪" },
    { 3955657629, "SG-8P Punisher Plasma", "惩罚者·等离子" },
    { 999487482, "ARC-12 Blitzer", "闪电" },
    { 3866352840, "LAS-5 Scythe", "镰刀" },
    { 1794436168, "LAS-16 Sickle", "镰形" },
    { 925809350, "PLAS-1 Scorcher", "灼烧者" },
    { 2887941494, "PLAS-101 Purifier", "净化者" },
    { 309178703, "LAS-17 Double-Edged Sickle", "双刃镰" },
    { 2870692210, "LAS-6 Trident", "三叉戟" },
    
    // SPECIAL
    { 4108040377, "FLAM-66 Torcher", "火炬" },
    { 2121387072, "JAR-5 Dominator", "主宰者" },
    { 469340936, "VG-70 Variable", "变量" },
    
    // SECONDARY
    { 207998803, "P-92 Warrant", "委任" },
    { 2264358800, "SG-22 Bushwhacker", "伏击者" },
    { 2811723672, "P-2 Peacemaker", "和平缔造者" },
    { 3981773112, "P-19 Redeemer", "救赎者" },
    { 2797735596, "GP-31 Grenade Pistol", "榴弹手枪" },
    { 2501707184, "LAS-7 Dagger", "匕首" },
    { 1374036584, "P-4 Senator", "参议员" },
    { 1938200223, "P-113 Verdict", "判决" },
    { 1902682578, "PLAS-15 Loyalist", "忠诚者" },
    { 2340232366, "P-72 Crisper", "酥脆者" },
    { 1084288106, "P-11 Stim Pistol", "刺激手枪" },
    { 861637146, "GP-31 Ultimatum", "最后通牒" },
    { 1920655850, "LAS-58 Talon", "利爪" },
    { 2018836169, "M6C/Socom Pistol", "手枪" },
    { 1102600214, "P-35 Re-Educator", "再教育者" },
    
    // MELEE
    { 2518036308, "CQC-19 Stun Lance", "眩晕矛" },
    { 3197732872, "CQC-30 Stun Baton", "眩晕警棍" },
    { 1462250732, "CQC-5 Combat Hatchet", "战斗手斧" },
    { 4109429659, "CQC-2 Saber", "军刀" },
    { 3859022603, "CQC-42 Machete", "砍刀" },
    { 4133671573, "CQC-72 Entrenchment Tool", "堑壕工具" },
    { 819954976, "CQC-1 One True Flag", "真一旗" },
    { 3330450692, "CQC-20 Breaching Hammer", "破门锤" },
    
    // SUPPORT WEAPON
    { 3744531484, "SG-88 Break-Action Shotgun", "折管霰弹枪" },
    { 14345846, "M-105 Stalwart", "坚定者" },
    { 2007887745, "RL-77 Airburst Rocket Launcher", "空爆火箭筒" },
    { 992079466, "ARC-3 Arc Thrower", "弧光投掷者" },
    { 875551083, "AC-8 Autocannon", "自动加农炮" },
    { 3923676543, "FAF-14 Spear", "长矛" },
    { 4152191751, "TX-41 Sterilizer", "灭菌器" },
    { 1432571981, "FLAM-40 Flame Thrower", "火焰喷射器" },
    { 3343676429, "GL-21 Grenade Launcher", "榴弹发射器" },
    { 533318241, "MG-206 Heavy Machine Gun", "重机枪" },
    { 2822568285, "LAS-98 Laser Cannon", "激光加农炮" },
    { 2232989803, "MLS-4X Commando", "突击队" },
    { 2625074523, "LAS-99 Quasar Cannon", "类星体加农炮" },
    { 3413606544, "EAT-17 Expendable Anti-Tank", "一次性反坦克" },
    { 458198946, "MG-43 Machine Gun", "机枪" },
    { 3078242205, "RS-422 Railgun", "轨道炮" },
    { 1298599997, "GR-8 Recoilless Rifle", "无后坐力步枪" },
    { 2207713849, "APW-1 Anti-Materiel Rifle", "反器材步枪" },
    { 3064825648, "MS-220 Missile Silo Controller", "导弹井控制器" },
    { 890972990, "StA-X3 W.A.S.P. Launcher", "胡蜂发射器" },
    { 153819019, "GL-52 De-Escalator", "降级者" },
    { 2140866400, "PLAS-45 Epoch", "纪元" },
    { 2918647117, "Missile Silo Controller", "导弹井控制器" },
    { 1813634375, "EAT-700 Expandable Napalm", "一次性凝固汽油" },
    { 336693041, "S-11 Spear Gun", "矛枪" },
    { 3748434442, "B/MD C4 Charge", "C4炸药" },
    { 397581595, "B/MD C4 Pack", "C4背包" },
    { 3572024208, "CQC-9 Defoliation Tool", "脱叶工具" },
    { 3455841218, "M-1000 Maxigun", "马克西机枪" },
    { 2934950455, "EAT-411 Leveller", "平整者" },
    { 3466282658, "G/SH-39 Shield", "护盾" },
    { 3330450692, "CQC-20 Breaching Hammer", "破门锤" },
    { 512147393, "Belt-Fed Grenade Launcher Backpack", "弹链榴弹发射器背包" },
    { 512147393, "GL-28 Belt-Fed Grenade Launcher", "弹链榴弹发射器" },
    { 2934950455, "EAT-411 Leveller", "平整者" },
    
    // BACKPACK
    { 2213467394, "Recoilless Backpack", "无后坐力背包" },
    { 3219107289, "Recoilless Backpack #2", "无后坐力背包2" },
    { 2173864768, "Autocannon Backpack", "自动加农炮背包" },
    { 3066314944, "Autocannon Backpack #2", "自动加农炮背包2" },
    { 271509801, "Spear Backpack #2", "长矛背包2" },
    { 2432087455, "Spear Backpack", "长矛背包" },
    { 2273006189, "Airburst Rocket Backpack", "空爆火箭背包" },
    { 2700946317, "AX/AR-23 'Guard Dog'", "护卫犬" },
    { 1440244352, "AX/LAS-5 'Guard Dog' Rover", "护卫犬·漫游者" },
    { 4243413869, "AX/TX-13 'Guard Dog' Dog Breath", "护卫犬·犬息" },
    { 4010403312, "Medic Backpack", "医疗背包" },
    { 1925755439, "Supply Backpack", "补给背包" },
    { 1313198083, "SH-32 Shield Generator Pack", "护盾发生器背包" },
    { 272480476, "SH-51 Directional Shield", "定向护盾" },
    { 2649062090, "LIFT-850 Jump Pack", "跳跃背包" },
    { 452826786, "LIFT-860 Hover Pack", "悬浮背包" },
    { 3253029690, "LIFT-182 Warp Pack", "扭曲背包" },
    { 4255545685, "B-100 Portable Hellbomb", "便携式地狱炸弹" },
    { 1028872423, "Broken Ballistic Shield", "破损弹道护盾" },
    { 790588279, "W.A.S.P. Launcher Backpack", "胡蜂发射器背包" },
    { 2906140436, "Unknown Backpack", "未知背包" },
    
    // SECRET TECHNOLOGY
    { 2739958254, "PhysGun", "物理枪" },
    { 838155692, "Camera", "相机" },
    
    // DELETED
    { 4119817289, "SG-225BB Breaker Bugbiter", "碎裂者·噬虫者" },
    { 1902002635, "SG-225NS Breaker Nailspitter", "碎裂者·吐钉者" },
};

