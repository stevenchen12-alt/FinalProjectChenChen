#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Block.h"
#include "PickupStation.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UPickupStationMinigame;
class AFinalCharacter;

UCLASS()
class FINALPROJECTCHENCHEN_API APickupStation : public AActor
{
	GENERATED_BODY()

public:
	APickupStation();

	// Called by AFinalCharacter when Left Mouse Button is pressed while in range
	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void AttemptStopMinigame();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
							UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
							bool bFromSweep, const FHitResult& Sweep);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void CloseMinigameUI();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	EBlockType BlockType = EBlockType::RedBrick;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup")
	TSubclassOf<UPickupStationMinigame> MinigameWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> Trigger;

private:
	UPROPERTY(Transient)
	TObjectPtr<UPickupStationMinigame> ActiveWidget;

	UPROPERTY(Transient)
	TObjectPtr<AFinalCharacter> OverlappingPlayer;
};