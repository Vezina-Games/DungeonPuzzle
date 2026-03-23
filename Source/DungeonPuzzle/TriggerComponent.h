// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"

#include "Triggerable.h"

#include "TriggerComponent.generated.h"

/**
 * 
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONPUZZLE_API UTriggerComponent : public UBoxComponent
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	// Sets default values for this component's properties
	UTriggerComponent();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	void Trigger(bool NewTriggerValue);
	
private:
	UPROPERTY(EditAnywhere)
	bool IsPressurePlate = false;
	
	UPROPERTY(EditAnywhere)
    bool IsToggle = false;
	
	UPROPERTY(EditAnywhere)
	bool OneTimeActivation = false;
	
	UPROPERTY(VisibleAnywhere)
	bool IsTriggered = false;
	
	UPROPERTY(VisibleAnywhere)
	int32 TriggerCount = 0;
	
	UPROPERTY(EditAnywhere)
	TArray<AActor*> MoverActors;
	
	TArray<UTriggerable*> TriggerableComponents;
	
};
