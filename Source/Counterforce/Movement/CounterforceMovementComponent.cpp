// Fill out your copyright notice in the Description page of Project Settings.


#include "CounterforceMovementComponent.h"

#include "Components/ShapeComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "States/MovementState_Falling.h"
#include "States/MovementState_Walking.h"


// Sets default values for this component's properties
UCounterforceMovementComponent::UCounterforceMovementComponent()
{
	StartingMovementState = UMovementState_Walking::StaticClass();
}

void UCounterforceMovementComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bDashed)
		DashDeltaTime += DeltaTime;
	
	bool bIsOnGroundNow = IsMovingOnGround();
	
	if (!bIsOnGroundNow && bWasOnGroundLastFrame)
		TimeSinceLeftGround = 0.f;
	else if (!bIsOnGroundNow)
		TimeSinceLeftGround += DeltaTime;
	else
		TimeSinceLeftGround = 0.f;

	bWasOnGroundLastFrame = bIsOnGroundNow;
}

void UCounterforceMovementComponent::PostStateMove(float DeltaTime)
{
	Super::PostStateMove(DeltaTime);
	
	bHasCachedFloor = false;
}

FVector UCounterforceMovementComponent::ComputeSlideVector(const FVector& Delta, const float Time,
	const FVector& Normal, const FHitResult& Hit) const
{
	FVector Result = Super::ComputeSlideVector(Delta, Time, Normal, Hit);
	if(IsFalling())
	{
		Result = HandleSlopeBoosting(Result, Delta, Time, Normal, Hit);
	}

	return Result;
}

bool UCounterforceMovementComponent::IsFalling() const
{
	return GetCurrentStateName() == SiMoStates::Falling;
}

UCounterforceMovementPreset* UCounterforceMovementComponent::GetPreset() const
{
	return MovementData ? MovementData->GetDefaultObject<UCounterforceMovementPreset>() : UCounterforceMovementPreset::StaticClass()->GetDefaultObject<UCounterforceMovementPreset>();
}

FBaseMovementStats UCounterforceMovementComponent::FindPresetOverride() const
{
	auto Preset = GetPreset();
	FBaseMovementStats FoundOverride;
	if (GetCurrentStateName() == SiMoStates::Falling)
	{
		FoundOverride = Preset->FallingOverride;
	}
	return FoundOverride;
}

float UCounterforceMovementComponent::GetMaxSpeed() const
{
	float Multiplier = 1.f;
	Multiplier *= bSprinting ? GetPreset()->SprintMultiplier : 1.f;
	
	FBaseMovementStats FoundOverride = FindPresetOverride(); 
	return FoundOverride.MaxSpeed.Get(GetPreset()->MaxSpeed) * Multiplier;
}

float UCounterforceMovementComponent::GetAcceleration() const
{
	float Multiplier = 1.f;
	Multiplier *= bSprinting ? GetPreset()->SprintMultiplier : 1.f;
	
	FBaseMovementStats FoundOverride = FindPresetOverride(); 
	return FoundOverride.Acceleration.Get(GetPreset()->Acceleration) * Multiplier;
}

float UCounterforceMovementComponent::GetGravity() const
{
	switch (GetAirZDirection())
	{
		case EAirZDirection::Falling: return GetPreset()->FallingGravity;
		case EAirZDirection::Rising: return GetPreset()->RisingGravity;
		
		default: return GetPreset()->FallingGravity;
	}
}

float UCounterforceMovementComponent::GetDashAcceleration() const
{
	return GetPreset()->DashAcceleration;
}

float UCounterforceMovementComponent::GetDashCooldown() const
{
	return GetPreset()->DashCooldown;
}

float UCounterforceMovementComponent::GetDashTime() const
{
	return GetPreset()->DashTime;
}

float UCounterforceMovementComponent::GetDeceleration() const
{
	FBaseMovementStats FoundOverride = FindPresetOverride(); 
	return FoundOverride.Deceleration.Get(GetPreset()->Deceleration);
}

float UCounterforceMovementComponent::GetTurningBoost() const
{
	FBaseMovementStats FoundOverride = FindPresetOverride(); 
	return FoundOverride.TurningBoost.Get(GetPreset()->TurningBoost);
}

