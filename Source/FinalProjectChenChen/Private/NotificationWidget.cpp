// NotificationWidget.cpp

#include "NotificationWidget.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"

void UNotificationWidget::DisplayMessage(const FText& NotificationMessage, float Duration) {
	FString Str = NotificationMessage.ToString();
	
	Str = Str.Replace(TEXT("|"), TEXT("|\n"));

	if (MessageText) {
		MessageText->SetText(FText::FromString(Str));
	}

	if (!IsInViewport()) {
		AddToViewport(100);
	}

	if (UWorld* World = GetWorld()) {
		World->GetTimerManager().ClearTimer(AutoHideTimerHandle);
		World->GetTimerManager().SetTimer(AutoHideTimerHandle, this, &UNotificationWidget::RemoveFromParent, Duration, false);
	}
}