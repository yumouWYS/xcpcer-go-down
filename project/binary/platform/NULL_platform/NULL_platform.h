#pragma once
#include "../platform/platform.h"

class NULLPlatform :public Platform
{
public:
	NULLPlatform(IMAGE& img_platform, Map_Msg* map_msg) :Platform(img_platform, map_msg) {}

	void PlatformChange(int direction = 0) override { }

	void Reset() override { Platform::Reset(); }
};