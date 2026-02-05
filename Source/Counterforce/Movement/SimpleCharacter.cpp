// Copyright Epic Games, Inc. All Rights Reserved.

#include "SimpleCharacter.h"
#include "Components/CapsuleComponent.h"

ASimpleCharacter::ASimpleCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create capsule component as root
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	CapsuleComponent->InitCapsuleSize(34.0f, 88.0f);
	CapsuleComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	CapsuleComponent->CanCharacterStepUpOn = ECB_No;
	CapsuleComponent->SetShouldUpdatePhysicsVolume(true);
	CapsuleComponent->SetCanEverAffectNavigation(false);
	CapsuleComponent->bDynamicObstacle = true;
	RootComponent = CapsuleComponent;

	// Create movement component
	MovementComponent = CreateDefaultSubobject<UCounterforceMovementComponent>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = CapsuleComponent;
}

UPawnMovementComponent* ASimpleCharacter::GetMovementComponent() const
{
	return MovementComponent;
}

void ASimpleCharacter::DoJump()
{
	if (MovementComponent)
		MovementComponent->TryJump();
}

void ASimpleCharacter::BeginSprint()
{
	MovementComponent->StartSprint();
}

void ASimpleCharacter::EndSprint()
{
	MovementComponent->StopSprint();
}

void ASimpleCharacter::DoDash()
{
	if (MovementComponent)
		MovementComponent->Dash();
}

