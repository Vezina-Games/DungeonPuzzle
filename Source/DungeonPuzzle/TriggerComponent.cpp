// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"

UTriggerComponent::UTriggerComponent()
{
}

void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (MoverActors.Num() > 0)
	{
		for (auto MoverActor : MoverActors)
		{
			if (MoverActor)
			{
				TriggerableComponents.Add(MoverActor->FindComponentByClass<UTriggerable>());
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Mover Actor is nullptr"));
			}
		}
	}
	
	
	if (IsPressurePlate)
	{
		OnComponentBeginOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapBegin);
		OnComponentEndOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapEnd);
	}
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTriggerComponent::Trigger(bool NewTriggerValue)
{
	IsTriggered = NewTriggerValue;
	
	if (TriggerableComponents.Num() > 0)
	{
		for (auto TriggerableComponent : TriggerableComponents)
		{
			if (TriggerableComponent)
				TriggerableComponent->SetShouldChange(NewTriggerValue);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("%s doesn't have a Mover Component"), *GetOwner()->GetActorNameOrLabel());
	}
}

void UTriggerComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("PressurePlateActivator"))
	{
		if (OneTimeActivation)
		{
			Trigger(IsToggle ? !IsTriggered : true);
			DestroyComponent();
		}
		else
		{
			TriggerCount++;
			
			if (!IsTriggered)
			{
				Trigger(true);
			}
		}
	}
}

void UTriggerComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor->ActorHasTag("PressurePlateActivator"))
	{
		TriggerCount--;
		
		if (IsTriggered && TriggerCount == 0)
		{
			Trigger(IsToggle ? !IsTriggered : false);
		}
	}
}

