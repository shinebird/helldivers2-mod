#pragma once
#include <string>
#include <vector>

// 坐骑哈希值数据
static std::vector<HashEntry> 当前操作索引ID = {
    {0, "[Terminid] Defend Planet", "[终结族] 保卫星球"},
    {1, "[Terminid] Peacekeeping Operation", "[终结族] 维和行动"},
    {2, "[Terminid] Hold City", "[终结族] 保卫城市"},
    {3, "[Terminid] Reclaim City", "[终结族] 收复城市"},
    {4, "[Terminid] Liberate Hive World", "[终结族] 解放虫窝世界"},
    {5, "[Terminid] Safeguard Vital E-711", "[终结族] 保卫VITAL E-711"},
    {6, "[Terminid] Activate TCS+", "[终结族] 启动TCS+"},
    {7, "[Terminid] Proving Ground Operation", "[终结族] 试炼场行动"},
    // 机器人
    {8, "[Automaton] Defend Planet", "[机器人] 保卫星球"},
    {9, "[Automaton] Peacekeeping Operation", "[机器人] 维和行动"},
    {10, "[Automaton] Hold City", "[机器人] 保卫城市"},
    {11, "[Automaton] Reclaim City", "[机器人] 收复城市"},
    {12, "[Automaton] Commando Operation", "[机器人] 突击兵行动"},
    {13, "[Automaton] Liberate Megafactory", "[机器人] 解放超大型工厂"},
    {14, "[Automaton] Liberate Cyberstan", "[机器人] 解放生化斯坦"},
    // 光能者
    {15, "[Illuminate] Disrupt Illuminate", "[光能者] 挫败光能者"},
    {16, "[Illuminate] Defend Planet", "[光能者] 保卫星球"},
    {17, "[Illuminate] Hold City", "[光能者] 保卫城市"},
    {18, "[Illuminate] Reclaim City", "[光能者] 收复城市"},
    {19, "[Illuminate] Quell Exostorm", "[光能者] 平息异界风暴"},
    {20, "[Illuminate] Avert Void", "[光能者] 抵御寂域"},
    {21, "[Illuminate] Disrupt Void", "[光能者] 扰乱寂域"},
    {22, "[Illuminate] City Void", "[光能者] 城市寂域"},
    {23, "[Illuminate] Investigate Void Planet", "[光能者] 调查寂域星球"},
    {24, "[Illuminate] Investigate Void Planet(2)", "[光能者] 调查寂域星球(2)"}
};
static std::vector<HashEntry> 交换所有操作非城市索引ID = {
    // 终结族
    {0, "[Terminid] Defend Planet", "[终结族] 保卫星球"},
    {1, "[Terminid] Peacekeeping Operation", "[终结族] 维和行动"},
    {4, "[Terminid] Liberate Hive World", "[终结族] 解放虫窝世界"},
    {5, "[Terminid] Safeguard Vital E-711", "[终结族] 保卫VITAL E-711"},
    {6, "[Terminid] Activate TCS+", "[终结族] 启动TCS+"},
    {7, "[Terminid] Proving Ground Operation", "[终结族] 试炼场行动"},
    // 机器人
    {8, "[Automaton] Defend Planet", "[机器人] 保卫星球"},
    {9, "[Automaton] Peacekeeping Operation", "[机器人] 维和行动"},
    {12, "[Automaton] Commando Operation", "[机器人] 突击兵行动"},
    // 光能者
    {15, "[Illuminate] Disrupt Illuminate", "[光能者] 挫败光能者"},
    {16, "[Illuminate] Defend Planet", "[光能者] 保卫星球"},
    {19, "[Illuminate] Quell Exostorm", "[光能者] 平息异界风暴"},
    {20, "[Illuminate] Avert Void", "[光能者] 抵御寂域"},
    {21, "[Illuminate] Disrupt Void", "[光能者] 扰乱寂域"},
    {23, "[Illuminate] Investigate Void Planet", "[光能者] 调查寂域星球"},
    {24, "[Illuminate] Investigate Void Planet(2)", "[光能者] 调查寂域星球(2)"}
};
static std::vector<HashEntry> 交换所有城市索引ID = {
    // 终结族
    {2, "[Terminid] Hold City", "[终结族] 保卫城市"},
    {3, "[Terminid] Reclaim City", "[终结族] 收复城市"},
    // 机器人
    {10, "[Automaton] Hold City", "[机器人] 保卫城市"},
    {11, "[Automaton] Reclaim City", "[机器人] 收复城市"},
    {13, "[Automaton] Liberate Megafactory", "[机器人] 解放超大型工厂"},
    {14, "[Automaton] Liberate Cyberstan", "[机器人] 解放生化斯坦"},
    // 光能者
    {17, "[Illuminate] Hold City", "[光能者] 保卫城市"},
    {18, "[Illuminate] Reclaim City", "[光能者] 收复城市"},
    {22, "[Illuminate] City Void", "[光能者] 城市寂域"},
};

static std::vector<HashEntry> 解锁星球ID = {
    { 0, "Terminid", "终结族" },
    { 2, "Hold City", "坚守城市" },
    { 3, "Reclaim City", "夺回城市" },
    { 7, "Automaton", "机器人" },
    { 9, "Hold City", "坚守城市" },
    { 10, "Reclaim City", "夺回城市" },
    { 12, "Liberate Megafactory", "解放巨型工厂" },
    { 13, "Liberate Cyberstan", "解放希伯斯坦" },
    { 14, "Illuminate", "光能者" },
    { 16, "Hold City", "坚守城市" },
    { 17, "Reclaim City", "夺回城市" },
};



static std::vector<HashEntry> 解锁星球ID列表 = {
    { 4294967295, "default", "默认" },
    { 0, "super earth", "超级地球" },
    { 1, "terminids", "虫族" },
    { 2, "automatons", "机器人" },
    { 3, "illuminate", "光能者" },
};