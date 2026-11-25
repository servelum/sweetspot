// Fill out your copyright notice in the Description page of Project Settings.

#include "SweetSpotAbilityComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

USweetSpotAbilityComponent::USweetSpotAbilityComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USweetSpotAbilityComponent::TickComponent(
	float DeltaTime,
	ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (ActiveZone != nullptr && (!IsValid(ActiveZone) || ActiveZone->IsResolved()))
	{
		ActiveZone = nullptr;
		CooldownRemaining = ActiveConfig.CooldownSeconds;
	}

	if (CooldownRemaining > 0.0f)
	{
		CooldownRemaining = FMath::Max(0.0f, CooldownRemaining - DeltaTime);
	}
}

void USweetSpotAbilityComponent::HandleAbilityInput()
{
	if (HasActiveZone())
	{
		ActiveZone->TriggerRecast();
		ActiveZone = nullptr;
		CooldownRemaining = ActiveConfig.CooldownSeconds;
		return;
	}

	if (IsOnCooldown())
	{
		return;
	}

	CastAbility();
}

bool USweetSpotAbilityComponent::HasActiveZone() const
{
	return IsValid(ActiveZone) && !ActiveZone->IsResolved();
}

void USweetSpotAbilityComponent::CastAbility()
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (Owner == nullptr || World == nullptr || ZoneClass == nullptr)
	{
		return;
	}

	ActiveConfig = ResolveConfig();
	const FVector SpawnLocation = ComputeTargetLocation(ActiveConfig.MaxCastRange);

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Owner;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ASweetSpotZone* SpawnedZone = World->SpawnActor<ASweetSpotZone>(
		ZoneClass,
		SpawnLocation,
		FRotator::ZeroRotator,
		SpawnParams);

	if (SpawnedZone != nullptr)
	{
		SpawnedZone->InitializeZone(ActiveConfig);
		ActiveZone = SpawnedZone;
	}
}

FSweetSpotAbilityConfig USweetSpotAbilityComponent::ResolveConfig() const
{
	if (!TuningPreset.IsNull())
	{
		const FSweetSpotAbilityConfig* Row = TuningPreset.GetRow<FSweetSpotAbilityConfig>(TEXT("SweetSpotAbility"));
		if (Row != nullptr)
		{
			return *Row;
		}
	}

	return DefaultConfig;
}

FVector USweetSpotAbilityComponent::ComputeTargetLocation(float MaxRange) const
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (Owner == nullptr || World == nullptr)
	{
		return FVector::ZeroVector;
	}

	const FVector OwnerLocation = Owner->GetActorLocation();
	FVector TargetLocation = OwnerLocation + Owner->GetActorForwardVector() * FMath::Min(MaxRange, 400.0f);

	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(Owner);

	const APawn* OwnerPawn = Cast<APawn>(Owner);
	const APlayerController* PlayerController = OwnerPawn != nullptr ? Cast<APlayerController>(OwnerPawn->GetController()) : nullptr;

	if (PlayerController != nullptr)
	{
		FVector ViewLocation;
		FRotator ViewRotation;
		PlayerController->GetPlayerViewPoint(ViewLocation, ViewRotation);

		const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * 5000.0f;
		FHitResult AimHit;
		if (World->LineTraceSingleByChannel(AimHit, ViewLocation, TraceEnd, ECC_Visibility, TraceParams))
		{
			TargetLocation = AimHit.ImpactPoint;
		}
	}

	// Clamp horizontal distance to MaxRange.
	FVector HorizontalOffset = TargetLocation - OwnerLocation;
	HorizontalOffset.Z = 0.0f;
	if (HorizontalOffset.Size() > MaxRange)
	{
		HorizontalOffset = HorizontalOffset.GetSafeNormal() * MaxRange;
		TargetLocation.X = OwnerLocation.X + HorizontalOffset.X;
		TargetLocation.Y = OwnerLocation.Y + HorizontalOffset.Y;
	}

	// Snap vertically onto static floor geometry so the zone sits flush on the ground.
	const FVector GroundStart(TargetLocation.X, TargetLocation.Y, OwnerLocation.Z + 200.0f);
	const FVector GroundEnd(TargetLocation.X, TargetLocation.Y, OwnerLocation.Z - 500.0f);
	FCollisionObjectQueryParams GroundObjects;
	GroundObjects.AddObjectTypesToQuery(ECC_WorldStatic);

	FHitResult GroundHit;
	if (World->LineTraceSingleByObjectType(GroundHit, GroundStart, GroundEnd, GroundObjects, TraceParams))
	{
		TargetLocation = GroundHit.ImpactPoint;
	}

	return TargetLocation;
}
