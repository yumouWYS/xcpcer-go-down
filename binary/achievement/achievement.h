#pragma once
#include <graphics.h>
#include "../../player/player.h"

class Achievement
{
private:
	
public:
	Achievement() = default;
	~Achievement() = default;

	int IsUnlocked(){}

	bool IsNewlyUnlocked(){}
	 
	void MarkAsViewed(){}

	std::string GetName(){}
};