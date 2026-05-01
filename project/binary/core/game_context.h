#pragma once

#include "game_events.h"

// 集中管理游戏全局状态，替代散落的全局变量
class GameContext {
public:
    // 游戏运行状态
    bool running = true;

    // 调试模式
    bool is_debug = false;

    // 当前关卡号
    int level = 0;

    // 暂停后返回标志
    bool pause_back = false;

    // 音量设置 (MCI range: 0-1000)
    int volume_bgm = 500;
    int volume_sound = 500;

    // 游戏事件总线
    GameEventBus game_events;

    // 单例访问
    static GameContext& Instance() {
        static GameContext instance;
        return instance;
    }

private:
    GameContext() = default;
    GameContext(const GameContext&) = delete;
    GameContext& operator=(const GameContext&) = delete;
};
