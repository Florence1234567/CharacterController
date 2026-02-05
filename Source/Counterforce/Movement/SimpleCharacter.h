// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CounterforceMovementComponent.h"
#include "GameFramework/Pawn.h"
#include "SimpleCharacter.generated.h"

class USimpleMovementComponentBase;
class UCapsuleComponent;

/**
 * A simple character pawn with basic movement capabilities.
 */
UCLASS()
class COUNTERFORCE_API ASimpleCharacter : public APawn
{
	GENERATED_BODY()

public:
	ASimpleCharacter();

	/** Returns the capsule component */
	UFUNCTION(BlueprintPure, Category = "Components")
	UCapsuleComponent* GetCapsuleComponent() const { return CapsuleComponent; }

	/** Returns the movement component */
	UFUNCTION(BlueprintPure, Category = "Components")
	UCounterforceMovementComponent* GetCounterforceMovementComponent() const { return MovementComponent; }

	//~ Begin APawn Interface
	virtual UPawnMovementComponent* GetMovementComponent() const override;
	//~ End APawn Interface
	
	
	//Player actions
	UFUNCTION(BlueprintCallable, Category = "SimpleCharacter")
	void DoJump();

	UFUNCTION(BlueprintCallable, Category = "SimpleCharacter")
	void BeginSprint();
	
	UFUNCTION(BlueprintCallable, Category = "SimpleCharacter")
	void EndSprint();
	
	UFUNCTION(BlueprintCallable, Category = "SimpleCharacter")
	void DoDash();

protected:
	/** The capsule component for collision */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> CapsuleComponent;

	/** The movement component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCounterforceMovementComponent> MovementComponent;
};
