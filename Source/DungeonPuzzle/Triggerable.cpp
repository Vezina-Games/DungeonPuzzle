// Fill out your copyright notice in the Description page of Project Settings.


#include "Triggerable.h"

// Sets default values for this component's properties
UTriggerable::UTriggerable()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UTriggerable::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

// Called every frame
void UTriggerable::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTriggerable::SetShouldChange(bool NewShouldChange)
{
	ShouldChange = NewShouldChange;
}

bool UTriggerable::GetShouldChange()
{
	return ShouldChange;
}

