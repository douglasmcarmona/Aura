// Gameplay Ability System Course - Aura

#include "AbilitySystem/Data/AbilityInfo.h"
#include "Aura/AuraLogChannels.h"

FAuraAbilityInfo UAbilityInfo::FindAbilityInfoForTag(const FGameplayTag& AbilityTag, bool bLogNotFound) const
{    
    if (!AbilityTag.IsValid()) return FAuraAbilityInfo();
    
    const FAuraAbilityInfo* Ability = AbilityInformation.FindByPredicate(
        [AbilityTag](const FAuraAbilityInfo& AbilityInfo)
        {
            return AbilityInfo.AbilityTag.MatchesTagExact(AbilityTag);
        }
    );
    
    const bool bAbilityFound = Ability != nullptr;
    if (!Ability && bLogNotFound)
    {
        UE_LOG(LogAura, Error, TEXT("Can't find info for AbilityTag [%s] on AbilityInfo [%s]"), *AbilityTag.ToString(), *GetNameSafe(this));
        
    }
    
    return bAbilityFound ? *Ability : FAuraAbilityInfo();
}
