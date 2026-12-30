#pragma once
#pragma once

// 刷怪坐标模式
static std::vector<HashEntry> 刷怪坐标模式ID = {
    { 0, "Crosshair", "准星位置" },
    { 1, "Player Pos", "玩家位置" },
    { 2, "Nearby", "周围位置" },
};

// ● 虫族（Terminids）
static std::vector<HashEntry> 虫族刷怪ID = {
    { 0xCF576442, "Scavenger", "拾荒虫" },
    { 0x93B54329, "Warrior", "战士虫" },
    { 0x60052616, "Warrior MK2", "战士虫 MK2" },
    { 0x8F7704F8, "Warrior MK3", "战士虫 MK3" },
    { 0xD6CEAF11, "Hive Guard", "巢护卫" },
    { 0xD1A37E30, "Hunter", "猎手虫" },
    { 0x390B51AD, "Nursing Commander", "育巢指挥官" },
    { 0xA2679E02, "Charger", "冲锋巨虫" },
    { 0x4CE0A543, "Charger Behemoth", "冲锋巨兽" },
    { 0x6D826AC1, "Nursing Spitter", "哺育喷吐者" },
    { 0x47AE3D0E, "Nursing Spitter MK2", "哺育喷吐者 MK2" },
    { 0x8672C541, "Bile Spitter", "胆汁喷吐者" },
    { 0x5DB0B082, "Stalker", "潜行者" },
    { 0x962A5257, "Shrieker", "尖啸者" },
    { 0x32037646, "Bile Titan", "胆汁泰坦" },
    { 0x2DD93365, "Impaler", "刺爆者" },
    { 0x56A09EEC, "Bile Warrior", "胆汁战士" },
    { 0x082F300E, "Pouncer", "扑杀者" },
    { 0xAFF5B26B, "Tentacle Monster", "触手怪" },
    { 0x05BD8103, "Bile Scavenger", "胆汁拾荒虫" },
    { 0x06B8FCD5, "Crimson Stalker", "深红潜行者" },
    { 0xEBA66F5C, "Burst Warrior", "爆裂战士" },
    { 0x9CDF9B52, "Burst Spitter", "爆裂喷吐者" },
    { 0xCCEC1CCD, "Unknown Insect", "未知虫体" },
};

// ● 机械族（Automatons）
static std::vector<HashEntry> 机械族刷怪ID = {
    { 0x6406AEF1, "Conscript Squad", "征召小队" },
    { 0xBE43C08E, "Marauder", "掠夺者" },
    { 0x60DF0436, "Gladiator", "斗士" },
    { 0x964DE5E5, "Commissar", "督战官" },
    { 0x341BEE06, "Scout Raider", "侦察袭击者" },
    { 0xF6D6F75B, "MG Raider", "机枪袭击者" },
    { 0x6F4E6468, "Rocket Raider", "火箭袭击者" },
    { 0x65D9EB91, "Scout Strider", "侦察步行机" },
    { 0x4B634472, "Berserker", "狂战士" },
    { 0x1DBAEAE7, "Heavy Devastator", "重型毁灭者" },
    { 0x6C44D48B, "Heavy Devastator MK2", "重型毁灭者 MK2" },
    { 0x82D0EB09, "Rocket Devastator", "火箭毁灭者" },
    { 0x639A1550, "Rocket Devastator MK2", "火箭毁灭者 MK2" },
    { 0x81BF7968, "Rocket Devastator MK3", "火箭毁灭者 MK3" },
    { 0x30D5739C, "Flame Hulk", "火焰浩克" },
    { 0xE5E739C3, "Escort Hulk", "护卫浩克" },
    { 0x32E94061, "Obliterator Hulk", "湮灭浩克" },
    { 0x72C5564A, "Tank", "坦克" },
    { 0x1A0EC706, "Dropship", "投放舰" },
    { 0xB162E1B8, "Scorcher Hulk", "喷火浩克" },
    { 0x3ED3D05A, "Factory Strider", "工厂步行机" },
    { 0x21B62DBF, "Devastator", "毁灭者" },
    { 0xDF29BDE5, "War Strider", "战争步行机" },
    { 0xBFB1567B, "War Strider MK2", "战争步行机 MK2" },
};

// ● 光能族（Illuminate）
static std::vector<HashEntry> 光能族刷怪ID = {
    { 0x6245930F, "Voteless", "无选民" },
    { 0x36F11753, "Observer", "观察者" },
    { 0xA0272E78, "Tripod", "三足机" },
    { 0xC0DB13A8, "Overseer", "监督者" },
    { 0xD3110F66, "Flesh Cluster", "血肉集群" },
    { 0xAB40F352, "Stingray", "黄貂鱼" },
    { 0x952E984A, "Squid Squad", "乌贼小队" },
    { 0x7667E749, "Unknown Squid", "未知乌贼" },
};

// ● 人类（Humans）
static std::vector<HashEntry> 人类刷怪ID = {
    { 0x653C074D, "SEAF Trooper", "SEAF部队士兵" },
};

