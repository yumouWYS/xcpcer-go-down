#pragma once;
#include "../scene/scene.h"
#include "scene/scene_manager/scene_manager.h"
#include <iostream>
#include <vector>
#include <cstring>

class ModeScene : public Scene {

private:
	const int MODENUM = 2;

public:
	
	/*enum class ModeSelect {
		Normal,
		Challenge;
	};*/
	
	MenuScene() = default;
	~MenuScene() = default;

	void OnEnter();
	
	void OnUpdate();

	void OnDraw();

	void OnInput(const ExMessage& msg);

	void OnExit();
};