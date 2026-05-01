#include <memory>
#include "select_mode_scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../button/button/button.h"

extern SceneManager scene_manager;

extern ButtonGroup select_mode_btn_group;

extern IMAGE img_select_mode_background;

void SelectModeScene::OnEnter()
{
	select_mode_btn_group.OnEnter();
}

// 绘制模式选择界面
void SelectModeScene::OnDraw()
{
	putimage(0, 0, &img_select_mode_background);
	select_mode_btn_group.OnDraw();
}

void SelectModeScene::OnInput(const ExMessage& msg)
{
	select_mode_btn_group.OnInput(msg);

	if (msg.message == WM_KEYDOWN)
	{
		switch (msg.vkcode)
		{
		case VK_ESCAPE:
			scene_manager.SwitchTo(SceneManager::SceneType::Login);
			break;
		}
	}

}

void SelectModeScene::OnUpdate() 
{

}

void SelectModeScene::OnExit()
{

}