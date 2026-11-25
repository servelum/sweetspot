// Fill out your copyright notice in the Description page of Project Settings.

#include "SweetSpotZone.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "PracticeDummy.h"

namespace
{
	constexpr float DefaultCylinderRadius = 50.0f;
	constexpr float DiscHeightScale = 0.02f;
}

ASweetSpotZone::ASweetSpotZone()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->InitSphereRadius(Config.ZoneRadius);
	CollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CollisionSphere->SetGenerateOverlapEvents(true);
	RootComponent = CollisionSphere;

	OuterZoneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OuterZoneMesh"));
	OuterZoneMesh->SetupAttachment(CollisionSphere);
	OuterZoneMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OuterZoneMesh->SetGenerateOverlapEvents(false);
	OuterZoneMesh->SetCastShadow(false);
	OuterZoneMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 2.0f));

	SweetSpotTargetMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SweetSpotTargetMesh"));
	SweetSpotTargetMesh->SetupAttachment(CollisionSphere);
	SweetSpotTargetMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SweetSpotTargetMesh->SetGenerateOverlapEvents(false);
	SweetSpotTargetMesh->SetCastShadow(false);
	SweetSpotTargetMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 4.0f));

	ShrinkingDiscMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShrinkingDiscMesh"));
	ShrinkingDiscMesh->SetupAttachment(CollisionSphere);
	ShrinkingDiscMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ShrinkingDiscMesh->SetGenerateOverlapEvents(false);
	ShrinkingDiscMesh->SetCastShadow(false);
	ShrinkingDiscMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 6.0f));
}

void ASweetSpotZone::BeginPlay()
{
	Super::BeginPlay();

	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ASweetSpotZone::HandleZoneBeginOverlap);
	CollisionSphere->OnComponentEndOverlap.AddDynamic(this, &ASweetSpotZone::HandleZoneEndOverlap);

	SetupVisualMaterials();
	CollisionSphere->SetSphereRadius(Config.ZoneRadius, true);
	UpdateVisualSizes();
	OnZoneConfigured(Config);
	ApplySlowToCurrentOverlaps();
}

void ASweetSpotZone::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearAllSlows();
	Super::EndPlay(EndPlayReason);
}

void ASweetSpotZone::InitializeZone(const FSweetSpotAbilityConfig& InConfig)
{
	ClearAllSlows();
	Config = InConfig;
	CollisionSphere->SetSphereRadius(Config.ZoneRadius, true);
	UpdateVisualSizes();
	OnZoneConfigured(Config);
	ApplySlowToCurrentOverlaps();
}

void ASweetSpotZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsResolved)
	{
		return;
	}

	ElapsedTime += DeltaTime;
	const float Progress = GetNormalizedProgress();
	const bool bInSweetSpot = IsInSweetSpotWindow();

	UpdateVisualProgress(Progress, bInSweetSpot);
	OnZoneProgressUpdated(Progress, bInSweetSpot);

	if (ElapsedTime >= Config.ZoneDuration)
	{
		ResolveZone(ESweetSpotRecastResult::Expired);
	}
}

ESweetSpotRecastResult ASweetSpotZone::TriggerRecast()
{
	if (bIsResolved)
	{
		return ESweetSpotRecastResult::Expired;
	}

	const float Progress = GetNormalizedProgress();
	ESweetSpotRecastResult Result = ESweetSpotRecastResult::SweetSpot;

	if (Progress < Config.SweetSpotStartFraction)
	{
		Result = ESweetSpotRecastResult::TooEarly;
	}
	else if (Progress > Config.SweetSpotEndFraction)
	{
		Result = ESweetSpotRecastResult::TooLate;
	}

	ResolveZone(Result);
	return Result;
}

bool ASweetSpotZone::IsInSweetSpotWindow() const
{
	const float Progress = GetNormalizedProgress();
	return Progress >= Config.SweetSpotStartFraction && Progress <= Config.SweetSpotEndFraction;
}

float ASweetSpotZone::GetNormalizedProgress() const
{
	if (Config.ZoneDuration <= 0.0f)
	{
		return 1.0f;
	}

	return FMath::Clamp(ElapsedTime / Config.ZoneDuration, 0.0f, 1.0f);
}

void ASweetSpotZone::HandleZoneBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (bIsResolved)
	{
		return;
	}

	APracticeDummy* Dummy = Cast<APracticeDummy>(OtherActor);
	if (Dummy == nullptr)
	{
		return;
	}

	DummiesInZone.AddUnique(Dummy);
	Dummy->ApplySlow(Config.SlowPercent);
}

void ASweetSpotZone::HandleZoneEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (bIsResolved)
	{
		return;
	}

	APracticeDummy* Dummy = Cast<APracticeDummy>(OtherActor);
	if (Dummy == nullptr)
	{
		return;
	}

	DummiesInZone.Remove(Dummy);
	Dummy->ClearSlow();
}

