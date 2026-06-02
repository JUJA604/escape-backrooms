#include "EBObjectiveManager.h"
#include "EngineUtils.h"

AEBObjectiveManager::AEBObjectiveManager()
{
    PrimaryActorTick.bCanEverTick = false;
    Objectives = {
        NSLOCTEXT("EscapeBackrooms", "ObjectiveStart", "Move through the first hallway and find the maintenance note."),
        NSLOCTEXT("EscapeBackrooms", "ObjectiveFindKey", "Search the storage room for the exit key."),
        NSLOCTEXT("EscapeBackrooms", "ObjectiveOpenDoor", "Return to the locked door and use the exit key."),
        NSLOCTEXT("EscapeBackrooms", "ObjectiveEscape", "Follow the flickering lights to the exit.")
    };
}

void AEBObjectiveManager::BeginPlay()
{
    Super::BeginPlay();
    SetStep(0);
}

void AEBObjectiveManager::SetStep(int32 NewStep)
{
    CurrentStep = FMath::Clamp(NewStep, 0, FMath::Max(Objectives.Num() - 1, 0));
}

void AEBObjectiveManager::CompleteTutorial()
{
    bTutorialComplete = true;
}

FText AEBObjectiveManager::GetCurrentObjective() const
{
    if (bTutorialComplete)
    {
        return NSLOCTEXT("EscapeBackrooms", "ObjectiveComplete", "Tutorial complete.");
    }

    return Objectives.IsValidIndex(CurrentStep)
        ? Objectives[CurrentStep]
        : NSLOCTEXT("EscapeBackrooms", "ObjectiveFallback", "Explore the backrooms.");
}

AEBObjectiveManager* AEBObjectiveManager::FindObjectiveManager(const UObject* WorldContextObject)
{
    if (!WorldContextObject)
    {
        return nullptr;
    }

    UWorld* World = WorldContextObject->GetWorld();
    if (!World)
    {
        return nullptr;
    }

    for (TActorIterator<AEBObjectiveManager> It(World); It; ++It)
    {
        return *It;
    }

    return nullptr;
}
