// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/InventoryTypes.h"

#include "UInventoryWidget.generated.h"

class UInventoryComponent;
class UTextBlock;
class UImage;
class UPanelWidget;
class UButton;
class UBorder;

UCLASS()
class THEGUTTERINGCANDLE_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void InitializeInventory(UInventoryComponent* InInventoryComponent);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void OpenInventory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void CloseInventory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool IsInventoryOpen() const { return bIsOpen; }

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void NextCategory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void PreviousCategory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void NextItem();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void PreviousItem();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseSelectedItem();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void HandleWheel(float AxisValue, bool bMouseOverCategories);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetMouseOverCategories(bool bValue);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetSelectedCategory(EItemCategory category);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	EItemCategory GetSelectedCategory() const { return SelectedCategory; }

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetSelectedItemIndex() const { return SelectedItemIndex; }

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventoryItem GetSelectedItem() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool CanInspectSelectedItem() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventoryItem GetInspectableItem() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventoryItem GetPrevItem() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventoryItem GetNextItem() const;

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void HandleInventoryChanged(const FInventoryItem& Item, bool bAdded);

	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void BP_OnInventoryRefreshed();

	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void BP_OnSelectionChanged();

	void RefreshCurrentItems();
	void ClampSelection();
	void BroadcastRefresh();

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventoryComponent> InventoryComponent;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	EItemCategory SelectedCategory = EItemCategory::Weapons;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 SelectedItemIndex = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TArray<FInventoryItem> CurrentItems;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	bool bIsOpen = false;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	bool bMouseOverCategories = false;
};