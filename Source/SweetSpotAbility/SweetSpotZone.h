// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameFramework/Actor.h"
#include "SweetSpotZone.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class APracticeDummy;

USTRUCT(BlueprintType)
struct FSweetSpotAbilityConfig : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float ZoneRadius = 275.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float ZoneDuration = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float SlowPercent = 0.40f;

	// Normalized 0..1 progress along ZoneDuration when the sweet spot opens/closes.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float SweetSpotStartFraction = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float SweetSpotEndFraction = 0.80f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float StunDuration = 1.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float MaxCastRange = 750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	float CooldownSeconds = 4.0f;
};

UENUM(BlueprintType)
enum class ESweetSpotRecastResult : uint8
{
	TooEarly,
	SweetSpot,
	TooLate,
	Expired
};

UCLASS()
class SWEETSPOTABILITY_API ASweetSpotZone : public AActor
{
	GENERATED_BODY()

public:
	ASweetSpotZone();

	virtual void Tick(float DeltaTime) override;

	void InitializeZone(const FSweetSpotAbilityConfig& InConfig);

	UFUNCTION(BlueprintCallable, Category = "Sweet Spot")
	ESweetSpotRecastResult TriggerRecast();

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	bool IsInSweetSpotWindow() const;

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	float GetNormalizedProgress() const;

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	const FSweetSpotAbilityConfig& GetConfig() const { return Config; }

	UFUNCTION(BlueprintPure, Category = "Sweet Spot")
	bool IsResolved() const { return bIsResolved; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Sweet Spot")
	void OnZoneConfigured(const FSweetSpotAbilityConfig& ActiveConfig);

	UFUNCTION(BlueprintImplementableEvent, Category = "Sweet Spot")
	void OnZoneProgressUpdated(float Progress, bool bInSweetSpot);

	UFUNCTION(BlueprintImplementableEvent, Category = "Sweet Spot")
	void OnZoneResolved(ESweetSpotRecastResult Result, int32 StunnedCount);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> OuterZoneMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> SweetSpotTargetMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> ShrinkingDiscMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visuals")
	TObjectPtr<UMaterialInterface> ZoneMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tuning")
	FSweetSpotAbilityConfig Config;

private:
	UFUNCTION()
	void HandleZoneBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void HandleZoneEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	void SetupVisualMaterials();
	void UpdateVisualSizes();
	void UpdateVisualProgress(float Progress, bool bInSweetSpot);
	void UpdateVisualResult(ESweetSpotRecastResult Result);

	void ApplySlowToCurrentOverlaps();
	void ClearAllSlows();
	void ResolveZone(ESweetSpotRecastResult Result);

	UPROPERTY()
	TArray<TObjectPtr<APracticeDummy>> DummiesInZone;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> OuterMat;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> TargetMat;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> ShrinkingMat;

	float BaseScaleXY = 1.0f;
	float ElapsedTime = 0.0f;
	bool bIsResolved = false;
};
