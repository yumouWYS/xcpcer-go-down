/*

	锟斤拷锟斤拷锟斤拷:全锟斤拷锟皆?
	锟斤拷锟斤拷:
		1.全锟街憋拷锟斤拷锟侥讹拷锟斤拷
		2.锟截诧拷锟斤拷源锟斤拷锟斤拷锟斤拷锟绞硷拷锟?

*/

#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "core/game_context.h"
#include "core/game_config.h"

// 锟斤拷锟斤拷锟斤拷锟酵凤拷募锟?
#include "scene/game_scene/game_scene.h"					// 锟斤拷戏锟斤拷锟斤拷
#include "scene/menu_scene/menu_scene.h"					// 锟剿碉拷锟斤拷锟斤拷
#include "scene/achievement_scene/achievement_scene.h"		// 锟缴就斤拷锟斤拷
#include "scene/death_scene/death_scene.h"					// 锟斤拷锟斤拷锟斤拷锟斤拷
#include "scene/select_mode_scene/select_mode_scene.h"		// 选锟斤拷模式锟斤拷锟斤拷
#include "scene/pause_scene/pause_scene.h"					// 锟斤拷停锟斤拷锟斤拷
#include "scene/scene/scene.h"								// 锟斤拷锟斤拷锟斤拷锟斤拷
#include "scene/scene_manager/scene_manager.h"				// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
#include "scene/select_level_scene/select_level_scene.h"	// 选锟斤拷乜锟斤拷锟斤拷锟?
#include "scene/set_up_scene/set_up_scene.h"				// 锟斤拷锟矫斤拷锟斤拷
#include "scene/CG_scene/CG_scene.h"				        // CG锟斤拷锟斤拷
#include "scene/win_scene/win_scene.h"				        // 胜锟斤拷锟斤拷锟斤拷
#include "scene/show_detail_scene/show_detail_scene.h"		// 锟斤拷锟斤拷锟斤拷锟角斤拷锟斤拷
#include "scene/login_scene/login_scene.h"					// 注锟斤拷,锟斤拷锟斤拷锟斤拷锟?
#include "scene/select_items_scene/select_items_scene.h"	// 选锟斤拷锟斤拷呓锟斤拷锟?
#include "scene/rank_scene/rank_scene.h"					// 选锟斤拷锟斤拷呓锟斤拷锟?

// 锟截匡拷锟斤拷锟酵凤拷募锟?
#include "map/map.h"

// 锟斤拷锟斤拷锟斤拷头锟侥硷拷
#include "player/player.h"

// 平台锟斤拷锟酵凤拷募锟?
#include "platform/platform/platform.h"
#include "core/platform_pool.h"

// 锟斤拷钮锟斤拷锟酵凤拷募锟?
#include "button/button/button.h"
#include "button/generic_scene_button/generic_scene_button.h"
#include "button/menu_button/menu_button.h"
#include "button/select_mode_button/select_mode_button.h"
#include "button/pause_button/pause_button.h"
#include "button/achievement_button/achievement_button.h"
#include "button/music_control_button/set_up_button.h"
#include "button/login_button/login_button.h"

// 使锟斤拷图锟斤拷锟斤拷转锟斤拷锟斤拷,锟斤拷锟斤拷锟酵硷拷锟斤拷锟皆达拷锟斤拷谐锟绞硷拷锟?
extern void FlipAtlas(Atlas& src, Atlas& dst);

// 游戏常量已迁移至 core/game_config.h
// 全局状态已迁移至 GameContext 单例
// 访问方式: GameContext::Instance().running 等

// 锟斤拷锟斤拷图片锟斤拷锟斤拷

// 锟斤拷锟斤拷图

IMAGE img_menu_background;           // 锟剿碉拷

IMAGE img_select_mode_background;	 // 选锟斤拷模式

IMAGE img_select_level_background;   // 选锟斤拷乜锟?

IMAGE img_game_background_1;         // 锟斤拷通模式
IMAGE img_game_background_2;         // 锟斤拷战模式

IMAGE img_death_background;          // 锟斤拷锟斤拷

IMAGE img_achievement_background;    // 锟缴撅拷

IMAGE img_pause_background;			 // 锟斤拷停

IMAGE img_set_up_background;		 // 锟斤拷锟斤拷

IMAGE img_ending_background;         // 通锟斤拷

IMAGE img_detail_background;         // 锟斤拷戏说锟斤拷
IMAGE img_ending_detail;
IMAGE img_death_detail;

IMAGE img_rank_background;           // 锟斤拷锟叫帮拷


IMAGE img_win_background;            // 胜锟斤拷


IMAGE img_showdetail_background;     // 锟斤拷锟斤拷锟斤拷锟斤拷

IMAGE img_login_background;          // 锟斤拷录

// 锟斤拷锟侥拷锟酵计?
IMAGE img_player_idle;

// 锟斤拷锟窖拷锟酵计?
IMAGE img_player_health;

// 平台
IMAGE img_NULL_platform;
IMAGE img_AC_platform;
IMAGE img_WA_platform;
IMAGE img_CE_platform;
IMAGE img_SPEED_RIGHT_platform;
IMAGE img_SPEED_LEFT_platform;
IMAGE img_TLE_platform;
IMAGE img_MLE_platform;

// 锟缴撅拷
IMAGE img_achievement[20];

