#include "Inventory/InventoryComponent.h"

#include "Inventory/UInventoryWidget.h"
#include "Inventory/InspectItemWidget.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeWithTestData();
}

void UInventoryComponent::AddItem(const FInventoryItem& Item)
{
	FInventoryItem NewItem = Item;
	if (NewItem.Quantity <= 0) NewItem.Quantity = 1;
	
	InventoryItems.Add(NewItem);
	OnInventoryChanged.Broadcast(NewItem, true);
}

void UInventoryComponent::RemoveItem(const FString& ItemID)
{
	for (int32 i = 0; i < InventoryItems.Num(); ++i)
	{
		if (InventoryItems[i].ItemID == ItemID)
		{
			FInventoryItem RemovedItem = InventoryItems[i];
			InventoryItems.RemoveAt(i);
			OnInventoryChanged.Broadcast(RemovedItem, false);
			return;
		}
	}
}

void UInventoryComponent::UseItem(const FString& ItemID)
{
	FInventoryItem Item = GetItemByID(ItemID);
	if (!Item.ItemID.IsEmpty() && Item.bCanUse)
	{
		if (Item.bIsConsumable)
		{
			RemoveItem(Item.ItemID);
		}

		OnItemUsed.Broadcast(Item);
	}
}

void UInventoryComponent::UseSelectedItem()
{
	if (CurrentUIMode != EInventoryUIMode::Inventory || !InventoryWidget)
	{
		return;
	}

	InventoryWidget->UseSelectedItem();
}

TArray<FInventoryItem> UInventoryComponent::GetItemsByCategory(EItemCategory Category)
{
	TArray<FInventoryItem> Result;
	for (const FInventoryItem& Item : InventoryItems)
	{
		if (Item.Category == Category)
		{
			Result.Add(Item);
		}
	}
	return Result;
}

FInventoryItem UInventoryComponent::GetItemByID(const FString& ItemID)
{
	for (const FInventoryItem& Item : InventoryItems)
	{
		if (Item.ItemID == ItemID)
		{
			return Item;
		}
	}
	return FInventoryItem();
}

void UInventoryComponent::InitializeWithTestData()
{
	CreateTestItems();
}

void UInventoryComponent::HandleMouseWheel(float AxisValue, bool bMouseOverCategories)
{
	InventoryWidget->HandleWheel(AxisValue, bMouseOverCategories);
}

