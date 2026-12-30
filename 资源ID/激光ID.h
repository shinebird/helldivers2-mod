#pragma once
#include <string>
#include <vector>
#include "HashEntry.h"

// 弧光ID数据
static std::vector<HashEntry> 激光ID = {
    { 1, "Laser Cannon", "激光加农炮" },
    { 2, "Cyborg Torch", "生化人火炬" },
    { 3, "Shoulder Mounted Camera", "肩扛式摄像头" },
    { 4, "Tripod Eye", "三脚架之眼" },
    { 5, "Medium Wide", "中型广角" },
    { 6, "Medium", "中型" },
    { 7, "Observer Eye", "观测者之眼" },
    { 8, "Laser Turret", "激光炮塔" },
    { 9, "Small", "小型" },
    { 10, "Tripod Eye MK3", "三脚架之眼 MK3" },
    { 11, "Phys Gun", "物理枪" },
    { 12, "Tripod Eye MK2", "三脚架之眼 MK2" },
    { 13, "Large Heavy", "大型重型" },
    { 14, "Large Light", "大型轻型" },
    { 15, "Unknown", "未知" },
    { 16, "Hivelord Acid", "虫巢领主酸液" },
    { 17, "Tripod Eye MK4", "三脚架之眼 MK4" },
    { 18, "Illuminate Large", "光能族大型" },
    { 19, "Laser Turret MK2", "激光炮塔 MK2" },
    { 20, "Medium Drone", "中型无人机" },
    { 21, "Outcast Flash Beam Chargeup", "流放者闪光光束蓄力" },
    { 22, "Illuminate Laser", "光能族激光" },
    { 23, "Illuminate Laser MK2", "光能族激光 MK2" },
    { 24, "Medium Focused", "中型聚焦" },
};
static std::vector<HashEntry> 传送背包行为ID = {
    { 0, "Teleportation on the spot", "原地传送" },
    { 5, "Default value", "默认值" },
    { 17, "Pack destruction", "背包销毁" }
};
