#pragma once

#include "delegate.h"

class Player;
class Platform;
class IMAGE;

// 平台效果数据包 - Platform子类通过此结构体报告效果，而非直接修改Player/Map_Msg
struct PlatformEffect {
    int score_delta = 0;
    int health_delta = 0;
    float speed_delta = 0;
    int left_delta = 0;
    int right_delta = 0;
    float bounce_vy = 0;
    float player_vy_delta = 0;   // 增量修改player velocity.y (TLE平台)
    float position_x_delta = 0;
    const wchar_t* sound = nullptr;
    int counter_type = -1;   // -1=无, 0=AC, 1=WA, 2=CE, 3=TLE, 4=MLE, 5=speed, 6=bounce
};

// 道具效果数据包 - Item子类通过此结构体报告效果
struct ItemEffect {
    // 地图速度控制
    bool set_speed = false;          // 设置地图速度为绝对值
    float speed = 0;
    bool negate_speed = false;       // 反转当前地图速度
    bool reset_speed = false;        // 恢复地图速度为real_speed

    // 玩家最大下落速度
    bool set_max_speed_y = false;
    float max_speed_y = 0;

    // 玩家竖直速度
    bool set_player_vy = false;
    float player_vy = 0;
    bool negate_player_vy = false;   // 反转玩家竖直速度

    // 玩家血量
    bool set_health = false;
    int health = 0;

    // 玩家位置
    bool set_position = false;
    float pos_x = 0;
    float pos_y = 0;

    // 玩家状态
    bool set_player_alive = false;
    bool alive = false;
    bool set_on_platform = false;
    bool on_platform = false;
};

// 游戏事件总线 — 集中所有域事件
struct GameEventBus {
    TMulticastDelegate<Player*, Platform*, int> OnPlayerLanded;
    TMulticastDelegate<const PlatformEffect&> OnPlatformEffect;
    TMulticastDelegate<const ItemEffect&> OnItemEffect;
    TMulticastDelegate<> OnPlayerDied;

    void ClearAll() {
        OnPlayerLanded.Clear();
        OnPlatformEffect.Clear();
        OnItemEffect.Clear();
        OnPlayerDied.Clear();
    }
};
