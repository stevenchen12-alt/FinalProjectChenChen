// SettingsWidget.cpp


#include "SettingsWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "FinalGameInstance.h"

void USettingsWidget::NativePreConstruct() {
	Super::NativePreConstruct();

	if (TitleText) {
		TitleText->SetColorAndOpacity(FSlateColor(FLinearColor::Black));
	}

	if (SettingsText) {
		SettingsText->SetColorAndOpacity(FSlateColor(FLinearColor::Black));
	}
}

void USettingsWidget::NativeConstruct() {
	Super::NativeConstruct();

	// Connect the start game button to StartGame()
	if (StartGameButton) {
		StartGameButton->OnClicked.AddDynamic(this, &USettingsWidget::NextScreen);
	}
}

void USettingsWidget::NextScreen() {
	ScreenIndex++;

	if (ScreenIndex == TotalScreens) {
		StartGame();

		return;
	}

	SettingTitles = {
		FText::FromString(TEXT("Construction Craze")),
		FText::FromString(TEXT("How To Play")),
		FText::FromString(TEXT("Tips")),
		FText::FromString(TEXT("Controls"))
	};

	SettingTexts = {
		FText::FromString(TEXT("As AI threatens job security around the world, you get laid off. As your savings run out, you chance upon work at a construction company. But their offer seems too good to be true ...")),
		FText::FromString(TEXT("Your boss is testing your construction skills. Use the reference model and build an exact replica. If you run out of blocks, the warehouse is always open to get more supplies. When you're done, run over to the button to check your work.")),
		FText::FromString(TEXT("Be careful. Accuracy and speed are both necessary in this line of work. If you mess up before the time limit, you'll have the opportunity to fix your work, but if you run out of time, you'll have to start all over again.")),
		FText::FromString(TEXT("Press numbers 2-8 on the keyboard to navigate between all of the blocks.\nRight-click on your mouse to place your chosen block.\nPress number 1 on the keyboard and left click to break a block.\nClick 'p' to access the shop.")),
	};

	if (TitleText) {
		TitleText->SetText(SettingTitles[ScreenIndex]);
	}

	if (SettingsText) {
		SettingsText->SetText(SettingTexts[ScreenIndex]);
	}

	if (ButtonText) {
		if (ScreenIndex == TotalScreens - 1) {
			ButtonText->SetText(FText::FromString(TEXT("Let's Play!")));
		}

		else {
			ButtonText->SetText(FText::FromString(TEXT("Next")));
		}
	}
}

void USettingsWidget::StartGame() {
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0)) {
		PC->SetShowMouseCursor(false);

		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}

	if (UFinalGameInstance* FinalGameInstance = Cast<UFinalGameInstance>(UGameplayStatics::GetGameInstance(this))) {
		FinalGameInstance->StartTimer();
	}

	FName NextLevelName = TEXT("/Game/Maps/Day1Map");
	UGameplayStatics::OpenLevel(this, NextLevelName, false);
}