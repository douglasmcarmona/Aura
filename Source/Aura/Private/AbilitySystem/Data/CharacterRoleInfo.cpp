// Gameplay Ability System Course - Aura


#include "AbilitySystem/Data/CharacterRoleInfo.h"

FCharacterRoleDefaultInfo UCharacterRoleInfo::GetRoleDefaultInfo(ECharacterRole CharacterRole)
{
	return CharacterRoleInformation.FindChecked(CharacterRole);
}
