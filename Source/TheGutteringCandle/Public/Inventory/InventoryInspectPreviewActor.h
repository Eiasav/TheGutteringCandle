// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inventory/InventoryTypes.h"

#include "InventoryInspectPreviewActor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USkeletalMeshComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class UDirectionalLightComponent;
class UPointLightComponent;
class USkyLightComponent;

UCLASS()
class THEGUTTERINGCANDLE_API AInventoryInspectPreviewActor : public AActor
{
	GENERATED_BODY()

public:
	AInventoryInspectPreviewActor();

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void SetInspectItem(const FInventoryItem& Item);

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void AddRotation(float DeltaYaw, float DeltaPitch);
	
	UFUNCTION(BlueprintCallable, Category = "Inspect")
	void AddZoom(float WheelDelta);

	UFUNCTION(BlueprintCallable, Category = "Inspect")
	UTextureRenderTarget2D* GetRenderTarget() const { return RenderTarget; }

protected:
	UTextureRenderTarget2D* CreateSizedRenderTarget(float ResolutionScale);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspect|Camera")
	float CameraDistance = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspect|Camera")
	float MinCameraDistance = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspect|Camera")
	float MaxCameraDistance = 800.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspect|Camera")
	float ZoomSpeed = 35.f;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> RotationPivot;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> MeshOffset;

	UPROPERTY()
	TObjectPtr<AActor> SpawnedPreviewActor;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneCaptureComponent2D> SceneCapture;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UDirectionalLightComponent> DirectionalLight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> PointLight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USkyLightComponent> SkyLight;

	UPROPERTY()
	TObjectPtr<UTextureRenderTarget2D> RenderTarget;

	FRotator CurrentRotation;
};
