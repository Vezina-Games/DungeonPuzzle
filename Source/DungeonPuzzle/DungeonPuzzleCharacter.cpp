// Copyright Epic Games, Inc. All Rights Reserved.

#include "DungeonPuzzleCharacter.h"

#include "CollectibleItem.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DungeonPuzzle.h"

#include "CollectibleItem.h"
#include "Lock.h"

ADungeonPuzzleCharacter::ADungeonPuzzleCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

void ADungeonPuzzleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ADungeonPuzzleCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ADungeonPuzzleCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADungeonPuzzleCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADungeonPuzzleCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ADungeonPuzzleCharacter::LookInput);
		
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ADungeonPuzzleCharacter::Interact);
	}
	else
	{
		UE_LOG(LogDungeonPuzzle, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void ADungeonPuzzleCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void ADungeonPuzzleCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void ADungeonPuzzleCharacter::Interact()
{
	FVector Start = GetFirstPersonCameraComponent()->GetComponentLocation();
	FVector End = Start + (GetFirstPersonCameraComponent()->GetForwardVector() * MaxInteractDistance);
	
	DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 5.0f, 0, 1.0f);
	
	FCollisionShape InteractShape = FCollisionShape::MakeSphere(InteractRadius);
	
	DrawDebugSphere(GetWorld(), End, InteractRadius, 20, FColor::Green, false, 5.0f);
	
	FHitResult HitResult;
	
	bool HasHit = GetWorld()->SweepSingleByChannel(
		HitResult, 
		Start,
		End, 
		FQuat::Identity, 
		ECC_GameTraceChannel2, 
		InteractShape
		);
	
	
	if (HasHit)
	{
		AActor* HitActor = HitResult.GetActor();
		
		UE_LOG(LogDungeonPuzzle, Display, TEXT("Hit Actor: %s"), *HitActor->GetActorNameOrLabel());
		
		if (HitActor->ActorHasTag("CollectibleItem"))
		{
			ACollectibleItem* CollectibleItem = Cast<ACollectibleItem>(HitActor);
			if (CollectibleItem)
			{
				// HitActor Is A CollectibleItem
				UE_LOG(LogDungeonPuzzle, Display, TEXT("Collectible Item Name: %s"), *CollectibleItem->ItemName);
				
				CollectedItems.Add(CollectibleItem->ItemName);
				
				CollectibleItem->Destroy();
			}
			
		}
		else if (HitActor->ActorHasTag("Lock"))
		{
			ALock* Lock = Cast<ALock>(HitActor);
			if (Lock)
			{
				// HitActor Is A Lock
				UE_LOG(LogDungeonPuzzle, Display, TEXT("Lock Item Name: %s"), *Lock->KeyItemName);
				
				if (!Lock->GetIsKeyPlaced())
				{
					// Lock Is Empty
					int32 ItemsRemoved = CollectedItems.RemoveSingle(Lock->KeyItemName);
					
					if (ItemsRemoved)
					{
						Lock->SetIsKeyPlaced(true);
					}
					else
					{
						UE_LOG(LogDungeonPuzzle, Display, TEXT("Key Item (%s) Not In Inventory!"), *Lock->KeyItemName);
					}
				}
				else
				{
					// Lock Has A Key
					
					CollectedItems.Add(Lock->KeyItemName);
				
					Lock->SetIsKeyPlaced(false);
					
				}
				
				
				
				
			}

			
		}
		else
		{
			UE_LOG(LogDungeonPuzzle, Display, TEXT("Unknown Item Hit"));
		}
		
		
	}
	else
	{
		UE_LOG(LogDungeonPuzzle, Warning, TEXT("No Actor Hit!"));
	}

	
	
	
	
	
	
	
	// GetWorld()->
}

void ADungeonPuzzleCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ADungeonPuzzleCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void ADungeonPuzzleCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void ADungeonPuzzleCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}
