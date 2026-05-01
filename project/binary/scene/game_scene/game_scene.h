#pragma once

#include <iostream>
#include <memory>
#include <vector>

#include "../scene/scene.h"
#include "../../platform/platform/platform.h"
#include "../../map/map.h"
#include "../../items/item/item.h"

extern int level;
class item;
class Platform;
class Player;
class Map_Msg;

class GameScene : public Scene {
public:
    // 关卡信息
    std::unique_ptr<Map_Msg> map_msg;
    std::unique_ptr<Player> player;

    // 道具信息
    std::vector<std::unique_ptr<item>> item_list;
    item* current_item = nullptr;
    int current_item_num = 0;

    GameScene() = default;
    ~GameScene() = default;

    void GeneratePlatform(std::vector<std::unique_ptr<Platform>>& platform_list);
    void DeletePlatform(std::vector<std::unique_ptr<Platform>>& platform_list);

    void OnEnter() override;
    void OnUpdate() override;
    void OnDraw() override;
    void OnInput(const ExMessage& msg) override;
    void OnExit() override;
};