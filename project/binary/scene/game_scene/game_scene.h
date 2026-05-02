#pragma once

#include <iostream>
#include <memory>
#include <vector>

#include "../scene/scene.h"
#include "../../platform/platform/platform.h"
#include "../../map/map.h"
#include "../../items/item/item.h"
#include "../../core/game_events.h"
#include "../../core/platform_pool.h"

class item;
class Platform;
class Player;
class Map_Msg;

class GameScene : public Scene {
public:
    // 游戏状态(死亡/胜利时不切换场景, 改为在游戏内展示)
    enum class GameState { Playing, Dead, Win };
    GameState state_ = GameState::Playing;

    // 关卡信息
    std::unique_ptr<Map_Msg> map_msg;
    std::unique_ptr<Player> player;

    // 道具信息
    std::vector<std::unique_ptr<item>> item_list;
    item* current_item = nullptr;
    int current_item_num = 0;

    GameScene() = default;
    ~GameScene() = default;

    void GeneratePlatform(PlatformPool& platform_pool);
    void DeletePlatform(PlatformPool& platform_pool);

    // 委托系统: 订阅所有游戏事件
    void BindEvents();

    void OnEnter() override;
    void OnUpdate() override;
    void OnDraw() override;
    void OnInput(const ExMessage& msg) override;
    void OnExit() override;
};