//锟斤拷锟斤拷
IMAGE image_item_carefully_BBQ;
IMAGE image_item_ctrl_Z;
IMAGE image_item_helpme_awei;
IMAGE image_item_hiraijin;
IMAGE image_item_once_again;
IMAGE image_item_the_world;
IMAGE item_hiraijin_sign;


IMAGE select_items_yes;
// 锟斤拷锟斤拷图锟斤拷锟斤拷锟斤拷
Atlas atlas_player_left;
Atlas atlas_player_right;
Atlas atlas_player_fall_idle;
Atlas atlas_CG;

// 按钮对象
// 菜单
std::unique_ptr<Button> btn_menu_start;
std::unique_ptr<Button> btn_menu_setup;
std::unique_ptr<Button> btn_menu_show_detail;
std::unique_ptr<Button> btn_menu_rank;
std::unique_ptr<Button> btn_menu_achievement;
std::unique_ptr<MenuExitButton> btn_menu_exit;

//音乐按钮
std::unique_ptr<MusicBKUP> btn_musicbkup;
std::unique_ptr<MusicBKDown> btn_musicbkdown;
std::unique_ptr<MusicEFUP> btn_musiceffup;
std::unique_ptr<MusicEFDown> btn_musiceffdown;

// 选择模式
std::unique_ptr<Button> btn_select_mode_normal;
std::unique_ptr<SelectModeChallengeButton> btn_select_mode_challenge;
std::unique_ptr<Button> btn_select_mode_return;

// 暂停
std::unique_ptr<Button> btn_pause_backgame;
std::unique_ptr<PauseBackMenuButton> btn_pause_backmenu;
std::unique_ptr<Button> btn_pause_setup;

// 成就
std::unique_ptr<Button> btn_achievement_rtmenu;
std::unique_ptr<AchievementDetailButton> btn_achievement_detail;

// 关于我们
std::unique_ptr<Button> btn_showus_return;

// 胜利
std::unique_ptr<Button> btn_win_next;
std::unique_ptr<Button> btn_win_return;

// 登录
std::unique_ptr<LoginNewButton> btn_login_new;
std::unique_ptr<LoginDeleteButton> btn_login_delete;
std::unique_ptr<Button> btn_login_return;

// 按钮组
ButtonGroup menu_btn_group;
ButtonGroup pause_btn_group;
ButtonGroup select_mode_btn_group;
ButtonGroup login_btn_group;
ButtonGroup achievement_btn_group;
ButtonGroup setup_btn_group;

// 锟斤拷锟藉按钮锟斤拷锟斤拷锟斤拷
// 锟剿碉拷
RECT region_menu_start;
RECT region_menu_show_detail;
RECT region_menu_setup;
RECT region_menu_rank;
RECT region_menu_achievement;
RECT region_menu_exit;

// 锟斤拷停锟斤拷锟斤拷
RECT region_pause_backgame;
RECT region_pause_backmenu;
RECT region_pause_setup;
// 选锟斤拷模式
RECT region_select_mode_normal;
RECT region_select_mode_challenge;
RECT region_select_mode_return;
// 锟缴撅拷
RECT region_achievement_rtmenu;
RECT region_achievement_detail;
// 锟斤拷锟斤拷锟接硷拷锟斤拷钮锟斤拷锟斤拷
RECT region_setting_musicbkup;
RECT region_setting_musicbkdown;
RECT region_setting_musiceffup;
RECT region_setting_musiceffdown;

// 锟斤拷锟斤拷锟斤拷锟斤拷
RECT region_showus_return;

// 胜锟斤拷
RECT region_win_next;
RECT region_win_return;


// 锟斤拷录
RECT region_login_new;
RECT region_login_delete;
RECT region_login_return;


// 场景对象
std::unique_ptr<Scene> game_scene;
std::unique_ptr<Scene> menu_scene;
std::unique_ptr<Scene> achievement_scene;
std::unique_ptr<Scene> death_scene;
std::unique_ptr<Scene> select_mode_scene;
std::unique_ptr<Scene> pause_scene;
std::unique_ptr<Scene> select_level_scene;
std::unique_ptr<Scene> setup_scene;
std::unique_ptr<Scene> detail_scene;
std::unique_ptr<Scene> rank_scene;
std::unique_ptr<Scene> win_scene;
std::unique_ptr<Scene> CG_scene;
std::unique_ptr<Scene> select_items_scene;

std::unique_ptr<Scene> showdetail_scene;
std::unique_ptr<Scene> login_scene;

// 锟斤拷锟藉场锟斤拷锟斤拷锟斤拷锟斤拷
SceneManager scene_manager;

// 玩家动画对象
std::unique_ptr<Animation> animation_player_left;
std::unique_ptr<Animation> animation_player_right;
std::unique_ptr<Animation> animation_player_idle;
std::unique_ptr<Animation> animation_player_fall_idle;


// 平台对象池 (替代 std::vector 的频繁 new/delete)
PlatformPool platform_pool;

// 关卡数据 (运行时从 resources/levels.dat 加载)
struct Map_massage map_massage[11];

