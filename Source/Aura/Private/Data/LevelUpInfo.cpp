// Gameplay Ability System Course - Aura


#include "Data/LevelUpInfo.h"

int32 ULevelUpInfo::FindLevelForXP(float XP) const
{
	bool bSearching = true;
	int32 Level = 1;
	while (bSearching)
	{
		if (LevelInformation.Num() - 1 <= Level) return Level;

		if (XP > LevelInformation[Level].LevelUpRequirement)
		{
			++Level;
		}
		else
		{
			bSearching = false;
		}
	}
	
	return Level;
}
