#pragma once
#include <string>
#include <vector>

// 效果伤害类型ID
static std::vector<HashEntry> 效果伤害类型ID = {
    { 0, "None", "无" },
    { 1, "PiercingSmall", "小型穿刺" },
    { 2, "PiercingMedium", "中型穿刺" },
    { 3, "PiercingLarge", "大型穿刺" },
    { 4, "PiercingLargeHEAT", "大型破甲穿刺" },
    { 5, "IncendiarySmall", "小型燃烧" },
    { 6, "IncendiaryMedium", "中型燃烧" },
    { 7, "BeamSmall", "小型光束" },
    { 8, "BeamLarge", "大型光束" },
    { 9, "Blunt", "钝击" },
    { 10, "SlashingSmall", "小型斩击" },
    { 11, "SlashingLarge", "大型斩击" },
    { 12, "VehicleStep", "载具踩踏" },
    { 13, "PiercingSmallStim", "小型穿刺兴奋剂" },
};