// 锟斤拷锟斤拷图片锟截材诧拷锟斤拷始锟斤拷图锟斤拷
void LoadImageAndAtlas()
{
	// 锟斤拷锟诫背锟斤拷图

	loadimage(&img_menu_background, _T("resources/menu_background.png"));                   // 锟斤拷锟斤拷说锟斤拷锟斤拷锟?

	loadimage(&img_select_mode_background, _T("resources/select_mode_background.png")); 	// 锟斤拷锟斤拷选锟斤拷模式锟斤拷锟斤拷

	loadimage(&img_select_level_background, _T("resources/select_level_background.png"));   // 锟斤拷锟斤拷选锟斤拷乜锟斤拷锟斤拷锟?

	loadimage(&img_game_background_1, _T("resources/game_background_1.png"));               // 锟斤拷锟斤拷锟斤拷通锟斤拷戏锟斤拷锟斤拷
	loadimage(&img_game_background_2, _T("resources/game_background_2.png"));               // 锟斤拷锟斤拷锟斤拷通锟斤拷戏锟斤拷锟斤拷

	loadimage(&img_death_background, _T("resources/game_over.png"));                        // 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷

	loadimage(&img_achievement_background, _T("resources/achievement_background.png"));		// 锟斤拷锟斤拷删捅锟斤拷锟?

	loadimage(&img_win_background, _T("resources/ending_1.png"));               	        // 锟斤拷锟斤拷胜锟斤拷锟斤拷锟斤拷

	loadimage(&img_detail_background, _T("resources/detail_scene_background.jpg"));         // 锟斤拷锟斤拷锟斤拷戏说锟斤拷锟斤拷锟斤拷图

	loadimage(&img_ending_detail, _T("resources/ending_1.png"), 190, 190, false);           // 锟斤拷锟斤拷锟斤拷戏胜锟斤拷锟斤拷锟斤拷

	loadimage(&img_death_detail, _T("resources/game_over.png"), 190, 190, false);           // 锟斤拷锟斤拷锟斤拷戏失锟杰憋拷锟斤拷

	loadimage(&img_rank_background, _T("resources/rank_scene_background.png"));             // 锟斤拷锟斤拷锟斤拷锟叫榜背撅拷

	loadimage(&img_set_up_background, _T("resources/setup_background.png"), 700, 700);      // 锟斤拷锟斤拷锟斤拷锟矫斤拷锟芥背锟斤拷

	loadimage(&img_pause_background, _T("resources/pause_background.png"), 700, 700);       // 锟斤拷锟斤拷锟斤拷停锟斤拷锟芥背锟斤拷

	loadimage(&img_login_background, _T("resources/login_background.png"), 700, 700);       // 锟斤拷锟斤拷锟铰糽ogin锟斤拷锟芥背锟斤拷

	// 锟斤拷锟斤拷删锟酵计?
	for (int i = 0;i < 20;i++)
	{
		TCHAR path_file[256];

		_stprintf_s(path_file, _T("resources/achievement_%d.jpg"), i);
		loadimage(&img_achievement[i], path_file, 150, 150);
	}

	// 锟斤拷锟侥拷锟酵计?
	loadimage(&img_player_idle, _T("resources/player_idle_1.png"), PLAYER_WIDTH, PLAYER_HEIGHT);
	// 锟斤拷锟窖拷锟酵计?
	loadimage(&img_player_health, _T("resources/player_health.png"), 16, 16);

	// 锟斤拷锟斤拷图片
	loadimage(&image_item_carefully_BBQ, _T("resources/image_item_carefully_BBQ.png"), 100, 100);
	loadimage(&image_item_ctrl_Z, _T("resources/image_item_ctrl_Z.png"), 100, 100);
	loadimage(&image_item_helpme_awei, _T("resources/image_item_helpme_awei.png"), 100, 100);
	loadimage(&image_item_hiraijin, _T("resources/image_item_hiraijin.png"), 100, 100);
	loadimage(&image_item_once_again, _T("resources/image_item_once_again.png"), 100, 100);
	loadimage(&image_item_the_world, _T("resources/image_item_the_world.png"), 100, 100);
	loadimage(&item_hiraijin_sign, _T("resources/item_hiraijin_sign.png"));

	loadimage(&select_items_yes, _T("resources/select_items_yes.png"), 100, 100);

	// 锟斤拷锟斤拷锟斤拷锟酵硷拷锟?

	atlas_player_left.LoadFromFile(_T("resources/left_walk_%d.png"), 6, 0);
	// 锟斤拷锟斤拷锟斤拷锟酵硷拷锟?
	FlipAtlas(atlas_player_left, atlas_player_right);
	// 锟斤拷锟斤拷锟阶雇硷拷锟?

	atlas_player_fall_idle.LoadFromFile(_T("resources/idle_fall_%d.png"), 5, 0);

	// CG图锟斤拷

	atlas_CG.LoadFromFile(_T("resources/cg_%d.png"), 12, 1);

	// 平台图片
	loadimage(&img_NULL_platform, _T("resources/NULL.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_AC_platform, _T("resources/AC.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_WA_platform, _T("resources/WA.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_CE_platform, _T("resources/CE.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_SPEED_RIGHT_platform, _T("resources/SPEED_RIGHT.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_SPEED_LEFT_platform, _T("resources/bounce.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_TLE_platform, _T("resources/TLE.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
	loadimage(&img_MLE_platform, _T("resources/MLE.png"), PLATFORM_WIDTH, PLATFORM_HEIGHT);
}

// 锟斤拷锟诫按钮锟截材诧拷锟斤拷始锟斤拷
void LoadButton()
{
	// 锟剿碉拷锟斤拷钮
	const int MENU_BUTTON_WIDTH = 115;
	const int MENU_BUTTON_HEIGHT = 45;

	// 锟斤拷锟斤拷start_game(锟斤拷始锟斤拷戏)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_menu_start.left = 200;
	region_menu_start.right = region_menu_start.left + MENU_BUTTON_WIDTH;
	region_menu_start.top = 210;
	region_menu_start.bottom = region_menu_start.top + MENU_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_menu_start = std::make_unique<GenericSceneButton>(region_menu_start,
		_T("resources/menu_start_game_idle.png"), _T("resources/menu_start_game_hovered.png"), _T("resources/menu_start_game_hovered.png"), MENU_BUTTON_WIDTH, MENU_BUTTON_HEIGHT, SceneManager::SceneType::Login);


	// 锟斤拷锟斤拷show_detail(锟斤拷戏说锟斤拷)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_menu_show_detail.left = 200;
	region_menu_show_detail.right = region_menu_show_detail.left + MENU_BUTTON_WIDTH;
	region_menu_show_detail.top = 280;
	region_menu_show_detail.bottom = region_menu_show_detail.top + MENU_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_menu_show_detail = std::make_unique<GenericSceneButton>(region_menu_show_detail,
		_T("resources/menu_show_detail_idle.png"), _T("resources/menu_show_detail_hovered.png"), _T("resources/menu_show_detail_hovered.png"), MENU_BUTTON_WIDTH, MENU_BUTTON_HEIGHT, SceneManager::SceneType::ShowDetail);


	// 锟斤拷锟斤拷setup(锟斤拷戏锟斤拷锟斤拷)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_menu_setup.left = 200;
	region_menu_setup.right = region_menu_setup.left + MENU_BUTTON_WIDTH;
	region_menu_setup.top = 350;
	region_menu_setup.bottom = region_menu_setup.top + MENU_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_menu_setup = std::make_unique<GenericSceneButton>(region_menu_setup,
		_T("resources/menu_setup_idle.png"), _T("resources/menu_setup_hovered.png"), _T("resources/menu_setup_hovered.png"), MENU_BUTTON_WIDTH, MENU_BUTTON_HEIGHT, SceneManager::SceneType::SetUp);


	// 锟斤拷锟斤拷rank(锟斤拷锟叫帮拷)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_menu_rank.left = 370;
	region_menu_rank.right = region_menu_rank.left + MENU_BUTTON_WIDTH;
	region_menu_rank.top = 210;
	region_menu_rank.bottom = region_menu_rank.top + MENU_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_menu_rank = std::make_unique<GenericSceneButton>(region_menu_rank,
		_T("resources/menu_rank_idle.png"), _T("resources/menu_rank_hovered.png"), _T("resources/menu_rank_hovered.png"), MENU_BUTTON_WIDTH, MENU_BUTTON_HEIGHT, SceneManager::SceneType::Rank);


	// 锟斤拷锟斤拷achievement(锟缴撅拷)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_menu_achievement.left = 370;
	region_menu_achievement.right = region_menu_achievement.left + MENU_BUTTON_WIDTH;
	region_menu_achievement.top = 280;
	region_menu_achievement.bottom = region_menu_achievement.top + MENU_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_menu_achievement = std::make_unique<GenericSceneButton>(region_menu_achievement,
		_T("resources/menu_achievement_idle.png"), _T("resources/menu_achievement_hovered.png"), _T("resources/menu_achievement_hovered.png"), MENU_BUTTON_WIDTH, MENU_BUTTON_HEIGHT, SceneManager::SceneType::Achievemnt);


	// 锟斤拷锟斤拷exit(锟剿筹拷锟斤拷戏)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_menu_exit.left = 370;
	region_menu_exit.right = region_menu_exit.left + MENU_BUTTON_WIDTH;
	region_menu_exit.top = 350;
	region_menu_exit.bottom = region_menu_exit.top + MENU_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_menu_exit = std::make_unique<MenuExitButton>(region_menu_exit,
		_T("resources/menu_exit_idle.png"), _T("resources/menu_exit_hovered.png"), _T("resources/menu_exit_hovered.png"), MENU_BUTTON_WIDTH, MENU_BUTTON_HEIGHT);

	//--------------------------------------------------------------------------------------------------------------------------

	// 选锟斤拷模式锟斤拷钮
	const int SELECT_MODE_BUTTON_WIDTH = 155;
	const int SELECT_MODE_BUTTON_HEIGHT = 60;

	// 锟斤拷锟斤拷normal(锟斤拷通模式)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_select_mode_normal.left = 260;
	region_select_mode_normal.right = region_select_mode_normal.left + SELECT_MODE_BUTTON_WIDTH;
	region_select_mode_normal.top = 190;
	region_select_mode_normal.bottom = region_select_mode_normal.top + SELECT_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_select_mode_normal = std::make_unique<GenericSceneButton>(region_select_mode_normal,
		_T("resources/select_mode_normal_idle.png"), _T("resources/select_mode_normal_hovered.png"), _T("resources/select_mode_normal_hovered.png"), SELECT_MODE_BUTTON_WIDTH, SELECT_MODE_BUTTON_HEIGHT, SceneManager::SceneType::SelectLevel);

	// 锟斤拷锟斤拷challenge(锟斤拷战模式)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_select_mode_challenge.left = 260;
	region_select_mode_challenge.right = region_select_mode_challenge.left + SELECT_MODE_BUTTON_WIDTH;
	region_select_mode_challenge.top = 280;
	region_select_mode_challenge.bottom = region_select_mode_challenge.top + SELECT_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_select_mode_challenge = std::make_unique<SelectModeChallengeButton>(region_select_mode_challenge,
		_T("resources/select_mode_challenge_idle.png"), _T("resources/select_mode_challenge_hovered.png"), _T("resources/select_mode_challenge_hovered.png"), SELECT_MODE_BUTTON_WIDTH, SELECT_MODE_BUTTON_HEIGHT);


	// 锟斤拷锟斤拷return(锟斤拷锟截菜碉拷)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_select_mode_return.left = 260;
	region_select_mode_return.right = region_select_mode_return.left + SELECT_MODE_BUTTON_WIDTH;
	region_select_mode_return.top = 370;
	region_select_mode_return.bottom = region_select_mode_return.top + SELECT_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_select_mode_return = std::make_unique<GenericSceneButton>(region_select_mode_return,
		_T("resources/select_mode_return_idle.png"), _T("resources/select_mode_return_hovered.png"), _T("resources/select_mode_return_hovered.png"), SELECT_MODE_BUTTON_WIDTH, SELECT_MODE_BUTTON_HEIGHT, SceneManager::SceneType::Menu);

	//--------------------------------------------------------------------------------------------------------------------------

	// 锟斤拷锟斤拷锟斤拷锟角帮拷钮
	const int SHOWUS_BUTTON_WIDTH = 155;
	const int SHOWUS_BUTTON_HEIGHT = 60;

	// 锟斤拷锟斤拷showus_return锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_showus_return.left = 520;
	region_showus_return.right = region_showus_return.left + SHOWUS_BUTTON_WIDTH;
	region_showus_return.top = 600;
	region_showus_return.bottom = region_showus_return.top + SHOWUS_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_showus_return = std::make_unique<GenericSceneButton>(region_showus_return,
		_T("resources/select_mode_return_idle.png"), _T("resources/select_mode_return_hovered.png"), _T("resources/select_mode_return_hovered.png"), SHOWUS_BUTTON_WIDTH, SHOWUS_BUTTON_HEIGHT, SceneManager::SceneType::Menu);

	//--------------------------------------------------------------------------------------------------------------------------


	// 胜锟斤拷锟斤拷钮
	const int WIN_BUTTON_WIDTH = 155;
	const int WIN_BUTTON_HEIGHT = 60;

	// 锟斤拷锟斤拷win_return锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_win_return.left = 155;
	region_win_return.right = region_win_return.left + WIN_BUTTON_WIDTH;
	region_win_return.top = 450;
	region_win_return.bottom = region_win_return.top + WIN_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_win_return = std::make_unique<GenericSceneButton>(region_win_return,
		_T("resources/select_mode_return_idle.png"), _T("resources/select_mode_return_hovered.png"), _T("resources/select_mode_return_hovered.png"), WIN_BUTTON_WIDTH, WIN_BUTTON_HEIGHT, SceneManager::SceneType::Menu);

	// 锟斤拷锟斤拷win_next锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_win_next.left = 390;
	region_win_next.right = region_win_next.left + WIN_BUTTON_WIDTH;
	region_win_next.top = 450;
	region_win_next.bottom = region_win_next.top + WIN_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_win_next = std::make_unique<GenericSceneButton>(region_win_next,
		_T("resources/select_mode_normal_idle.png"), _T("resources/select_mode_normal_hovered.png"), _T("resources/select_mode_normal_hovered.png"), WIN_BUTTON_WIDTH, WIN_BUTTON_HEIGHT, SceneManager::SceneType::Next);


	//---------------------------------------------------------------------------------------------

	// 锟斤拷锟斤拷锟斤拷锟斤拷锟接硷拷锟斤拷钮锟截诧拷


	// 锟斤拷锟斤拷锟斤拷钮锟斤拷小锟斤拷锟斤拷
	const int MUSIC_SET_BUTTON_WIDTH = 55;
	const int MUSIC_SET_BUTTON_HEIGHT = 45;

	region_setting_musicbkup.left = 540;
	region_setting_musicbkup.right = region_setting_musicbkup.left + MUSIC_SET_BUTTON_WIDTH;
	region_setting_musicbkup.top = 330;
	region_setting_musicbkup.bottom = region_setting_musicbkup.top + MUSIC_SET_BUTTON_HEIGHT;

	btn_musicbkup = std::make_unique<MusicBKUP>(region_setting_musicbkup,
		_T("resources/musicup_idle.png"), _T("resources/musicup_hovered.png"), _T("resources/musicup_hovered.png"), MUSIC_SET_BUTTON_WIDTH, MUSIC_SET_BUTTON_HEIGHT);

	region_setting_musicbkdown.left = 600;
	region_setting_musicbkdown.right = region_setting_musicbkdown.left + MUSIC_SET_BUTTON_WIDTH;
	region_setting_musicbkdown.top = 330;
	region_setting_musicbkdown.bottom = region_setting_musicbkdown.top + MUSIC_SET_BUTTON_HEIGHT;

	btn_musicbkdown = std::make_unique<MusicBKDown>(region_setting_musicbkdown,
		_T("resources/musicdown_idle.png"), _T("resources/musicdown_hovered.png"), _T("resources/musicdown_hovered.png"), MUSIC_SET_BUTTON_WIDTH, MUSIC_SET_BUTTON_HEIGHT);

	// 锟斤拷效锟接硷拷
	region_setting_musiceffup.left = 540;
	region_setting_musiceffup.right = region_setting_musiceffup.left + MUSIC_SET_BUTTON_WIDTH;
	region_setting_musiceffup.top = 390;
	region_setting_musiceffup.bottom = region_setting_musiceffup.top + MUSIC_SET_BUTTON_HEIGHT;

	btn_musiceffup = std::make_unique<MusicEFUP>(region_setting_musiceffup,
		_T("resources/musicup_idle.png"), _T("resources/musicup_hovered.png"), _T("resources/musicup_hovered.png"), MUSIC_SET_BUTTON_WIDTH, MUSIC_SET_BUTTON_HEIGHT);

	region_setting_musiceffdown.left = 600;
	region_setting_musiceffdown.right = region_setting_musiceffdown.left + MUSIC_SET_BUTTON_WIDTH;
	region_setting_musiceffdown.top = 390;
	region_setting_musiceffdown.bottom = region_setting_musiceffdown.top + MUSIC_SET_BUTTON_HEIGHT;

	btn_musiceffdown = std::make_unique<MusicEFDown>(region_setting_musiceffdown,
		_T("resources/musicdown_idle.png"), _T("resources/musicdown_hovered.png"), _T("resources/musicdown_hovered.png"), MUSIC_SET_BUTTON_WIDTH, MUSIC_SET_BUTTON_HEIGHT);

	//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


	// 锟斤拷停锟斤拷锟芥按钮
	const int PAUSE_MODE_BUTTON_WIDTH = 155;
	const int PAUSE_MODE_BUTTON_HEIGHT = 60;

	// 锟斤拷锟矫凤拷锟斤拷锟斤拷戏锟斤拷钮锟斤拷围
	// 锟斤拷锟矫凤拷锟斤拷锟斤拷戏锟斤拷钮锟斤拷围
	region_pause_backgame.left = 260;
	region_pause_backgame.right = region_pause_backgame.left + PAUSE_MODE_BUTTON_WIDTH;
	region_pause_backgame.top = 190;
	region_pause_backgame.bottom = region_pause_backgame.top + PAUSE_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_pause_backgame = std::make_unique<GenericSceneButton>(region_pause_backgame,
		_T("resources/pause_backgame_idle.png"), _T("resources/pause_backgame_hovered.png"), _T("resources/pause_backgame_hovered.png"), PAUSE_MODE_BUTTON_WIDTH, PAUSE_MODE_BUTTON_HEIGHT, SceneManager::SceneType::Game);

	// 锟斤拷锟矫凤拷锟截菜碉拷锟斤拷锟斤拷
	region_pause_backmenu.left = 260;
	region_pause_backmenu.right = region_pause_backmenu.left + PAUSE_MODE_BUTTON_WIDTH;
	region_pause_backmenu.top = 280;
	region_pause_backmenu.bottom = region_pause_backmenu.top + PAUSE_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_pause_backmenu = std::make_unique<PauseBackMenuButton>(region_pause_backmenu,
		_T("resources/select_mode_return_idle.png"), _T("resources/select_mode_return_hovered.png"), _T("resources/select_mode_return_hovered.png"), PAUSE_MODE_BUTTON_WIDTH, PAUSE_MODE_BUTTON_HEIGHT);

	// 锟斤拷锟斤拷锟斤拷锟矫帮拷钮
	region_pause_setup.left = 260;
	region_pause_setup.right = region_pause_setup.left + PAUSE_MODE_BUTTON_WIDTH;
	region_pause_setup.top = 370;
	region_pause_setup.bottom = region_pause_setup.top + PAUSE_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_pause_setup = std::make_unique<GenericSceneButton>(region_pause_setup,
		_T("resources/menu_setup_idle.png"), _T("resources/menu_setup_hovered.png"), _T("resources/menu_setup_hovered.png"), PAUSE_MODE_BUTTON_WIDTH, PAUSE_MODE_BUTTON_HEIGHT, SceneManager::SceneType::SetUp);

	//--------------------------------------------------------------------------------------------------------------------------

	// 锟缴撅拷模式锟斤拷钮
	const int ACHIEVEMENT_MODE_BUTTON_WIDTH = 130;
	const int ACHIEVEMENT_MODE_BUTTON_HEIGHT = 50;


	// 锟斤拷锟斤拷rtmenu(锟斤拷锟截菜碉拷)锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围

	region_achievement_rtmenu.left = 470;
	region_achievement_rtmenu.right = region_achievement_rtmenu.left + ACHIEVEMENT_MODE_BUTTON_WIDTH;

	region_achievement_rtmenu.top = 470;
	region_achievement_rtmenu.bottom = region_achievement_rtmenu.top + ACHIEVEMENT_MODE_BUTTON_HEIGHT;


	// 锟斤拷锟斤拷锟截诧拷

	btn_achievement_rtmenu = std::make_unique<GenericSceneButton>(region_achievement_rtmenu,
		_T("resources/select_mode_return_idle.png"), _T("resources/select_mode_return_hovered.png"), _T("resources/select_mode_return_hovered.png"), SELECT_MODE_BUTTON_WIDTH, SELECT_MODE_BUTTON_HEIGHT, SceneManager::SceneType::Menu);


	//--------------------------------------------------------------------------------------------------------------------------

	// 锟斤拷录锟斤拷锟芥按钮login
	const int LOGIN_BUTTON_WIDTH = 130;
	const int LOGIN_BUTTON_HEIGHT = 50;


	// 锟斤拷锟斤拷锟铰斤拷锟芥档锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_login_new.left = 85;
	region_login_new.right = region_login_new.left + ACHIEVEMENT_MODE_BUTTON_WIDTH;
	region_login_new.top = 480;
	region_login_new.bottom = region_login_new.top + ACHIEVEMENT_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_login_new = std::make_unique<LoginNewButton>(region_login_new,
		_T("resources/login_new_archive_idle.png"), _T("resources/login_new_archive_hovered.png"), _T("resources/login_new_archive_hovered.png"), LOGIN_BUTTON_WIDTH, LOGIN_BUTTON_HEIGHT);


	// 锟斤拷锟斤拷删锟斤拷锟芥档锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_login_delete.left = 290;
	region_login_delete.right = region_login_delete.left + ACHIEVEMENT_MODE_BUTTON_WIDTH;
	region_login_delete.top = 480;
	region_login_delete.bottom = region_login_delete.top + ACHIEVEMENT_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_login_delete = std::make_unique<LoginDeleteButton>(region_login_delete,
		_T("resources/login_delete_archive_idle.png"), _T("resources/login_delete_archive_hovered.png"), _T("resources/login_delete_archive_hovered.png"), LOGIN_BUTTON_WIDTH, LOGIN_BUTTON_HEIGHT);

	// 锟斤拷锟诫返锟截菜碉拷锟斤拷锟斤拷锟截材诧拷锟斤拷锟斤拷锟斤拷锟戒范围
	region_login_return.left = 505;
	region_login_return.right = region_login_return.left + ACHIEVEMENT_MODE_BUTTON_WIDTH;
	region_login_return.top = 480;
	region_login_return.bottom = region_login_return.top + ACHIEVEMENT_MODE_BUTTON_HEIGHT;

	// 锟斤拷锟斤拷锟截诧拷
	btn_login_return = std::make_unique<GenericSceneButton>(region_login_return,
		_T("resources/select_mode_return_idle.png"), _T("resources/select_mode_return_hovered.png"), _T("resources/select_mode_return_hovered.png"), LOGIN_BUTTON_WIDTH, LOGIN_BUTTON_HEIGHT, SceneManager::SceneType::Menu);

	// 初始化按钮组
	menu_btn_group.Add(btn_menu_start.get());
	menu_btn_group.Add(btn_menu_show_detail.get());
	menu_btn_group.Add(btn_menu_setup.get());
	menu_btn_group.Add(btn_menu_rank.get());
	menu_btn_group.Add(btn_menu_achievement.get());
	menu_btn_group.Add(btn_menu_exit.get());

	pause_btn_group.Add(btn_pause_backgame.get());
	pause_btn_group.Add(btn_pause_backmenu.get());
	pause_btn_group.Add(btn_pause_setup.get());

	select_mode_btn_group.Add(btn_select_mode_normal.get());
	select_mode_btn_group.Add(btn_select_mode_challenge.get());
	select_mode_btn_group.Add(btn_select_mode_return.get());

	login_btn_group.Add(btn_login_new.get());
	login_btn_group.Add(btn_login_delete.get());
	login_btn_group.Add(btn_login_return.get());

	achievement_btn_group.Add(btn_achievement_rtmenu.get());
	achievement_btn_group.Add(btn_achievement_detail.get());

	setup_btn_group.Add(btn_musicbkup.get());
	setup_btn_group.Add(btn_musicbkdown.get());
	setup_btn_group.Add(btn_musiceffup.get());
	setup_btn_group.Add(btn_musiceffdown.get());
}


// 锟斤拷锟斤拷锟斤拷锟斤拷
void LoadMusic()
{
	// CG锟斤拷锟斤拷
	mciSendString(_T("open resources/cg.MP3 alias cg"), NULL, 0, NULL);

	// 锟剿碉拷锟斤拷锟斤拷
	mciSendString(_T("open resources/bgm_menu_1.MP3 alias bgm_menu_1"), NULL, 0, NULL);
	mciSendString(L"setaudio bgm_menu_1 volume to 500", NULL, 0, NULL);

	// 锟斤拷通模式
	mciSendString(_T("open resources/bgm_normal_1.MP3 alias bgm_normal_1"), NULL, 0, NULL);
	mciSendString(L"setaudio bgm_normal_1 volume to 500", NULL, 0, NULL);

	// 锟斤拷锟絚g锟斤拷锟斤拷
	mciSendString(_T("open resources/bgm_ending_1.MP3 alias bgm_ending_1"), NULL, 0, NULL);

	// 锟斤拷战模式
	mciSendString(_T("open resources/bgm_challenge_1.MP3 alias bgm_challenge_1"), NULL, 0, NULL);
	mciSendString(L"setaudio bgm_challenge_1 volume to 500", NULL, 0, NULL);

	// 锟斤拷效
	mciSendString(_T("open resources/锟斤拷锟斤拷锟斤拷.MP3"), NULL, 0, NULL);
	mciSendString(_T("open resources/锟斤拷锟斤拷.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/锟斤拷血锟斤拷效.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/锟斤拷锟斤拷.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/胜锟斤拷.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/锟斤拷锟斤拷.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/锟劫度硷拷锟斤拷.mp3"), NULL, 0, NULL);

	mciSendString(_T("open resources/锟斤拷跃锟斤拷效.mp3"), NULL, 0, NULL);
	mciSendString(_T("setaudio resources/锟斤拷跃锟斤拷效.mp3 volume to 200"), NULL, 0, NULL);

	mciSendString(_T("open resources/通锟斤拷锟斤拷效.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/锟饺撅拷锟斤拷.mp3"), NULL, 0, NULL);
	mciSendString(_T("open resources/ctrlz.MP3"), NULL, 0, NULL);
	mciSendString(_T("open resources/DIO时停.mp3"), NULL, 0, NULL);

	mciSendString(_T("open resources/Ac锟斤拷效.mp3"), NULL, 0, NULL);
	mciSendString(_T("setaudio resources/Ac锟斤拷效.mp3 volume to 100"), NULL, 0, NULL);

	mciSendString(_T("open resources/锟斤拷锟斤拷.mp3"), NULL, 0, NULL);

}

// 从 resources/levels.dat 加载关卡数据
// 格式: speed,target_score,w0..w7,i0..i5
void LoadLevelData()
{
	// 默认数据(文件加载失败时的回退)
	const float default_data[11][18] = {
		{1.0f, 50, 40,20,20,10,10,0,0,0, 0,0,0,0,0,0,0,0},
		{1.0f, 80, 40,20,20,10,10,0,0,0, 0,0,1,0,0,0,0,0},
		{1.0f, 100,40,20,10,10,10,10,0,0, 0,0,1,0,0,0,0,0},
		{1.3f, 114,40,20,10,10,5,5,0,0,  0,0,1,0,0,1,0,0},
		{1.3f, 150,40,20,10,5,5,5,5,10,  0,0,1,0,1,1,0,0},
		{1.3f, 180,40,20,5,5,5,0,24,1,   0,1,0,0,1,1,0,0},
		{1.5f, 191,40,20,5,5,5,24,0,1,   1,0,0,0,1,1,0,0},
		{1.5f, 200,35,20,10,10,10,10,5,0, 0,1,1,1,0,0,0,0},
		{1.5f, 250,35,15,10,10,10,0,0,20, 0,0,1,1,0,1,0,0},
		{1.8f, 300,35,21,5,5,5,12,12,5,   1,1,0,0,0,1,0,0},
		{1.3f, 2147483647.f,35,21,10,6,6,9,9,4, 0,0,0,0,0,0,0,0}
	};

	std::ifstream file("resources/levels.dat");
	if (!file.is_open())
	{
		// 文件不存在, 回退到硬编码数据
		for (int i = 0; i < 11; ++i)
		{
			map_massage[i].speed = default_data[i][0];
			map_massage[i].target_score = (int)default_data[i][1];
			for (int j = 0; j < 8; ++j)
				map_massage[i].platform_weight.push_back((int)default_data[i][2 + j]);
			for (int j = 0; j < 6; ++j)
				map_massage[i].item_choice.push_back(default_data[i][10 + j] != 0);
		}
		return;
	}

	std::string line;
	int idx = 0;
	while (std::getline(file, line) && idx < 11)
	{
		// 跳过空行和注释
		if (line.empty() || line[0] == '#') continue;

		std::stringstream ss(line);
		std::string token;
		int col = 0;
		float speed = 1.0f;
		int target = 100;
		std::vector<int> weights;
		std::vector<bool> items;

		while (std::getline(ss, token, ',') && col < 18)
		{
			float val = (float)std::atof(token.c_str());
			if (col == 0) speed = val;
			else if (col == 1) target = (int)val;
			else if (col >= 2 && col < 10) weights.push_back((int)val);
			else if (col >= 10 && col < 16) items.push_back(val != 0);
			col++;
		}

		if (col >= 16)
		{
			map_massage[idx].speed = speed;
			map_massage[idx].target_score = target;
			map_massage[idx].platform_weight = weights;
			map_massage[idx].item_choice = items;
			idx++;
		}
	}

	// 文件数据不足时用默认值补全
	while (idx < 11)
	{
		map_massage[idx].speed = default_data[idx][0];
		map_massage[idx].target_score = (int)default_data[idx][1];
		for (int j = 0; j < 8; ++j)
			map_massage[idx].platform_weight.push_back((int)default_data[idx][2 + j]);
		for (int j = 0; j < 6; ++j)
			map_massage[idx].item_choice.push_back(default_data[idx][10 + j] != 0);
		idx++;
	}
}

void LoadGameResources()
{
	// 加载关卡配置文件
	LoadLevelData();

	// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷源
	AddFontResourceEx(_T("resources/IPix.ttf"), FR_PRIVATE, NULL);

	game_scene = std::make_unique<GameScene>();
	menu_scene = std::make_unique<MenuScene>();

	achievement_scene = std::make_unique<AchievementScene>();
	death_scene = std::make_unique<DeathScene>();

	showdetail_scene = std::make_unique<ShowDetailScene>();
	select_mode_scene = std::make_unique<SelectModeScene>();
	pause_scene = std::make_unique<PauseScene>();
	select_level_scene = std::make_unique<SelectLevelScene>();
	setup_scene = std::make_unique<SetUpScene>();
	rank_scene = std::make_unique<RankScene>();
	login_scene = std::make_unique<LoginScene>();
	win_scene = std::make_unique<WinScene>();
	CG_scene = std::make_unique<CGScene>();

	select_items_scene = std::make_unique<SelectItemsScene>();

	animation_player_left = std::make_unique<Animation>();
	animation_player_right = std::make_unique<Animation>();
	animation_player_fall_idle = std::make_unique<Animation>();

	LoadButton();

	LoadImageAndAtlas();

	LoadMusic();

	// 为锟斤拷锟斤拷锟斤拷锟斤拷图锟斤拷锟斤拷源
	animation_player_left->SetAtlas(&atlas_player_left);
	animation_player_right->SetAtlas(&atlas_player_right);
	animation_player_fall_idle->SetAtlas(&atlas_player_fall_idle);
}

