// Gameplay Ability System Course - Aura

#include "UI/HUD/AuraHUD.h"
#include "UI/Widget/AuraUserWidget.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "UI/WidgetController/SpellMenuWidgetController.h"

#define DEFINE_WIDGETCONTROLLER_CONSTRUCTION(Widget) \
	U##Widget##WidgetController* AAuraHUD::Get##Widget##WidgetController(const FWidgetControllerParams& WCParams) \
	{ \
		if (Widget##WidgetController == nullptr) \
		{ \
			Widget##WidgetController = NewObject<U##Widget##WidgetController>(this, Widget##WidgetControllerClass); \
			Widget##WidgetController->SetWidgetControllerParams(WCParams); \
			Widget##WidgetController->BindCallbacksToDependencies(); \
		} \
		return Widget##WidgetController; \
	}

DEFINE_WIDGETCONTROLLER_CONSTRUCTION(Overlay)
DEFINE_WIDGETCONTROLLER_CONSTRUCTION(AttributeMenu)
DEFINE_WIDGETCONTROLLER_CONSTRUCTION(SpellMenu)

// UOverlayWidgetController* AAuraHUD::GetOverlayWidgetController(const FWidgetControllerParams& WCParams)
// {
// 	if (OverlayWidgetController == nullptr)
// 	{
// 		OverlayWidgetController = NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
// 		OverlayWidgetController->SetWidgetControllerParams(WCParams);
// 		OverlayWidgetController->BindCallbacksToDependencies();
// 		return OverlayWidgetController;
// 	}
//
// 	return OverlayWidgetController;
// }

// UAttributeMenuWidgetController* AAuraHUD::GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams)
// {
// 	if (AttributeMenuWidgetController == nullptr)
// 	{
// 		AttributeMenuWidgetController = NewObject<UAttributeMenuWidgetController>(this, AttributeMenuWidgetControllerClass);
// 		AttributeMenuWidgetController->SetWidgetControllerParams(WCParams);
// 		AttributeMenuWidgetController->BindCallbacksToDependencies();		
// 	}
// 		
// 	return AttributeMenuWidgetController;	
// }
//
// USpellMenuWidgetController* AAuraHUD::GetSpellMenuWidgetController(const FWidgetControllerParams& WCParams)
// {
// 	if (SpellMenuWidgetController == nullptr)
// 	{
// 		SpellMenuWidgetController = NewObject<USpellMenuWidgetController>(this, SpellMenuWidgetControllerClass);
// 		SpellMenuWidgetController->SetWidgetControllerParams(WCParams);
// 		SpellMenuWidgetController->BindCallbacksToDependencies();
// 	}
// 	return SpellMenuWidgetController;
// }

void AAuraHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	checkf(OverlayWidgetClass, TEXT("Overlay widget class unitialized. Please fill in BP_AuraHUD"));
	checkf(OverlayWidgetControllerClass, TEXT("Overlay widget controller class unitialized. Please fill in BP_AuraHUD"));

	UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), OverlayWidgetClass);
	OverlayWidget = Cast<UAuraUserWidget>(Widget);

	const FWidgetControllerParams WCParams(PC, PS, ASC, AS);

	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(WCParams);
	OverlayWidget->SetWidgetController(WidgetController);
	WidgetController->BroadcastInitialValues();	
	OverlayWidget->AddToViewport();
}
