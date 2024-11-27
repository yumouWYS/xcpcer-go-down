#include "map_scene.h"
#include "../scene_manager/scene_manager.h"
#include "../../player/player.h"
#include "../../map/map.h" // 假设有一个 Map 类来处理地图逻辑

extern SceneManager scene_manager;
extern Player* player;

void MapScene::OnEnter() {
    // 加载地图资源，这里假设有一个 LoadMap 函数
    Map* map = new Map(); 
    if (map->Load()) {
        // 地图加载成功后，可以初始化玩家位置等
        player = new Player();
        player->SetPosition(map->GetStartX(), map->GetStartY());
    }
    else {
        // 地图加载失败，可能需要处理错误
        delete map;
        // 可以切换到错误场景或退出游戏
        scene_manager.SwitchTo(SceneManager::SceneType::Menu);
    }
    // 注意：这里我们假设 Map 类自己管理其生命周期，或者在其他地方被适当清理
}

void MapScene::OnUpdate() {
    if (player) {
        player->OnUpdate();
        // 检查玩家是否与地图上的某些对象（如障碍物、敌人等）发生碰撞
        // 这里省略了具体的碰撞检测逻辑，因为它可能依赖于 Map 类的实现
    }
    // 地图特有的更新逻辑，如动画、敌人AI等
}

void MapScene::OnDraw() {
    // 绘制地图背景
    // 假设 Map 类有一个 Draw 方法来绘制整个地图
    Map* map;
    map->Draw();
    

    // 绘制玩家
    if (player) {
        player->OnDraw();
    }

    // 绘制其他UI元素，如当前关卡信息
    static TCHAR text[64];
    _stprintf_s(text, _T("当前关卡: 地图1"), level + 1); 
    outtextxy(10, 100, text);

    // 其他提示信息
    outtextxy(10, 120, _T("AD 移动 P暂停 k跳跃 ESC退出到主菜单"));
}

void MapScene::OnInput(const ExMessage& msg) {
    if (msg.message == WM_KEYDOWN) {
        if (player) {
            player->OnInput(msg);
        }

        switch (msg.vkcode) {
        case 'P':
            scene_manager.SwitchTo(SceneManager::SceneType::Pause);
            break;
        case VK_ESCAPE:
            scene_manager.SwitchTo(SceneManager::SceneType::Menu);
            break;
            // 可以添加其他按键处理逻辑
        }
    }
}

void MapScene::OnExit() {
    // 清理资源，如释放地图对象
    
    std::cout << "退出地图场景" << std::endl;
}


