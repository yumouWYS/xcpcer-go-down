#pragma once
#include "../platform/platform.h"
#include "../../core/game_context.h"

extern IMAGE img_NULL_platform;

class ACPlatform :public Platform
{
public:
	ACPlatform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	// 触发标记
	bool is_platform = false;

	void PlatformChange(int direction = 0) override
	{
		if (!is_platform && is_visited)
		{
			// 修改自身贴图
			img_platform = &img_NULL_platform;

			PlatformEffect effect;
			effect.sound = _T("play resources/Ac音效.mp3 from 0");
			effect.counter_type = 0;   // AC统计
			if (direction)
			{
				effect.score_delta = 6;
				effect.health_delta = 1;
			}
			else
			{
				effect.score_delta = 3;
			}
			is_platform = true;
			GameContext::Instance().game_events.OnPlatformEffect.Broadcast(effect);
		}
	}

	void Reset() override { is_platform = false; Platform::Reset(); }
};