void UInventoryComponent::CreateTestItems()
{
	InventoryItems.Empty();

	// Оружие
	{
		FInventoryItem Knife;
		Knife.ItemID = "knife_01";
		Knife.ItemName = "Knife";
		Knife.ItemDescription = "A regular kitchen knife. It can come in handy in a dangerous situation.";
		Knife.Category = EItemCategory::Weapons;
		Knife.Quantity = 1;
		Knife.bCanUse = true;
		Knife.PreviewOffset = FVector(0.f, 0.f, 0.f);
		Knife.PreviewRotation = FRotator(45.f, 90.f, 0.f);
		Knife.PreviewScale = 1.0f;
		Knife.PreviewActorClass = LoadClass<AActor>(
			nullptr,
			TEXT("/Game/Items/Knife.Knife_C")
		);
		AddItem(Knife);
	}

	{
		FInventoryItem Knife;
		Knife.ItemID = "knife_02";
		Knife.ItemName = "Knife2";
		Knife.ItemDescription = "A regular kitchen knife. It can come in handy in a dangerous situation.";
		Knife.Category = EItemCategory::Weapons;
		Knife.Quantity = 1;
		Knife.bCanUse = true;
		Knife.PreviewOffset = FVector(0.f, 0.f, 0.f);
		Knife.PreviewRotation = FRotator(45.f, 90.f, 0.f);
		Knife.PreviewScale = 0.75f;
		Knife.PreviewActorClass = LoadClass<AActor>(
			nullptr,
			TEXT("/Game/Items/Knife.Knife_C")
		);

		AddItem(Knife);
	}

	{
		FInventoryItem Knife;
		Knife.ItemID = "knife_03";
		Knife.ItemName = "Knife3";
		Knife.ItemDescription = "A regular kitchen knife. It can come in handy in a dangerous situation.";
		Knife.Category = EItemCategory::Weapons;
		Knife.Quantity = 1;
		Knife.bCanUse = true;

		Knife.PreviewOffset = FVector(0.f, 0.f, 0.f);
		Knife.PreviewRotation = FRotator(45.f, 90.f, 0.f);
		Knife.PreviewScale = 0.5f;
		Knife.PreviewActorClass = LoadClass<AActor>(
			nullptr,
			TEXT("/Game/Items/Knife.Knife_C")
		);

		AddItem(Knife);
	}
	//// Ключи
	//{
	//	FInventoryItem GoldenKey;
	//	GoldenKey.ItemID = "key_gold";
	//	GoldenKey.ItemName = "Золотой ключ";
	//	GoldenKey.ItemDescription = "Красивый золотой ключ с замысловатым узором.";
	//	GoldenKey.Category = EItemCategory::Keys;
	//	GoldenKey.Quantity = 1;
	//	GoldenKey.bCanUse = false;
	//	AddItem(GoldenKey);
	//}

	//{
	//	FInventoryItem SilverKey;
	//	SilverKey.ItemID = "key_silver";
	//	SilverKey.ItemName = "Серебряный ключ";
	//	SilverKey.ItemDescription = "Потускневший серебряный ключ.";
	//	SilverKey.Category = EItemCategory::Keys;
	//	SilverKey.Quantity = 1;
	//	SilverKey.bCanUse = false;
	//	AddItem(SilverKey);
	//}

	//// Документы
	//{
	//	FInventoryItem Letter;
	//	Letter.ItemID = "doc_letter";
	//	Letter.ItemName = "Письмо";
	//	Letter.ItemDescription = "Страшное письмо, обнаруженное в подвале. Текст смазан кровью.";
	//	Letter.Category = EItemCategory::Documents;
	//	Letter.Quantity = 1;
	//	Letter.bCanUse = false;
	//	AddItem(Letter);
	//}

	//{
	//	FInventoryItem Note;
	//	Note.ItemID = "doc_note";
	//	Note.ItemName = "Записка";
	//	Note.ItemDescription = "Написано карандашом: 'Не доверяй никому'.";
	//	Note.Category = EItemCategory::Documents;
	//	Note.Quantity = 1;
	//	Note.bCanUse = false;
	//	AddItem(Note);
	//}

	//// Разное
	//{
	//	FInventoryItem Lighter;
	//	Lighter.ItemID = "misc_lighter";
	//	Lighter.ItemName = "Зажигалка";
	//	Lighter.ItemDescription = "Обычная зажигалка. Работает.";
	//	Lighter.Category = EItemCategory::Miscellaneous;
	//	Lighter.Quantity = 1;
	//	Lighter.bCanUse = true;
	//	AddItem(Lighter);
	//}

	//{
	//	FInventoryItem Compass;
	//	Compass.ItemID = "misc_compass";
	//	Compass.ItemName = "Компас";
	//	Compass.ItemDescription = "Старинный компас с красивой резьбой. Стрелка дрожит.";
	//	Compass.Category = EItemCategory::Miscellaneous;
	//	Compass.Quantity = 1;
	//	Compass.bCanUse = false;
	//	AddItem(Compass);
	//}
}

void UInventoryComponent::InitializeInventoryUI(APlayerController* OwningPlayer)
{
	CachedPlayerController = OwningPlayer;

	if (!CachedPlayerController)
	{
		return;
	}

	if (InventoryWidgetClass && !InventoryWidget)
	{
		InventoryWidget = CreateWidget<UInventoryWidget>(
			CachedPlayerController,
			InventoryWidgetClass
		);

		if (InventoryWidget)
		{
			InventoryWidget->AddToViewport(100);
			InventoryWidget->InitializeInventory(this);
			InventoryWidget->CloseInventory();
		}
	}

	if (InspectWidgetClass && !InspectWidget)
	{
		InspectWidget = CreateWidget<UInspectItemWidget>(
			CachedPlayerController,
			InspectWidgetClass
		);

		if (InspectWidget)
		{
			InspectWidget->AddToViewport(200);
			InspectWidget->InitializeInventory(this);
			InspectWidget->CloseInspect();
		}
	}

	CurrentUIMode = EInventoryUIMode::Closed;
}

