// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BaseComponent.h"
#include "GameplayEffectTypes.h"

#include "HealthComponent.generated.h"

class UHealthAttributeSet;
class ABaseCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FHealthChangeDelegate, FHitResult, AttackHit, AActor*, Instigate, const float, OldValue, const float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDeadDelegate, AActor*, Instigate);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class TIMERUNNER_API UHealthComponent : public UBaseComponent
{
	GENERATED_BODY()

public:

	// Sets default values for this component's properties
	UHealthComponent();

public:

	UFUNCTION(BlueprintPure)
	inline float GetMaxHP() const;
	UFUNCTION(BlueprintPure)
	inline float GetCurrentHP() const;

protected:

	virtual void BeginPlay() override;
	virtual void TakeAbilityDamage(AActor* Instigator, const float OldValue, const float NewValue);
	virtual void OnFullInitOwner() override;

private:

	UFUNCTION()
	virtual void OnChangeHealth(FHitResult AttackHit,AActor* Instigator, const float OldValue, const float NewValue);

public:

	UPROPERTY(BlueprintAssignable)
	FHealthChangeDelegate ChangeHealth;

	UPROPERTY(BlueprintAssignable)
	FDeadDelegate Dead;

private:

	UPROPERTY()
	TWeakObjectPtr<AActor> Owner;

	UPROPERTY()
	TObjectPtr<const UHealthAttributeSet> HealthAttribute;
};
