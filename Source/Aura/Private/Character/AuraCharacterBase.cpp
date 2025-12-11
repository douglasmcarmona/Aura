#include "Character/AuraCharacterBase.h"

#include "AuraGameplayTags.h"
#include "AbilitySystem/AuraAbilitySystemComponent.h"
#include "Aura/Aura.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystem/AuraAbilitySystemFunctionLibrary.h"
#include "AbilitySystem/Ability/Debuff/DebuffNiagaraComponent.h"
#include "AbilitySystem/Ability/Passive/PassiveNiagaraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"

AAuraCharacterBase::AAuraCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_VisibilityWithExceptions, ECR_Ignore);
	GetCapsuleComponent()->SetGenerateOverlapEvents(false);

	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);
	GetMesh()->SetCollisionResponseToChannel(ECC_VisibilityWithExceptions, ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;

	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), "WeaponHandSocket");
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Weapon->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;

	BurnNiagaraComponent = CreateDefaultSubobject<UDebuffNiagaraComponent>("BurnEffect");
	BurnNiagaraComponent->SetupAttachment(GetRootComponent());
	BurnNiagaraComponent->DebuffTag = FAuraGameplayTags::Get().Debuff_Burn;

	StunNiagaraComponent = CreateDefaultSubobject<UDebuffNiagaraComponent>("StunEffect");
	StunNiagaraComponent->SetupAttachment(GetRootComponent());
	StunNiagaraComponent->DebuffTag = FAuraGameplayTags::Get().Debuff_Stun;

	PassiveSpellEffectAttachComponent = CreateDefaultSubobject<USceneComponent>("PassiveSpellEffectAttachPoint");
	PassiveSpellEffectAttachComponent->SetupAttachment(GetRootComponent());

	HaloOfProtectionNiagaraComponent = CreateDefaultSubobject<UPassiveNiagaraComponent>("HaloOfProtection");
	HaloOfProtectionNiagaraComponent->SetupAttachment(PassiveSpellEffectAttachComponent);

	LifeSiphonNiagaraComponent = CreateDefaultSubobject<UPassiveNiagaraComponent>("LifeSiphon");
	LifeSiphonNiagaraComponent->SetupAttachment(PassiveSpellEffectAttachComponent);

	ManaSiphonNiagaraComponent = CreateDefaultSubobject<UPassiveNiagaraComponent>("ManaSiphon");
	ManaSiphonNiagaraComponent->SetupAttachment(PassiveSpellEffectAttachComponent);
}

float AAuraCharacterBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	const float DamageValue = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	OnDamageReceived.Broadcast(DamageValue);
	return DamageValue;
}

void AAuraCharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

void AAuraCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	PassiveSpellEffectAttachComponent->SetWorldRotation(FRotator::ZeroRotator);
}

void AAuraCharacterBase::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAuraCharacterBase, bIsStunned);
	DOREPLIFETIME(AAuraCharacterBase, bIsBurning);
	DOREPLIFETIME(AAuraCharacterBase, bInShockLoop);
	DOREPLIFETIME(AAuraCharacterBase, bIsShocking);
}

UAbilitySystemComponent* AAuraCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAnimMontage* AAuraCharacterBase::GetHitReactMontage_Implementation()
{	
	return HitReactMontage;
}

void AAuraCharacterBase::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level) const
{
	check(EffectClass);
	check(GetAbilitySystemComponent());
	FGameplayEffectContextHandle EffectContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	FGameplayEffectSpecHandle EffectSpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(EffectClass, Level, EffectContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*EffectSpecHandle.Data.Get(), GetAbilitySystemComponent());
}

void AAuraCharacterBase::AddStartupAbilities() const
{
	if (!HasAuthority()) return;
	UAuraAbilitySystemComponent* AuraASC = CastChecked<UAuraAbilitySystemComponent>(AbilitySystemComponent);
	AuraASC->AddCharacterAbilities(StartupAbilities);
	AuraASC->AddCharacterPassiveAbilities(StartupPassiveAbilities);
}

FVector AAuraCharacterBase::GetCombatSocketLocation_Implementation(const FGameplayTag& CombatSocketTag) const
{
	const FTaggedSocket* Socket = CombatSockets.FindByPredicate(
		[CombatSocketTag](FTaggedSocket Socket)
		{
			return Socket.SocketTag.MatchesTagExact(CombatSocketTag);
		}
	);

	if (!Socket) return FVector();

	FName SocketName = Socket->SocketName;

	if (Socket->SocketOrigin == ESocketOrigin::ESO_Character)
	{
		return GetMesh()->GetSocketLocation(SocketName);
	}
	if (Socket->SocketOrigin == ESocketOrigin::ESO_Weapon)
	{
		return Weapon->GetSocketLocation(SocketName);
	}

	return FVector();
}

