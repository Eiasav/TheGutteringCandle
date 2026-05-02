// Fill out your copyright notice in the Description page of Project Settings.
#include "Inventory/InspectItemWidget.h"

#include "Inventory/InventoryInspectPreviewActor.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "Engine/Texture.h"
#include "Engine/TextureRenderTarget2D.h"
#include <Inventory/InventoryComponent.h>

void UInspectItemWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetVisibility(ESlateVisibility::Collapsed);

	if (PreviewMaterial && Image_ItemPreview)
	{
		PreviewMID = UMaterialInstanceDynamic::Create(PreviewMaterial, this);
		Image_ItemPreview->SetBrushFromMaterial(PreviewMID);
	}

	if (GetWorld())
	{
		FActorSpawnParameters Params;
		Params.ObjectFlags |= RF_Transient;

		PreviewActor = GetWorld()->SpawnActor<AInventoryInspectPreviewActor>(
			AInventoryInspectPreviewActor::StaticClass(),
			FVector(0.f, 0.f, -100000.f),
			FRotator::ZeroRotator,
			Params
		);
	}
}

void UInspectItemWidget::NativeDestruct()
{
	if (PreviewActor)
	{
		PreviewActor->Destroy();
		PreviewActor = nullptr;
	}

	Super::NativeDestruct();
}

void UInspectItemWidget::InitializeInventory(UInventoryComponent* InInventoryComponent)
{
	InventoryComponent = InInventoryComponent;
}

void UInspectItemWidget::OpenInspect(const FInventoryItem& Item)
{
	bIsOpen = true;
	SetVisibility(ESlateVisibility::Visible);

	if (Text_ItemName)
	{
		Text_ItemName->SetText(FText::FromString(Item.ItemName));
	}

	if (PreviewActor)
	{
		PreviewActor->SetInspectItem(Item);

		if (PreviewMID && PreviewActor->GetRenderTarget())
		{
			PreviewMID->SetTextureParameterValue(
				TEXT("PreviewTexture"),
				PreviewActor->GetRenderTarget()
			);
		}
	}
}

void UInspectItemWidget::CloseInspect()
{
	bIsOpen = false;
	SetVisibility(ESlateVisibility::Collapsed);
}

void UInspectItemWidget::RotateInspectedItem(float DeltaX, float DeltaY)
{
	if (!bIsOpen || !PreviewActor)
	{
		return;
	}

	const float RotationSpeed = 0.35f;

	PreviewActor->AddRotation(
		DeltaX * RotationSpeed,
		DeltaY * RotationSpeed
	);
}

void UInspectItemWidget::ZoomInspectedItem(float WheelDelta)
{
	if (!bIsOpen || !PreviewActor)
	{
		return;
	}

	PreviewActor->AddZoom(WheelDelta);
}