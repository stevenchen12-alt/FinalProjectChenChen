// FinalGameMode.cpp

#include "FinalGameMode.h"
#include "Blueprint/UserWidget.h"
#include "ResultWidget.h"
#include "SettingsWidget.h"
#include "NotificationWidget.h"
#include "FinalGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "ReferenceBoard.h"
#include "FinalCharacter.h"
#include "ShopComponent.h"
#include "ShopWidget.h"
#include "SubmitButton.h"
#include "ShowcasePedestal.h"
#include "InventoryComponent.h"

AFinalGameMode::AFinalGameMode() {
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ShopComponent = CreateDefaultSubobject<UShopComponent>(TEXT("ShopComponent"));
}

void AFinalGameMode::BeginPlay() {
	Super::BeginPlay();

	UFinalGameInstance* FinalGameInstance = GetFinalGameInstance();

	if (FinalGameInstance) {
		if (FinalGameInstance->bFirstLoad) {
			if (SettingsWidgetClass) {
				USettingsWidget* SettingsWidget = CreateWidget<USettingsWidget>(GetWorld(), SettingsWidgetClass);

				if (SettingsWidget) {
					// Show the widget
					SettingsWidget->AddToViewport();

					if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) {
						PC->SetShowMouseCursor(true);

						// Swap input mode to UI only to be able to click on the widget
						FInputModeUIOnly InputMode;
						InputMode.SetWidgetToFocus(SettingsWidget->TakeWidget());
						PC->SetInputMode(InputMode);
					}
				}
			}

			FinalGameInstance->bFirstLoad = false;
		}

		bStartTimer = FinalGameInstance->bStartTimer;
	}

	bGameOver = false;
	Message = TEXT("");
	Score = 0;
	MoneyCollected = 0;

	if (FinalGameInstance) {
		MoneyCollected = FinalGameInstance->MoneyCollected;

		// Get the current map name
		FString CurrentMapName = FPaths::GetBaseFilename(GetWorld()->GetMapName());

		if (CurrentMapName.Contains(TEXT("Day1Map"))) {
			CurrentDayIndex = 0;
			LevelSeconds = 300.0f;
		}

		else if (CurrentMapName.Contains(TEXT("Day2Map"))) {
			CurrentDayIndex = 1;
			LevelSeconds = 300.0f;
		}

		else if (CurrentMapName.Contains(TEXT("Day3Map"))) {
			CurrentDayIndex = 2;
			LevelSeconds = 360.0f;
		}

		else if (CurrentMapName.Contains(TEXT("Day4Map"))) {
			CurrentDayIndex = 3;
			LevelSeconds = 360.0f;
		}

		else if (CurrentMapName.Contains(TEXT("Day5Map"))) {
			CurrentDayIndex = 4;
			LevelSeconds = 420.0f;
		}

		else if (CurrentMapName.Contains(TEXT("Day6Map"))) {
			CurrentDayIndex = 5;
			LevelSeconds = 420.0f;
		}

		FinalGameInstance->SetDayIndex(CurrentDayIndex);
	}

	// Find PlayerBuildPad and randomly pick a template from the list of today's templates
	BuildPad = Cast<APlayerBuildPad>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerBuildPad::StaticClass()));
	ReferenceBoard = Cast<AReferenceBoard>(UGameplayStatics::GetActorOfClass(GetWorld(), AReferenceBoard::StaticClass()));
	ShowcasePedestal = Cast<AShowcasePedestal>(UGameplayStatics::GetActorOfClass(GetWorld(), AShowcasePedestal::StaticClass()));
	
	if (BuildPad) {
		if (DayTemplates.IsValidIndex(CurrentDayIndex)) {
			TArray<TObjectPtr<UStructureTemplate>>& List = DayTemplates[CurrentDayIndex].Templates;

			if (List.Num() > 0) {
				int32 Index = FMath::RandRange(0, List.Num() - 1);
				BuildPad->ActiveTemplate = List[Index];

				TArray<AActor*> FoundBoards;

				UGameplayStatics::GetAllActorsOfClass(GetWorld(), AReferenceBoard::StaticClass(), FoundBoards);

				for (AActor* BoardActor : FoundBoards) {
					if (AReferenceBoard* Board = Cast<AReferenceBoard>(BoardActor)) {
						Board->UpdateDisplayedImage();
					}
				}
			}

			else {
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("AFinalGameMode: Template pool for Day %d is empty!"), CurrentDayIndex + 1));
			}
		}
	}

	else {
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("AFinalGameMode: No BuildPad found in level!"));
	}

	if (bStartTimer) {
		// Set timer for LevelSeconds. Calls HandleTimeExpired when time runs out
		GetWorld()->GetTimerManager().SetTimer(LevelTimer, this, &AFinalGameMode::HandleTimeExpired, 1, true);
	}
}

