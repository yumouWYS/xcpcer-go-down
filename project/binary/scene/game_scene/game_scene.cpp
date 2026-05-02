#include <algorithm>
#include <memory>

#include "../../data.h"

// 场景
#include "game_scene.h"
#include "../scene_manager/scene_manager.h"

// 玩家
#include "../../player/player.h"

// 平台
#include "../../platform/platform/platform.h"
#include "../../platform/AC_platform/AC_platform.h"
#include "../../platform/WA_platform/WA_platform.h"
#include "../../platform/NULL_platform/NULL_platform.h"
#include "../../platform/bounce_platform/bounce_platform.h"
#include "../../platform/CE_platform/CE_platform.h"
#include "../../platform/speed_platform/speed_platform.h"
#include "../../platform/TLE_platform/TLE_platform.h"
#include "../../platform/MLE_platform/MLE_platform.h"

// 道具
#include "../../core/item_factory.h"

#include "../../core/game_context.h"
#include "../../core/platform_pool.h"
#include "../../core/platform_factory.h"
// GameContext::Instance().level migrated to GameContext
// GameContext::Instance().pause_back migrated to GameContext

extern IMAGE img_menu_background;
extern IMAGE img_game_background_1;
extern IMAGE img_game_background_2;
extern IMAGE img_NULL_platform;
extern IMAGE img_AC_platform;
extern IMAGE img_WA_platform;
extern IMAGE img_CE_platform;
extern IMAGE img_SPEED_RIGHT_platform;
extern IMAGE img_SPEED_LEFT_platform;
extern IMAGE img_TLE_platform;
extern IMAGE img_MLE_platform;

extern SceneManager scene_manager;
extern PlatformPool platform_pool;

extern std::vector<Data> data_list;
extern Data* current_data;

void GameScene::OnEnter()
{
    state_ = GameState::Playing;
    mciSendString(_T("stop bgm_menu_1 "), NULL, 0, NULL);
    if (GameContext::Instance().level == 10) {
        mciSendString(_T("play bgm_challenge_1 repeat"), NULL, 0, NULL);
    } else {
        mciSendString(_T("play bgm_normal_1 repeat"), NULL, 0, NULL);
    }

    srand((unsigned)time(NULL));

    // 订阅事件
    BindEvents();

    if (!GameContext::Instance().pause_back) {
        // 初始化关卡信息
        map_msg = std::make_unique<Map_Msg>(GameContext::Instance().level);

        // 设置玩家初始位置
        player = std::make_unique<Player>(map_msg.get());
        player->SetPosition(200, 100);

        // 初始化道具信息
        item_list.clear();
        current_item = nullptr;
        for (int i = 0; i < map_msg->item_choice.size(); i++) {
            if (map_msg->item_choice[i]) {
                auto item_ptr = ItemFactory::Create(i, player.get(), map_msg.get());
                if (item_ptr) {
                    item_list.push_back(std::move(item_ptr));
                }
            }
        }
        if (!item_list.empty()) {
            current_item = item_list.begin()->get();
            current_item_num = 0;
        }

        // 重置平台参数
        platform_pool.ReleaseAll();

        // 放置初始的几个平台
        Platform* plat;
        plat = platform_pool.Acquire<ACPlatform>(img_AC_platform, map_msg.get());
        plat->SetPosition(0, 514 + 100);
        plat = platform_pool.Acquire<NULLPlatform>(img_NULL_platform, map_msg.get());
        plat->SetPosition(114, 414 + 100);
        plat = platform_pool.Acquire<WAPlatform>(img_WA_platform, map_msg.get());
        plat->SetPosition(100, 314 + 100);
        plat = platform_pool.Acquire<NULLPlatform>(img_NULL_platform, map_msg.get());
        plat->SetPosition(330, 214 + 100);
        plat = platform_pool.Acquire<NULLPlatform>(img_NULL_platform, map_msg.get());
        plat->SetPosition(214, 114 + 100);
    }
}

