#pragma once

/*

*/
#include "../scene/scene.h"

class SelectLevelScene :public Scene
{
public:
	enum class level 
	{
		AC,
		WA,
		TLE,
	};
public:
	SelectLevelScene() = default;
	~SelectLevelScene() = default;

	void OnEnter();

	void OnUpdate();

	void OnDraw();

	void OnInput(const ExMessage& msg);

	void OnExit();


};