bool UInventoryComponent::IsInventoryOpen() const
{
	return CurrentUIMode == EInventoryUIMode::Inventory;
}

bool UInventoryComponent::IsInspectOpen() const
{
	return CurrentUIMode == EInventoryUIMode::Inspect;
}

void UInventoryComponent::ZoomInspectItem(float WheelDelta)
{
	if (CurrentUIMode != EInventoryUIMode::Inspect || !InspectWidget)
	{
		return;
	}

	InspectWidget->ZoomInspectedItem(WheelDelta);
}

void UInventoryComponent::ToggleInventoryUI()
{
	if (CurrentUIMode == EInventoryUIMode::Closed)
	{
		OpenInventoryUI();
	}
	else
	{
		CloseInventoryUI();
	}
}

void UInventoryComponent::OpenInventoryUI()
{
	if (!InventoryWidget)
	{
		return;
	}

	if (InspectWidget)
	{
		InspectWidget->CloseInspect();
	}

	InventoryWidget->OpenInventory();
	CurrentUIMode = EInventoryUIMode::Inventory;

	ApplyInventoryInputMode(InventoryWidget);
}

void UInventoryComponent::CloseInventoryUI()
{
	if (InspectWidget)
	{
		InspectWidget->CloseInspect();
	}

	if (InventoryWidget)
	{
		InventoryWidget->CloseInventory();
	}

	CurrentUIMode = EInventoryUIMode::Closed;
	ApplyGameInputMode();
}

void UInventoryComponent::RequestInspectSelectedItem()
{
	if (CurrentUIMode != EInventoryUIMode::Inventory)
	{
		return;
	}

	if (!InventoryWidget || !InspectWidget)
	{
		return;
	}

	if (!InventoryWidget->CanInspectSelectedItem())
	{
		return;
	}

	const FInventoryItem Item = InventoryWidget->GetInspectableItem();

	InventoryWidget->SetVisibility(ESlateVisibility::Collapsed);
	InspectWidget->OpenInspect(Item);

	CurrentUIMode = EInventoryUIMode::Inspect;

	ApplyInventoryInputMode(InspectWidget);
}

void UInventoryComponent::CloseInspectMode()
{
	if (CurrentUIMode != EInventoryUIMode::Inspect)
	{
		return;
	}

	if (InspectWidget)
	{
		InspectWidget->CloseInspect();
	}

	if (InventoryWidget)
	{
		InventoryWidget->OpenInventory();
	}

	CurrentUIMode = EInventoryUIMode::Inventory;

	ApplyInventoryInputMode(InventoryWidget);
}

void UInventoryComponent::Back()
{
	if (CurrentUIMode == EInventoryUIMode::Inspect)
	{
		CloseInspectMode();
		return;
	}

	if (CurrentUIMode == EInventoryUIMode::Inventory)
	{
		CloseInventoryUI();
	}
}

void UInventoryComponent::RotateInspectItem(float DeltaX, float DeltaY)
{
	if (CurrentUIMode != EInventoryUIMode::Inspect)
	{
		return;
	}

	if (InspectWidget)
	{
		InspectWidget->RotateInspectedItem(DeltaX, DeltaY);
	}
}

void UInventoryComponent::ApplyInventoryInputMode(UUserWidget* FocusWidget)
{
	if (!CachedPlayerController)
	{
		return;
	}

	FInputModeGameAndUI InputMode;

	if (FocusWidget)
	{
		InputMode.SetWidgetToFocus(FocusWidget->TakeWidget());
	}

	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	CachedPlayerController->SetInputMode(InputMode);
	CachedPlayerController->bShowMouseCursor = true;
}

void UInventoryComponent::ApplyGameInputMode()
{
	if (!CachedPlayerController)
	{
		return;
	}

	FInputModeGameOnly InputMode;
	CachedPlayerController->SetInputMode(InputMode);
	CachedPlayerController->bShowMouseCursor = false;
}