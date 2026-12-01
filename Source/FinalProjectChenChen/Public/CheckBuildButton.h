#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckBuildButton.generated.h"

class APlayerBuildPad;

UCLASS()
class FINALPROJECTCHENCHEN_API ACheckBuildButton : public AActor
{
	GENERATED_BODY()

public:
	ACheckBuildButton();

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

protected:
	virtual void BeginPlay() override;

	// How long the red missing/wrong highlights stay visible after stepping on the button
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Check Button", meta = (ClampMin = "0.5", Units = "s"))
	float HighlightDuration = 6.0f;

private:
	UPROPERTY()
	TObjectPtr<APlayerBuildPad> BuildPad;

	bool bPlayerOnButton = false;
};