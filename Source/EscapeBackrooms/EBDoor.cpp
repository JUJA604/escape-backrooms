#include "EBDoor.h"
#include "EBInventoryComponent.h"
#include "EBObjectiveManager.h"
#include "EBPlayerCharacter.h"
#include "Components/StaticMeshComponent.h"

AEBDoor::AEBDoor()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    DoorMesh->SetupAttachment(Root);
    DoorMesh->SetRelativeScale3D(FVector(0.12f, 1.0f, 1.8f));
}

void AEBDoor::Interact_Implementation(AActor* Interactor)
{
    if (bOpen)
    {
        return;
    }

    if (bLocked)
    {
        const AEBPlayerCharacter* Player = Cast<AEBPlayerCharacter>(Interactor);
        const UEBInventoryComponent* Inventory = Player ? Player->GetInventory() : nullptr;
        if (!Inventory || !Inventory->HasItem(RequiredItem))
        {
            return;
        }
    }

    bOpen = true;
    SetActorRotation(GetActorRotation() + FRotator(0.0f, 90.0f, 0.0f));

    if (AEBObjectiveManager* ObjectiveManager = AEBObjectiveManager::FindObjectiveManager(this))
    {
        ObjectiveManager->SetStep(ObjectiveStepOnOpen);
    }
}

FText AEBDoor::GetInteractionText_Implementation() const
{
    if (bOpen)
    {
        return NSLOCTEXT("EscapeBackrooms", "DoorOpen", "Opened");
    }

    return bLocked
        ? NSLOCTEXT("EscapeBackrooms", "DoorLocked", "Use exit key")
        : NSLOCTEXT("EscapeBackrooms", "DoorInteract", "Open door");
}
