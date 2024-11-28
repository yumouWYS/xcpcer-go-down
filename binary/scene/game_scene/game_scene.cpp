#include "game_scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../player/player.h"
#include "../../platform/platform/platform.h"

extern SceneManager scene_manager;
extern Player *player;
extern int level;
extern std::vector<Platform*> platform_list;

void GameScene::OnEnter()
{
	player = new Player();
	player->SetPosition(114,514);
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
	static TCHAR text[64];
	_stprintf_s(text, _T("level:%d"), level + 1);
	outtextxy(10, 50, text);
	
	outtextxy(10, 70, _T("P暂停 ESC退出到主菜单"));

	// player->OnDraw();
}

void GameScene::OnInput(const ExMessage& msg)
{
	
	if (msg.message == WM_KEYDOWN)
	{
		player->OnInput(msg);
		if (msg.message == WM_KEYDOWN)
		{
			switch (msg.vkcode)
			{
			case 'P':
				scene_manager.SwitchTo(SceneManager::SceneType::Pause);
				break;
			case VK_ESCAPE:
				scene_manager.SwitchTo(SceneManager::SceneType::Menu);
				break;
			}

		}
	}


}

void GameScene::OnExit()
{
	std::cout << "游戏退出" << std::endl;
}
