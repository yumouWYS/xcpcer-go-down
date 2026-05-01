#pragma once
#include <vector>

struct Data 
{
	char name[12] = "xcpcer";					// 锟斤拷锟斤拷锟斤拷锟?
	int unlocked_level = 0;						// 锟斤拷锟斤拷锟侥关匡拷锟斤拷
	bool unlocked_achievement[12] = { false };	// 锟斤拷锟斤拷锟缴撅拷
	int level_score[11][3] = { 0 };				// 锟斤拷应每锟截的凤拷锟斤拷,每锟斤拷锟斤拷锟矫恳伙拷丶锟铰硷拷锟斤拷锟?

	int num_AC = 0;
	int num_WA = 0;
	int num_death = 0;
	int num_CE = 0;
	int num_TLE = 0;
	int num_MLE = 0;
	int num_opposite = 0;
	int num_bounce = 0;
	int num_speed = 0;

	// 锟斤拷锟斤拷==锟斤拷锟斤拷锟?
	bool operator==(const Data& other) const
	{
		if (strcmp(name, other.name) != 0)		       // 锟饺斤拷锟斤拷锟斤拷
			return false;

		if (unlocked_level != other.unlocked_level)    // 锟饺较斤拷锟斤拷锟侥关匡拷锟斤拷
			return false;

		return true;
	}

	// 锟斤拷锟铰成撅拷
	void UpdateAchievement()
	{
		// 0 锟斤拷锟斤拷锟斤拷锟斤拷          锟接底诧拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟?
		if (num_death >= 1)
		{
			unlocked_achievement[0] = true;
		}

		// 1 锟斤拷锟斤拷谁锟斤拷锟斤拷锟斤拷锟斤拷     锟斤拷栈(锟斤拷锟斤拷一锟斤拷锟斤拷锟斤拷)
		if (num_death >= 1)
		{
			unlocked_achievement[1] = true;
		}

		// 2 锟斤拷锟角ｏ拷锟斤拷          锟斤拷锟斤拷CE
		if (num_CE >= 1)
		{
			unlocked_achievement[2] = true;
		}

		// 3 made in heaven   锟斤拷锟斤拷3锟斤拷[TLE]
		if (num_TLE >= 3)
		{
			unlocked_achievement[3] = true;
		}

		// 4 锟斤拷锟斤拷锟斤拷小          锟斤拷锟斤拷3锟斤拷[MLE]
		if (num_MLE >= 3)
		{
			unlocked_achievement[4] = true;
		}

		// 5 锟斤拷锟揭伙拷锟斤拷          锟斤拷锟斤拷3锟斤拷[opposite]
		if (num_opposite >= 3)
		{
			unlocked_achievement[5] = true;
		}

		// 6 锟竭猴拷锟斤拷锟?         锟斤拷锟斤拷3锟斤拷[bounce]
		if (num_bounce >= 3)
		{
			unlocked_achievement[6] = true;
		}

		// 7 锟斤拷锟斤拷锟斤拷          锟斤拷锟斤拷3锟斤拷[speed]
		if (num_speed >= 3)
		{
			unlocked_achievement[7] = true;
		}

		// 8 锟斤拷燃锟斤拷锟?         锟饺癸拷锟斤拷锟斤拷锟叫憋拷锟斤拷平台
		if (num_TLE && num_MLE && num_CE && num_WA)
		{
			unlocked_achievement[8] = true;
		}

		// 9 GrandMaster      锟斤拷锟饺拷锟斤拷删锟?
		unlocked_achievement[9] = true;
		for (int i = 0;i < 20;i++)
		{
			if (unlocked_achievement[i] == false)
			{
				unlocked_achievement[9] = false;
				break;
			}
		}

		// 10 锟斤拷选锟斤拷锟斤拷锟斤拷       锟斤拷锟斤拷锟斤拷20锟斤拷
		if (num_death >= 20)
		{
			unlocked_achievement[10] = true;
		}


		// 11 绛旀閿欒         韪╁埌20娆A
		if (num_WA >= 20)
		{
			unlocked_achievement[11] = true;
		}

	}
};

