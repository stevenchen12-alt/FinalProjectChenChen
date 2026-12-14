// Fill out your copyright notice in the Description page of Project Settings.


#include "FinalHUD.h"
#include "FinalGameMode.h"
#include "Blueprint/UserWidget.h"
#include "InventoryComponent.h"
#include "FinalCharacter.h"
#include "FinalGameInstance.h"
#include "Kismet/GameplayStatics.h"

void AFinalHUD::BeginPlay()
{
	Super::BeginPlay();
	UFinalGameInstance* GameInstance = Cast<UFinalGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	
	if (!GameInstance || GameInstance->bStartTimer)
	{
		ShowHUD();
	}
}

int32 AFinalHUD::GetCurrentScore()
{
	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		return GameMode->GetScore();
	}
	return 0;
}

int32 AFinalHUD::GetSlotCount(EInventorySlot Slot) const
{
	if (AFinalCharacter* Character = Cast<AFinalCharacter>(GetOwningPawn()))
	{
		if (Character->InventoryComponent)
		{
			return Character->InventoryComponent->GetCount(Slot);
		}
	}
	return 0;
}

FString AFinalHUD::GetTimeLeft() const
{
	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		float TimeRemaining = GameMode->GetTimeRemaining();
		int32 Minutes = FMath::FloorToInt(TimeRemaining / 60.f);
		int32 Seconds = FMath::Modulo(TimeRemaining, 60.f);
		return FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
	}
	return TEXT("00:00");
}

int32 AFinalHUD::GetMoney() const
{
	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		return GameMode->GetMoneyCollected();
	}
	return 0;
}

int32 AFinalHUD::GetQuota() const
{
	int32 Quota = 1000;

	AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	UFinalGameInstance* FinalGameInstance = GameMode->GetFinalGameInstance();

	if (FinalGameInstance) {
		Quota = FinalGameInstance->GetCurrentDayQuota();
	}
	return Quota;
}

void AFinalHUD::ShowHUD()
{
	if (!FinalHUDWidget && FinalHUDWidgetClass)
	{
		FinalHUDWidget = CreateWidget<UUserWidget>(GetWorld(), FinalHUDWidgetClass);
	}

	if (FinalHUDWidget && !FinalHUDWidget->IsInViewport())
	{
		FinalHUDWidget->AddToViewport();
	}
}

bool AFinalHUD::IsRunPowerupActive() const
{
	if (const AFinalCharacter* Character = Cast<AFinalCharacter>(GetOwningPawn()))
	{
		return Character->IsRunPowerupActive();
	}
	return false;
}

bool AFinalHUD::IsJumpPowerupActive() const
{
	if (const AFinalCharacter* Character = Cast<AFinalCharacter>(GetOwningPawn()))
	{
		return Character->IsJumpPowerupActive();
	}
	return false;
}
