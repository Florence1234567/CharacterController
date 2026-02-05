// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CounterforceMovementPreset.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FBaseMovementStats
{
	GENERATED_BODY()
	
	/** Maximum movement speed */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	TOptional<float> MaxSpeed;

	/** Acceleration rate */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	TOptional<float> Acceleration;

	/** Deceleration rate */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	TOptional<float> Deceleration;

	/** Boost applied to acceleration when turning - Only preserves speed, never changes is */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	TOptional<float> TurningBoost;
};

UCLASS(Blueprintable)
class COUNTERFORCE_API UCounterforceMovementPreset : public UObject
{
	GENERATED_BODY()

public:
	///-- Default Values --///	
	/** Maximum movement speed */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MaxSpeed = 200.0f;

	/** Acceleration rate */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float Acceleration = 2000.0f;

	/** Deceleration rate */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float Deceleration = 4000.0f;;

	/** Boost applied to acceleration when turning - Only preserves speed, never changes is */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float TurningBoost = 8.f;
	
	/** Boost applied to acceleration when turning - Only preserves speed, never changes is */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float SprintMultiplier = 1.35;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	FBaseMovementStats FallingOverride;
	
	/** Gravity */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float FallingGravity = 980.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float RisingGravity = 980.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Walking")
	float MaxFloorCosine = 0.71f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jump")
	float JumpSpeed = 750.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jump")
	float CoyoteTime = 0.15f;
	
#if WITH_EDITORONLY_DATA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jump")
	float JumpHeight = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jump")
	float TimeToApex = 0.f;

	/** Dash */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Dash")
	float DashAcceleration = 750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Dash")
	float DashCooldown = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Dash")
	float DashTime = 0.2f;
	
#endif

#if WITH_EDITOR
	void PropagateToEditorValues();
	virtual void PostLoad() override;
	void PropagateToDrivingValues();
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
	
};
