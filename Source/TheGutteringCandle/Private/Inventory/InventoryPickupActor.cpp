#include "Inventory/InventoryPickupActor.h"
#include "Inventory/InventoryComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"

AInventoryPickupActor::AInventoryPickupActor()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	VisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualRoot"));
	VisualRoot->SetupAttachment(Root);

	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
	InteractionSphere->SetupAttachment(Root);
	InteractionSphere->SetSphereRadius(150.f);
	InteractionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AInventoryPickupActor::PickUp(UInventoryComponent* InventoryComponent)
{
	if (!InventoryComponent)
	{
		return;
	}

	InventoryComponent->AddItem(ItemData);

	if (SpawnedVisualActor)
	{
		SpawnedVisualActor->Destroy();
	}

	Destroy();
}

void AInventoryPickupActor::BeginPlay()
{
	Super::BeginPlay();
	
	SpawnVisualActor(); 
}

void AInventoryPickupActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (VisualRoot)
	{
		VisualRoot->AddLocalRotation(FRotator(0.f, 60.f * DeltaTime, 0.f));

		float Offset = FMath::Sin(GetWorld()->TimeSeconds * 2.f) * 10.f;
		VisualRoot->SetRelativeLocation(FVector(0.f, 0.f, Offset));
	}
}

void AInventoryPickupActor::SpawnVisualActor()
{
	if (!ItemData.PreviewActorClass)
	{
		return;
	}

	FActorSpawnParameters Params;
	Params.ObjectFlags |= RF_Transient;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	SpawnedVisualActor = GetWorld()->SpawnActor<AActor>(
		ItemData.PreviewActorClass,
		GetActorLocation(),
		GetActorRotation(),
		Params
	);

	if (!SpawnedVisualActor)
	{
		return;
	}

	SpawnedVisualActor->AttachToComponent(
		VisualRoot,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale
	);

	SpawnedVisualActor->SetActorRelativeLocation(FVector::ZeroVector);
	SpawnedVisualActor->SetActorRelativeRotation(FRotator::ZeroRotator);
	SpawnedVisualActor->SetActorRelativeScale3D(FVector(1.f));
}