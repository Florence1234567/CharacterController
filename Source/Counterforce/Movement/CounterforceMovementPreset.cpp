// Fill out your copyright notice in the Description page of Project Settings.


#include "CounterforceMovementPreset.h"

#include "CounterforceMovementComponent.h"

inline constexpr float MIN_APEX_TIME = 5.f/50.f; //5 frames

#if WITH_EDITOR
void UCounterforceMovementPreset::PropagateToEditorValues()
{
	if (RisingGravity > UE_KINDA_SMALL_NUMBER * 10.f)
	{
		TimeToApex = JumpSpeed / RisingGravity;
		JumpHeight = TimeToApex * JumpSpeed / 2;
	}
}

void UCounterforceMovementPreset::PostLoad()
{
	PropagateToEditorValues();

	Super::PostLoad();
}

void UCounterforceMovementPreset::PropagateToDrivingValues()
{
	TimeToApex = FMath::Max(TimeToApex, MIN_APEX_TIME);
		
	JumpSpeed = 2 * JumpHeight / TimeToApex;
	RisingGravity = JumpSpeed / TimeToApex;
}

void UCounterforceMovementPreset::PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	if (PropertyChangedEvent.Property->GetName()
		== GET_MEMBER_NAME_CHECKED(UCounterforceMovementPreset, JumpHeight) ||
		PropertyChangedEvent.Property->GetName()
		== GET_MEMBER_NAME_CHECKED(UCounterforceMovementPreset, TimeToApex))
	{
		PropagateToDrivingValues();
	}
	else if (PropertyChangedEvent.Property->GetName()
		== GET_MEMBER_NAME_CHECKED(UCounterforceMovementPreset, JumpSpeed) ||
		PropertyChangedEvent.Property->GetName()
		== GET_MEMBER_NAME_CHECKED(UCounterforceMovementPreset, RisingGravity))
	{
		PropagateToEditorValues();
	}

	
}
#endif