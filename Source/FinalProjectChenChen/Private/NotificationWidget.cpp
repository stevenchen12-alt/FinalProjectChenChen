// NotificationWidget.cpp

#include "NotificationWidget.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"
#include "Framework/Application/SlateApplication.h"
#include "Fonts/FontMeasure.h"

void UNotificationWidget::DisplayMessage(const FText& NotificationMessage, float Duration) {
	FText Str = WrapText(NotificationMessage);

	if (MessageText) {
		MessageText->SetText(Str);
	}

	if (!IsInViewport()) {
		AddToViewport(100);
	}

	if (UWorld* World = GetWorld()) {
		World->GetTimerManager().ClearTimer(AutoHideTimerHandle);
		World->GetTimerManager().SetTimer(AutoHideTimerHandle, this, &UNotificationWidget::RemoveFromParent, Duration, false);
	}
}

FText UNotificationWidget::WrapText(FText Message) {
	if (!FSlateApplication::IsInitialized()) {
		return Message;
	}

	MessageText->SetAutoWrapText(false);

	FString Str = Message.ToString();
	TArray<FString> Segments;

	Str.ParseIntoArray(Segments, TEXT("|"), true);

	if (Segments.IsEmpty()) {
		return Message;
	}

	for (FString& Segment : Segments) {
		Segment.TrimStartAndEndInline();
	}

	TSharedRef<FSlateFontMeasure> FontMeasure = FSlateApplication::Get().GetRenderer()->GetFontMeasureService();

	const FSlateFontInfo FontInfo = MessageText->GetFont();

	FString Result;
	FString CurrentLine = Segments[0];

	for (int32 i = 1; i < Segments.Num(); i++) {
		const FString Line = CurrentLine + TEXT(" | ") + Segments[i];
		const float Width = FontMeasure->Measure(Line, FontInfo).X;

		if (Width <= MaxBoxWidth) {
			CurrentLine = Line;
		}

		else {
			if (!Result.IsEmpty()) {
				Result += TEXT("\n");
			}

			Result += CurrentLine;

			CurrentLine = Segments[i];
		}
	}

	if (!Result.IsEmpty()) {
		Result += TEXT("\n");
	}

	Result += CurrentLine;

	return FText::FromString(Result);
}