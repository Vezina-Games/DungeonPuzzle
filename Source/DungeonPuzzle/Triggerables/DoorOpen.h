// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Triggerable.h"
#include "DoorOpen.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONPUZZLE_API UDoorOpen : public UTriggerable
{
	GENERATED_BODY()
	
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:	
	UPROPERTY(EditAnywhere)
	FRotator CloseRotation;
	UPROPERTY(EditAnywhere)
	FRotator OpenRotation;
	
	UPROPERTY(EditAnywhere)
	float MoveTime = 5.0f;
	
	FRotator CurrentRotation;
};
