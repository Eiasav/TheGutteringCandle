// Fill out your copyright notice in the Description page of Project Settings.
#include "Inventory/InventoryPreviewActor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Engine/GameViewportClient.h"
#include "Engine/TextureRenderTarget2D.h"

AInventoryPreviewActor::AInventoryPreviewActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	ItemPivot = CreateDefaultSubobject<USceneComponent>(TEXT("ItemPivot"));
	ItemPivot->SetupAttachment(Root);

	DirectionalLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("DirectionalLight"));
	DirectionalLight->SetupAttachment(Root);
	DirectionalLight->SetRelativeRotation(FRotator(-35.f, -20.f, 0.f));
	DirectionalLight->Intensity = 6.f;

	PointLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLight"));
	PointLight->SetupAttachment(Root);
	PointLight->SetRelativeLocation(FVector(80.f, 0.f, 50.f));
	PointLight->Intensity = 2000.f;

	SceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCapture"));
	SceneCapture->SetupAttachment(Root);
	//SceneCapture->SetRelativeLocation(FVector(180.f, 0.f, 0.f));
	//SceneCapture->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	//SceneCapture->FOVAngle = 30.f;
	SceneCapture->SetRelativeLocation(FVector(300.f, 0.f, 0.f));
	SceneCapture->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	SceneCapture->FOVAngle = 60.f;
	SceneCapture->ProjectionType = ECameraProjectionMode::Perspective;
	SceneCapture->bCaptureEveryFrame = false;
	SceneCapture->bCaptureOnMovement = false;
	SceneCapture->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
	
	SceneCapture->ShowOnlyActors.Add(this);
	
	SceneCapture->CaptureSource = ESceneCaptureSource::SCS_BaseColor;
	//SceneCapture->ShowFlags.SetAtmosphere(false);
	//SceneCapture->ShowFlags.SetFog(false);
	//SceneCapture->ShowFlags.SetVolumetricFog(false);
	//SceneCapture->ShowFlags.SetSkyLighting(false);
	//SceneCapture->ShowFlags.SetCloud(false);
	//SceneCapture->ShowFlags.SetPostProcessing(false);
	SceneCapture->ShowFlags.SetLighting(true);
	SceneCapture->ShowFlags.SetMaterials(true);
	SceneCapture->ShowFlags.SetPostProcessing(true);
	SceneCapture->ShowFlags.SetDiffuse(true);
	SceneCapture->ShowFlags.SetSpecular(true);

}

void AInventoryPreviewActor::SetPreviewItem(const FInventoryItem& Item)
{
	if (!RenderTarget)
	{
		RenderTarget = CreateSizedRenderTarget(0.5f);
		SceneCapture->TextureTarget = RenderTarget;
	}

	ItemPivot->SetRelativeLocation(Item.PreviewOffset);
	ItemPivot->SetRelativeRotation(Item.PreviewRotation);
	ItemPivot->SetRelativeScale3D(FVector(Item.PreviewScale));

	if (SpawnedPreviewActor)
	{
		SpawnedPreviewActor->Destroy();
		SpawnedPreviewActor = nullptr;
	}

	if (Item.PreviewActorClass)
	{
		FActorSpawnParameters Params;
		Params.ObjectFlags |= RF_Transient;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		SpawnedPreviewActor = GetWorld()->SpawnActor<AActor>(
			Item.PreviewActorClass,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			Params
		);

		if (SpawnedPreviewActor)
		{
			FBox BoundsBox(EForceInit::ForceInit);

			TArray<UPrimitiveComponent*> PrimitiveComponents;
			SpawnedPreviewActor->GetComponents<UPrimitiveComponent>(PrimitiveComponents);

			for (UPrimitiveComponent* Comp : PrimitiveComponents)
			{
				if (Comp && Comp->IsVisible())
				{
					BoundsBox += Comp->Bounds.GetBox();
				}
			}

			if (BoundsBox.IsValid)
			{
				const FVector Center = BoundsBox.GetCenter();
				ItemPivot->SetRelativeLocation(-Center);
			}

			SpawnedPreviewActor->AttachToComponent(
				ItemPivot,
				FAttachmentTransformRules::SnapToTargetNotIncludingScale
			);
			SpawnedPreviewActor->SetActorRelativeLocation(FVector::ZeroVector);
			SpawnedPreviewActor->SetActorRelativeRotation(FRotator::ZeroRotator);
			SpawnedPreviewActor->SetActorRelativeScale3D(FVector::OneVector);

			SceneCapture->ShowOnlyActors.Add(SpawnedPreviewActor);
		}
	}

	SceneCapture->CaptureScene();
}

UTextureRenderTarget2D* AInventoryPreviewActor::CreateSizedRenderTarget(float ResolutionScale)
{
	FVector2d ViewportSize{ 1024.f, 1024.f };

	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->GetViewportSize(ViewportSize);
	}

	const int32 Width = FMath::Max(256, FMath::RoundToInt(ViewportSize.X * ResolutionScale));
	const int32 Height = FMath::Max(256, FMath::RoundToInt(ViewportSize.Y * ResolutionScale));

	UTextureRenderTarget2D* NewRenderTarget = NewObject<UTextureRenderTarget2D>(this);
	NewRenderTarget->InitAutoFormat(Width, Height);
	NewRenderTarget->ClearColor = FLinearColor::Black;
	return NewRenderTarget;
}