void AFinalGameMode::EndPlay(const EEndPlayReason::Type Reason) {
	GetWorld()->GetTimerManager().ClearTimer(LevelTimer);

	Super::EndPlay(Reason);
}

void AFinalGameMode::ShowPlayerMessage(const FText& NotificationMessage, float Duration) {
	if (!NotificationWidgetClass) {
		return;
	}

	if (!ActiveNotificationWidget) {
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0)) {
			ActiveNotificationWidget = CreateWidget<UNotificationWidget>(PC, NotificationWidgetClass);
		}
	}

	if (ActiveNotificationWidget) {
		ActiveNotificationWidget->DisplayMessage(NotificationMessage, Duration);
	}
}

void AFinalGameMode::SubmitBuildResult(const FBuildEvaluationResult& Result) {
	if (bGameOver) {
		return;
	}

	LastEvaluation = Result;

	int32 ScoreAdded = CalculateScore();
	Score += ScoreAdded;

	int32 MoneyAdded = CalculateMoneyCollected();
	MoneyCollected += MoneyAdded;

	AverageAccuracy = CalculateAverageAccuracy();

	FString NotificationMessage;

	if (LastEvaluation.bIsPerfectMatch) {
		NotificationMessage = FString::Printf(TEXT("100%% correct! +%d gems!"), MoneyAdded);

		ShowPlayerMessage(FText::FromString(NotificationMessage), 5.0f);
	}

	else {
		NotificationMessage = FString::Printf(TEXT("%d/%d blocks correct! +%d gems!"), LastEvaluation.NumCorrectBlocks, LastEvaluation.TotalTargetBlocks, MoneyAdded);
		
		ShowPlayerMessage(FText::FromString(NotificationMessage), 5.0f);
	}

	if (BuildPad) {
		BuildPad->ClearBuildPad();

		if (DayTemplates.IsValidIndex(CurrentDayIndex)) {
			TArray<TObjectPtr<UStructureTemplate>>& List = DayTemplates[CurrentDayIndex].Templates;

			if (List.Num() > 0) {
				int32 Index = FMath::RandRange(0, List.Num() - 1);
				BuildPad->ActiveTemplate = List[Index];

				TArray<AActor*> FoundBoards;

				UGameplayStatics::GetAllActorsOfClass(GetWorld(), AReferenceBoard::StaticClass(), FoundBoards);

				for (AActor* BoardActor : FoundBoards) {
					if (AReferenceBoard* Board = Cast<AReferenceBoard>(BoardActor)) {
						Board->UpdateDisplayedImage();
					}
				}

				TArray<AActor*> FoundSubmitButtons;

				UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASubmitButton::StaticClass(), FoundSubmitButtons);

				for (AActor* ButtonActor : FoundSubmitButtons) {
					if (ASubmitButton* SubmitButton = Cast<ASubmitButton>(ButtonActor)) {
						SubmitButton->ResetButton();
					}
				}
				
				if (ShowcasePedestal) {
					ShowcasePedestal->BuildShowcaseStructure();
				}
			}

			else {
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("AFinalGameMode: Template pool for Day %d is empty!"), CurrentDayIndex + 1));
			}
		}
	}
}


float AFinalGameMode::GetTimeRemaining() const {
	return LevelSeconds;
}

int32 AFinalGameMode::GetScore() const 
{
	return Score;
}

int32 AFinalGameMode::GetMoneyCollected() const {
	return MoneyCollected;
}

bool AFinalGameMode::SpendMoney(int32 Amount) {
	if (Amount < 0 || GetMoneyCollected() < Amount) {
		return false;
	}

	MoneyCollected -= Amount;
	OnMoneyChanged.Broadcast(MoneyCollected);

	return true;
}

