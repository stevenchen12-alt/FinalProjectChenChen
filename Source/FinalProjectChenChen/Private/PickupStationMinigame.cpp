#include "PickupStationMinigame.h"
#include "TimerManager.h"

void UPickupStationMinigame::NativeConstruct()
{
	Super::NativeConstruct();

	PointerAlpha = 0.0f;
	Direction = 1.0f;
	CurrentSpeed = BasePointerSpeed;
	bIsFrozen = false;
}

void UPickupStationMinigame::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(FreezeTimerHandle);
	}

	Super::NativeDestruct();
}

void UPickupStationMinigame::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (bIsFrozen)
	{
		return;
	}

	PointerAlpha += Direction * CurrentSpeed * InDeltaTime;

	if (PointerAlpha >= 1.0f)
	{
		PointerAlpha = 1.0f;
		Direction = -1.0f;
	}
	else if (PointerAlpha <= 0.0f)
	{
		PointerAlpha = 0.0f;
		Direction = 1.0f;
	}
}

int32 UPickupStationMinigame::EvaluateClick()
{
	if (bIsFrozen)
	{
		return 0;
	}

	const float DistanceFromCenter = FMath::Abs(PointerAlpha - 0.5f);
	int32 AwardedBlocks = 0;

	if (DistanceFromCenter <= GreenHalfWidth)
	{
		AwardedBlocks = 3; // Green zone
	}
	else if (DistanceFromCenter <= LightGreenHalfWidth)
	{
		AwardedBlocks = 1; // Light Green zone
	}
	else
	{
		AwardedBlocks = 0; // Red zone
	}

	if (AwardedBlocks > 0)
	{
		CurrentSpeed = FMath::Min(CurrentSpeed + SpeedIncreasePerHit, MaxPointerSpeed);
	}
	else
	{
		CurrentSpeed = BasePointerSpeed;
		bIsFrozen = true;

		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(
				FreezeTimerHandle,
				this,
				&UPickupStationMinigame::UnfreezePointer,
				RedFreezeDuration,
				false
			);
		}
	}

	OnZoneLanded(AwardedBlocks, CurrentSpeed);
	return AwardedBlocks;
}

void UPickupStationMinigame::UnfreezePointer()
{
	bIsFrozen = false;
}