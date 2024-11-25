#pragma once

/*
	负责人:
	功能:
		1.
		2.
	示例:
		1.



*/
#include"../animation/animation.h"
#include <graphics.h>
#include <iostream>

class Player
{
public:
	// const int PLAYER_SPEED = 3;
	// const int PLAYER_WIDTH = 80;
	// const int PLAYER_HEIGHT = 80;
private:
	// POINT position = { 500,500 };
	bool is_on_platform = false;
	bool is_move_left = false;
	bool is_move_right = false;
	bool is_facing_left = false;
	Animation* anim_left = nullptr;
	Animation* anim_right = nullptr;
public:
	void OnUpdate();

	void OnDraw();

	void OnInput(const ExMessage& msg);

};