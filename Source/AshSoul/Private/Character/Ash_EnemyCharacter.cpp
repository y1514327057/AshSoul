// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Ash_EnemyCharacter.h"

#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "AttributeSet/Ash_AttributeSet.h"
#include "Component/CombatComponent/EnemyCombatComponent.h"
#include "DataAssets/StartUpAbilityData.h"
#include "DebugHelper/DebugHelper.h"
#include "Engine/AssetManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PlayerState/Ash_PlayerState.h"


// Sets default values
AAsh_EnemyCharacter::AAsh_EnemyCharacter()
{
	// 放置在关卡中或运行时生成，都允许 AIController 自动接管。
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// 角色不直接跟随 Controller 的俯仰、翻滚和朝向旋转。
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	// 不通过移动组件朝向 Controller 的目标旋转。
	GetCharacterMovement()->bUseControllerDesiredRotation = false;

	// 自动朝移动方向转身。
	GetCharacterMovement()->bOrientRotationToMovement = true;

	// 转身速度：Pitch、Yaw、Roll，单位为度/秒。
	GetCharacterMovement()->RotationRate =
		FRotator(0.f, 180.f, 0.f);

	// 最大行走速度，默认单位为厘米/秒。
	GetCharacterMovement()->MaxWalkSpeed = 300.f;

	// 行走时的制动减速度，默认单位为厘米/秒²。
	GetCharacterMovement()->BrakingDecelerationWalking = 1000.f;


	EnemyCombatComponent = CreateDefaultSubobject<UEnemyCombatComponent>(TEXT("EnemyCombatComponent"));


	AbilitySystemComponent =
		CreateDefaultSubobject<UAsh_AbilitySystemComponent>(
			TEXT("AbilitySystemComponent"));

	AttributeSet =
		CreateDefaultSubobject<UAsh_AttributeSet>(
			TEXT("AttributeSet"));

	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(
		EGameplayEffectReplicationMode::Minimal);
}

void AAsh_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	AbilitySystemComponent->InitAbilityActorInfo(this, this);
}


UAbilitySystemComponent*
AAsh_EnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent.Get();
}

void AAsh_EnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (GetStartAbilityData().IsNull())
	{
		return;
	}
	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		GetStartAbilityData().ToSoftObjectPath(),
		FStreamableDelegate::CreateLambda(
			[this]()
			{
				if (UStartUpAbilityData* LoadData = GetStartAbilityData().Get())
				{
					LoadData->GiveToAbilitySystemComponent(AbilitySystemComponent);
					DebugHelper::Print(TEXT("Loading StartUp Ability Data"), FColor::Yellow);
				}
			}
		));
}

UAsh_AttributeSet*
AAsh_EnemyCharacter::GetAttributeSet() const
{
	return AttributeSet.Get();
}

UPawnCombatComponent* AAsh_EnemyCharacter::GetPawnCombatComponent() const
{
	return EnemyCombatComponent.Get();
}
