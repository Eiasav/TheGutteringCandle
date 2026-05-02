#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/InventoryTypes.h"
#include "InventoryComponent.generated.h"

UENUM(BlueprintType)
enum class EInventoryUIMode : uint8
{
	Closed,
	Inventory,
	Inspect
};

class UInventoryWidget;
class UInspectItemWidget;

UCLASS(ClassGroup = (Inventory), meta = (BlueprintSpawnableComponent))
class THEGUTTERINGCANDLE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	virtual void BeginPlay() override;

	// Инвентарь
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TArray<FInventoryItem> InventoryItems;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory UI")
	TSubclassOf<UInventoryWidget> InventoryWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory UI")
	TSubclassOf<UInspectItemWidget> InspectWidgetClass;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory UI")
	TObjectPtr<UInventoryWidget> InventoryWidget;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory UI")
	TObjectPtr<UInspectItemWidget> InspectWidget;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory UI")
	EInventoryUIMode CurrentUIMode = EInventoryUIMode::Closed;

	// Делегаты
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnItemUsed OnItemUsed;

	// Методы
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddItem(const FInventoryItem& Item);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void RemoveItem(const FString& ItemID);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseItem(const FString& ItemID);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseSelectedItem();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	TArray<FInventoryItem> GetItemsByCategory(EItemCategory Category);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventoryItem GetItemByID(const FString& ItemID);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void InitializeWithTestData();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void HandleMouseWheel(float AxisValue, bool bMouseOverCategories);

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void InitializeInventoryUI(APlayerController* OwningPlayer);

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void ToggleInventoryUI();

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void OpenInventoryUI();

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void CloseInventoryUI();

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void RequestInspectSelectedItem();

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void CloseInspectMode();

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void Back();

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void RotateInspectItem(float DeltaX, float DeltaY);

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	bool IsInventoryOpen() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	bool IsInspectOpen() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory UI")
	void ZoomInspectItem(float WheelDelta);
private:
	void CreateTestItems();

	void ApplyInventoryInputMode(UUserWidget* FocusWidget);
	void ApplyGameInputMode();

private:
	TObjectPtr<APlayerController> CachedPlayerController;
};