// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TimeRunner/Characters/BaseCharacter.h"
#include <Data/Structs/StateBackStorage.h>
#include "Interfaces/StateBackInterface.h"
#include "Global/GlobalTimer/GlobalTimer.h"
#include "Interfaces/WallRunInterface.h"
#include "Interfaces/TimeDilationInterface.h"
#include "GenericTeamAgentInterface.h"
#include "TimerRunnerCharacter.generated.h"

class UInputAction;
class UInputMappingContext;
class UCameraComponent;
class UArrowComponent;
class UIntoxicationComponent;
class UTimeRunnerHealthComponent;
class UTimeDilationComponent;
class URunWallComponent;
class UCountermotionComponent;
class UDamageAttributeSet;
struct FInputActionInstance;

USTRUCT(BlueprintType)
struct FInput
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* RunAction;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* LookActions;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* JumpActions;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* SwitchSpeedActions;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* CrouchActions;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* AttackAction;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* OldestStateAction;
	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputAction* DashAction;

	UPROPERTY(EditAnywhere, meta = (Categories = "Input"))
	UInputMappingContext* InputContext;
};

UCLASS()
class TIMERUNNER_API ATimerRunnerCharacter : public ABaseCharacter,
											 public IStateBackInterface,
											 public IWallRunInterface,
											 public ITimeDilationInterface,
											 public IGenericTeamAgentInterface

{
	GENERATED_BODY()

public:

	ATimerRunnerCharacter();

public:

	inline const FInput& GetInputObject() const;
	virtual void PreRegisterAllComponents() override;
	virtual void NotifyJumpApex() override;

	// IAbilitySystemInterface begin
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	// IAbilitySystemInterface end

	// IGenericTeamAgentInterface begin
	virtual FGenericTeamId GetGenericTeamId() const;
	// IGenericTeamAgentInterface end

	// IStateBackInterface begin
	virtual void SetOldestState(const FCountermotionData& Data) override;
	void BPSetOldestState_Implementation(const FCountermotionData& Data);
	// IStateBackInterface end

	// IWallRunInterface begin
	void StartRunWall_Implementation();
	void StopRunWall_Implementation(const bool DisableCanWall = true);
	float GetTimeActiveRunWall_Implementation();
	// IWallRunInterface end

	// ITimeDilationInterface begin
	void ApplyTimeDilation_Implementation();
	void ResetTimeDilation_Implementation();
	bool GetCanApplyTimeDilation_Implementation() const;
	void SetCanApplyTimeDilation_Implementation(bool CanDilation);
	// ITimeDilationInterface end

	UFUNCTION(BlueprintPure, Category = "Attack")
	float GetDamage() const;

protected:

	// Character method begin
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual void OnWalkingOffLedge_Implementation(const FVector& PreviousFloorImpactNormal, const FVector& PreviousFloorContactNormal,
												  const FVector& PreviousLocation, float TimeDelta) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void HandleAbilitySystemInitialized() override;
	// Character method end

	void InputRunTriggerCharacter(const FInputActionInstance& Instance);
	bool CanActivateDilation();
	void InputRunCompletedCharacter(const FInputActionInstance& Instance);
	void InputLookCharacter(const FInputActionInstance& Instance);
	void InputJumpStartCharacter(const FInputActionInstance& Instance);
	void InputJumpCompletedCharacter(const FInputActionInstance& Instance);
	void InputSwitchSpeedTriggerCharacter(const FInputActionInstance& Instance);
	void InputCrouchStartCharacter(const FInputActionInstance& Instance);
	void InputAttackStartedCharacter(const FInputActionInstance& Instance);
	void InputOldestBackStartCharacter(const FInputActionInstance& Instance);
	void InputDashStartCharacter(const FInputActionInstance& Instance);

	void Attack();

	void ActivateDash();

	UFUNCTION(BlueprintCallable)
	bool GetIsInputMove() const;

private:

	bool GetIsOnGround();
	void SetIsInputMove(const bool InputMove);

	UFUNCTION()
	void OnChangeLevelOfSpeed(const ELevelSpeed NewSpeed);
	void StopWallRun_Timer();

	UFUNCTION()
	void OnActivetedRunWall();

	bool IsCrouching();

protected:

	// Component begin;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> KatanaMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> SkeletonMeshUpBody;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UArrowComponent> ArrowDirectionComponent;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<URunWallComponent> RunWallComponent;

	// Custom components begin
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimeRunnerHealthComponent> HealthComponent;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UIntoxicationComponent> IntoxicationComponent;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimeDilationComponent> DilationComponent;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UCountermotionComponent> CountermotionComponent;

	// Castom components end

	//  Component end
	UPROPERTY(EditAnywhere, meta = (Category = "Parameters|Input"))
	FInput InputObjects;

protected:

	// Uproperty variables begin

	UPROPERTY(EditAnywhere, meta = (Category = "Parameters|Attack", ClampMin = "0.0"))
	TObjectPtr<const UDamageAttributeSet> Damage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Category = "Parameters|Attack", ClampMin = "0.0"))
	float DistanceAttack;
	UPROPERTY(EditAnywhere, meta = (Category = "Parameters|Attack"))
	TArray<TEnumAsByte<EObjectTypeQuery>> ChannelsAttack;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Category = "Parameters|Attack"))
	TEnumAsByte<ETraceTypeQuery> TypeAttackChannel;

	UPROPERTY(EditAnywhere, meta = (Category = "Parameters|Sockets"))
	FName SocketKatana;

	UPROPERTY(EditAnywhere, meta = (Category = "Parameters|StateBack"))
	FGameplayTagContainer ApplyOldestStateAbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parameters|Dash", meta = (ClampMin = "0"))
	float DurationDash;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parameters|Dash", meta = (ClampMin = "0"))
	float ForceDash;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parameters|Dash", meta = (ClampMin = "0", Units = "s"))
	float TimeReloadDash;

	UPROPERTY(BlueprintReadWrite, Category = "Parameters|Dash")
	bool IsDashing{false};
	// Uproperty variables end

private:

	UPROPERTY(EditAnywhere, Category = "Parameters|Dash|Tag")
	FGameplayTagContainer DashTagAbility;

	UPROPERTY(EditAnywhere, Category = "Parameters|Attack|Tag")
	FGameplayTag ApplyAttackAbilityTag;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	TArray<FHitResult> HitPotentialTargets;
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	TArray<FHitResult> HitTargets;

	UPROPERTY(EditAnywhere)
	bool CanTimeDilation{true};

	bool WasDashInAir{false};
	bool m_IsInputMove;
};
