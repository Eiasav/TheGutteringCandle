// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryItemSlotWidget.h"
#include "Inventory/InventoryPreviewActor.h"

#include "Engine/Texture.h"
#include "Engine/TextureRenderTarget2D.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"


void UInventoryItemSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (PreviewMaterial && Image_Item3D)
	{
		PreviewMID = UMaterialInstanceDynamic::Create(PreviewMaterial, this);
		Image_Item3D->SetBrushFromMaterial(PreviewMID);
	}

	if (GetWorld())
	{
		FActorSpawnParameters Params;
		Params.ObjectFlags |= RF_Transient;
		PreviewActor = GetWorld()->SpawnActor<AInventoryPreviewActor>(AInventoryPreviewActor::StaticClass(), FVector(0.f, 0.f, -100000.f), FRotator::ZeroRotator, Params);
	}
}

void UInventoryItemSlotWidget::NativeDestruct()
{
	if (PreviewActor)
	{
		PreviewActor->Destroy();
		PreviewActor = nullptr;
	}

	Super::NativeDestruct();
}

void UInventoryItemSlotWidget::SetupSlot(const FInventoryItem& Item, bool bIsCenter, bool bIsEmpty)
{
	if (bIsEmpty)
	{
		SetVisibility(ESlateVisibility::HitTestInvisible);

		if (Image_Item3D)
		{
			Image_Item3D->SetVisibility(ESlateVisibility::Hidden);
		}

	/*	if (Text_ItemName)
		{
			Text_ItemName->SetText(FText::GetEmpty());
		}*/

		return;
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (Image_Item3D)
	{
		Image_Item3D->SetVisibility(ESlateVisibility::Visible);
	}

	//if (Text_ItemName)
	//{
	//	Text_ItemName->SetText(FText::FromString(Item.ItemName));
	//}

	if (PreviewActor)
	{
		PreviewActor->SetPreviewItem(Item);

		if (PreviewMID && PreviewActor->GetRenderTarget())
		{
			PreviewMID->SetTextureParameterValue(TEXT("PreviewTexture"), PreviewActor->GetRenderTarget());
		}
	}

	//etRenderScale(bIsCenter ? FVector2D(1.2f, 1.2f) : FVector2D(1.0f, 1.0f));
	SetRenderOpacity(bIsCenter ? 1.0f : 0.8f);
}