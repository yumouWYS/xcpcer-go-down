#include <memory>
#include "scene_manager.h"

extern std::unique_ptr<Scene> game_scene;
extern std::unique_ptr<Scene> menu_scene;
extern std::unique_ptr<Scene> achievement_scene;
extern std::unique_ptr<Scene> death_scene;
extern std::unique_ptr<Scene> select_mode_scene;
extern std::unique_ptr<Scene> pause_scene;
extern std::unique_ptr<Scene> select_level_scene;
extern std::unique_ptr<Scene> setup_scene;
extern std::unique_ptr<Scene> showdetail_scene;
extern std::unique_ptr<Scene> login_scene;
extern std::unique_ptr<Scene> win_scene;
extern std::unique_ptr<Scene> select_items_scene;
extern std::unique_ptr<Scene> rank_scene;

// 设置当前的场景
void SceneManager::SetCurrentScene(Scene* scene)
{
	// 设置当前的场景为scene
	current_scene = scene;
	// 并且进入当前的场景
	current_scene->OnEnter();
}

// 实现场景间的切换
void SceneManager::SwitchTo(SceneType type)
{
	// 退出旧场景
	current_scene->OnExit();
	// 选择新场景
	switch (type)
	{
	case SceneType::Menu:
		current_scene = menu_scene.get();
		break;
	case SceneType::Game:
		current_scene = game_scene.get();
		break;
	case SceneType::SelectLevel:
		current_scene = select_level_scene.get();
		break;
	case SceneType::Pause:
		current_scene = pause_scene.get();
		break;
	case SceneType::SetUp:
		current_scene = setup_scene.get();
		break;
	case SceneType::SelectMode:
		current_scene = select_mode_scene.get();
		break;
	case SceneType::Death:
		current_scene = death_scene.get();
		break;
	case SceneType::Achievemnt:
		current_scene = achievement_scene.get();
		break;
	case SceneType::ShowDetail:
		current_scene = showdetail_scene.get();
		break;
	case SceneType::Login:
		current_scene = login_scene.get();
		break;
	case SceneType::Win:
		current_scene = win_scene.get();
		break;
	case SceneType::SelectItem:
		current_scene = select_items_scene.get();
		break;
	case SceneType::Rank:
		current_scene = rank_scene.get();
		break;
	default:
		break;
	}
	// 进入新场景
	current_scene->OnEnter();
}

// 更新场景的函数
void SceneManager::OnUpdate()
{
	current_scene->OnUpdate();
}

// 绘制场景的函数
void SceneManager::OnDraw()
{
	current_scene->OnDraw();
}

// 接受输入的函数
void SceneManager::OnInput(const ExMessage& msg)
{
	current_scene->OnInput(msg);
}
