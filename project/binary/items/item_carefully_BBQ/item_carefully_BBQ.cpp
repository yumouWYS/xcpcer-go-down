#include"item_carefully_BBQ.h"
#include "../../core/game_context.h"

extern IMAGE image_item_carefully_BBQ;
item_carefully_BBQ::item_carefully_BBQ(Player* player, Map_Msg* map_msg)
{
	this->id = 1;
	cd = 20 * 60;
	time_keeper = 0;
	duration = 20 * 60;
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
void item_carefully_BBQ::OnDraw()
{
	// 道具图像的右上角坐标
	int x = 550;
	int y = 50;
	// 道具图像的宽度和高度
	int width = 100;
	int height = 100;

	IMAGE* itemImage = &image_item_carefully_BBQ;
	// 绘制道具图像到左上角

	PutImage(x, y, itemImage);
	outtextxy(530, 150, _T("仔细烧烤"));
	outtextxy(530, 170, _T("缓速+缓降"));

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
		1.speed降低到 0.5
		2.更新istriggered为true
*/
void item_carefully_BBQ::triggering()
{
	mciSendString(_T("play resources/速度减缓.mp3 from 0"), NULL, 0, NULL);
	istriggered = 1;

	ItemEffect effect;
	effect.set_speed = true;
	effect.speed = 0.5f;
	effect.set_max_speed_y = true;
	effect.max_speed_y = 2.5f;
	if (player->is_on_platform)
	{
		effect.set_player_vy = true;
		effect.player_vy = -0.5f;
	}
	GameContext::Instance().game_events.OnItemEffect.Broadcast(effect);
}

/*
	负责人：
	功能：
		1.抵消triggering的效果
*/
void item_carefully_BBQ::end_trigger()
{
	istriggered = 0;

	ItemEffect effect;
	effect.reset_speed = true;
	effect.set_max_speed_y = true;
	effect.max_speed_y = 10;
	if (player->is_on_platform)
	{
		effect.set_player_vy = true;
		effect.player_vy = -map_msg->real_speed;
	}
	GameContext::Instance().game_events.OnItemEffect.Broadcast(effect);
}

void  item_carefully_BBQ::during_change()
{
	map_msg->speed = 0.5f;
}
