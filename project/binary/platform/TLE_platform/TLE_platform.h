#pragma once
#include "../platform/platform.h"
#include "../../core/game_context.h"

class TLEPlatform :public Platform
{
public:
	TLEPlatform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	//触发标记
	bool is_platform = false;

	void PlatformChange(int direction = 0) override
	{
		if (!is_platform && is_visited)
		{
			// 修改自身贴图
			img_platform = &img_NULL_platform;

			PlatformEffect effect;
			effect.counter_type = 3;   // TLE统计
			if (!direction)
			{
				effect.score_delta = -2;
				effect.speed_delta = 0.2f;
				effect.player_vy_delta = -0.2f;
			}
			else
			{
				effect.score_delta = 2;
				effect.speed_delta = -0.2f;
			}
			is_platform = true;
			GameContext::Instance().game_events.OnPlatformEffect.Broadcast(effect);
		}
	}

	void Reset() override { is_platform = false; Platform::Reset(); }
};