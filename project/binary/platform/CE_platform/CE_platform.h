#pragma once
#include "../platform/platform.h"
#include "../../core/game_context.h"

class CEPlatform :public Platform
{
public:
	CEPlatform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	//触发标记
	bool is_platform = false;

	void PlatformChange(int direction = 0) override
	{
		if (!is_platform && is_visited)
		{
			// 修改自身贴图
			img_platform = &img_NULL_platform;

			PlatformEffect effect;
			effect.counter_type = 2;   // CE统计
			if (direction)
			{
				effect.health_delta = 100;   // 回满（处理器钳位到12）
				effect.score_delta = 2;
			}
			else
			{
				effect.health_delta = -100;  // 杀死（处理器钳位到0）
			}
			is_platform = true;
			GameContext::Instance().game_events.OnPlatformEffect.Broadcast(effect);
		}
	}

	void Reset() override { is_platform = false; Platform::Reset(); }
};