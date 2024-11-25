#include "game_scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../player/player.h"
#include "../../platform/platform/platform.h"

extern SceneManager scene_manager;
extern Player *player;

extern std::vector<Platform*> platform_list;

void GameScene::OnEnter()
{
	player = new Player();
}

void GameScene::OnUpdate()
{
	player->OnUpdate();
	for (Platform* platform : platform_list) 
	{
		if (platform->CheckCollision(*player)) 
		{
		
		
		}
	}
}

void GameScene::OnDraw()
{
	outtextxy(10, 10, _T("游戏绘图内容"));
	player->OnDraw();
}

void GameScene::OnInput(const ExMessage& msg)
{
	
	if (msg.message == WM_KEYDOWN)
	{
		player->OnInput(msg);
	}
}

void GameScene::OnExit()
{
	std::cout << "游戏退出" << std::endl;
}
