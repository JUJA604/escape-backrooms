#include "EBExitTrigger.h"
#include "EBObjectiveManager.h"
#include "EBPlayerCharacter.h"
#include "Components/BoxComponent.h"

AEBExitTrigger::AEBExitTrigger()
{
    PrimaryActorTick.bCanEverTick = false;
    Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
    SetRootComponent(Box);
    Box->SetBoxExtent(FVector(180.0f, 180.0f, 120.0f));
    Box->SetCollisionProfileName(TEXT("Trigger"));
    Box->OnComponentBeginOverlap.AddDynamic(this, &AEBExitTrigger::HandleOverlap);
}

void AEBExitTrigger::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!Cast<AEBPlayerCharacter>(OtherActor))
    {
        return;
    }

    if (AEBObjectiveManager* ObjectiveManager = AEBObjectiveManager::FindObjectiveManager(this))
    {
        ObjectiveManager->CompleteTutorial();
    }
}
