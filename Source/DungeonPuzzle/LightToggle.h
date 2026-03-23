// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Triggerable.h"

#include "Components/ActorComponent.h"
#include "Components/SpotLightComponent.h"

#include "LightToggle.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DUNGEONPUZZLE_API ULightToggle : public UTriggerable
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULightToggle();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	
private:
	UPROPERTY(EditAnywhere)
	float TimeToTurnOn = 2.0f;
	
	UPROPERTY(EditAnywhere)
	float IntensityToggleOn = 250.0f;
	
	UPROPERTY(EditAnywhere)
	float IntensityToggleOff = 0.0f;
	
	UPROPERTY(VisibleAnywhere)
	ULightComponent* SpotLightComp;
};
