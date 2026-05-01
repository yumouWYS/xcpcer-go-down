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
	if (!scene) return;
	current_scene = scene;
	current_scene->OnEnter();
}

// 实现场景间的切换
void SceneManager::SwitchTo(SceneType type)
{
	if (current_scene) {
		current_scene->OnExit();
	}

	Scene* next = nullptr;
	switch (type)
	{
	case SceneType::Menu:
		next = menu_scene.get();
		break;
	case SceneType::Game:
		next = game_scene.get();
		break;
	case SceneType::SelectLevel:
		next = select_level_scene.get();
		break;
	case SceneType::Pause:
		next = pause_scene.get();
		break;
	case SceneType::SetUp:
		next = setup_scene.get();
		break;
	case SceneType::SelectMode:
		next = select_mode_scene.get();
		break;
	case SceneType::Death:
		next = death_scene.get();
		break;
	case SceneType::Achievemnt:
		next = achievement_scene.get();
		break;
	case SceneType::ShowDetail:
		next = showdetail_scene.get();
		break;
	case SceneType::Login:
		next = login_scene.get();
		break;
	case SceneType::Win:
		next = win_scene.get();
		break;
	case SceneType::SelectItem:
		next = select_items_scene.get();
		break;
	case SceneType::Rank:
		next = rank_scene.get();
		break;
	default:
		return;
	}

	if (!next) return;
	current_scene = next;
	current_scene->OnEnter();
}

// 更新场景的函数
void SceneManager::OnUpdate()
{
	if (current_scene) current_scene->OnUpdate();
}

// 绘制场景的函数
void SceneManager::OnDraw()
{
	if (current_scene) current_scene->OnDraw();
}

// 接受输入的函数
void SceneManager::OnInput(const ExMessage& msg)
{
	if (current_scene) current_scene->OnInput(msg);
}
