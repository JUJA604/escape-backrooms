#include "EBKeyItem.h"
#include "EBInventoryComponent.h"
#include "EBObjectiveManager.h"
#include "EBPlayerCharacter.h"
#include "Components/StaticMeshComponent.h"

AEBKeyItem::AEBKeyItem()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetRelativeScale3D(FVector(0.25f));
}

void AEBKeyItem::Interact_Implementation(AActor* Interactor)
{
    AEBPlayerCharacter* Player = Cast<AEBPlayerCharacter>(Interactor);
    if (!Player || !Player->GetInventory())
    {
        return;
    }

    Player->GetInventory()->AddItem(ItemId);

    if (AEBObjectiveManager* ObjectiveManager = AEBObjectiveManager::FindObjectiveManager(this))
    {
        ObjectiveManager->SetStep(ObjectiveStepOnPickup);
    }

    Destroy();
}

FText AEBKeyItem::GetInteractionText_Implementation() const
{
    return FText::Format(NSLOCTEXT("EscapeBackrooms", "PickupFormat", "Pick up {0}"), DisplayName);
}
