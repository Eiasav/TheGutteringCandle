#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/InventoryTypes.h"
#include "InventoryComponent.h"
#include "InspectItemWidget.generated.h"

class UImage;
class UTextBlock;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class AInventoryInspectPreviewActor;

UCLASS()
class THEGUTTERINGCANDLE_API UInspectItemWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void InitializeInventory(UInventoryComponent* InInventoryComponent);

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void OpenInspect(const FInventoryItem& Item);

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void CloseInspect();

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	bool IsInspectOpen() const { return bIsOpen; }

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void RotateInspectedItem(float DeltaX, float DeltaY);
	
	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void ZoomInspectedItem(float WheelDelta);
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventoryComponent> InventoryComponent;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_ItemPreview;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_ItemName;

	UPROPERTY(EditDefaultsOnly, Category = "Inspect")
	TObjectPtr<UMaterialInterface> PreviewMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> PreviewMID;

	UPROPERTY()
	TObjectPtr<AInventoryInspectPreviewActor> PreviewActor;

	UPROPERTY(BlueprintReadOnly, Category = "Inspect")
	bool bIsOpen = false;
	
};
