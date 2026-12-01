// FinalGameInstance.h

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FinalGameInstance.generated.h"

class UShopItemData;

UCLASS()
class FINALPROJECTCHENCHEN_API UFinalGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Run")
    int32 MoneyCollected = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Run")
    TMap<TObjectPtr<UShopItemData>, int32> PurchasedItems;

    UPROPERTY(BlueprintReadOnly, Category = "Run")
    int32 TotalDays = 6;

    /** Index 0 for Day 1
      * Index 1 for Day 2
      * Index 2 for Day 3
      * Index 3 for Day 4
      * Index 4 for Day 5
      * Index 5 for Day 6
    */
    UPROPERTY(BlueprintReadOnly, Category = "Run")
    int32 DayIndex = 0;

    UFUNCTION(BlueprintCallable, Category = "Run")
    void SaveMoney(int32 NewMoneyCollected) { MoneyCollected = NewMoneyCollected; }

    void SavePowerups(const TMap<TObjectPtr<UShopItemData>, int32>& NewPurchasedItems) { PurchasedItems = NewPurchasedItems; }

    /** Call this when the player chooses Play Again. */
    UFUNCTION(BlueprintCallable, Category = "Run")
    void RestartGame();

    UFUNCTION(BlueprintCallable, Category = "Run")
    void NextLevel();

    UFUNCTION(BlueprintCallable, Category = "Run")
    void SetDayIndex(int32 newIndex);

    UFUNCTION(BlueprintCallable, Category = "Timer")
    void StartTimer();

    UFUNCTION(BlueprintCallable, Category = "Timer")
    void StopTimer();

    UFUNCTION(BlueprintCallable, Category = "Rules")
    int32 GetCurrentDayQuota();

    bool bFirstLoad = true;
    bool bStartTimer = false;
};