void AFinalGameMode::EndGame(bool bWon) {
	if (bGameOver) {
		return;
	}

	GetWorld()->GetTimerManager().PauseTimer(LevelTimer);

	bGameOver = true;

	int32 Quota = 1000;

	UFinalGameInstance* FinalGameInstance = GetFinalGameInstance();

	if (FinalGameInstance) {
		Quota = FinalGameInstance->GetCurrentDayQuota();
	}

	int32 Difference = FMath::Abs(MoneyCollected - Quota);
	
	if (bWon) {
		Message = FString::Printf(TEXT("You met your daily quota! +%d gems!"), Difference);
	}

	else if (Message.IsEmpty()) {
		Message = FString::Printf(TEXT("You only needed %d more gems to meet your daily quota!"), Difference);
	}

	if (ResultWidgetClass) {
		UResultWidget* ResultWidget = CreateWidget<UResultWidget>(GetWorld(), ResultWidgetClass);

		if (ResultWidget) {
			ResultWidget->SetupResultScreen(bWon, Score, Difference, AverageAccuracy, Message);

			// Show the widget
			ResultWidget->AddToViewport();

			if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) {
				PC->SetShowMouseCursor(true);

				// Swap input mode to UI only to be able to click on the widget
				FInputModeUIOnly InputMode;
				InputMode.SetWidgetToFocus(ResultWidget->TakeWidget());
				PC->SetInputMode(InputMode);
			}
		}
	}
}

void AFinalGameMode::HandleTimeExpired() {
	LevelSeconds--;

	if (LevelSeconds <= 0)
	{
		UFinalGameInstance* FinalGameInstance = GetFinalGameInstance();

		if (FinalGameInstance) {
			if (MoneyCollected >= FinalGameInstance->GetCurrentDayQuota()) {
				EndGame(true);
			}

			else {
				EndGame(false);
			}
		}
	}
}

bool AFinalGameMode::PauseTimer() {
	if (UWorld* World = GetWorld()) {
		FTimerManager& TimerManager = World->GetTimerManager();

		if (TimerManager.IsTimerActive(LevelTimer)) {
			TimerManager.PauseTimer(LevelTimer);

			return true;
		}
	}

	return false;
}

bool AFinalGameMode::ResumeTimer() {
	if (UWorld* World = GetWorld()) {
		FTimerManager& TimerManager = World->GetTimerManager();

		if (TimerManager.IsTimerPaused(LevelTimer)) {
			TimerManager.UnPauseTimer(LevelTimer);
		}
	}

	return false;
}

void AFinalGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) {
	Super::HandleStartingNewPlayer_Implementation(NewPlayer);

	if (NewPlayer) {
		if (UInputComponent* IC = NewPlayer->InputComponent) {
			// Bind 'h' to OpenSettingsWidget() through the player's input component
			IC->BindKey(EKeys::H, IE_Pressed, this, &AFinalGameMode::OpenSettingsWidget);

			// Bind 'z' to DebugWinLevel() through the player's input component
			IC->BindKey(EKeys::Z, IE_Pressed, this, &AFinalGameMode::DebugWinLevel);

			// Bind 'x' to DebugLoseLevel() through the player's input component
			IC->BindKey(EKeys::X, IE_Pressed, this, &AFinalGameMode::DebugLoseLevel);

			// Bind 'c' to DebugWinLevelLast() through the player's input component
			IC->BindKey(EKeys::C, IE_Pressed, this, &AFinalGameMode::DebugWinLevelLast);

			// Bind 'm' to DebugAddMoney() through the player's input component
			IC->BindKey(EKeys::M, IE_Pressed, this, &AFinalGameMode::DebugAddMoney);

			// Bind 'p' to ToggleShop() through the player's input component
			IC->BindKey(EKeys::P, IE_Pressed, this, &AFinalGameMode::ToggleShop);

			if (AFinalCharacter* FinalCharacter = Cast<AFinalCharacter>(NewPlayer->GetCharacter())) {
				// Bind 'r' to StartRunPowerup() through the player's input component
				IC->BindKey(EKeys::R, IE_Pressed, FinalCharacter, &AFinalCharacter::StartRunPowerup);

				// Bind 'j' to StartJumpPowerup() through the player's input component
				IC->BindKey(EKeys::J, IE_Pressed, FinalCharacter, &AFinalCharacter::StartJumpPowerup);
			}
		}
	}
}

