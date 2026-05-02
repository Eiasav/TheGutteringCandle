

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/InventoryTypes.h"
#include "InventoryItemSlotWidget.generated.h"

class UImage;
class UTextBlock;
class UMaterialInstanceDynamic;
class AInventoryPreviewActor;

UCLASS()
class THEGUTTERINGCANDLE_API UInventoryItemSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetupSlot(const FInventoryItem& Item, bool bIsCenter, bool bIsEmpty);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Item3D;

	//UPROPERTY(meta = (BindWidgetOptional))
	//TObjectPtr<UTextBlock> Text_ItemName;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TObjectPtr<UMaterialInterface> PreviewMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> PreviewMID;

	UPROPERTY()
	TObjectPtr<AInventoryPreviewActor> PreviewActor;
};