// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Ash_PlayerCharacter.h"

#include "AshGameplayAbility/Ash_AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Component/CombatComponent/PlayerCombatComponent.h"

#include "Components/CapsuleComponent.h"
#include "DataAssets/StartUpAbilityData.h"
#include "DebugHelper/DebugHelper.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/SpringArmComponent.h"
#include "PlayerState/Ash_PlayerState.h"


AAsh_PlayerCharacter::AAsh_PlayerCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
	// 创建弹簧臂
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(
		TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;
	// 摄像机
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(
		TEXT("FollowCamera"));

	FollowCamera->SetupAttachment(
		CameraBoom,
		USpringArmComponent::SocketName
	);

	FollowCamera->bUsePawnControlRotation = false;
	
	
	PlayerCombatComponent=CreateDefaultSubobject<UPlayerCombatComponent>(TEXT("PlayerCombat"));

}

UAbilitySystemComponent* AAsh_PlayerCharacter::GetAbilitySystemComponent() const
{
	AAsh_PlayerState* Ash_PlayerState = Cast<AAsh_PlayerState>(GetPlayerState());
	if (!Ash_PlayerState)return nullptr;
	return Ash_PlayerState->GetAbilitySystemComponent();
}

UAsh_AttributeSet* AAsh_PlayerCharacter::GetAttributeSet() const
{
	AAsh_PlayerState* Ash_PlayerState = Cast<AAsh_PlayerState>(GetPlayerState());
	if (!Ash_PlayerState)return nullptr;
	return Ash_PlayerState->GetAttributeSet();
}

void AAsh_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (!IsValid(GetAbilitySystemComponent()) || !HasAuthority())return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);

	//初始化能力
	if (GetStartAbilityData().IsNull())
	{
		UE_LOG(LogTemp, Warning,
		       TEXT("[%s] CharacterStartUpData is null!"),
		       *GetNameSafe(this));
		return;
	}
	//懒加载
	//按需同步加载能力配置资产，然后把配置里的能力授予角色
	if (UStartUpAbilityData* StartUpAbilityData = GetStartAbilityData().LoadSynchronous())
	{
		StartUpAbilityData->
			GiveToAbilitySystemComponent(Cast<UAsh_AbilitySystemComponent>(GetAbilitySystemComponent()));
	}
}

void AAsh_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if (!IsValid(GetAbilitySystemComponent()))return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
}

UPawnCombatComponent* AAsh_PlayerCharacter::GetPawnCombatComponent() const
{
	return PlayerCombatComponent;
}


void AAsh_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	DebugHelper::Print("Player Character BeginPlay");
}
