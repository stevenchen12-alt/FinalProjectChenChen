// PlayerBuildPad.cpp


#include "PlayerBuildPad.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
APlayerBuildPad::APlayerBuildPad()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	FloorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorMesh"));
	FloorMesh->SetupAttachment(RootComponent);
	FloorMesh->SetCollisionProfileName(TEXT("BlockAll"));
	FloorMesh->ComponentTags.Add(FName("DesignatedZone"));

	ConstructionTape1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConstructionTape1"));
	ConstructionTape1->SetupAttachment(RootComponent);
	ConstructionTape1->SetCollisionProfileName(TEXT("NoCollision"));
	

	ConstructionTape2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConstructionTape2"));
	ConstructionTape2->SetupAttachment(RootComponent);
	ConstructionTape2->SetCollisionProfileName(TEXT("NoCollision"));

	ConstructionTape3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConstructionTape3"));
	ConstructionTape3->SetupAttachment(RootComponent);
	ConstructionTape3->SetCollisionProfileName(TEXT("NoCollision"));

	ConstructionTape4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConstructionTape4"));
	ConstructionTape4->SetupAttachment(RootComponent);
	ConstructionTape4->SetCollisionProfileName(TEXT("NoCollision"));

	CornerCube1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CornerCube1"));
	CornerCube1->SetupAttachment(RootComponent);
	CornerCube1->SetCollisionProfileName(TEXT("NoCollision"));

	CornerCube2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CornerCube2"));
	CornerCube2->SetupAttachment(RootComponent);
	CornerCube2->SetCollisionProfileName(TEXT("NoCollision"));

	CornerCube3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CornerCube3"));
	CornerCube3->SetupAttachment(RootComponent);
	CornerCube3->SetCollisionProfileName(TEXT("NoCollision"));

	CornerCube4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CornerCube4"));
	CornerCube4->SetupAttachment(RootComponent);
	CornerCube4->SetCollisionProfileName(TEXT("NoCollision"));
}

FIntVector APlayerBuildPad::WorldToGrid(const FVector& WorldLocation) const {
	float GridSize = 100.0f;

	if (ActiveTemplate) {
		GridSize = ActiveTemplate->GridSize;
	}

	FVector LocalPosition = GetActorTransform().InverseTransformPositionNoScale(WorldLocation);

	return FIntVector(FMath::RoundToInt(LocalPosition.X / GridSize), FMath::RoundToInt(LocalPosition.Y / GridSize), FMath::RoundToInt(LocalPosition.Z / GridSize));
}

void APlayerBuildPad::NotifyBlockPlaced(ABlock* Block) {
	if (!Block) {
		return;
	}

	// Get the block's position and material and add it to player layout
	FIntVector Position = WorldToGrid(Block->GetActorLocation());
	UMaterialInterface* Material = Block->GetBlockMaterial();
	
	PlayerLayout.Add(Position, Material);
	
	PlacedBlockActors.Add(Position, Block);
	ClearBuildHighlights();
}

void APlayerBuildPad::NotifyBlockRemoved(ABlock* Block) {
	if (!Block) {
		return;
	}

	// Get the block's position and use it to remove it from player layout
	FIntVector Position = WorldToGrid(Block->GetActorLocation());

	PlayerLayout.Remove(Position);
	
	PlacedBlockActors.Remove(Position);

	ClearBuildHighlights();
}


TMap<FIntVector, TObjectPtr<UMaterialInterface>> APlayerBuildPad::GetShiftedLayout(const TMap<FIntVector, TObjectPtr<UMaterialInterface>>& OriginalLayout) {
	TMap<FIntVector, TObjectPtr<UMaterialInterface>> Result;

	if (OriginalLayout.IsEmpty()) {
		return Result;
	}

	FIntVector MinCoordinates(INT32_MAX, INT32_MAX, INT32_MAX);

	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : OriginalLayout) {
		MinCoordinates.X = FMath::Min(MinCoordinates.X, Entry.Key.X);
		MinCoordinates.Y = FMath::Min(MinCoordinates.Y, Entry.Key.Y);
		MinCoordinates.Z = FMath::Min(MinCoordinates.Z, Entry.Key.Z);
	}

	// Allot space for OriginalLayout.Num() entries
	Result.Reserve(OriginalLayout.Num());

	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : OriginalLayout) {
		Result.Add(Entry.Key - MinCoordinates, Entry.Value);
	}

	return Result;
}

