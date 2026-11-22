// Fill out your copyright notice in the Description page of Project Settings.


#include "SweetSpotAbilityComponent.h"
#include "Engine/Engine.h"

// Sets default values for this component's properties
USweetSpotAbilityComponent::USweetSpotAbilityComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void USweetSpotAbilityComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void USweetSpotAbilityComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void USweetSpotAbilityComponent::TriggerAbility()
{
	UE_LOG(LogTemp, Display, TEXT("SweetSpotAbility"));

	if (GEngine == nullptr)
	{
		return;
	}

	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Purple, TEXT("Cast Q"));
}

