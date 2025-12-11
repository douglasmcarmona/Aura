// Gameplay Ability System Course - Aura


#include "Editor/AuraCreateFadeMaterial.h"
#include "EditorUtilityLibrary.h"
#include "EditorAssetLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MaterialEditingLibrary.h"

void UAuraCreateFadeMaterial::Execute()
{
	for (FAssetData AssetData : UEditorUtilityLibrary::GetSelectedAssetData())
	{
		UObject* DuplicatedAsset = UEditorAssetLibrary::DuplicateAsset(AssetData.PackageName.ToString(), FString::Printf(TEXT("%s_f"), *AssetData.PackageName.ToString()));
		
		if (UMaterial* FadeMaterial = Cast<UMaterial>(DuplicatedAsset))
		{
			//FadeMaterial->property
			//UKismetSystemLibrary::Generic_SetEditorProperty(FadeMaterial, FName("BlendMode"), (void*)EBlendMode::BLEND_Masked, );
		}
	}
}
