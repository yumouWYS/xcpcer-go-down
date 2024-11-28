#pragma once
#include "../scene/scene.h"
#include <iostream>

class MapScene :public Scene
{
private:

public:
	MapScene() = default;
	~MapScene() = default;

	void OnEnter() {};

	void OnUpdate() {};

	void OnDraw() {};

	void OnInput(const ExMessage& msg);

	void OnExit() {};
	
	int level=0;

	
};