void GameScene::OnUpdate()
{
    if (!player || !map_msg) return;

    // 非Playing状态跳过游戏逻辑
    if (state_ != GameState::Playing) return;

    GeneratePlatform(platform_pool);

    if (!platform_pool.empty()) {
        platform_pool.ForEach([](Platform& platform) {
            platform.OnUpdate();
        });
    }

    // === 碰撞检测(扫掠式, 从Player::OnUpdate迁移至此) ===
    const float player_old_y = player->position.y;
    if (player->down_platform != nullptr)
    {
        if (player->down_platform->CheckLeave(player.get()))
        {
            player->is_on_platform = false;
            player->down_platform->is_on_platform = false;
            player->down_platform = nullptr;
        }
        else
        {
            // 持续效果: 每帧触发(仅speed平台有实际效果)
            player->down_platform->PlatformChange();
        }
    }
    else
    {
        for (size_t i = 0; i < platform_pool.Capacity(); ++i) {
            Platform* plat = platform_pool[i];
            if (plat) {
                plat->CheckCollison(player.get(), player_old_y);
                if (player->is_on_platform)
                    break;
            }
        }
    }

    player->OnUpdate();

    if (!item_list.empty()) {
        for (auto& item_ptr : item_list) {
            item_ptr->OnUpdate();
        }
    }

    // 删除出界的平台
    DeletePlatform(platform_pool);

    // 判断胜利
    if (map_msg->score >= map_msg->target_score) {
        mciSendString(_T("stop bgm_normal_1"), NULL, 0, NULL);
        mciSendString(_T("stop bgm_challenge_1"), NULL, 0, NULL);
        mciSendString(_T("play resources/胜利.mp3 from 0"), NULL, 0, NULL);

        // 解锁下一关
        if (GameContext::Instance().level < 10)
            GameContext::Instance().level++;
        else
            GameContext::Instance().level = 10;

        if (GameContext::Instance().level >= current_data->unlocked_level) {
            current_data->unlocked_level = GameContext::Instance().level;
        }

        if (map_msg->score >= current_data->level_score[GameContext::Instance().level - 1][0]) {
            current_data->level_score[GameContext::Instance().level - 1][0] = map_msg->score;
            sort(current_data->level_score[GameContext::Instance().level - 1], current_data->level_score[GameContext::Instance().level - 1] + 3);
        }

        state_ = GameState::Win;
        return;
    }

    // 判断死亡
    bool flag = true;
    if (!player->is_alive) {
        if (map_msg->item_choice[4]) {
            for (auto& item_ptr : item_list) {
                if (item_ptr->get_id() == 5) {
                    if (item_ptr->is_ready()) {
                        item_ptr->triggering();
                        player->is_alive = true;
                        flag = false;
                    } else {
                        break;
                    }
                }
            }
        }
        if (flag) {
            mciSendString(_T("play resources/死亡.mp3 from 0"), NULL, 0, NULL);
            mciSendString(_T("stop bgm_normal_1"), NULL, 0, NULL);
            mciSendString(_T("stop bgm_challenge_1"), NULL, 0, NULL);

            if (map_msg->score > current_data->level_score[GameContext::Instance().level][0]) {
                current_data->level_score[GameContext::Instance().level][0] = map_msg->score;
                sort(current_data->level_score[GameContext::Instance().level], current_data->level_score[GameContext::Instance().level] + 3);
            }

            current_data->num_death++;
            GameContext::Instance().pause_back = 0;
            state_ = GameState::Dead;
        }
    }
}

void GameScene::OnDraw()
{
    if (!player || !map_msg) return;

    putimage(0, 0, &img_game_background_1);

    if (GameContext::Instance().level == 10) {
        putimage(0, 0, &img_game_background_2);
    }

    platform_pool.ForEach([](Platform& platform) {
        platform.OnDraw();
    });

    player->OnDraw();

    if (!item_list.empty() && current_item != nullptr) {
        current_item->OnDraw();
    }

    map_msg->OnDraw();
    settextstyle(20, 0, _T("IPix"));

    // 游戏内死亡/胜利展示
    if (state_ != GameState::Playing)
    {
        // 半透明遮罩(用黑底+白色半透明混合模拟)
        setfillcolor(RGB(30, 30, 30));
        solidrectangle(100, 180, 600, 550);

        settextstyle(60, 0, _T("IPix"));
        setbkmode(TRANSPARENT);

        if (state_ == GameState::Win)
        {
            settextcolor(RGB(255, 215, 0));
            outtextxy(200, 220, _T("通关!"));
            settextcolor(RGB(255, 255, 255));
        }
        else
        {
            settextcolor(RGB(255, 50, 50));
            outtextxy(150, 220, _T("Game Over"));
            settextcolor(RGB(255, 255, 255));
        }

        settextstyle(40, 0, _T("IPix"));
        static TCHAR score_text[64];
        _stprintf_s(score_text, _T("最终得分: %d"), map_msg->score);
        outtextxy(210, 320, score_text);

        settextstyle(25, 0, _T("IPix"));
        outtextxy(250, 480, _T("按任意键继续"));
    }
}

