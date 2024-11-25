/*
	负责人:ja1u0va
	功能:
		1.定义全局变量





*/
#include "../scene/scene_manager/scene_manager.h"
#include "../scene/scene/scene.h"
#include "../player/player.h"
#include "../platform/platform/platform.h"
#include <vector>

bool running = true;

int level = 0;

// 定义菜单界面
Scene* menu_scene = nullptr;
// 定义游戏界面
Scene* game_scene = nullptr;
Scene* select_Level_scene = nullptr;
Scene* pause_scene = nullptr;
// 定义界面管理器
SceneManager scene_manager;

Player* player = nullptr;
std::vector<Platform*> platform_list;
