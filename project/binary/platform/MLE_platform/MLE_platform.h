#pragma once
#include "../platform/platform.h"
#include "../../core/game_context.h"

class MLEPlatform :public Platform
{
public:
	MLEPlatform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	//触发标记
	bool is_platform = false;

	void PlatformChange(int direction = 0) override
	{
		if (!is_platform)
		{
			// 修改自身贴图
			img_platform = &img_NULL_platform;

			PlatformEffect effect;
			effect.counter_type = 4;   // MLE统计
			if (direction)
			{
				effect.left_delta = -20;
				effect.right_delta = 20;
				effect.score_delta = 1;
			}
			else
			{
				effect.left_delta = 20;
				effect.right_delta = -20;
				effect.score_delta = -2;
			}
			is_platform = true;
			GameContext::Instance().game_events.OnPlatformEffect.Broadcast(effect);
		}
	}

	void Reset() override { is_platform = false; Platform::Reset(); }
};

