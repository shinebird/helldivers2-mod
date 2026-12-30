#pragma once
#include <string>
#include <vector>


static std::vector<HashEntry> 受击反馈类型ID = {
    { 1, "Bug", "虫族" },
    { 2, "Bug_Armor", "虫族装甲" },
    { 3, "Cyborg", "生化人" },
    { 4, "Cyborg_Armor", "生化人装甲" },
    { 5, "Illuminate", "光能者" },
    { 6, "Illuminate_Armor", "光能者装甲" },
    { 7, "EnergyShield_Illuminate", "光能者能量护盾" },
    { 8, "EnergyShield_Illuminate_Panel", "光能者能量护盾面板" },
    { 9, "EnergyShield_SE", "SE能量护盾" },
    { 10, "EnergyShield_Backpack", "背包能量护盾" },
    { 11, "Human", "人类" },
    { 12, "VehicleHull", "载具车身" },
    { 13, "VehicleWheel", "载具轮胎" },
    { 14, "TutorialDummy", "教程假人" },
    { 15, "Helldiver", "地狱潜兵" },
    { 16, "BallisticShield_Backpack", "弹道背包护盾" },
};


static std::vector<HashEntry> 格挡近战ID = {
    { 0, "None", "无" },
    { 1, "ProtectAll", "保护全部" },
    { 2, "ProtectDamage", "保护伤害" },
};

static std::vector<HashEntry> 颜色ID = {
    { 0, "None", "无" },
    { 1, "Illuminate Blue", "光能者蓝色" },
    { 2, "Helldivers Orange", "地狱潜兵橙色" },
};
