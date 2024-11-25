#include "player.h"

void Player::OnUpdate()
{
	if (is_on_platform)
	{
		std::cout << "玩家在平台上" << "\n";
	}
	else 
	{
		std::cout << "玩家在空中" << "\n";
	}

}

void Player::OnDraw()
{
	outtextxy(10, 30, _T("玩家被绘制"));

}

void Player::OnInput(const ExMessage& msg) 
{

}