float UCounterforceMovementComponent::GetMaxFloorCosine() const
{
	return GetPreset()->MaxFloorCosine;
}

float UCounterforceMovementComponent::GetJumpInitialSpeed() const
{
	return GetPreset()->JumpSpeed;
}

float UCounterforceMovementComponent::GetCoyoteTime() const
{
	return GetPreset()->CoyoteTime;
}

EAirZDirection UCounterforceMovementComponent::GetAirZDirection() const
{
	if (IsFalling())
	{
		return Velocity.Z > 0.f ? EAirZDirection::Rising : EAirZDirection::Falling;
	}

	return EAirZDirection::NotInAir;
}

bool UCounterforceMovementComponent::CanJump_Implementation()
{
	return IsMovingOnGround() || TimeSinceLeftGround <= GetCoyoteTime();
}

void UCounterforceMovementComponent::TryJump()
{
	if (CanJump())
	{
		Velocity.Z = GetJumpInitialSpeed();
		SetMovementState(UMovementState_Falling::StaticClass());
	}
}

void UCounterforceMovementComponent::StartSprint()
{
	bSprinting = true;
}

void UCounterforceMovementComponent::StopSprint()
{
	bSprinting = false;
}

void UCounterforceMovementComponent::Dash()
{
	if (!bDashed || DashDeltaTime >= GetDashCooldown())
	{
		FVector DashDirection = LastMovementDirection;

		if (DashDirection.IsNearlyZero())
			DashDirection = GetOwner()->GetActorForwardVector();

		DashDirection.Z = 0.f;
		DashDirection.Normalize();
	
		FVector DashVelocity = DashDirection * GetDashAcceleration();

		FVector DashDistance = DashVelocity * 0.2f;
	
		FHitResult Hit;
		SafeMoveUpdatedComponent(DashDistance, UpdatedComponent->GetComponentQuat(), true, Hit);

		DashDeltaTime = 0.0f;
		bDashed = true;
	}
}

void UCounterforceMovementComponent::FindFloor(const FVector& CapsuleLocation, FFindFloorResult& OutFloorResult,
                                               bool bCanUseCachedLocation, FHitResult* DownwardSweepResult)
{
	TRACE_CPUPROFILER_EVENT_SCOPE(USimpleMovementComponent_FindFloor);

	// No collision, no floor...
	if (!UpdatedComponent->IsQueryCollisionEnabled())
	{
		OutFloorResult.Clear();
		return;
	}
	
	if (bCanUseCachedLocation && bHasCachedFloor)
	{
		OutFloorResult = Floor;
		return;
	}
	
	// Increase height check slightly if walking, to prevent floor height adjustment from later invalidating the floor result.
	const float HeightCheckAdjust = (IsMovingOnGround() ? UCharacterMovementComponent::MAX_FLOOR_DIST + UE_KINDA_SMALL_NUMBER : -UCharacterMovementComponent::MAX_FLOOR_DIST);
	
	float FloorSweepTraceDist = FMath::Max(UCharacterMovementComponent::MAX_FLOOR_DIST, /*Normally we'd put the step hight here + */ HeightCheckAdjust);;
	
	FHitResult HitToUse;
	if (!DownwardSweepResult)
	{
		DownwardSweepResult = &HitToUse;
	}
	
	if (FloorSweepTraceDist > 0.f)
	{
		FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(FindFloor), false, GetOwner());
		FCollisionResponseParams ResponseParams;
		const ECollisionChannel CollisionChannel = UpdatedComponent->GetCollisionObjectType();
		InitCollisionParams(QueryParams,ResponseParams);
		if (UShapeComponent* ShapeUpdatedComponent = Cast<UShapeComponent>(UpdatedComponent))
		{
			FVector Start = (CapsuleLocation) + FVector(0, 0, FloorSweepTraceDist);
			FVector End = (CapsuleLocation) - FVector(0, 0, FloorSweepTraceDist + 1.f);
			FCollisionShape CollisionShape = ShapeUpdatedComponent->GetCollisionShape();

			if (CollisionShape.IsCapsule())
			{
				CollisionShape.SetCapsule(CollisionShape.GetCapsuleRadius() - 1.f, CollisionShape.GetCapsuleHalfHeight()- 1.f);
			}
			
			GetWorld()->SweepSingleByChannel(*DownwardSweepResult, Start, End, UpdatedComponent->GetComponentQuat(), CollisionChannel, CollisionShape, QueryParams, ResponseParams);
				
		} else
			//Do a line trace to find floor if our updated component isn't a shape
		{
			ensureMsgf(false, TEXT("No implementation for non shape colliders"));
		}
	}
	
	if (IsWalkableGround(DownwardSweepResult))
	{
		OutFloorResult.SetFromSweep(*DownwardSweepResult, DownwardSweepResult->Distance, true);
		Floor = OutFloorResult;
		bHasCachedFloor = true;
	} else if (bHasCachedFloor)
	{
		Floor.SetFromSweep(*DownwardSweepResult, DownwardSweepResult->Distance, false);
	}
}

