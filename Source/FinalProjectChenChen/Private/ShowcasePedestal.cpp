#include "ShowcasePedestal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerBuildPad.h"
#include "StructureTemplate.h"
#include "Block.h"

AShowcasePedestal::AShowcasePedestal()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	PedestalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestalMesh"));
	PedestalMesh->SetupAttachment(RootComponent);

	StructureAnchor = CreateDefaultSubobject<USceneComponent>(TEXT("StructureAnchor"));
	StructureAnchor->SetupAttachment(RootComponent);
}

void AShowcasePedestal::BeginPlay()
{
	Super::BeginPlay();

	BuildPad = Cast<APlayerBuildPad>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerBuildPad::StaticClass()));

	// Run on next tick so AFinalGameMode::BeginPlay has already assigned ActiveTemplate
	GetWorldTimerManager().SetTimerForNextTick(this, &AShowcasePedestal::BuildShowcaseStructure);
}

void AShowcasePedestal::ClearShowcase()
{
	for (ABlock* Block : SpawnedShowcaseBlocks)
	{
		if (IsValid(Block))
		{
			Block->Destroy();
		}
	}
	SpawnedShowcaseBlocks.Empty();
}

void AShowcasePedestal::BuildShowcaseStructure()
{
	ClearShowcase();

	if (!BuildPad)
	{
		BuildPad = Cast<APlayerBuildPad>(UGameplayStatics::GetActorOfClass(GetWorld(), APlayerBuildPad::StaticClass()));
	}

	if (!BuildPad || !BuildPad->ActiveTemplate || !BlockClass || !GetWorld())
	{
		return;
	}

	const UStructureTemplate* Template = BuildPad->ActiveTemplate;
	if (Template->Layout.IsEmpty())
	{
		return;
	}

	// Find grid bounds so we can center XY on StructureAnchor and rest the bottom layer (MinZ) flush on top
	FIntVector MinGrid(INT32_MAX, INT32_MAX, INT32_MAX);
	FIntVector MaxGrid(INT32_MIN, INT32_MIN, INT32_MIN);

	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : Template->Layout)
	{
		MinGrid.X = FMath::Min(MinGrid.X, Entry.Key.X);
		MinGrid.Y = FMath::Min(MinGrid.Y, Entry.Key.Y);
		MinGrid.Z = FMath::Min(MinGrid.Z, Entry.Key.Z);

		MaxGrid.X = FMath::Max(MaxGrid.X, Entry.Key.X);
		MaxGrid.Y = FMath::Max(MaxGrid.Y, Entry.Key.Y);
		MaxGrid.Z = FMath::Max(MaxGrid.Z, Entry.Key.Z);
	}

	const float CenterX = (MinGrid.X + MaxGrid.X) * 0.5f;
	const float CenterY = (MinGrid.Y + MaxGrid.Y) * 0.5f;
	const float Step = Template->GridSize * DisplayScale;

	const FTransform AnchorTransform = StructureAnchor->GetComponentTransform();

	for (const TPair<FIntVector, TObjectPtr<UMaterialInterface>>& Entry : Template->Layout)
	{
		const FIntVector& Coord = Entry.Key;
		UMaterialInterface* Mat = Entry.Value;

		const FVector LocalOffset(
			(Coord.X - CenterX) * Step,
			(Coord.Y - CenterY) * Step,
			(Coord.Z - MinGrid.Z) * Step
		);

		const FVector WorldPos = AnchorTransform.TransformPosition(LocalOffset);
		const FRotator WorldRot = AnchorTransform.GetRotation().Rotator();

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ABlock* ShowcaseBlock = GetWorld()->SpawnActor<ABlock>(BlockClass, WorldPos, WorldRot, SpawnParams);
		if (ShowcaseBlock)
		{
			// Do NOT add "PlacedBlock" tag so player cannot break it and ClearBuildPad ignores it
			ShowcaseBlock->SetActorEnableCollision(false);
			ShowcaseBlock->SetActorScale3D(FVector(DisplayScale));
			ShowcaseBlock->InitializeBlock(EBlockType::None, Mat);
			SpawnedShowcaseBlocks.Add(ShowcaseBlock);
		}
	}
}