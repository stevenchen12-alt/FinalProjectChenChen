// PlayerBuildPad.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StructureTemplate.h"
#include "Block.h"
#include "PlayerBuildPad.generated.h"

USTRUCT(BlueprintType)
struct FBuildEvaluationResult {
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Score")
	int32 NumCorrectBlocks = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Score")
	int32 NumWrongBlocks = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Score")
	int32 TotalTargetBlocks = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Score")
	float Accuracy = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Score")
	bool bIsPerfectMatch = false;
};


UCLASS()
class FINALPROJECTCHENCHEN_API APlayerBuildPad : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlayerBuildPad();

	// The template the player is currently trying to copy
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Validation")
	TObjectPtr<UStructureTemplate> ActiveTemplate;

	// Static Meshes for the construction area
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> FloorMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> ConstructionTape1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> ConstructionTape2;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> ConstructionTape3;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> ConstructionTape4;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> CornerCube1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> CornerCube2;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> CornerCube3;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> CornerCube4;

	// Called after placing a block
	UFUNCTION(BlueprintCallable, Category = "Validation")
	void NotifyBlockPlaced(ABlock* Block);

	// Called after destroying a block
	UFUNCTION(BlueprintCallable, Category = "Validation")
	void NotifyBlockRemoved(ABlock* Block);

	// Called from done button to get result and pass it to game mode
	UFUNCTION(BlueprintPure, Category = "Validation")
	FBuildEvaluationResult EvaluateBuild() const;

	// Clears player layout and destroys all blocks on it
	UFUNCTION(BlueprintCallable, Category = "Validation")
	void ClearBuildPad();

	// Clears player layout without destroying blocks on it
	UFUNCTION(BlueprintCallable, Category = "Validation")
	void ResetTrackedLayout();

	// Helper for HUD to get current template's reference image
	UFUNCTION(BlueprintPure, Category = "Validation")
	UTexture2D* GetReferenceImage() const;

	// Converts block's world location into local x, y, z coordinates
	UFUNCTION(BlueprintPure, Category = "Validation")
	FIntVector WorldToGrid(const FVector& WorldLocation) const;
	
	UFUNCTION(CallInEditor, Category = "Validation")
    void BakeBlocksOnPadToTemplate();
    
    // Spawns blocks from ActiveTemplate onto the pad in the editor so you can inspect or edit them
    UFUNCTION(CallInEditor, Category = "Validation")
    void BuildTemplateOnPad();
	
	// Material applied as an overlay on placed blocks with the wrong material or wrong position
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Validation|Highlight")
	TObjectPtr<UMaterialInterface> WrongBlockOverlayMaterial;

	// Translucent red material applied to ghost blocks spawned where blocks are missing
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Validation|Highlight")
	TObjectPtr<UMaterialInterface> MissingBlockGhostMaterial;

	// Blueprint class used to spawn translucent missing-block ghosts (assign BP_Block)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Validation|Highlight")
	TSubclassOf<ABlock> GhostBlockClass;

	// Highlights missing and wrong blocks for Duration seconds (<= 0 stays on until cleared)
	UFUNCTION(BlueprintCallable, Category = "Validation|Highlight")
	void HighlightBuildErrors(float Duration = 5.0f);

	// Removes all red overlays and missing-block ghosts
	UFUNCTION(BlueprintCallable, Category = "Validation|Highlight")
	void ClearBuildHighlights();	

private:
	// Tracks the player's current blocks
	UPROPERTY(VisibleAnywhere, Category = "Validation")
	TMap<FIntVector, TObjectPtr<UMaterialInterface>> PlayerLayout;

	// Shifts all coordinates in a layout so its minimum x, y, z corner becomes (0, 0, 0)
	static TMap<FIntVector, TObjectPtr<UMaterialInterface>> GetShiftedLayout(const TMap<FIntVector, TObjectPtr<UMaterialInterface>>& OriginalLayout);
	
	UPROPERTY()
	TMap<FIntVector, TObjectPtr<ABlock>> PlacedBlockActors;

	UPROPERTY(Transient)
	TArray<TObjectPtr<ABlock>> MissingGhostActors;

	FTimerHandle ClearHighlightsTimer;
};
