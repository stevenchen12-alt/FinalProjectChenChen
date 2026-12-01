// FinalGameInstance.cpp

#include "FinalGameInstance.h"

void UFinalGameInstance::RestartGame() {
	MoneyCollected = 0;
	DayIndex = 0;
}

void UFinalGameInstance::NextLevel() {
	DayIndex++;

	if (DayIndex >= TotalDays) {
		RestartGame();
	}
}

void UFinalGameInstance::SetDayIndex(int32 newIndex) {
	if (newIndex >= TotalDays || newIndex < 0) {
		return;
	}

	DayIndex = newIndex;
}

void UFinalGameInstance::StartTimer() {
	bStartTimer = true;
}

void UFinalGameInstance::StopTimer() {
	bStartTimer = false;
}

int32 UFinalGameInstance::GetCurrentDayQuota() {
	TArray<int32> DayQuotas = { 1000, 1000, 1000, 1000, 1000, 1000 };

	return DayQuotas[DayIndex];
}