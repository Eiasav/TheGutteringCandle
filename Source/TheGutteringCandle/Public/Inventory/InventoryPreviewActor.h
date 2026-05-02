// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inventory/InventoryTypes.h"
#include "InventoryPreviewActor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USkeletalMeshComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class UDirectionalLightComponent;
class UPointLightComponent;

UCLASS()
class THEGUTTERINGCANDLE_API AInventoryPreviewActor : public AActor
{
	GENERATED_BODY()

public:
	AInventoryPreviewActor();

	UFUNCTION(BlueprintCallable, Category = "Inventory Preview")
	void SetPreviewItem(const FInventoryItem& Item);

	UFUNCTION(BlueprintCallable, Category = "Inventory Preview")
	UTextureRenderTarget2D* GetRenderTarget() const { return RenderTarget; }

protected:
	UTextureRenderTarget2D* CreateSizedRenderTarget(float ResolutionScale);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> ItemPivot;
	
	UPROPERTY()
	TObjectPtr<AActor> SpawnedPreviewActor;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneCaptureComponent2D> SceneCapture;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UDirectionalLightComponent> DirectionalLight;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> PointLight;

	UPROPERTY()
	TObjectPtr<UTextureRenderTarget2D> RenderTarget;
};