void ASweetSpotZone::SetupVisualMaterials()
{
	if (ZoneMaterial == nullptr)
	{
		return;
	}

	OuterMat = OuterZoneMesh->CreateDynamicMaterialInstance(0, ZoneMaterial);
	if (OuterMat != nullptr)
	{
		OuterMat->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.1f, 0.4f, 1.0f));
		OuterMat->SetScalarParameterValue(TEXT("Opacity"), 0.22f);
	}

	TargetMat = SweetSpotTargetMesh->CreateDynamicMaterialInstance(0, ZoneMaterial);
	if (TargetMat != nullptr)
	{
		TargetMat->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.85f, 0.1f));
		TargetMat->SetScalarParameterValue(TEXT("Opacity"), 0.20f);
	}

	ShrinkingMat = ShrinkingDiscMesh->CreateDynamicMaterialInstance(0, ZoneMaterial);
	if (ShrinkingMat != nullptr)
	{
		ShrinkingMat->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.75f, 0.95f, 1.0f));
		ShrinkingMat->SetScalarParameterValue(TEXT("Opacity"), 0.35f);
	}
}

void ASweetSpotZone::UpdateVisualSizes()
{
	BaseScaleXY = Config.ZoneRadius / DefaultCylinderRadius;
	const FVector FullScale(BaseScaleXY, BaseScaleXY, DiscHeightScale);

	OuterZoneMesh->SetRelativeScale3D(FullScale);
	ShrinkingDiscMesh->SetRelativeScale3D(FullScale);

	const float TargetScaleXY = FMath::Max(0.01f, BaseScaleXY * (1.0f - Config.SweetSpotStartFraction));
	SweetSpotTargetMesh->SetRelativeScale3D(FVector(TargetScaleXY, TargetScaleXY, DiscHeightScale));
}

void ASweetSpotZone::UpdateVisualProgress(float Progress, bool bInSweetSpot)
{
	const float CurrentScaleXY = FMath::Max(0.01f, BaseScaleXY * (1.0f - Progress));
	ShrinkingDiscMesh->SetRelativeScale3D(FVector(CurrentScaleXY, CurrentScaleXY, DiscHeightScale));

	if (ShrinkingMat != nullptr)
	{
		const FLinearColor DiscColor = bInSweetSpot
			? FLinearColor(1.0f, 0.85f, 0.1f)
			: FLinearColor(0.75f, 0.95f, 1.0f);

		ShrinkingMat->SetVectorParameterValue(TEXT("Color"), DiscColor);
		ShrinkingMat->SetScalarParameterValue(TEXT("Opacity"), bInSweetSpot ? 0.70f : 0.35f);
	}
}

void ASweetSpotZone::UpdateVisualResult(ESweetSpotRecastResult Result)
{
	FLinearColor FlashColor = FLinearColor(0.5f, 0.5f, 0.5f);
	FString ResultText = TEXT("Expired");

	switch (Result)
	{
	case ESweetSpotRecastResult::SweetSpot:
		FlashColor = FLinearColor(0.1f, 0.9f, 0.25f);
		ResultText = TEXT("SweetSpot!");
		break;
	case ESweetSpotRecastResult::TooEarly:
		FlashColor = FLinearColor(0.95f, 0.15f, 0.15f);
		ResultText = TEXT("TooEarly");
		break;
	case ESweetSpotRecastResult::TooLate:
		FlashColor = FLinearColor(1.0f, 0.5f, 0.1f);
		ResultText = TEXT("TooLate");
		break;
	case ESweetSpotRecastResult::Expired:
	default:
		break;
	}

	SweetSpotTargetMesh->SetVisibility(false);
	ShrinkingDiscMesh->SetVisibility(false);

	if (OuterMat != nullptr)
	{
		OuterMat->SetVectorParameterValue(TEXT("Color"), FlashColor);
		OuterMat->SetScalarParameterValue(TEXT("Opacity"), 0.55f);
	}

	if (GEngine != nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FlashColor.ToFColor(true), ResultText);
	}
}

void ASweetSpotZone::ApplySlowToCurrentOverlaps()
{
	if (bIsResolved)
	{
		return;
	}

	TArray<AActor*> OverlappingActors;
	CollisionSphere->GetOverlappingActors(OverlappingActors, APracticeDummy::StaticClass());

	for (AActor* Actor : OverlappingActors)
	{
		APracticeDummy* Dummy = Cast<APracticeDummy>(Actor);
		if (Dummy != nullptr)
		{
			DummiesInZone.AddUnique(Dummy);
			Dummy->ApplySlow(Config.SlowPercent);
		}
	}
}

void ASweetSpotZone::ClearAllSlows()
{
	for (APracticeDummy* Dummy : DummiesInZone)
	{
		if (IsValid(Dummy))
		{
			Dummy->ClearSlow();
		}
	}

	DummiesInZone.Empty();
}

void ASweetSpotZone::ResolveZone(ESweetSpotRecastResult Result)
{
	if (bIsResolved)
	{
		return;
	}

	bIsResolved = true;

	int32 StunnedCount = 0;
	if (Result == ESweetSpotRecastResult::SweetSpot)
	{
		for (APracticeDummy* Dummy : DummiesInZone)
		{
			if (IsValid(Dummy))
			{
				Dummy->ApplyStun(Config.StunDuration);
				StunnedCount++;
			}
		}
	}

	ClearAllSlows();
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	UpdateVisualResult(Result);
	OnZoneResolved(Result, StunnedCount);

	SetLifeSpan(0.35f);
}
	