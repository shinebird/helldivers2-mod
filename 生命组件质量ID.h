#pragma once
#include <string>
#include <vector>

// 效果伤害类型ID
static std::vector<HashEntry> 生命组件质量ID = {
    { 0, "Small", "小型" },
    { 1, "Medium", "中型" },
    { 2, "Large", "大型" },
    { 3, "Massive", "巨型" },
};

static std::vector<HashEntry> 健康组件死亡传播ID = {
    { 0, "None", "无" },
    { 1, "ToParent", "指向父级" },
    { 2, "ToChildren", "指向子级" },
    { 3, "Both", "双向" },
};

static std::vector<HashEntry> 健康组件伤害乘数ID = {
    { 0, "None", "无" },
    { 1, "Critical", "致命" },
    { 2, "Normal", "正常" },
    { 3, "Reduced", "减少" },
    { 4, "Symbolic", "象征性" },
};

static std::vector<HashEntry> 健康组件打击效果ID = {
    { 0, "None", "无" },
    { 1, "Bug", "虫子" },
    { 2, "BugArmor", "虫子护甲" },
    { 3, "Cyborg", "生化人" },
    { 4, "CyborgArmor", "生化人护甲" },
    { 5, "Illuminate", "光能者" },
    { 6, "IlluminateArmor", "光能者护甲" },
    { 7, "EnergyShieldIlluminate", "光能者能量护盾" },
    { 8, "EnergyShieldIlluminatePanel", "光能者能量护盾面板" },
    { 9, "EnergyShieldSE", "超级地球能量护盾" },
    { 10, "EnergyShieldBackpack", "能量护盾背包" },
    { 11, "Human", "人类" },
    { 12, "VehicleHull", "载具车体" },
    { 13, "VehicleWheel", "载具车轮" },
    { 14, "TutorialDummy", "教程假人" },
    { 15, "Helldiver", "绝地潜兵" },
    { 16, "BallisticShieldBackpack", "弹道护盾背包" },
};


static std::vector<HashEntry> 健康组件爆炸ID = {
    { 0, "None", "无" },
    { 1, "Outer Radius", "外半径" },
    { 2, "All", "全部" },
};

