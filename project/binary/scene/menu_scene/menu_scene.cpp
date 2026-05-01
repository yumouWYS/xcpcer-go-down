#include "menu_scene.h"
#include "../../button/button/button.h"
#include "../../button/menu_button/menu_button.h"
#include "../../core/game_context.h"

extern SceneManager scene_manager;

extern ButtonGroup menu_btn_group;

extern IMAGE img_menu_background;

void MenuScene::OnEnter()
{
	menu_btn_group.OnEnter();

	mciSendString(_T("stop bgm_normal_1 "), NULL, 0, NULL);
	mciSendString(_T("stop bgm_challenge_1 "), NULL, 0, NULL);
	mciSendString(_T("play bgm_menu_1 repeat"), NULL, 0, NULL);
}

void MenuScene::OnUpdate()
{
}

void MenuScene::OnDraw()
{
	putimage(0, 0, &img_menu_background);
	menu_btn_group.OnDraw();
}

void MenuScene::OnInput(const ExMessage& msg)
{
	menu_btn_group.OnInput(msg);

	if (msg.message == WM_KEYDOWN)
	{
		if(msg.vkcode==VK_ESCAPE)
			GameContext::Instance().running = false;
	}
}

void MenuScene::OnExit()
{

}
