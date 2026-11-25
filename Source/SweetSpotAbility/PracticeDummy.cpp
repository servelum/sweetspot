// Fill out your copyright notice in the Description page of Project Settings.


#include "PracticeDummy.h"
#include "Components/StaticMeshComponent.h"

APracticeDummy::APracticeDummy()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetGenerateOverlapEvents(true);
	RootComponent = MeshComponent;
}

void APracticeDummy::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
	PatrolDirection = GetActorForwardVector();
}

void APracticeDummy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (StunTimeRemaining > 0.0f)
	{
		StunTimeRemaining = FMath::Max(0.0f, StunTimeRemaining - DeltaTime);
		if (StunTimeRemaining <= 0.0f)
		{
			UpdateCrowdControlState();
		}
	}

	const float EffectiveSpeed = GetEffectiveMoveSpeed();
	if (PatrolDistance <= 0.0f || EffectiveSpeed <= 0.0f)
	{
		return;
	}

	CurrentOffset += EffectiveSpeed * DeltaTime * DirectionSign;
	if (CurrentOffset >= PatrolDistance)
	{
		CurrentOffset = PatrolDistance;
		DirectionSign = -1;
	}
	else if (CurrentOffset <= 0.0f)
	{
		CurrentOffset = 0.0f;
		DirectionSign = 1;
	}

	SetActorLocation(StartLocation + PatrolDirection * CurrentOffset);
}

void APracticeDummy::ApplySlow(float SlowPercent)
{
	ActiveSlowPercent = FMath::Clamp(SlowPercent, 0.0f, 1.0f);
	UpdateCrowdControlState();
}

void APracticeDummy::ClearSlow()
{
	ActiveSlowPercent = 0.0f;
	UpdateCrowdControlState();
}

void APracticeDummy::ApplyStun(float DurationSeconds)
{
	if (DurationSeconds <= 0.0f)
	{
		return;
	}

	StunTimeRemaining = FMath::Max(StunTimeRemaining, DurationSeconds);
	UpdateCrowdControlState();
}

float APracticeDummy::GetEffectiveMoveSpeed() const
{
	if (StunTimeRemaining > 0.0f)
	{
		return 0.0f;
	}

	return BaseMoveSpeed * (1.0f - ActiveSlowPercent);
}

void APracticeDummy::UpdateCrowdControlState()
{
	EDummyCCState NewState = EDummyCCState::Normal;

	if (StunTimeRemaining > 0.0f)
	{
		NewState = EDummyCCState::Stunned;
	}
	else if (ActiveSlowPercent > 0.0f)
	{
		NewState = EDummyCCState::Slowed;
	}

	if (NewState == CurrentCCState)
	{
		return;
	}

	CurrentCCState = NewState;
	OnCrowdControlStateChanged(CurrentCCState);
}