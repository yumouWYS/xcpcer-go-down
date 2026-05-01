#pragma once
#include "../scene/scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../button/button/button.h"
#include "../../core/page_navigator.h"
#include <iostream>	

/*
成就界面
	负责人：minato
	功能：根据需求文档，完成功能，填充素材
*/

class AchievementScene :public Scene
{
private:
	PageNavigator page_nav_;
	static const int PAGE_NUM = 12;
	bool is_peek = false;	// 是否偷偷查看成就
public:
	AchievementScene() = default;
	~AchievementScene() = default;

	void OnEnter();

	void OnUpdate();

	void OnDraw();

	void OnInput(const ExMessage& msg);

};