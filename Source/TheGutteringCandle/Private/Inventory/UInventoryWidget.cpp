// Fill out your copyright notice in the Description page of Project Settings.
#include "Inventory/UInventoryWidget.h"
#include "Inventory/InventoryComponent.h"

#pragma optimize("", off)

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetVisibility(ESlateVisibility::Collapsed);
}

void UInventoryWidget::InitializeInventory(UInventoryComponent* InInventoryComponent)
{
	InventoryComponent = InInventoryComponent;

	if (InventoryComponent)
	{
		InventoryComponent->OnInventoryChanged.AddDynamic(this, &UInventoryWidget::HandleInventoryChanged);
	}

	RefreshCurrentItems();
	BroadcastRefresh();
}

void UInventoryWidget::OpenInventory()
{
	bIsOpen = true;
	SetVisibility(ESlateVisibility::Visible);
	RefreshCurrentItems();
	BroadcastRefresh();
}

void UInventoryWidget::CloseInventory()
{
	bIsOpen = false;
	SetVisibility(ESlateVisibility::Collapsed);
}

void UInventoryWidget::HandleInventoryChanged(const FInventoryItem& Item, bool bAdded)
{
	RefreshCurrentItems();
	BroadcastRefresh();
}

void UInventoryWidget::RefreshCurrentItems()
{
	CurrentItems.Empty();

	if (!InventoryComponent)
	{
		return;
	}

	CurrentItems = InventoryComponent->GetItemsByCategory(SelectedCategory);
	ClampSelection();
}

void UInventoryWidget::ClampSelection()
{
	if (CurrentItems.Num() == 0)
	{
		SelectedItemIndex = 0;
		return;
	}

	SelectedItemIndex = FMath::Clamp(SelectedItemIndex, 0, CurrentItems.Num() - 1);
}

void UInventoryWidget::BroadcastRefresh()
{
	BP_OnInventoryRefreshed();
	BP_OnSelectionChanged();
}

void UInventoryWidget::NextCategory()
{
	int32 CategoryIndex = static_cast<int32>(SelectedCategory);
	CategoryIndex = (CategoryIndex + 1) % 4;
	SelectedCategory = static_cast<EItemCategory>(CategoryIndex);

	SelectedItemIndex = 0;
	RefreshCurrentItems();
	BroadcastRefresh();
}

void UInventoryWidget::PreviousCategory()
{
	int32 CategoryIndex = static_cast<int32>(SelectedCategory);
	CategoryIndex = (CategoryIndex - 1 + 4) % 4;
	SelectedCategory = static_cast<EItemCategory>(CategoryIndex);

	SelectedItemIndex = 0;
	RefreshCurrentItems();
	BroadcastRefresh();
}

void UInventoryWidget::NextItem()
{
	if (CurrentItems.Num() == 0)
	{
		return;
	}

	SelectedItemIndex = (SelectedItemIndex + 1) % CurrentItems.Num();
	BP_OnSelectionChanged();
}

void UInventoryWidget::PreviousItem()
{
	if (CurrentItems.Num() == 0)
	{
		return;
	}

	SelectedItemIndex = (SelectedItemIndex - 1 + CurrentItems.Num()) % CurrentItems.Num();
	BP_OnSelectionChanged();
}

void UInventoryWidget::UseSelectedItem()
{
	if (!InventoryComponent || CurrentItems.Num() == 0)
	{
		return;
	}

	const FInventoryItem SelectedItem = CurrentItems[SelectedItemIndex];
	if (SelectedItem.bCanUse)
	{
		InventoryComponent->UseItem(SelectedItem.ItemID);
	}
}

void UInventoryWidget::HandleWheel(float AxisValue, bool bInMouseOverCategories)
{
	if (FMath::IsNearlyZero(AxisValue))
	{
		return;
	}

	if (bInMouseOverCategories)
	{
		if (AxisValue > 0.f)
		{
			PreviousCategory();
		}
		else
		{
			NextCategory();
		}
	}
	else
	{
		if (AxisValue > 0.f)
		{
			PreviousItem();
		}
		else
		{
			NextItem();
		}
	}
}

void UInventoryWidget::SetMouseOverCategories(bool bValue)
{
	bMouseOverCategories = bValue;
}

void UInventoryWidget::SetSelectedCategory(EItemCategory category)
{
	if (category == SelectedCategory) {
		return;
	}

	SelectedCategory = category;

	SelectedItemIndex = 0;
	RefreshCurrentItems();
	BroadcastRefresh();
}

FInventoryItem UInventoryWidget::GetSelectedItem() const
{
	if (CurrentItems.IsValidIndex(SelectedItemIndex))
	{
		return CurrentItems[SelectedItemIndex];
	}

	return FInventoryItem();
}

bool UInventoryWidget::CanInspectSelectedItem() const
{
	const FInventoryItem Item = GetSelectedItem();

	return !Item.ItemID.IsEmpty() && Item.PreviewActorClass;
}

FInventoryItem UInventoryWidget::GetInspectableItem() const
{
	return GetSelectedItem();
}


FInventoryItem UInventoryWidget::GetPrevItem() const
{
	if (CurrentItems.IsValidIndex(SelectedItemIndex - 1))
	{
		return CurrentItems[SelectedItemIndex - 1];
	}

	return FInventoryItem();
}


FInventoryItem UInventoryWidget::GetNextItem() const
{
	if (CurrentItems.IsValidIndex(SelectedItemIndex + 1))
	{
		return CurrentItems[SelectedItemIndex + 1];
	}

	return FInventoryItem();
}