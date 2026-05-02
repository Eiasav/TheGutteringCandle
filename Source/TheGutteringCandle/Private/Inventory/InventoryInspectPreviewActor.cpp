// Fill out your copyright notice in the Description page of Project Settings.
#include "Inventory/InventoryInspectPreviewActor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/GameViewportClient.h"
#include "Engine/TextureRenderTarget2D.h"

AInventoryInspectPreviewActor::AInventoryInspectPreviewActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	RotationPivot = CreateDefaultSubobject<USceneComponent>(TEXT("RotationPivot"));
	RotationPivot->SetupAttachment(Root);
	
	MeshOffset = CreateDefaultSubobject<USceneComponent>(TEXT("MeshOffset"));
	MeshOffset->SetupAttachment(RotationPivot);

	DirectionalLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("DirectionalLight"));
	DirectionalLight->SetupAttachment(Root);
	DirectionalLight->SetRelativeRotation(FRotator(-30.f, -40.f, 0.f));
	DirectionalLight->Intensity = 12.f;

	PointLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLight"));
	PointLight->SetupAttachment(Root);
	PointLight->SetRelativeLocation(FVector(80.f, 30.f, 40.f));
	PointLight->Intensity = 8000.f;

	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	SkyLight->SetupAttachment(Root);
	SkyLight->Intensity = 1.0f;
	SkyLight->Mobility = EComponentMobility::Movable;

	SceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCapture"));
	SceneCapture->SetupAttachment(Root); 
	
	CameraDistance = 300.f;
	SceneCapture->SetRelativeLocation(FVector(CameraDistance, 0.f, 0.f));
	SceneCapture->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));
	
	SceneCapture->FOVAngle = 45.f;
	SceneCapture->ProjectionType = ECameraProjectionMode::Perspective;
	SceneCapture->bCaptureEveryFrame = false;
	SceneCapture->bCaptureOnMovement = false;
	SceneCapture->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
	
	SceneCapture->ShowOnlyActors.Add(this);

	SceneCapture->ShowFlags.SetLighting(true);
	SceneCapture->ShowFlags.SetMaterials(true);
	SceneCapture->ShowFlags.SetDiffuse(true);
	SceneCapture->ShowFlags.SetSpecular(true);
	SceneCapture->ShowFlags.SetAtmosphere(false);
	SceneCapture->ShowFlags.SetFog(false);
	SceneCapture->ShowFlags.SetVolumetricFog(false);
	SceneCapture->ShowFlags.SetCloud(false);
}

void AInventoryInspectPreviewActor::SetInspectItem(const FInventoryItem& Item)
{
	if (!RenderTarget)
	{
		RenderTarget = CreateSizedRenderTarget(1.f);
		SceneCapture->TextureTarget = RenderTarget;
	}

	CurrentRotation = Item.PreviewRotation;

	RotationPivot->SetRelativeLocation(Item.PreviewOffset);
	RotationPivot->SetRelativeRotation(CurrentRotation);
	RotationPivot->SetRelativeScale3D(FVector(Item.PreviewScale));

	MeshOffset->SetRelativeLocation(FVector::ZeroVector);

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
				MeshOffset->SetRelativeLocation(-Center);
			}

			SpawnedPreviewActor->AttachToComponent(
				MeshOffset,
				FAttachmentTransformRules::SnapToTargetNotIncludingScale
			);
			SpawnedPreviewActor->SetActorRelativeLocation(FVector::ZeroVector);
			SpawnedPreviewActor->SetActorRelativeRotation(FRotator::ZeroRotator);
			SpawnedPreviewActor->SetActorRelativeScale3D(FVector::OneVector);

			SceneCapture->ShowOnlyActors.Add(SpawnedPreviewActor);
		}
	}

	//if (Item.PreviewStaticMesh)
	//{
	//	StaticMeshComponent->SetStaticMesh(Item.PreviewStaticMesh);
	//	StaticMeshComponent->SetVisibility(true);
	//	SceneCapture->ShowOnlyComponents.Add(StaticMeshComponent);

	//	const FBoxSphereBounds Bounds = StaticMeshComponent->CalcBounds(FTransform::Identity);
	//	MeshOffset->SetRelativeLocation(-Bounds.Origin);
	//}
	//else if (Item.PreviewSkeletalMesh)
	//{
	//	SkeletalMeshComponent->SetSkeletalMesh(Item.PreviewSkeletalMesh);
	//	SkeletalMeshComponent->SetVisibility(true);
	//	SceneCapture->ShowOnlyComponents.Add(SkeletalMeshComponent);

	//	const FBoxSphereBounds Bounds = SkeletalMeshComponent->CalcBounds(FTransform::Identity);
	//	MeshOffset->SetRelativeLocation(-Bounds.Origin);
	//}

	SceneCapture->CaptureScene();
}

void AInventoryInspectPreviewActor::AddRotation(float DeltaYaw, float DeltaPitch)
{
	CurrentRotation.Yaw += DeltaYaw;
	CurrentRotation.Pitch = FMath::Clamp(CurrentRotation.Pitch + DeltaPitch, -80.f, 80.f);

	RotationPivot->SetRelativeRotation(CurrentRotation);

	SceneCapture->CaptureScene();
}

void AInventoryInspectPreviewActor::AddZoom(float WheelDelta)
{
	CameraDistance = FMath::Clamp(
		CameraDistance - WheelDelta * ZoomSpeed,
		MinCameraDistance,
		MaxCameraDistance
	);

	if (SceneCapture)
	{
		SceneCapture->SetRelativeLocation(FVector(CameraDistance, 0.f, 0.f));
		SceneCapture->CaptureScene();
	}
}

UTextureRenderTarget2D* AInventoryInspectPreviewActor::CreateSizedRenderTarget(float ResolutionScale)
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