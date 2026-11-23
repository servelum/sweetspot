// Fill out your copyright notice in the Description page of Project Settings.


#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PracticeDummy.generated.h"

class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EDummyCCState : uint8
{
	Normal,
	Slowed,
	Stunned
};

UCLASS()
class SWEETSPOTABILITY_API APracticeDummy : public AActor
{
	GENERATED_BODY()

public:
	APracticeDummy();

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Crowd Control")
	void ApplySlow(float SlowPercent);

	UFUNCTION(BlueprintCallable, Category = "Crowd Control")
	void ClearSlow();

	UFUNCTION(BlueprintCallable, Category = "Crowd Control")
	void ApplyStun(float DurationSeconds);

	UFUNCTION(BlueprintPure, Category = "Crowd Control")
	EDummyCCState GetCrowdControlState() const { return CurrentCCState; }

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Crowd Control")
	void OnCrowdControlStateChanged(EDummyCCState NewState);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

private:
	float GetEffectiveMoveSpeed() const;
	void UpdateCrowdControlState();

	static constexpr float AverageChampionMoveSpeed = 335.0f;

	UPROPERTY(EditAnywhere, Category = "Patrol")
	float BaseMoveSpeed = AverageChampionMoveSpeed;

	UPROPERTY(EditAnywhere, Category = "Patrol")
	float PatrolDistance = 600.0f;

	FVector StartLocation = FVector::ZeroVector;
	FVector PatrolDirection = FVector::ForwardVector;
	float CurrentOffset = 0.0f;
	int32 DirectionSign = 1;

	float ActiveSlowPercent = 0.0f;
	float StunTimeRemaining = 0.0f;
	EDummyCCState CurrentCCState = EDummyCCState::Normal;

};