FBuildEvaluationResult APlayerBuildPad::EvaluateBuild() const {
	FBuildEvaluationResult Result;

	if (!ActiveTemplate) {
		return Result;
	}

	TMap<FIntVector, TObjectPtr<UMaterialInterface>>& TargetLayout = ActiveTemplate->Layout;

	Result.TotalTargetBlocks = TargetLayout.Num();

	if (Result.TotalTargetBlocks == 0 || PlayerLayout.IsEmpty()) {
		return Result;
	}

	TMap<FIntVector, TObjectPtr<UMaterialInterface>> ShiftedPlayer = GetShiftedLayout(PlayerLayout);
	TMap<FIntVector, TObjectPtr<UMaterialInterface>> ShiftedTarget = GetShiftedLayout(TargetLayout);

	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& TargetEntry : ShiftedTarget) {
		if (const TObjectPtr<UMaterialInterface>* PlayerMaterial = ShiftedPlayer.Find(TargetEntry.Key)) {
			if (*PlayerMaterial == TargetEntry.Value) {
				Result.NumCorrectBlocks++;
			}
		}
	}

	Result.NumWrongBlocks = Result.TotalTargetBlocks - Result.NumCorrectBlocks;

	int32 NetCorrect = FMath::Max(0, Result.NumCorrectBlocks - Result.NumWrongBlocks);
	Result.Accuracy = (static_cast<float>(NetCorrect) / static_cast<float>(Result.TotalTargetBlocks)) * 100.0f;

	//GEngine->AddOnScreenDebugMessage(-1, 20.0f, FColor::Yellow, FString::Printf(TEXT("Correct Blocks: %d, Wrong Blocks: %d, Total Blocks: %d, Net Correct Blocks: %d, Accuracy: %.1f"), Result.NumCorrectBlocks, Result.NumWrongBlocks, Result.TotalTargetBlocks, NetCorrect, Result.Accuracy));

	if (Result.NumCorrectBlocks == Result.TotalTargetBlocks) {
		Result.bIsPerfectMatch = true;
	}

	else {
		Result.bIsPerfectMatch = false;
	}
	
	return Result;
}

void APlayerBuildPad::ClearBuildPad() {
	ClearBuildHighlights();
	ResetTrackedLayout();
	PlacedBlockActors.Empty();

	TArray<AActor*> FoundBlocks;

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABlock::StaticClass(), FoundBlocks);

	for (AActor* BlockActor : FoundBlocks) {
		if (BlockActor && BlockActor->ActorHasTag(FName("PlacedBlock"))) {
			BlockActor->Destroy();
		}
	}
}

void APlayerBuildPad::ResetTrackedLayout() {
	PlayerLayout.Empty();
}

UTexture2D* APlayerBuildPad::GetReferenceImage() const {
	if (ActiveTemplate) {
		return ActiveTemplate->ReferenceImage;
	}

	return nullptr;
}

void APlayerBuildPad::BakeBlocksOnPadToTemplate()
{
	if (!ActiveTemplate || !GetWorld())
	{
		UE_LOG(LogTemp, Warning, TEXT("APlayerBuildPad: Assign ActiveTemplate before baking!"));
		return;
	}

	TArray<AActor*> FoundBlocks;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABlock::StaticClass(), FoundBlocks);

	ActiveTemplate->Modify();
	ActiveTemplate->Layout.Empty();

	for (AActor* Actor : FoundBlocks)
	{
		ABlock* Block = Cast<ABlock>(Actor);
		
		FVector LocalPos = GetActorTransform().InverseTransformPositionNoScale(Block->GetActorLocation());
		if (FMath::Abs(LocalPos.X) <= 600.0f && FMath::Abs(LocalPos.Y) <= 600.0f && LocalPos.Z >= -10.0f)
		{
			FIntVector GridCoord = WorldToGrid(Block->GetActorLocation());
			if (UMaterialInterface* Mat = Block->GetBlockMaterial())
			{
				ActiveTemplate->Layout.Add(GridCoord, Mat);
			}
		}
	}
}

void APlayerBuildPad::ClearBuildHighlights()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(ClearHighlightsTimer);
	}

	// Remove red overlay from all placed blocks
	for (TPair<FIntVector, TObjectPtr<ABlock>>& Pair : PlacedBlockActors)
	{
		if (IsValid(Pair.Value))
		{
			if (UStaticMeshComponent* Mesh = Pair.Value->FindComponentByClass<UStaticMeshComponent>())
			{
				Mesh->SetOverlayMaterial(nullptr);
			}
		}
	}

	// Destroy spawned missing-block ghosts
	for (ABlock* Ghost : MissingGhostActors)
	{
		if (IsValid(Ghost))
		{
			Ghost->Destroy();
		}
	}
	MissingGhostActors.Empty();
}

