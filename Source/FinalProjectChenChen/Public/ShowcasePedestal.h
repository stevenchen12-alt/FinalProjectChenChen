#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShowcasePedestal.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class APlayerBuildPad;
class ABlock;

UCLASS()
class FINALPROJECTCHENCHEN_API AShowcasePedestal : public AActor
{
	GENERATED_BODY()

public:
	AShowcasePedestal();

	// Reads ActiveTemplate from BuildPad and spawns the 3D showcase model
	UFUNCTION(BlueprintCallable, Category = "Showcase")
	void BuildShowcaseStructure();

	// Destroys any currently spawned showcase blocks
	UFUNCTION(BlueprintCallable, Category = "Showcase")
	void ClearShowcase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> PedestalMesh;

	// Place this scene component at the exact top-center surface of PedestalMesh in BP_ShowcasePedestal
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> StructureAnchor;

	// Assign BP_Block here in BP_ShowcasePedestal
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Showcase")
	TSubclassOf<ABlock> BlockClass;

	// Optional scale (e.g. 0.5f for a tabletop miniature, 1.0f for full-size)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Showcase", meta = (ClampMin = "0.1"))
	float DisplayScale = 0.75f;

private:
	UPROPERTY()
	TObjectPtr<APlayerBuildPad> BuildPad;

	UPROPERTY(Transient)
	TArray<TObjectPtr<ABlock>> SpawnedShowcaseBlocks;
};