// 全种族刷怪ID汇总（用于下拉框）
static std::vector<HashEntry> 全种族刷怪ID = {
    // 分隔: 虫族
    { 0, "--- Terminids ---", "--- 虫族 ---" },
    { 0xCF576442, "  Scavenger", "  拾荒虫" },
    { 0x93B54329, "  Warrior", "  战士虫" },
    { 0x60052616, "  Warrior MK2", "  战士虫 MK2" },
    { 0x8F7704F8, "  Warrior MK3", "  战士虫 MK3" },
    { 0xD6CEAF11, "  Hive Guard", "  巢护卫" },
    { 0xD1A37E30, "  Hunter", "  猎手虫" },
    { 0x390B51AD, "  Nursing Commander", "  育巢指挥官" },
    { 0xA2679E02, "  Charger", "  冲锋巨虫" },
    { 0x4CE0A543, "  Charger Behemoth", "  冲锋巨兽" },
    { 0x6D826AC1, "  Nursing Spitter", "  哺育喷吐者" },
    { 0x47AE3D0E, "  Nursing Spitter MK2", "  哺育喷吐者 MK2" },
    { 0x8672C541, "  Bile Spitter", "  胆汁喷吐者" },
    { 0x5DB0B082, "  Stalker", "  潜行者" },
    { 0x962A5257, "  Shrieker", "  尖啸者" },
    { 0x32037646, "  Bile Titan", "  胆汁泰坦" },
    { 0x2DD93365, "  Impaler", "  刺爆者" },
    { 0x56A09EEC, "  Bile Warrior", "  胆汁战士" },
    { 0x082F300E, "  Pouncer", "  扑杀者" },
    { 0xAFF5B26B, "  Tentacle Monster", "  触手怪" },
    { 0x05BD8103, "  Bile Scavenger", "  胆汁拾荒虫" },
    { 0x06B8FCD5, "  Crimson Stalker", "  深红潜行者" },
    { 0xEBA66F5C, "  Burst Warrior", "  爆裂战士" },
    { 0x9CDF9B52, "  Burst Spitter", "  爆裂喷吐者" },
    { 0xCCEC1CCD, "  Unknown Insect", "  未知虫体" },
    // 分隔: 机械族
    { 0, "--- Automatons ---", "--- 机械族 ---" },
    { 0x6406AEF1, "  Conscript Squad", "  征召小队" },
    { 0xBE43C08E, "  Marauder", "  掠夺者" },
    { 0x60DF0436, "  Gladiator", "  斗士" },
    { 0x964DE5E5, "  Commissar", "  督战官" },
    { 0x341BEE06, "  Scout Raider", "  侦察袭击者" },
    { 0xF6D6F75B, "  MG Raider", "  机枪袭击者" },
    { 0x6F4E6468, "  Rocket Raider", "  火箭袭击者" },
    { 0x65D9EB91, "  Scout Strider", "  侦察步行机" },
    { 0x4B634472, "  Berserker", "  狂战士" },
    { 0x1DBAEAE7, "  Heavy Devastator", "  重型毁灭者" },
    { 0x6C44D48B, "  Heavy Devastator MK2", "  重型毁灭者 MK2" },
    { 0x82D0EB09, "  Rocket Devastator", "  火箭毁灭者" },
    { 0x639A1550, "  Rocket Devastator MK2", "  火箭毁灭者 MK2" },
    { 0x81BF7968, "  Rocket Devastator MK3", "  火箭毁灭者 MK3" },
    { 0x30D5739C, "  Flame Hulk", "  火焰浩克" },
    { 0xE5E739C3, "  Escort Hulk", "  护卫浩克" },
    { 0x32E94061, "  Obliterator Hulk", "  湮灭浩克" },
    { 0x72C5564A, "  Tank", "  坦克" },
    { 0x1A0EC706, "  Dropship", "  投放舰" },
    { 0xB162E1B8, "  Scorcher Hulk", "  喷火浩克" },
    { 0x3ED3D05A, "  Factory Strider", "  工厂步行机" },
    { 0x21B62DBF, "  Devastator", "  毁灭者" },
    { 0xDF29BDE5, "  War Strider", "  战争步行机" },
    { 0xBFB1567B, "  War Strider MK2", "  战争步行机 MK2" },
    // 分隔: 光能族
    { 0, "--- Illuminate ---", "--- 光能族 ---" },
    { 0x6245930F, "  Voteless", "  无选民" },
    { 0x36F11753, "  Observer", "  观察者" },
    { 0xA0272E78, "  Tripod", "  三足机" },
    { 0xC0DB13A8, "  Overseer", "  监督者" },
    { 0xD3110F66, "  Flesh Cluster", "  血肉集群" },
    { 0xAB40F352, "  Stingray", "  黄貂鱼" },
    { 0x952E984A, "  Squid Squad", "  乌贼小队" },
    { 0x7667E749, "  Unknown Squid", "  未知乌贼" },
    // 分隔: 人类
    { 0, "--- Humans ---", "--- 人类 ---" },
    { 0x653C074D, "  SEAF Trooper", "  SEAF部队士兵" },
};