void UCounterforceMovementComponent::ComputeLateralVelocity(float DeltaTime, FVector& CurrentVelocity)
{
	LastMovementDirection = PendingInputVector;
	
	//Ignore Z for movement changes
	float SavedZ = CurrentVelocity.Z;
	CurrentVelocity.Z = 0;

	FVector HorizontalVector = PendingInputVector * FVector(1,1,0);
	
	if (HorizontalVector.IsNearlyZero() == false)
	{
		if (CurrentVelocity.GetSafeNormal().Dot(HorizontalVector.GetSafeNormal()) < 0.98f && GetTurningBoost() > 0.f)
		{
			CurrentVelocity = FMath::VInterpTo(CurrentVelocity, HorizontalVector.GetSafeNormal() * CurrentVelocity.Length(),
			   DeltaTime, GetTurningBoost());
		}

		float ChosenAccel = GetMaxSpeed() * GetMaxSpeed() > CurrentVelocity.SquaredLength() ?
			GetAcceleration() : GetDeceleration();
		
		CurrentVelocity = FMath::VInterpConstantTo(CurrentVelocity,
		   GetMaxSpeed() * HorizontalVector.GetClampedToMaxSize(1.f),
		   DeltaTime, ChosenAccel);
		
	} else
	{
		CurrentVelocity = FMath::VInterpConstantTo(CurrentVelocity,
   FVector::ZeroVector,
			DeltaTime, GetDeceleration());
	}
	
	//Restore Z at the end
	CurrentVelocity.Z = SavedZ;
}

FVector UCounterforceMovementComponent::HandleSlopeBoosting(const FVector& SlideResult, const FVector& Delta,
	const float Time, const FVector& Normal, const FHitResult& Hit) const
{
	FVector Result = SlideResult;
	const float ResultZ = Result.Z;
	if (ResultZ > 0.f)
	{
		// Don't move any higher than we originally intended.
		const float ZLimit = Delta.Z * Time;
		if (ResultZ - ZLimit > UE_KINDA_SMALL_NUMBER)
		{
			if (ZLimit > 0.f)
			{
				// Rescale the entire vector (not just the Z component) otherwise we change the direction and likely head right back into the impact.
				const float UpPercent = ZLimit / ResultZ;
				Result *= UpPercent;
			}
			else
			{
				Result = FVector::ZeroVector;
			}

			// Make remaining portion of original result horizontal and parallel to impact normal.
			const FVector RemainderXY = FVector::VectorPlaneProject(SlideResult - Result, FVector::DownVector);
			const FVector NormalXY = FVector::VectorPlaneProject(Normal, FVector::DownVector).GetSafeNormal();
			const FVector Adjust = Super::ComputeSlideVector(RemainderXY, 1.f, NormalXY, Hit);
			Result += Adjust;
		}
	}

	return Result;
}

bool UCounterforceMovementComponent::IsWalkableGround(FHitResult* Hit)
{
	if (!Hit->IsValidBlockingHit()) return false;
	
	return Hit->Normal.Dot(FVector::UpVector) > GetMaxFloorCosine();
}

void UCounterforceMovementComponent::SetFloorFromHit(FHitResult& Hit)
{
	Floor.SetFromSweep(Hit, Hit.Distance, true);
	bHasCachedFloor = true;
}