void GameScene::OnInput(const ExMessage& msg)
{
    if (!player || !map_msg) return;

    // 死亡/胜利时按任意键导航
    if (state_ != GameState::Playing)
    {
        if (msg.message == WM_KEYUP || msg.message == WM_LBUTTONDOWN)
        {
            if (state_ == GameState::Win)
            {
                int lvl = GameContext::Instance().level;
                if (lvl == 10)
                    scene_manager.SwitchTo(SceneManager::SceneType::SelectMode);
                else
                    scene_manager.SwitchTo(SceneManager::SceneType::SelectLevel);
            }
            else // Dead
            {
                if (GameContext::Instance().level == 10)
                    scene_manager.SwitchTo(SceneManager::SceneType::SelectItem);
                else
                    scene_manager.SwitchTo(SceneManager::SceneType::SelectLevel);
            }
        }
        return;
    }

    player->OnInput(msg);

    if (!map_msg->item_choice.empty() && current_item != nullptr) {
        current_item->OnInput(msg);
    }

    if (msg.message == WM_KEYDOWN) {
        switch (msg.vkcode) {
            case VK_ESCAPE:
                GameContext::Instance().pause_back = true;
                scene_manager.SwitchTo(SceneManager::SceneType::Pause);
                break;
            case 'Z':
                GameContext::Instance().is_debug = !GameContext::Instance().is_debug;
                break;
            case VK_CONTROL:
                if (!item_list.empty() && !current_item->is_in_duration()) {
                    current_item_num = (current_item_num + 1) % item_list.size();
                    current_item = item_list[current_item_num].get();
                }
                break;
        }
    }
}

void GameScene::OnExit()
{
    // 清理事件订阅
    GameContext::Instance().game_events.ClearAll();

    if (!GameContext::Instance().pause_back) {
        player.reset();
        map_msg.reset();
        item_list.clear();
        current_item = nullptr;
    }
}

void GameScene::BindEvents()
{
    auto& events = GameContext::Instance().game_events;

    // ── 玩家着陆事件: 触发平台一次性效果 ──
    events.OnPlayerLanded.Add([this](Player* /*p*/, Platform* plat, int direction) {
        plat->PlatformChange(direction);
    });

    // ── 平台效果事件: 统一修改Player/Map_Msg/Data ──
    events.OnPlatformEffect.Add([this](const PlatformEffect& e) {
        // 分数
        map_msg->score += e.score_delta;

        // 血量
        if (e.health_delta != 0) {
            player->health += e.health_delta;
            if (player->health > 12) player->health = 12;
            if (player->health < 0)  player->health = 0;
        }

        // 地图速度
        if (e.speed_delta != 0) {
            map_msg->speed += e.speed_delta;
            map_msg->real_speed += e.speed_delta;
            if (map_msg->real_speed < 0.6f) {
                map_msg->speed = 0.6f;
                map_msg->real_speed = 0.6f;
            }
        }

        // 边界范围
        if (e.left_delta != 0) {
            map_msg->left_limit += e.left_delta;
            if (map_msg->left_limit < 0) map_msg->left_limit = 0;
        }
        if (e.right_delta != 0) {
            map_msg->right_limit += e.right_delta;
            if (map_msg->right_limit > 550) map_msg->right_limit = 550;
        }

        // 弹跳 (设置玩家竖直速度)
        if (e.bounce_vy != 0) {
            player->velocity.y = e.bounce_vy;
            if (e.bounce_vy < 0) {
                // 向上弹跳 → 离开平台
                player->is_on_platform = false;
                player->down_platform = nullptr;
            }
        }

        // 玩家竖直速度增量 (TLE平台)
        if (e.player_vy_delta != 0) {
            player->velocity.y += e.player_vy_delta;
        }

        // 玩家水平位移 (speed平台)
        if (e.position_x_delta != 0) {
            player->position.x += e.position_x_delta;
        }

        // 音效
        if (e.sound != nullptr) {
            mciSendString(e.sound, NULL, 0, NULL);
        }

        // 统计计数
        if (e.counter_type >= 0) {
            switch (e.counter_type) {
                case 0: current_data->num_AC++;     break;
                case 1: current_data->num_WA++;     break;
                case 2: current_data->num_CE++;     break;
                case 3: current_data->num_TLE++;    break;
                case 4: current_data->num_MLE++;    break;
                case 5: current_data->num_speed++;  break;
                case 6: current_data->num_bounce++; break;
            }
        }
    });

    // ── 道具效果事件: 统一修改Player/Map_Msg ──
    events.OnItemEffect.Add([this](const ItemEffect& e) {
        if (e.set_speed)          map_msg->speed = e.speed;
        if (e.negate_speed)       map_msg->speed = -map_msg->speed;
        if (e.reset_speed)        map_msg->speed = map_msg->real_speed;
        if (e.set_max_speed_y)    player->max_speed_y = e.max_speed_y;
        if (e.set_player_vy)      player->velocity.y = e.player_vy;
        if (e.negate_player_vy)   player->velocity.y = -player->velocity.y;
        if (e.set_health)         player->health = e.health;
        if (e.set_position)       player->SetPosition((int)e.pos_x, (int)e.pos_y);
        if (e.set_player_alive)   player->is_alive = e.alive;
        if (e.set_on_platform)    player->is_on_platform = e.on_platform;
    });
}

