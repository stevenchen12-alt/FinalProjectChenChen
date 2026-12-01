#include "CheckBuildButton.h"
#include "FinalCharacter.h"
#include "PlayerBuildPad.h"
#include "Kismet/GameplayStatics.h"

ACheckBuildButton::ACheckBuildButton()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ACheckBuildButton::BeginPlay()
{
	Super::BeginPlay();
	BuildPad = Cast<APlayerBuildPad>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerBuildPad::StaticClass()));
}

void ACheckBuildButton::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (bPlayerOnButton || !OtherActor || !OtherActor->IsA<AFinalCharacter>())
	{
		return;
	}

	bPlayerOnButton = true;

	if (!BuildPad)
	{
		BuildPad = Cast<APlayerBuildPad>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerBuildPad::StaticClass()));
	}

	if (BuildPad)
	{
		BuildPad->HighlightBuildErrors(HighlightDuration);
	}
}

void ACheckBuildButton::NotifyActorEndOverlap(AActor* OtherActor)
{
	Super::NotifyActorEndOverlap(OtherActor);

	if (OtherActor && OtherActor->IsA<AFinalCharacter>())
	{
		bPlayerOnButton = false;
	}
}