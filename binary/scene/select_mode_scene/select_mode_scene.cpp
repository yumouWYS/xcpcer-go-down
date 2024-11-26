#include "select_mode_scene.h"
#include <vector>

extern SceneManager scene_manager;
extern int Mode_;

void ModeScene::OnEnter() {
	std::cout << "进入模式选择界面" << std::endl;

}

void ModeScene::OnExit(){
	std::cout << "退出模式选择界面" << std::endl;

}

//绘制模式选择界面
void ModeScene::OnDraw() {
	outtextxy(20, 20, _T("A D选模式"));
	outtextxy(20, 20, "放置模式图")；
	static char Mode[1]{"普通","挑战"};//两个模式
	_sprintf_s(Mode, "当前模式:%s", *Mode);
	outtextxy(10, 50, Mode[Mode_]);
	outtextxy(20, 20, "按ESC返回上一页");

}

void ModeScene::OnInput(const ExMessage& msg) {
	switch (msg.vkcode)
	{
	case 'A':
		Mode_ = (Mode_  + MODENUM) % MODENUM;
		break;
	case 'D':
		Mode_ = (Mode_ ) % MODENUM;
		break;
	case VK_ESCAPE:
		scene_manager.SwitchTo(SceneManager::SceneType::Menu);
		break;
	}

}

void ModeScene::OnUpdate() {

	std::cout << "正在选关" << std::endl;
}