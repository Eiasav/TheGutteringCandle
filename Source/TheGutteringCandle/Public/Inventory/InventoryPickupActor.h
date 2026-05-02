#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inventory/InventoryTypes.h"
#include "InventoryPickupActor.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UInventoryComponent;

UCLASS()
class THEGUTTERINGCANDLE_API AInventoryPickupActor : public AActor
{
	GENERATED_BODY()

public:
	AInventoryPickupActor();

	UFUNCTION(BlueprintCallable)
	void PickUp(UInventoryComponent* InventoryComponent);

	UFUNCTION(BlueprintCallable)
	FInventoryItem GetItemData() const { return ItemData; }

protected:
	void BeginPlay() override;

	void Tick(float DeltaTime) override;

	void SpawnVisualActor();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> VisualRoot;

	UPROPERTY()
	TObjectPtr<AActor> SpawnedVisualActor;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USphereComponent> InteractionSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	FInventoryItem ItemData;
};