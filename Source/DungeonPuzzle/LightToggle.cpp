// Fill out your copyright notice in the Description page of Project Settings.


#include "LightToggle.h"

// Sets default values for this component's properties
ULightToggle::ULightToggle()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}
	
	SpotLightComp = Owner->FindComponentByClass<ULightComponent>();
	
	if (!SpotLightComp)
	{
		UE_LOG(LogTemp, Error, TEXT("LightToggle: ULightComponent not found on actor %s"), *GetOwner()->GetName());
		this->ULightToggle::DestroyComponent();
		return;
	}
}


// Called when the game starts
void ULightToggle::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

// Called every frame
void ULightToggle::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	float CurrentIntensity = SpotLightComp->Intensity;
	float IntensityDestination = GetShouldChange() ? IntensityToggleOff : IntensityToggleOn;
	
	if (CurrentIntensity != IntensityDestination)
	{
		float Speed = (IntensityToggleOn-IntensityToggleOff) / TimeToTurnOn;
		
		float NewIntensity = FMath::FInterpTo(CurrentIntensity, IntensityDestination, DeltaTime, Speed);
		
		SpotLightComp->SetIntensity(NewIntensity);

	}
	
	
}



