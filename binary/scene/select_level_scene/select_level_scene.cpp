#include "select_level_scene.h"
#include <iostream>


void SelectLevelScene::OnEnter() 
{

}

void SelectLevelScene::OnUpdate() 
{
	std::cout << "选关" << std::endl;
}

void SelectLevelScene::OnDraw() 
{
	outtextxy(10, 10, _T("A D选关"));
}

void SelectLevelScene::OnInput(const ExMessage& msg) 
{
	if (msg.message == WM_KEYDOWN)
	{
		switch (msg.vkcode)
		{
		case 'A':
			
			break;
		case 'D':

			break;

		}

	}
}

void SelectLevelScene::OnExit() 
{


}