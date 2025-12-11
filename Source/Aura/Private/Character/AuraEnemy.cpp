// Gameplay Ability System Course - Aura

#include "Character/AuraEnemy.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "Components/WidgetComponent.h"
#include "UI/Widget/AuraUserWidget.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "Aura/Public/AuraGameplayTags.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AI/AuraAIController.h"
#include "Aura/Aura.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"

AAuraEnemy::AAuraEnemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	GetMesh()->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	Weapon->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);

	AbilitySystemComponent = CreateDefaultSubobject<UAuraAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	bUseControllerRotationRoll = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;

	AttributeSet = CreateDefaultSubobject<UAuraAttributeSet>("AttributeSet");

	HealthBar = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent());

	BaseWalkSpeed = 250.f;
}

void AAuraEnemy::BeginPlay()
{
	Super::BeginPlay();
	GetOnASCRegisteredDelegate().Broadcast(AbilitySystemComponent);
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	AbilitySystemComponent->RegisterGameplayTagEvent(FAuraGameplayTags::Get().Debuff_Stun, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AAuraEnemy::OnStunTagChanged);
	InitAbilitySystemComponentActorInfo();
	InitializeDefaultAttributes();
	UAuraAbilitySystemFunctionLibrary::GiveStartupAbilities(this, AbilitySystemComponent, CharacterRole);

	if (UAuraUserWidget* EnemyHealthBar = Cast<UAuraUserWidget>(HealthBar->GetUserWidgetObject()))
	{
		EnemyHealthBar->SetWidgetController(this);
	}

	if (const UAuraAttributeSet* EnemyAS = Cast<UAuraAttributeSet>(AttributeSet))
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(EnemyAS->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnHealthChanged.Broadcast(Data.NewValue, false);
			}
		);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(EnemyAS->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnMaxHealthChanged.Broadcast(Data.NewValue, false);
			}
		);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(EnemyAS->GetArmorAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				UE_LOG(LogTemp, Warning, TEXT("%s armor changed to %f"), *GetName(), Data.NewValue);
			}
		);
		OnHealthChanged.Broadcast(EnemyAS->GetHealth(), false);
		OnMaxHealthChanged.Broadcast(EnemyAS->GetMaxHealth(), false);
	}

	AbilitySystemComponent->RegisterGameplayTagEvent(FAuraGameplayTags::Get().Effects_HitReact, EGameplayTagEventType::AnyCountChange)
		.AddUObject(this, &AAuraEnemy::HitReactTagReceived);
}

void AAuraEnemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!HasAuthority()) return;
	EnemyController = Cast<AAuraAIController>(NewController);
	EnemyController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	EnemyController->RunBehaviorTree(BehaviorTree);	
	EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
	EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"), CharacterRole != ECharacterRole::Warrior);
	EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("Alive"), true);
	EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("Stunned"), false);
}

AActor* AAuraEnemy::GetCombatTarget_Implementation() const
{
	return CombatTarget;
}

void AAuraEnemy::SetCombatTarget_Implementation(AActor* InCombatTarget)
{
	CombatTarget = InCombatTarget;
}

void AAuraEnemy::SetIsShocking_Implementation(const bool InShocking)
{
	Super::SetIsShocking_Implementation(InShocking);
	ServerSetBlackboardShocking(InShocking);
}

void AAuraEnemy::ServerSetBlackboardShocking_Implementation(const bool InShocking)
{
	EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("Shocking"), InShocking);
}

void AAuraEnemy::InitAbilitySystemComponentActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
}

void AAuraEnemy::InitializeDefaultAttributes() const
{
	if (HasAuthority())
	{
		UAuraAbilitySystemFunctionLibrary::InitializeDefaultAttributes(this, CharacterRole, Level, AbilitySystemComponent);
	}
}

void AAuraEnemy::MulticastHandleDeath_Implementation(const FVector& DeathImpulse)
{
	Super::MulticastHandleDeath_Implementation(DeathImpulse);
	HealthBar->SetVisibility(false);
	
}

void AAuraEnemy::OnStunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	Super::OnStunTagChanged(CallbackTag, NewCount);

	if (EnemyController && EnemyController->GetBlackboardComponent())
		EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("Stunned"), bIsStunned);
}

void AAuraEnemy::HighlightActor_Implementation()
{
	GetMesh()->SetRenderCustomDepth(true);
	Weapon->SetRenderCustomDepth(true);
}

void AAuraEnemy::UnhighlightActor_Implementation()
{
	GetMesh()->SetRenderCustomDepth(false);
	Weapon->SetRenderCustomDepth(false);
}

void AAuraEnemy::HitReactTagReceived(FGameplayTag EventTag, int32 TagCount)
{
	bHitReacting = TagCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;

	if (EnemyController && EnemyController->GetBlackboardComponent() && !bIsStunned)
	{
		EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
	}
}

void AAuraEnemy::Die(const FVector& DeathImpulse)
{
	Super::Die(DeathImpulse);
	SpawnLoot();
	GetCharacterMovement()->MaxWalkSpeed = 0.f;	
	SetLifeSpan(DeadSpan);
	EnemyController->GetBlackboardComponent()->SetValueAsBool(FName("Alive"), false);
}
