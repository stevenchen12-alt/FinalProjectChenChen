// NotificationWidget.cpp

#include "NotificationWidget.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"

void UNotificationWidget::DisplayMessage(const FText& NotificationMessage, float Duration) {
	if (MessageText) {
		MessageText->SetText(NotificationMessage);
	}

	if (!IsInViewport()) {
		AddToViewport(100);
	}

	if (UWorld* World = GetWorld()) {
		World->GetTimerManager().ClearTimer(AutoHideTimerHandle);
		World->GetTimerManager().SetTimer(AutoHideTimerHandle, this, &UNotificationWidget::RemoveFromParent, Duration, false);
	}
}