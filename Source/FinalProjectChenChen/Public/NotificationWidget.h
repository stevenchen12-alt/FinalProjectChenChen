// NotificationWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NotificationWidget.generated.h"

class UTextBlock;

UCLASS()
class FINALPROJECTCHENCHEN_API UNotificationWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void DisplayMessage(const FText& NotificationMessage, float Duration = 3.0f);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	UFUNCTION(BlueprintCallable, Category = "UI|Text")
	FText WrapText(FText Message);

private:
	FTimerHandle AutoHideTimerHandle;

	float MaxBoxWidth = 500.0f;
};