void AAuraCharacterBase::Die(const FVector& DeathImpulse)
{
	Weapon->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
	MulticastHandleDeath(DeathImpulse);
}

bool AAuraCharacterBase::IsDead_Implementation() const
{
	return bDead;
}

AActor* AAuraCharacterBase::GetAvatar_Implementation()
{
	return this;
}

TArray<FTaggedMontage> AAuraCharacterBase::GetAttackMontages_Implementation() const
{
	return AttackMontages;
}

UNiagaraSystem* AAuraCharacterBase::GetBloodEffect_Implementation() const
{
	return BloodEffect;
}

FTaggedMontage AAuraCharacterBase::GetTaggedMontageByMontageTag_Implementation(const FGameplayTag& MontageTag) const
{
	const FTaggedMontage* TaggedMontageFound = AttackMontages.FindByPredicate(
		[MontageTag](const FTaggedMontage& TaggedMontage)
		{
			return TaggedMontage.MontageTag.MatchesTagExact(MontageTag);
		}
	);

	return TaggedMontageFound ? *TaggedMontageFound : FTaggedMontage();
}

int32 AAuraCharacterBase::GetMinionCount_Implementation() const
{
	return MinionCount;
}

void AAuraCharacterBase::AddToMinionCount_Implementation(int32 Amount)
{
	MinionCount += Amount;
}

int32 AAuraCharacterBase::GetMinionResummonThreshold_Implementation() const
{
	int32 DefaultThreshold = 3;
	UCurveTable* SummonMinionsAbilitySettingsCurve = UAuraAbilitySystemFunctionLibrary::GetCharacterRoleInfo(AbilitySystemComponent->GetAvatarActor())->SummonMinionsAbilitySettings;

	if (!SummonMinionsAbilitySettingsCurve) return DefaultThreshold;

	FRealCurve* ThresholdCurve = SummonMinionsAbilitySettingsCurve->FindCurve(FName("ResummonThreshold"), FString());

	if (ThresholdCurve)
	{
		return ThresholdCurve->Eval(Execute_GetCharacterLevel(this));
	}

	return DefaultThreshold;
}

ECharacterRole AAuraCharacterBase::GetCharacterRole_Implementation() const
{
	return CharacterRole;
}

void AAuraCharacterBase::MulticastHandleDeath_Implementation(const FVector& DeathImpulse)
{
	Weapon->SetEnableGravity(true);
	Weapon->SetSimulatePhysics(true);
	Weapon->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	Weapon->AddImpulse(DeathImpulse * .25f, NAME_None, true);

	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	GetMesh()->AddImpulse(DeathImpulse, NAME_None, true);
	
	GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation(), GetActorRotation());
	Dissolve();
	bDead = true;
	BurnNiagaraComponent->Deactivate();
	StunNiagaraComponent->Deactivate();
	OnDeath.Broadcast(this);
}

FOnASCRegistered& AAuraCharacterBase::GetOnASCRegisteredDelegate()
{
	return OnASCRegistered;
}

FOnDeath& AAuraCharacterBase::GetOnDeathDelegate()
{
	return OnDeath;
}

USkeletalMeshComponent* AAuraCharacterBase::GetWeapon_Implementation()
{
	return Weapon;
}

bool AAuraCharacterBase::GetIsShocking_Implementation() const
{
	return bIsShocking;
}

void AAuraCharacterBase::SetIsShocking_Implementation(const bool InShocking)
{
	bIsShocking = InShocking;
}

FOnDamageReceived& AAuraCharacterBase::GetOnDamageReceivedDelegate()
{
	return OnDamageReceived;
}

void AAuraCharacterBase::Dissolve()
{
	if (IsValid(DissolveMaterialInstance))
	{
		UMaterialInstanceDynamic* DynMatInst = UMaterialInstanceDynamic::Create(DissolveMaterialInstance, this);
		GetMesh()->SetMaterial(0, DynMatInst);
		StartMeshDissolveTimeline(DynMatInst);
	}
	if (IsValid(WeaponDissolveMaterialInstance))
	{
		UMaterialInstanceDynamic* DynMatInst = UMaterialInstanceDynamic::Create(WeaponDissolveMaterialInstance, this);
		Weapon->SetMaterial(0, DynMatInst);
		StartWeaponDissolveTimeline(DynMatInst);
	}
}

void AAuraCharacterBase::OnStunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bIsStunned = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bIsStunned ? 0.f : BaseWalkSpeed;		
}
