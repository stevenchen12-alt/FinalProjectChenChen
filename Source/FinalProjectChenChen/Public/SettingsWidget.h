// SettingsWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingsWidget.generated.h"

class UButton;
class UTextBlock;

UCLASS()
class FINALPROJECTCHENCHEN_API USettingsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;

	UFUNCTION()
	void NextScreen();

	UFUNCTION()
	void StartGame();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> StartGameButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ButtonText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SettingsText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setting Text")
	TArray<FText> SettingTitles;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setting Text")
	TArray<FText> SettingTexts;


private:
	int32 ScreenIndex = 0;
	int32 TotalScreens = 7;

	bool bIsFirstLoad = 0;

	void CloseSettingsWidget();
};