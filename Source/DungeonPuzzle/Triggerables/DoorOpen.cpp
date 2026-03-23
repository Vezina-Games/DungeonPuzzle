// Fill out your copyright notice in the Description page of Project Settings.


#include "Triggerables/DoorOpen.h"

// Called when the game starts
void UDoorOpen::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentRotation = GetOwner()->GetActorRotation();
}

// Called every frame
void UDoorOpen::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	CurrentRotation = GetOwner()->GetActorRotation();
	
	FRotator Destination = GetShouldChange() ? OpenRotation : CloseRotation;
	
	if (!CurrentRotation.Equals(Destination))
	{
		float YawDelta = FMath::FindDeltaAngleDegrees(OpenRotation.Yaw, CloseRotation.Yaw);
		float Speed = FMath::Abs(YawDelta) / MoveTime;
	
		FRotator NewRotation = FMath::RInterpConstantTo(CurrentRotation, Destination, DeltaTime, Speed);
			
		GetOwner()->SetActorRotation(NewRotation);
	}
}