void APlayerBuildPad::HighlightBuildErrors(float Duration)
{
	ClearBuildHighlights();

	if (!ActiveTemplate || ActiveTemplate->Layout.IsEmpty() || !GetWorld())
	{
		return;
	}

	const float GridSize = ActiveTemplate->GridSize;
	TMap<FIntVector, TObjectPtr<UMaterialInterface>> ShiftedTarget = GetShiftedLayout(ActiveTemplate->Layout);

	// Determine where the shifted (0,0,0) origin maps on the pad:
	// - If player has placed blocks, anchor to their minimum corner (matching EvaluateBuild)
	// - If pad is empty, center the missing blueprint on the pad at Z = 0
	FIntVector AnchorGrid = FIntVector::ZeroValue;

	if (!PlayerLayout.IsEmpty())
	{
		FIntVector PlayerMin(INT32_MAX, INT32_MAX, INT32_MAX);
		for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : PlayerLayout)
		{
			PlayerMin.X = FMath::Min(PlayerMin.X, Entry.Key.X);
			PlayerMin.Y = FMath::Min(PlayerMin.Y, Entry.Key.Y);
			PlayerMin.Z = FMath::Min(PlayerMin.Z, Entry.Key.Z);
		}
		AnchorGrid = PlayerMin;
	}
	else
	{
		FIntVector MaxShifted(0, 0, 0);
		for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : ShiftedTarget)
		{
			MaxShifted.X = FMath::Max(MaxShifted.X, Entry.Key.X);
			MaxShifted.Y = FMath::Max(MaxShifted.Y, Entry.Key.Y);
		}
		AnchorGrid = FIntVector(-MaxShifted.X / 2, -MaxShifted.Y / 2, 0);
	}

	// Build expected pad-space map
	TMap<FIntVector, TObjectPtr<UMaterialInterface>> ExpectedPadLayout;
	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : ShiftedTarget)
	{
		ExpectedPadLayout.Add(AnchorGrid + Entry.Key, Entry.Value);
	}

	// 1. Highlight placed blocks that are either in an extra/wrong spot or using the wrong material
	for (const TPair<FIntVector, TObjectPtr<ABlock>>& PlacedEntry : PlacedBlockActors)
	{
		const FIntVector& PadCoord = PlacedEntry.Key;
		ABlock* PlacedBlock = PlacedEntry.Value;
		if (!IsValid(PlacedBlock))
		{
			continue;
		}

		const TObjectPtr<UMaterialInterface>* ExpectedMat = ExpectedPadLayout.Find(PadCoord);
		const bool bIsWrongOrExtra = (!ExpectedMat) || (*ExpectedMat != PlacedBlock->GetBlockMaterial());

		if (bIsWrongOrExtra && WrongBlockOverlayMaterial)
		{
			if (UStaticMeshComponent* Mesh = PlacedBlock->FindComponentByClass<UStaticMeshComponent>())
			{
				Mesh->SetOverlayMaterial(WrongBlockOverlayMaterial);
			}
		}
	}

	// 2. Spawn red translucent ghost blocks for every expected coordinate that is currently empty
	if (GhostBlockClass && MissingBlockGhostMaterial)
	{
		for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& ExpectedEntry : ExpectedPadLayout)
		{
			const FIntVector& PadCoord = ExpectedEntry.Key;
			if (!PlayerLayout.Contains(PadCoord))
			{
				const FVector LocalPos(PadCoord.X * GridSize, PadCoord.Y * GridSize, PadCoord.Z * GridSize);
				const FVector WorldPos = GetActorTransform().TransformPosition(LocalPos);

				FActorSpawnParameters SpawnParams;
				SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

				ABlock* GhostBlock = GetWorld()->SpawnActor<ABlock>(GhostBlockClass, WorldPos, GetActorRotation(), SpawnParams);
				if (GhostBlock)
				{
					GhostBlock->SetActorEnableCollision(false);
					GhostBlock->SetBlockMaterial(MissingBlockGhostMaterial);
					MissingGhostActors.Add(GhostBlock);
				}
			}
		}
	}

	if (Duration > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(ClearHighlightsTimer, this, &APlayerBuildPad::ClearBuildHighlights, Duration, false);
	}
}

void APlayerBuildPad::BuildTemplateOnPad()
{
	if (!ActiveTemplate || !GetWorld())
	{
		UE_LOG(LogTemp, Warning, TEXT("APlayerBuildPad: Assign ActiveTemplate before building!"));
		return;
	}

	if (ActiveTemplate->Layout.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("APlayerBuildPad: ActiveTemplate layout is empty!"));
		return;
	}

	// Clear any existing blocks currently sitting on the pad first
	ClearBuildPad();

	const float GridSize = ActiveTemplate->GridSize;
	TSubclassOf<ABlock> SpawnClass = GhostBlockClass ? GhostBlockClass : TSubclassOf<ABlock>(ABlock::StaticClass());

	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : ActiveTemplate->Layout)
	{
		const FIntVector& GridCoord = Entry.Key;
		UMaterialInterface* BlockMat = Entry.Value;

		const FVector LocalPos(GridCoord.X * GridSize, GridCoord.Y * GridSize, GridCoord.Z * GridSize);
		const FVector WorldPos = GetActorTransform().TransformPosition(LocalPos);

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ABlock* NewBlock = GetWorld()->SpawnActor<ABlock>(SpawnClass, WorldPos, GetActorRotation(), SpawnParams);
		if (NewBlock)
		{
			NewBlock->Tags.Add(FName("PlacedBlock"));

			if (BlockMat)
			{
				NewBlock->SetBlockMaterial(BlockMat);
			}
		}
	}
}