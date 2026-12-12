#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PickupStationMinigame.generated.h"

UCLASS()
class FINALPROJECTCHENCHEN_API UPickupStationMinigame : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Minigame")
	int32 EvaluateClick(int32 BonusBlocks = 0);

	UFUNCTION(BlueprintPure, Category = "Minigame")
	float GetPointerAlpha() const { return PointerAlpha; }

	UFUNCTION(BlueprintPure, Category = "Minigame")
	bool IsPointerFrozen() const { return bIsFrozen; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Minigame")
	void OnZoneLanded(int32 BlocksAwarded, float NewSpeed);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minigame Tuning", meta = (ClampMin = "0.1"))
	float BasePointerSpeed = 1.2f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minigame Tuning", meta = (ClampMin = "0.0"))
	float SpeedIncreasePerHit = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minigame Tuning", meta = (ClampMin = "0.5"))
	float MaxPointerSpeed = 5.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minigame Tuning", meta = (ClampMin = "0.0", Units = "s"))
	float RedFreezeDuration = 0.5f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minigame Tuning", meta = (ClampMin = "0.01", ClampMax = "0.5"))
	float GreenHalfWidth = 0.04f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Minigame Tuning", meta = (ClampMin = "0.05", ClampMax = "0.5"))
	float LightGreenHalfWidth = 0.125f;

	
private:
	void UnfreezePointer();

	float PointerAlpha = 0.0f;
	float Direction = 1.0f;
	float CurrentSpeed = 1.2f;
	bool bIsFrozen = false;

	FTimerHandle FreezeTimerHandle;
};