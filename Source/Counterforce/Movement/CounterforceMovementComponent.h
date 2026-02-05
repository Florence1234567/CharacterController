// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CounterforceMovementPreset.h"
#include "SimpleMovement/SimpleCore/SimpleMovementComponent.h"

#include "CounterforceMovementComponent.generated.h"

UENUM(BlueprintType)
enum class EAirZDirection : uint8
{
	NotInAir,
	Rising,
	Falling
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnApexReached);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COUNTERFORCE_API UCounterforceMovementComponent : public USimpleMovementComponentBase
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCounterforceMovementComponent();
	
	/** The data the states pull from to perform their calculations */
	UPROPERTY(EditAnywhere)
	TSubclassOf<class UCounterforceMovementPreset> MovementData;
	
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//~~Begin USimpleMovementComponentBase Interface */
	virtual void PostStateMove(float DeltaTime) override;
	//~~End USimpleMovementComponentBase Interface */
	
	//~~Begin UMovementComponent Interface */
	virtual FVector ComputeSlideVector(const FVector& Delta, const float Time, const FVector& Normal, const FHitResult& Hit) const override;
	virtual bool IsFalling() const override;
	//~~End UMovementComponent Interface */
	
	///-- Const getters --///
	UCounterforceMovementPreset* GetPreset() const;
	FBaseMovementStats FindPresetOverride() const;

	virtual float GetMaxSpeed() const override;
	virtual float GetAcceleration() const;
	virtual float GetDeceleration() const;
	virtual float GetGravity() const;

	virtual float GetDashAcceleration() const;
	virtual float GetDashCooldown() const;
	virtual float GetDashTime() const;
	virtual float GetTurningBoost() const;
	virtual float GetMaxFloorCosine() const;
	virtual float GetJumpInitialSpeed() const;
	virtual float GetCoyoteTime() const;
	
	EAirZDirection GetAirZDirection() const;

	///-- Bools  --///
	virtual bool IsSprinting() const
	{
		return bSprinting;
	};
	
	///-- Movement Actions --///
	UFUNCTION(BlueprintNativeEvent)
	bool CanJump();
	
	void TryJump();
	void StartSprint();
	void StopSprint();
	void Dash();
	
	///-- Movement Library --///
	void FindFloor(FFindFloorResult& OutFloorResult, bool bCanUseCachedLocation, FHitResult* DownwardSweepResult = nullptr)
	{
		FindFloor(UpdatedComponent->GetComponentLocation(), OutFloorResult, bCanUseCachedLocation, DownwardSweepResult);
	}
	void FindFloor(const FVector& CapsuleLocation, FFindFloorResult& OutFloorResult, bool bCanUseCachedLocation, FHitResult* DownwardSweepResult = nullptr);
	virtual bool IsWalkableGround(FHitResult* Hit);
	virtual void SetFloorFromHit(FHitResult& Hit);
	
	void ComputeLateralVelocity(float DeltaTime, FVector& CurrentVelocity);

	FVector HandleSlopeBoosting(const FVector& SlideResult, const FVector& Delta, const float Time, const FVector& Normal, const FHitResult& Hit) const;


	//--- Delegates ---//
	UPROPERTY(BlueprintAssignable)
	FOnApexReached OnApexReached;
	
protected:
	/** Floor Data*/
	FFindFloorResult Floor;
	bool bHasCachedFloor;

	/** Sprint */
	bool bSprinting = false;

	/** Dash */
	float DashDeltaTime = 0.0f;
	bool bDashed = false;
	FVector LastMovementDirection;

	/** Coyote Time */
	float TimeSinceLeftGround = 0.f;
	bool bWasOnGroundLastFrame = false;
};