void GameScene::GeneratePlatform(PlatformPool& pool)
{
    const int MOD = 100;
    int INTERVAL = 100;
    if (map_msg->speed > 0) {
        INTERVAL = (int)(100 / map_msg->speed);
    } else if (map_msg->speed <= 0) {
        INTERVAL = 2147483647;
    }

    static int counter = 0;
    static int cnt = 0;

    if ((++counter) % INTERVAL == 0) {
        int seed = rand() % MOD + 1;
        int type = 0;
        int sum_weight = 0;
        for (int i = 0; i < 8; i++) {
            if (map_msg->platform_weight[i] != 0) {
                sum_weight += map_msg->platform_weight[i];
                if (seed <= sum_weight) {
                    type = i;
                    break;
                }
            }
        }

        if (type != 0) {
            cnt++;
        } else {
            cnt = 0;
        }
        if (cnt >= 5) {
            type = 0;
        }

        int generater_x = rand() % (500 - 100);

        // 重叠检测：避免新平台与spawn区域已有平台重叠
        const int SPAWN_Y = 720;
        const int SPAWN_CHECK_RANGE = 60;   // Y方向检查范围
        const int MIN_X_GAP = 100;          // 平台最小水平间距(平台宽度)
        const int MAX_RETRIES = 5;
        bool overlap;
        for (int retry = 0; retry < MAX_RETRIES; ++retry) {
            overlap = false;
            for (size_t i = 0; i < pool.Capacity(); ++i) {
                Platform* existing = pool[i];
                if (!existing || !existing->CheckExist()) continue;
                if (std::abs(existing->shape.top - SPAWN_Y) <= SPAWN_CHECK_RANGE) {
                    if (std::abs(generater_x - (int)existing->shape.left) < MIN_X_GAP) {
                        overlap = true;
                        break;
                    }
                }
            }
            if (!overlap) break;
            generater_x = rand() % (500 - 100);
        }

        // 每种平台类型对应的IMAGE
        static IMAGE* images[] = {
            &img_AC_platform, &img_WA_platform, &img_NULL_platform,
            &img_SPEED_RIGHT_platform, &img_SPEED_LEFT_platform,
            &img_MLE_platform, &img_TLE_platform, &img_CE_platform
        };

        Platform* plat = PlatformFactory::Create(type, *images[type], map_msg.get(), pool);
        if (plat) {
            plat->SetPosition(generater_x, SPAWN_Y);
        }
    }
}

void GameScene::DeletePlatform(PlatformPool& pool)
{
    // 标记出界平台
    for (size_t i = 0; i < pool.Capacity(); ++i) {
        Platform* plat = pool[i];
        if (plat && (plat->shape.top < -500 || plat->shape.top > 721)) {
            plat->Disappear();
        }
    }

    // 回收不存在的平台 (修复原swap-and-pop中 i++ 跳过新元素的bug)
    for (size_t i = 0; i < pool.Capacity(); ++i) {
        Platform* plat = pool[i];
        if (plat && !plat->CheckExist()) {
            pool.Release(plat);
        }
    }
}
