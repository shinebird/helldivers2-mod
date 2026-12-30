#pragma once
#include <string>
#include <vector>


static std::vector<HashEntry> 策略类别ID = {
    { 0, "CloseAirSupport", "近距离空中支援" },
    { 1, "OrbitalFireSupport", "轨道火力支援" },
    { 2, "HellpodDeployment", "地狱舱部署" },
    { 3, "TactialAirInsertion", "战术空中投送" },
    { 4, "Special", "特殊" },
    { 5, "OrbitalBombardment", "轨道轰炸" },
};

static std::vector<HashEntry> 空投舱节点ID = {
    { 3902607911, "Default Node", "默认节点" },
    { 1992741347, "Weapon Node (Left Side)", "武器节点（左侧）" },
    { 2145467647, "Weapon Node (Right Side)", "武器节点（右侧）" },
    { 85105251, "Backpack & Drone Node (Left Side)", "背包与无人机节点（左侧）" },
    { 3993544543, "Backpack & Drone Node (Right Side)", "背包与无人机节点（右侧）" },
    { 3403337729, "Supply Node (Right Upper)", "补给节点（右上）" },
    { 2107067175, "Supply Node (Right Lower)", "补给节点（右下）" },
    { 2470858930, "Supply Node (Left Upper)", "补给节点（左上）" },
    { 170431915, "Supply Node (Left Lower)", "补给节点（左下）" },
    { 592951861, "Missile Silo Node", "导弹发射井节点" },
    { 4267111841, "Missile Silo Controller Node", "导弹发射井控制器节点" },
    { 3902607911, "Spire Sterilizer Node (Left Side)", "尖塔灭菌器节点（左侧）" },
    { 679793626, "Spire Sterilizer (Right Side)", "尖塔灭菌器（右侧）" },
    { 1419068670, "Flag Node", "旗帜节点" },
    { 2761511504, "Missile Silo Node", "导弹发射井节点" },
};

static std::vector<HashEntry> 空投舱交换侧ID = {
    { 0, "None", "无" },
    { 1, "Right", "右侧" },
    { 2, "Left", "左侧" },
};

static std::vector<HashEntry> 空投舱高度变体ID = {
    { 0, "Payload", "载荷" },
    { 1, "Reinforce", "增援" },
    { 2, "InitialSpawn", "初始出生" },
};


