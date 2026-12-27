// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/Attributes/Health/HealthAttributeSet.h"
#include <GameplayEffectExtension.h>
#include <Characters/BaseCharacter.h>
#include <Global/PlayerState/TRPlayerState.h>

UHealthAttributeSet::UHealthAttributeSet() : AppliedDamage(0.0f), Healing(0.0f)
{
}

void UHealthAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	ClampAttributes(Attribute, GetHealthAttribute(), NewValue, 0.0f, GetMaxHealth());
}

void UHealthAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	AActor* InstigatActor = Data.EffectSpec.GetEffectContext().GetInstigatorAbilitySystemComponent()->GetOwner();
	const float OldHealth = GetHealth();
	if (Data.EvaluatedData.Attribute == GetAppliedDamageAttribute())
	{
		const float NewValue = FMath::Clamp(GetHealth() - GetAppliedDamage(), 0.0f, GetMaxHealth());

		SetHealth(NewValue);
		SetAppliedDamage(0.0f);
	}
	else if (Data.EvaluatedData.Attribute == GetHealingAttribute())
	{
		const float NewValue = FMath::Clamp(GetHealth() + GetHealing(), 0.0f, GetMaxHealth());

		SetHealth(NewValue);
		SetHealing(0.0f);
	}

	if (OldHealth != GetHealth())
	{
		FHitResult HitAttack;
		if (auto PlayerState = Cast<APlayerState>(InstigatActor))
		{
			if (auto* BaseCharacter = Cast<ABaseCharacter>(PlayerState->GetPawn()))
			{
				HitAttack = BaseCharacter->GetAttackHit();
			}
		}
		ChangeHealth.Broadcast(HitAttack, InstigatActor, OldHealth, GetHealth());
	}
}
