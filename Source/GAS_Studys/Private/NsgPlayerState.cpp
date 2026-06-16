// Fill out your copyright notice in the Description page of Project Settings.


#include "NsgPlayerState.h"
#include "AbilitySystemComponent.h"
#include "NsgAttributeSet.h"

ANsgPlayerState::ANsgPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);

	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UNsgAttributeSet>(TEXT("AttributeSet"));

	SetNetUpdateFrequency(100.f);
}

UAbilitySystemComponent* ANsgPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
