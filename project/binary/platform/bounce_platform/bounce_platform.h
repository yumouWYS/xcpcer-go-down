#pragma once
#include "../platform/platform.h"
#include "../../core/game_context.h"

class bounce_Platform :public Platform
{
public:
	bounce_Platform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	void PlatformChange(int direction = 0) override
	{
		PlatformEffect effect;
		effect.sound = _T("play resources/跳跃音效.mp3 from 0");
		effect.counter_type = 6;   // bounce统计

		if (is_visited)
		{
			if (direction)
			{
				effect.bounce_vy = 10;
			}
			else
			{
				effect.bounce_vy = -14;
			}
		}
		GameContext::Instance().game_events.OnPlatformEffect.Broadcast(effect);
	}

	void Reset() override { Platform::Reset(); }
};