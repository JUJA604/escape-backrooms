#include "EBNote.h"
#include "EBObjectiveManager.h"
#include "Components/StaticMeshComponent.h"

AEBNote::AEBNote()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetRelativeScale3D(FVector(0.5f, 0.1f, 0.35f));
}

void AEBNote::Interact_Implementation(AActor* Interactor)
{
    if (AEBObjectiveManager* ObjectiveManager = AEBObjectiveManager::FindObjectiveManager(this))
    {
        ObjectiveManager->SetStep(ObjectiveStepOnRead);
    }
}

FText AEBNote::GetInteractionText_Implementation() const
{
    return NSLOCTEXT("EscapeBackrooms", "ReadNote", "Read note");
}
