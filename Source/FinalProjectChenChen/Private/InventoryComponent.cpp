// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryComponent.h"
#include "ShopItemData.h"
#include "FinalGameInstance.h"
#include "FinalGameMode.h"
#include "Kismet/GameplayStatics.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// Load in saved powerups from the game instance
	if (UFinalGameInstance* GameInstance = Cast<UFinalGameInstance>(GetWorld()->GetGameInstance())) {
		PurchasedItems = GameInstance->PurchasedItems;
	}
}

void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UInventoryComponent::EquipSlot(EInventorySlot NewSlot)
{
	if (EquippedSlot != NewSlot && Slots.Contains(NewSlot))
	{
		EquippedSlot = NewSlot;
		OnSlotChanged.Broadcast(EquippedSlot, Slots[EquippedSlot]);
	}
}

void UInventoryComponent::CycleSlot(float ScrollDirection)
{
	if (Slots.Num() == 0) return;

	TArray<EInventorySlot> Keys;
	Slots.GetKeys(Keys);

	int32 CurrentIndex = Keys.IndexOfByKey(EquippedSlot);
	if (CurrentIndex == INDEX_NONE)
	{
		CurrentIndex = 0;
	}

	if (ScrollDirection > 0.0f)
	{
		CurrentIndex = (CurrentIndex + 1) % Keys.Num();
	}
	else if (ScrollDirection < 0.0f)
	{
		CurrentIndex = (CurrentIndex - 1 + Keys.Num()) % Keys.Num();
	}

	EquipSlot(Keys[CurrentIndex]);
}

bool UInventoryComponent::IsBreakToolEquipped() const
{
	if (const FBlockSlotData* Data = Slots.Find(EquippedSlot))
	{
		return Data->bIsBreakTool;
	}
	return false;
}

FBlockSlotData UInventoryComponent::GetEquippedSlotData() const
{
	if (const FBlockSlotData* Data = Slots.Find(EquippedSlot))
	{
		return *Data;
	}
	return FBlockSlotData();
}

bool UInventoryComponent::AddBlockByType(EBlockType BrokenType)
{
	if (BrokenType == EBlockType::None)
	{
		return false;
	}

	for (TPair<EInventorySlot, FBlockSlotData>& Pair : Slots)
	{
		FBlockSlotData& SlotData = Pair.Value;
		if (!SlotData.bIsBreakTool && SlotData.BlockType == BrokenType)
		{
			FString BlockName = *SlotData.DisplayName.ToString();
			FString Message;

			if (SlotData.Count >= SlotData.Capacity)
			{
				if (BlockName.IsEmpty()) {
					Message = TEXT("Limit reached!");
				}

				else {
					Message = FString::Printf(TEXT("Limit for %s reached!"), *BlockName);
				}

				if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(this))) {
					GameMode->ShowPlayerMessage(FText::FromString(Message), 5.0f);
				}

				return false;
			}

			SlotData.Count++;

			if (BlockName.IsEmpty()) {
				Message = FString::Printf(TEXT("Received | Total Owned: %d"), SlotData.Count);
			}

			else {
				Message = FString::Printf(TEXT("Received %s | Total Owned: %d"), *BlockName, SlotData.Count);
			}

			if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(this))) {
				GameMode->ShowPlayerMessage(FText::FromString(Message), 5.0f);
			}

			return true;
		}
	}
	return false;
}

bool UInventoryComponent::ConsumeEquipped()
{
	FBlockSlotData* SlotData = Slots.Find(EquippedSlot);
	if (!SlotData || SlotData->bIsBreakTool || SlotData->Count <= 0)
	{
		return false;
	}

	SlotData->Count--;
	OnSlotChanged.Broadcast(EquippedSlot, *SlotData);

	FString Message = FString::Printf(TEXT("Consumed %s | Total Owned: %d"), *SlotData->DisplayName.ToString(), SlotData->Count);

	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(this))) {
		GameMode->ShowPlayerMessage(FText::FromString(Message), 5.0f);
	}

	return true;
}

bool UInventoryComponent::CanPlaceEquipped() const
{
	const FBlockSlotData* SlotData = Slots.Find(EquippedSlot);
	return SlotData && !SlotData->bIsBreakTool && SlotData->Count > 0;
}

int32 UInventoryComponent::GetCount(EInventorySlot Slot) const
{
	const FBlockSlotData* SlotData = Slots.Find(Slot);
	if (!SlotData)
	{
		return 0;
	}
	return SlotData->Count;
}

// For powerups
void UInventoryComponent::AddPurchasedItem(UShopItemData* Item, int32 Quantity) {
	if (!Item || Quantity <= 0) {
		return;
	}

	int32& CurrentQuantity = PurchasedItems.FindOrAdd(Item);
	CurrentQuantity += Quantity;

	FString Message = FString::Printf(TEXT("Bought: %s | Total Owned: %d"), *Item->DisplayName.ToString(), CurrentQuantity);
	
	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(this))) {
		GameMode->ShowPlayerMessage(FText::FromString(Message), 5.0f);
	}

	OnPurchasedItemAdded.Broadcast(Item, CurrentQuantity);
}

int32 UInventoryComponent::GetPurchasedItemQuantity(UShopItemData* Item) const {
	if (const int32* FoundQuantity = PurchasedItems.Find(Item)) {
		return *FoundQuantity;
	}

	return 0;
}

// If there are available number of items to use, decrement the item quantity and return true. Else, return false.
bool UInventoryComponent::UsePowerup(UShopItemData* Item) {
	if (!Item) {
		return false;
	}

	int32& CurrentQuantity = PurchasedItems.FindOrAdd(Item);

	if (CurrentQuantity <= 0) {
		CurrentQuantity = 0;
		
		return false;
	}

	CurrentQuantity--;

	FString Message = FString::Printf(TEXT("Consumed: %s | Remaining: %d"), *Item->DisplayName.ToString(), CurrentQuantity);

	if (AFinalGameMode* GameMode = Cast<AFinalGameMode>(UGameplayStatics::GetGameMode(this))) {
		GameMode->ShowPlayerMessage(FText::FromString(Message), 5.0f);
	}

	OnPurchasedItemAdded.Broadcast(Item, CurrentQuantity);

	return true;
}

int32 UInventoryComponent::GetMinigameBonusBlocks() const {
	if (!MinigameBonusItemData) {
		return 0;
	}

	return FMath::Clamp(GetPurchasedItemQuantity(MinigameBonusItemData), 0, 2);
}