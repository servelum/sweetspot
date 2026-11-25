// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataTable.h"
#include "SweetSpotZone.h"
#include "SweetSpotAbilityComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SWEETSPOTABILITY_API USweetSpotAbilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USweetSpotAbilityComponent();

	virtual void TickComponent(
		float DeltaTime,
		ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Sweet Spot")
	void HandleAbilityInput();

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	bool HasActiveZone() const;

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	bool IsOnCooldown() const { return CooldownRemaining > 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	float GetCooldownRemaining() const { return CooldownRemaining; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sweet Spot")
	TSubclassOf<ASweetSpotZone> ZoneClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sweet Spot")
	FSweetSpotAbilityConfig DefaultConfig;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sweet Spot")
	FDataTableRowHandle TuningPreset;

private:
	void CastAbility();
	FSweetSpotAbilityConfig ResolveConfig() const;
	FVector ComputeTargetLocation(float MaxRange) const;

	UPROPERTY()
	TObjectPtr<ASweetSpotZone> ActiveZone = nullptr;

	FSweetSpotAbilityConfig ActiveConfig;
	float CooldownRemaining = 0.0f;
};