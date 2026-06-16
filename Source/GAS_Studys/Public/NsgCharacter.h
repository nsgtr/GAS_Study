// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "NsgCharacter.generated.h"

class UAbilitySystemComponent;
class UNsgAttributeSet;
class ANsgPlayerState;
struct FOnAttributeChangeData;

UCLASS()
class GAS_STUDYS_API ANsgCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANsgCharacter();

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category = "GAS")
	UAbilitySystemComponent* GetNsgAbilitySystemComponent() const { return AbilitySystemComponent; }

	UFUNCTION(BlueprintPure, Category = "GAS")
	UNsgAttributeSet* GetAttributeSet() const { return AttributeSet; }

	UFUNCTION(BlueprintPure, Category = "GAS")
	ANsgPlayerState* GetNsgPlayerState() const;

	UFUNCTION(BlueprintPure, Category = "GAS")
	bool IsAbilitySystemInitialized() const { return bAbilitySystemInitialized; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void InitAbilityActorInfo();
	void BindAttributeChangeDelegates();
	void ApplyMoveSpeedToMovement() const;
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);
	void HandleManaChanged(const FOnAttributeChangeData& Data);
	void HandleMaxManaChanged(const FOnAttributeChangeData& Data);
	void HandleMoveSpeedChanged(const FOnAttributeChangeData& Data);
	void HandleEvasionRateChanged(const FOnAttributeChangeData& Data);
	void HandleHealthRegenChanged(const FOnAttributeChangeData& Data);
	void HandleManaRegenChanged(const FOnAttributeChangeData& Data);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS", DisplayName = "On Ability System Initialized")
	void BP_OnAbilitySystemInitialized();

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Health Changed")
	void BP_OnHealthChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Max Health Changed")
	void BP_OnMaxHealthChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Mana Changed")
	void BP_OnManaChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Max Mana Changed")
	void BP_OnMaxManaChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Move Speed Changed")
	void BP_OnMoveSpeedChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Evasion Rate Changed")
	void BP_OnEvasionRateChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Health Regen Changed")
	void BP_OnHealthRegenChanged(float OldValue, float NewValue);

	UFUNCTION(BlueprintImplementableEvent, Category = "GAS|Attributes", DisplayName = "On Mana Regen Changed")
	void BP_OnManaRegenChanged(float OldValue, float NewValue);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UNsgAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	bool bAbilitySystemInitialized = false;

	bool bAttributeDelegatesBound = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
