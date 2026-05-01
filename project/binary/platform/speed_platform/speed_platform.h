#pragma once
#include "../platform/platform.h"
#include "../../core/game_context.h"

class speed_Platform :public Platform
{
public:
	speed_Platform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	void PlatformChange(int direction = 0) override
	{
		PlatformEffect effect;
		effect.position_x_delta = 2;
		effect.counter_type = 5;   // speed统计
		GameContext::Instance().game_events.OnPlatformEffect.Broadcast(effect);
	}

	void Reset() override { Platform::Reset(); }
};
