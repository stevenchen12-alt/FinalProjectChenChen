// SettingsWidget.cpp

#include "SettingsWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "FinalGameInstance.h"
#include "FinalGameMode.h"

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

	if (UFinalGameInstance* FinalGameInstance = Cast<UFinalGameInstance>(UGameplayStatics::GetGameInstance(this))) {
		bIsFirstLoad = FinalGameInstance->bFirstLoad;
	}
}

void USettingsWidget::NextScreen() {
	TotalScreens = SettingTitles.Num();

	ScreenIndex++;

	if (ScreenIndex == TotalScreens) {
		ScreenIndex = 0;

		if (bIsFirstLoad) {
			StartGame();
		}

		else {
			CloseSettingsWidget();
		}
		
		return;
	}

	SettingTitles = {
		FText::FromString(TEXT("Construction Craze")),
		FText::FromString(TEXT("How To Play")),
		FText::FromString(TEXT("Tips")),
		FText::FromString(TEXT("The Company")),
		FText::FromString(TEXT("Controls")),
		FText::FromString(TEXT("Replenishing Blocks")),
		FText::FromString(TEXT("Shop and Powerups")),
	};

	SettingTexts = {
		FText::FromString(TEXT("As AI threatens job security around the world, you get laid off. As your savings run out, you chance upon work at a construction company. But their offer seems too good to be true ...")),
		FText::FromString(TEXT("Your boss is testing your construction skills. Use the reference model and build an exact replica. If you run out of blocks, the warehouse is always open to get more supplies. When you're done, run over to the button to check your work.")),
		FText::FromString(TEXT("Be careful. Accuracy and speed are both necessary in this line of work. A correct build will grant you gems, but an incorrect build will not. The more structures you replicate correctly, the more gems you get!")),
		FText::FromString(TEXT("The company takes a cut of your earnings each day. As the days progress, you earn more gems for more complicated structures, but the cut the company takes also increases.\n\nYour goal? Earn as many gems as you can! In this economy, you can’t get enough!")),
		FText::FromString(TEXT("Press numbers 2-8 on the keyboard to navigate between all of the blocks.\nRight-click on your mouse to place your chosen block.\nPress number 1 on the keyboard and left-click to break a block.\n\nClick [H] to open the help menu.")),
		FText::FromString(TEXT("Blocks are, unfortunately, heavy. You can only carry so many of each at a time. When you run out of blocks, replenish them at the warehouse. Our warehouse is filled with different types of blocks.\n\nTo get more blocks, stand in front of the block that you need. Click on the screen to stop the black arrow from moving. If the arrow stops on dark green, you get more blocks than if the arrow stops on light green. If the arrow stops on red, no worries! Just try again!")),
		FText::FromString(TEXT("Use your items to buy items in the shop that can help you build faster.\n\nClick [P] to access the shop.\nClick [R] to activate sprint for 30 seconds.\nClick [J] to increase jump height for 30 seconds."))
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

void USettingsWidget::CloseSettingsWidget() {
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0)) {
		PC->SetShowMouseCursor(false);

		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}

	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(this))) {
		GameMode->ResumeTimer();
	}

	RemoveFromParent();
}