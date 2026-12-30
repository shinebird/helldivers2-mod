#pragma once
#define _CRT_SECURE_NO_WARNINGS
#define _WIN32_WINNT 0x0601
#include <winsock2.h>
#include <ws2tcpip.h>
#include <Windows.h>
#include <d3d11on12.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <TlHelp32.h>
#include <Psapi.h>
#include <cstdint>
#include <cmath>
#include <cstdlib>

#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

#include "deps/imgui/imgui.h"
#include "deps/imgui/imgui_impl_win32.h"
#include "deps/imgui/imgui_impl_dx11.h"
#include "deps/minhook/MinHook.h"

#include "HashEntry.h"
#include "资源ID/附加节点ID.h"
#include "资源ID/坐骑哈希值.h"
#include "资源ID/物品哈希值.h"
#include "资源ID/库存哈希值.h"
#include "资源ID/派系哈希值.h"
#include "资源ID/弹道ID.h"
#include "资源ID/任务ID.h"
#include "资源ID/DSS轰炸.h"
#include "资源ID/DSS飞鹰ID.h"
#include "资源ID/敌人交换ID.h"
#include "资源ID/伤害ID.h"
#include "资源ID/状态效果类型ID.h"
#include "资源ID/爆炸ID.h"
#include "资源ID/效果伤害类型ID.h"
#include "资源ID/火焰模版ID.h"
#include "资源ID/弹坑类型ID.h"
#include "资源ID/表面碰撞类型ID.h"
#include "资源ID/弧光ID.h"
#include "资源ID/激光ID.h"
#include "资源ID/策略ID.h"
#include "资源ID/策略按钮ID.h"
#include "资源ID/战备序列.h"
#include "资源ID/策略类别.h"
#include "资源ID/来源类型ID.h"
#include "资源ID/策略呼叫类型ID.h"
#include "资源ID/策略目标要求ID.h"
#include "资源ID/策略冷却类型ID.h"
#include "资源ID/空投物品ID.h"
#include "资源ID/生成位置ID.h"
#include "资源ID/包裹模型ID.h"
#include "资源ID/策略图标ID.h"
#include "资源ID/HUD类型ID.h"
#include "资源ID/策略颜色ID.h"
#include "资源ID/星球修改ID.h"
#include "生命组件质量ID.h"

#include "资源ID/武器交换ID.h"
#include "武器配件类型ID.h"
#include "武器配件自定义ID.h"
#include "资源ID/词条名称ID.h"
#include "资源ID/词条图标ID.h"
#include "资源ID/词条描述ID.h"
#include "资源ID/词条类型ID.h"
#include "资源ID/词条被动加成ID.h"
#include "资源ID/词条修饰符ID.h"
#include "资源ID/词条倍率ID.h"
#include "资源ID/预加载包ID.h"

#include "地图编辑器ID.h"
#include "护盾修改ID.h"
#include "炮台属性ID.h"
#include "微调任务任务ID.h"
#include "刷怪数据ID.h"
#include "全局变量.h"
#include "工具函数.h"
#include "游戏偏移.h"
#include "游戏功能函数.h"
#include "bluecoin.h"
#include "菜单函数.h"
#include "主菜单.h"
#include "DXHOOK.h"
#include "保存配置.h"
#include "云配置.h"


