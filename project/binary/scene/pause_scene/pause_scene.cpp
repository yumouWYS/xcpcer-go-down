#include "pause_scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../button/button/button.h"
#include "../../button/pause_button/pause_button.h"
#include <iostream>

extern SceneManager scene_manager;

extern ButtonGroup pause_btn_group;

extern IMAGE img_pause_background;//暂停界面背景图

void PauseScene::OnEnter()
{
	pause_btn_group.OnEnter();
}

void PauseScene::OnUpdate()
{
	std::cout << "暂停界面" << "\n";
}

void PauseScene::OnDraw()
{
	putimage(0, 0, &img_pause_background);
	pause_btn_group.OnDraw();
}

void PauseScene::OnInput(const ExMessage& msg)
{
	pause_btn_group.OnInput(msg);

	if (msg.message == WM_KEYDOWN) {
		switch (msg.vkcode)
		{
		case VK_ESCAPE:
			scene_manager.SwitchTo(SceneManager::SceneType::Game);
			break;
		}
	}
}

void PauseScene::OnExit()
{

}