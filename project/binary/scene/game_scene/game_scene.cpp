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
#include "../../items/item_carefully_BBQ/item_carefully_BBQ.h"
#include "../../items/item_ctrl_Z/item_ctrl_Z.h"
#include "../../items/item_helpme_awei/item_helpme_awei.h"
#include "../../items/item_hiraijin/item_hiraijin.h"
#include "../../items/item_once_again/item_once_again.h"
#include "../../items/item_the_world/item_the_world.h"

#include "../../core/game_context.h"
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
extern std::vector<std::unique_ptr<Platform>> platform_list;

extern std::vector<Data> data_list;
extern Data* current_data;

void GameScene::OnEnter()
{
    mciSendString(_T("stop bgm_menu_1 "), NULL, 0, NULL);
    if (GameContext::Instance().level == 10) {
        mciSendString(_T("play bgm_challenge_1 repeat"), NULL, 0, NULL);
    } else {
        mciSendString(_T("play bgm_normal_1 repeat"), NULL, 0, NULL);
    }

    srand((unsigned)time(NULL));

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
                switch (i) {
                    case 0:
                        item_list.push_back(std::make_unique<item_carefully_BBQ>(player.get(), map_msg.get()));
                        break;
                    case 1:
                        item_list.push_back(std::make_unique<item_ctrl_Z>(player.get(), map_msg.get()));
                        break;
                    case 2:
                        item_list.push_back(std::make_unique<item_helpme_awei>(player.get(), map_msg.get()));
                        break;
                    case 3:
                        item_list.push_back(std::make_unique<item_hiraijin>(player.get(), map_msg.get()));
                        break;
                    case 4:
                        item_list.push_back(std::make_unique<item_once_again>(player.get(), map_msg.get()));
                        break;
                    case 5:
                        item_list.push_back(std::make_unique<item_the_world>(player.get(), map_msg.get()));
                        break;
                    default:
                        break;
                }
            }
        }
        if (!item_list.empty()) {
            current_item = item_list.begin()->get();
            current_item_num = 0;
        }

        // 重置平台参数
        platform_list.clear();

        // 放置初始的几个平台
        platform_list.push_back(std::make_unique<ACPlatform>(img_AC_platform, map_msg.get()));
        platform_list.back()->SetPosition(0, 514 + 100);
        platform_list.push_back(std::make_unique<NULLPlatform>(img_NULL_platform, map_msg.get()));
        platform_list.back()->SetPosition(114, 414 + 100);
        platform_list.push_back(std::make_unique<WAPlatform>(img_WA_platform, map_msg.get()));
        platform_list.back()->SetPosition(100, 314 + 100);
        platform_list.push_back(std::make_unique<NULLPlatform>(img_NULL_platform, map_msg.get()));
        platform_list.back()->SetPosition(330, 214 + 100);
        platform_list.push_back(std::make_unique<NULLPlatform>(img_NULL_platform, map_msg.get()));
        platform_list.back()->SetPosition(214, 114 + 100);
    }
}

void GameScene::OnUpdate()
{
    if (!player || !map_msg) return;

    GeneratePlatform(platform_list);

    if (!platform_list.empty()) {
        for (auto& platform : platform_list) {
            platform->OnUpdate();
        }
    }

    player->OnUpdate();

    if (!item_list.empty()) {
        for (auto& item_ptr : item_list) {
            item_ptr->OnUpdate();
        }
    }

    // 删除出界的平台
    DeletePlatform(platform_list);

    // 判断胜利
    if (map_msg->score >= map_msg->target_score) {
        mciSendString(_T("stop bgm_normal_1"), NULL, 0, NULL);
        mciSendString(_T("stop bgm_challenge_1"), NULL, 0, NULL);

        static TCHAR text[64];
        _stprintf_s(text, _T("你通关了!"));
        MessageBox(GetHWnd(), text, _T("Win"), MB_OK);

        if (GameContext::Instance().level >= current_data->unlocked_level) {
            current_data->unlocked_level = GameContext::Instance().level + 1;
        }

        if (map_msg->score >= current_data->level_score[GameContext::Instance().level][0]) {
            current_data->level_score[GameContext::Instance().level][0] = map_msg->score;
            sort(current_data->level_score[GameContext::Instance().level], current_data->level_score[GameContext::Instance().level] + 3);
        }

        scene_manager.SwitchTo(SceneManager::SceneType::Win);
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

            static TCHAR text[64];
            _stprintf_s(text, _T("最终得分:%d !"), map_msg->score);
            MessageBox(GetHWnd(), text, _T("Game Over"), MB_OK);

            if (map_msg->score > current_data->level_score[GameContext::Instance().level][0]) {
                current_data->level_score[GameContext::Instance().level][0] = map_msg->score;
                sort(current_data->level_score[GameContext::Instance().level], current_data->level_score[GameContext::Instance().level] + 3);
            }

            current_data->num_death++;
            GameContext::Instance().pause_back = 0;
            scene_manager.SwitchTo(SceneManager::SceneType::Death);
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

    for (auto& platform : platform_list) {
        platform->OnDraw();
    }

    player->OnDraw();

    if (!item_list.empty() && current_item != nullptr) {
        current_item->OnDarw();
    }

    map_msg->OnDraw();
    settextstyle(20, 0, _T("IPix"));
}

void GameScene::OnInput(const ExMessage& msg)
{
    if (!player || !map_msg) return;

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
    if (!GameContext::Instance().pause_back) {
        player.reset();
        map_msg.reset();
        item_list.clear();
        current_item = nullptr;
    }
}

void GameScene::GeneratePlatform(std::vector<std::unique_ptr<Platform>>& platform_list)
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
        switch (type) {
            case 0:  // AC
                platform_list.push_back(std::make_unique<ACPlatform>(img_AC_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 1:  // WA
                platform_list.push_back(std::make_unique<WAPlatform>(img_WA_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 2:  // NULL
                platform_list.push_back(std::make_unique<NULLPlatform>(img_NULL_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 3:  // speed
                platform_list.push_back(std::make_unique<speed_Platform>(img_SPEED_RIGHT_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 4:  // bounce
                platform_list.push_back(std::make_unique<bounce_Platform>(img_SPEED_LEFT_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 5:  // MLE
                platform_list.push_back(std::make_unique<MLEPlatform>(img_MLE_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 6:  // TLE
                platform_list.push_back(std::make_unique<TLEPlatform>(img_TLE_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            case 7:  // CE
                platform_list.push_back(std::make_unique<CEPlatform>(img_CE_platform, map_msg.get()));
                platform_list.back()->SetPosition(generater_x, 720);
                break;
            default:
                break;
        }
    }
}

void GameScene::DeletePlatform(std::vector<std::unique_ptr<Platform>>& platform_list)
{
    for (auto& platform : platform_list) {
        if (platform->shape.top < -500 || platform->shape.top > 721) {
            platform->Disappear();
        }
    }

    for (size_t i = 0; i < platform_list.size(); i++) {
        if (!platform_list[i]->CheckExist()) {
            std::swap(platform_list[i], platform_list.back());
            platform_list.pop_back();
        }
    }
}
