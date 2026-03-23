// Fill out your copyright notice in the Description page of Project Settings.


#include "Mover.h"
#include "Math/UnrealMathUtility.h"

// Called when the game starts
void UMover::BeginPlay()
{
	Super::BeginPlay();
	
	StartLocation = GetOwner()->GetActorLocation();
	EndLocation = StartLocation + MoveOffset;
}

// Called every frame
void UMover::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	FVector CurrentLocation = GetOwner()->GetActorLocation();
	FVector Destination = GetShouldChange() ? EndLocation : StartLocation;
	
	if (!CurrentLocation.Equals(Destination))
	{
		float Speed = MoveOffset.Length() / MoveTime;
	
		FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, Destination, DeltaTime, Speed);
	
		GetOwner()->SetActorLocation(NewLocation);
	}
}