void AFinalGameMode::NextLevel() {
	UFinalGameInstance* FinalGameInstance = GetFinalGameInstance();

	if (FinalGameInstance) {
		FinalGameInstance->SaveMoney(FMath::Abs(FinalGameInstance->GetCurrentDayQuota() - MoneyCollected));

		if (AFinalCharacter* Player = Cast<AFinalCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0))) {
			if (UInventoryComponent* InventoryComponent = Player->FindComponentByClass<UInventoryComponent>()) {
				FinalGameInstance->SavePowerups(InventoryComponent->PurchasedItems);
			}
		}
	}
}

void AFinalGameMode::OpenSettingsWidget() {
	PauseTimer();

	if (SettingsWidgetClass) {
		USettingsWidget* SettingsWidget = CreateWidget<USettingsWidget>(GetWorld(), SettingsWidgetClass);

		if (SettingsWidget) {
			// Show the widget
			SettingsWidget->AddToViewport();

			if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) {
				PC->SetShowMouseCursor(true);

				// Swap input mode to UI only to be able to click on the widget
				FInputModeUIOnly InputMode;
				InputMode.SetWidgetToFocus(SettingsWidget->TakeWidget());
				PC->SetInputMode(InputMode);
			}
		}
	}
}

void AFinalGameMode::DebugWinLevel() {
	EndGame(true);
}

void AFinalGameMode::DebugLoseLevel() {
	EndGame(false);
}

void AFinalGameMode::DebugWinLevelLast() {
	UFinalGameInstance* FinalGameInstance = Cast<UFinalGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (FinalGameInstance) {
		FinalGameInstance->SetDayIndex(FinalGameInstance->TotalDays-1);
	}

	EndGame(true);
}

int32 AFinalGameMode::CalculateScore() {
	int32 Points = LastEvaluation.NumCorrectBlocks * PointsPerCorrectBlock;
	int32 Penalty = LastEvaluation.NumWrongBlocks * PenaltyPerWrongBlock;

	return FMath::Max(0, Points - Penalty);
}

int32 AFinalGameMode::CalculateMoneyCollected() {
	int32 BuildScore = CalculateScore();

	return FMath::RoundToInt((LastEvaluation.Accuracy * (BuildScore / 100.0f)) / 10.0);
}

float AFinalGameMode::CalculateAverageAccuracy() {
	TotalAccuracy += LastEvaluation.Accuracy;
	NumBuildsCompleted++;

	return TotalAccuracy / NumBuildsCompleted;
}

void AFinalGameMode::ToggleShop() {
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);

	if (!PC) {
		return;
	}

	// Close the shop if it's already open
	if (ActiveShopWidget && ActiveShopWidget->IsInViewport()) {
		ActiveShopWidget->CloseShop();
		ActiveShopWidget = nullptr;

		return;
	}

	// Get the inventory component
	APawn* PlayerPawn = PC->GetPawn();
	
	if (PlayerPawn) {
		UInventoryComponent* InventoryComponent = PlayerPawn->FindComponentByClass<UInventoryComponent>();

		if (ShopWidgetClass && ShopComponent && InventoryComponent) {
			ActiveShopWidget = CreateWidget<UShopWidget>(PC, ShopWidgetClass);

			if (ActiveShopWidget) {
				ActiveShopWidget->AddToViewport();

				ActiveShopWidget->InitializeShop(ShopComponent, InventoryComponent);

				FInputModeGameAndUI InputMode;
				InputMode.SetWidgetToFocus(ActiveShopWidget->TakeWidget());
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
		}
	}
}

void AFinalGameMode::DebugAddMoney() {
	MoneyCollected += 1000;

	if (ActiveShopWidget) {
		ActiveShopWidget->UpdateShop(MoneyCollected);
	}
}

UFinalGameInstance* AFinalGameMode::GetFinalGameInstance() {
	UFinalGameInstance* FinalGameInstance = Cast<UFinalGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (FinalGameInstance) {
		return FinalGameInstance;
	}

	return nullptr;
}