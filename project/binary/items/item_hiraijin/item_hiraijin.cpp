#include"item_hiraijin.h"
#include "../../core/game_context.h"

extern IMAGE item_hiraijin_sign;

item_hiraijin::item_hiraijin(Player* player, Map_Msg* map_msg)
{
	this->id = 4;
	cd = 5 * 60;
	time_keeper = 0;
	duration = 0 * 60;
	is_cding = 0;
	istriggered = 0;
	this->player = player;
	this->map_msg = map_msg;
}

/*
	负责人：
	功能：
		1.绘制一个100*100的道具图像在左上角
		2.如果道具在cd中（is_cding == true），根据time_keeper与cd的比例绘制道具图像上的黑色蒙版
*/
void item_hiraijin::OnDraw()
{
	if (trigger_time == 1)
	{
		PutImage((int)memory_x, (int)memory_y, &item_hiraijin_sign);
	}

	// 道具图像的左上角坐标
	int x = 550;
	int y = 50;
	// 道具图像的宽度和高度
	int width = 100;
	int height = 100;

	IMAGE* itemImage = &image_item_hiraijin; /***/
	// 绘制道具图像到左上角

	PutImage(x, y, itemImage);
	outtextxy(530, 150, _T("飞雷神之术"));
	outtextxy(530, 170, _T("传送回标记"));

	// 检查道具是否在CD中
	if (is_cding) {
		// 计算蒙版覆盖的比例
		float overlay_ratio = static_cast<float>(time_keeper) / cd;
		// 确保比例不会超过1.0
		if (overlay_ratio > 1.0f) {
			overlay_ratio = 1.0f;
		}

		// 在道具图像上绘制黑色蒙版
		DrawBlackOverlay(x, y, width, height, overlay_ratio);
	}
}

/*
	负责人：
	功能：
		1.第一次使用时记录位置，第二次使用时回到这个位置
		2.第二次使用后，更新istriggered为true
*/
void item_hiraijin::triggering()
{
	mciSendString(_T("play resources/飞雷神.MP3 from 0"), NULL, 0, NULL);

	trigger_time++;
	switch (trigger_time)
	{
	case 1:
		memory_x = player->position.x;
		memory_y = player->position.y;
		break;
	case 2:
		trigger_time = 0;
		{
			ItemEffect effect;
			effect.set_position = true;
			effect.pos_x = memory_x;
			effect.pos_y = memory_y;
			GameContext::Instance().game_events.OnItemEffect.Broadcast(effect);
		}
		istriggered = true;
		break;
	default:
		break;
	}
}

/*
	负责人：
	功能：
		1.抵消triggering的效果
*/
void item_hiraijin::end_trigger()
{
	ItemEffect effect;
	effect.set_on_platform = true;
	effect.on_platform = false;
	GameContext::Instance().game_events.OnItemEffect.Broadcast(effect);
}