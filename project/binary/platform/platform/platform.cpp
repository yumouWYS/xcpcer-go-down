#include "platform.h"
#include "../../core/game_context.h"


Platform::Platform(IMAGE& img_platform, Map_Msg* map_msg)
{
	this->img_platform = &img_platform;
	velocity.y = -up_velocity;
	this->map_msg = map_msg;
}

void Platform::Reset()
{
	is_exist = true;
	is_visited = false;
	is_leave = false;
	is_on_platform = false;
	change_times = 1;
	velocity = { 0, -up_velocity };
	shape = { 0, 0 };
}

void Platform::OnUpdate()
{
	if (is_visited && change_times > 0)
	{
		change_times--;
	}
	
	velocity.y = -up_velocity;
	velocity.y *= map_msg->speed;

	shape.top += velocity.y;
	shape.bottom = shape.top + 20;

	render_position.x = (int)shape.left;
	render_position.y = (int)shape.top - 20;
}


void Platform::OnDraw()
{
	PutImage(render_position.x, render_position.y, img_platform);

	if (GameContext::Instance().is_debug)
	{
		// 被踩过且离开了则显示黄线
		if (is_leave)
		{
			setlinecolor(RGB(0, 255, 255));
			line((int)shape.left, (int)shape.top, (int)shape.right, (int)shape.top);
		}
		// 否则显示红线
		else
		{
			setlinecolor(RGB(255, 0, 0));
			line((int)shape.left, (int)shape.top, (int)shape.right, (int)shape.top);
			setlinecolor(RGB(0, 255, 255));
			line((int)shape.left, (int)shape.bottom, (int)shape.right, (int)shape.bottom);
			setlinecolor(RGB(255, 0, 0));
			line((int)shape.left, (int)shape.top, (int)shape.left, (int)shape.bottom);
			line((int)shape.right, (int)shape.top, (int)shape.right, (int)shape.bottom);
		}
	}
}


void Platform::SetPosition(int x, int y)
{
	shape.left = (float)x;
	shape.right = shape.left + 100;
	shape.top = (float)y;
}

void Platform::Disappear()
{
	is_exist = false;
}

bool Platform::CheckExist()
{
	return is_exist;
}

void Platform::CheckCollison(Player* player, float player_old_y)	//扫掠碰撞检测
{
	float player_top = player->position.y;
	float player_bottom = player->position.y + player->size.y;
	float player_left = player->position.x;
	float player_right = player->position.x + player->size.x;

	// 扫掠路径: 玩家本帧将要移动的距离 (叠加UpdatePosition中的重力)
	float player_vy = player->velocity.y;
	if (!player->is_on_platform && player_vy < player->max_speed_y)
	{
		player_vy += player->gravity;
		if (player_vy > player->max_speed_y)
			player_vy = player->max_speed_y;
	}
	float player_new_top = player_top + player_vy;
	float player_new_bottom = player_bottom + player_vy;

	// X方向扫掠区间(考虑水平移动)
	float player_vx = player->velocity.x;
	float sweep_left = player_left + (player_vx < 0 ? player_vx : 0);
	float sweep_right = player_right + (player_vx > 0 ? player_vx : 0);

	bool x_overlap_swept = (shape.left < sweep_right && shape.right > sweep_left);
	bool x_overlap = (shape.left < player_right && shape.right > player_left);

	if (!x_overlap_swept && !x_overlap) return;

	// ---- 离散AABB重叠检测(兜底：扫掠漏掉时接住) ----
	bool collision_down = (shape.top <= player_bottom);
	bool collision_up = (shape.bottom >= player_top);
	bool aabb_overlap = (collision_down && collision_up && x_overlap);

	// ---- 上部碰撞(landing): 扫掠检测穿过平台顶部 ----
	if (player_bottom <= shape.top && player_new_bottom >= shape.top)
	{
		if (!is_on_platform)
		{
			if (player_vy > 0)
			{
				player->position.y = shape.top - player->size.y;
			}
			player->platform_velocity = up_velocity * map_msg->speed;
			player->velocity.y = velocity.y;
		}
		is_on_platform = true;
		player->is_on_platform = true;
		player->down_platform = this;
		is_visited = true;
		GameContext::Instance().game_events.OnPlayerLanded.Broadcast(player, this, 0);
	}
	// ---- 下部碰撞(head hit): 扫掠检测穿过平台底部 ----
	else if (player_top >= shape.bottom && player_new_top <= shape.bottom)
	{
		player->velocity.y = 1;
		if (map_msg->speed < 0)
		{
			player->velocity.y = 3;
			player->position.y -= 2;
		}
		player->is_jumping = false;
		is_visited = true;
		GameContext::Instance().game_events.OnPlayerLanded.Broadcast(player, this, 1);
	}
	// ---- 兜底: 离散AABB重叠(处理边缘情况 + 侧向擦边) ----
	else if (aabb_overlap)
	{
		// 上撞(离散): 玩家脚在平台底部之上
		if (player_bottom <= shape.bottom)
		{
			if (!is_on_platform)
			{
				if (player->velocity.y > 0)
				{
					if (player_bottom > shape.top)
						player->position.y = shape.top - player->size.y;
				}
				player->platform_velocity = up_velocity * map_msg->speed;
				player->velocity.y = velocity.y;
			}
			is_on_platform = true;
			player->is_on_platform = true;
			player->down_platform = this;
			is_visited = true;
			GameContext::Instance().game_events.OnPlayerLanded.Broadcast(player, this, 0);
		}
		// 下撞(离散): 玩家头碰到平台底
		else if (player_top + 1 >= shape.top)
		{
			player->velocity.y = 1;
			if (map_msg->speed < 0)
			{
				player->velocity.y = 3;
				player->position.y -= 2;
			}
			player->is_jumping = false;
			is_visited = true;
			GameContext::Instance().game_events.OnPlayerLanded.Broadcast(player, this, 1);
		}
		// 侧向擦边: 不完全在平台纵向范围内的碰撞
		else
		{
			if (player_left < shape.left)
			{
				if (player_right + 1 >= shape.left)
					player->position.x -= 1;
				if (player->is_right_key_down)
					player->velocity.x = 0;
			}
			if (player_right > shape.right)
			{
				if (player_left - 1 <= shape.left)
					player->position.x += 1;
				if (player->is_left_key_down)
					player->velocity.x = 0;
			}
		}
	}
}

bool Platform::CheckLeave(Player* player)
{
	if (player != nullptr)
	{
		float player_bottom = player->position.y;
		float player_top = player->position.y + player->size.y;
		float player_left = player->position.x;
		float player_right = player->position.x + player->size.x;
		if (player_left > shape.right || player_right < shape.left || player_bottom>shape.top)
		{
			return true;
		}
		return false;
	}
	return false;
}