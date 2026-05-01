#pragma once

#include "../scene/scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../core/page_navigator.h"
#include "easyx.h"
#include <iostream>
#include "../../data.h"
#include <vector>

class RankScene :public Scene
{

private:
	struct RankDetail
	{
		int score = 0;
		char name[12] = "xcpcer";
	};

	PageNavigator page_nav_;
	static const int PAGE_SUM = 10;

	vector<RankDetail>rank[11];

public:
	RankScene() = default;
	~RankScene() = default;

	void OnEnter();

	void OnUpdate();

	void OnDraw();

	void OnInput(const ExMessage& msg);

	void OnExit();


};