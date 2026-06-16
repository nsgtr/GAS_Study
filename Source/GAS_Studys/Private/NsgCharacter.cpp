// Fill out your copyright notice in the Description page of Project Settings.


#include "NsgCharacter.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffectTypes.h"
#include "NsgAttributeSet.h"
#include "NsgPlayerState.h"

// Sets default values
ANsgCharacter::ANsgCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ANsgCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitAbilityActorInfo();
}

void ANsgCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	InitAbilityActorInfo();
}

UAbilitySystemComponent* ANsgCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

ANsgPlayerState* ANsgCharacter::GetNsgPlayerState() const
{
	return GetPlayerState<ANsgPlayerState>();
}

// Called when the game starts or when spawned
void ANsgCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void ANsgCharacter::InitAbilityActorInfo()
{
	ANsgPlayerState* NsgPlayerState = GetNsgPlayerState();
	if (!NsgPlayerState)
	{
		return;
	}

	AbilitySystemComponent = NsgPlayerState->GetAbilitySystemComponent();
	AttributeSet = NsgPlayerState->GetAttributeSet();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(NsgPlayerState, this);
	}

	if (AbilitySystemComponent && AttributeSet)
	{
		BindAttributeChangeDelegates();
		ApplyMoveSpeedToMovement();

		if (!bAbilitySystemInitialized)
		{
			bAbilitySystemInitialized = true;
			BP_OnAbilitySystemInitialized();
		}
	}
}

void ANsgCharacter::BindAttributeChangeDelegates()
{
	if (!AbilitySystemComponent || bAttributeDelegatesBound)
	{
		return;
	}

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetHealthAttribute()).AddUObject(this, &ANsgCharacter::HandleHealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &ANsgCharacter::HandleMaxHealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetManaAttribute()).AddUObject(this, &ANsgCharacter::HandleManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetMaxManaAttribute()).AddUObject(this, &ANsgCharacter::HandleMaxManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetMoveSpeedAttribute()).AddUObject(this, &ANsgCharacter::HandleMoveSpeedChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetEvasionRateAttribute()).AddUObject(this, &ANsgCharacter::HandleEvasionRateChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetHealthRegenAttribute()).AddUObject(this, &ANsgCharacter::HandleHealthRegenChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UNsgAttributeSet::GetManaRegenAttribute()).AddUObject(this, &ANsgCharacter::HandleManaRegenChanged);

	bAttributeDelegatesBound = true;
}

void ANsgCharacter::ApplyMoveSpeedToMovement() const
{
	if (AttributeSet && GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = AttributeSet->GetMoveSpeed();
	}
}

void ANsgCharacter::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
	BP_OnHealthChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	BP_OnMaxHealthChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleManaChanged(const FOnAttributeChangeData& Data)
{
	BP_OnManaChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleMaxManaChanged(const FOnAttributeChangeData& Data)
{
	BP_OnMaxManaChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleMoveSpeedChanged(const FOnAttributeChangeData& Data)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = Data.NewValue;
	}

	BP_OnMoveSpeedChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleEvasionRateChanged(const FOnAttributeChangeData& Data)
{
	BP_OnEvasionRateChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleHealthRegenChanged(const FOnAttributeChangeData& Data)
{
	BP_OnHealthRegenChanged(Data.OldValue, Data.NewValue);
}

void ANsgCharacter::HandleManaRegenChanged(const FOnAttributeChangeData& Data)
{
	BP_OnManaRegenChanged(Data.OldValue, Data.NewValue);
}

// Called every frame
void ANsgCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANsgCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

