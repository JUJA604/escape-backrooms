#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBObjectiveManager.generated.h"

UCLASS()
class ESCAPEBACKROOMS_API AEBObjectiveManager : public AActor
{
    GENERATED_BODY()

public:
    AEBObjectiveManager();

    UFUNCTION(BlueprintCallable, Category = "Objective")
    void SetStep(int32 NewStep);

    UFUNCTION(BlueprintCallable, Category = "Objective")
    void CompleteTutorial();

    UFUNCTION(BlueprintPure, Category = "Objective")
    FText GetCurrentObjective() const;

    UFUNCTION(BlueprintPure, Category = "Objective")
    bool IsTutorialComplete() const { return bTutorialComplete; }

    UFUNCTION(BlueprintCallable, Category = "Objective")
    static AEBObjectiveManager* FindObjectiveManager(const UObject* WorldContextObject);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category = "Objective")
    TArray<FText> Objectives;

    UPROPERTY(VisibleAnywhere, Category = "Objective")
    int32 CurrentStep = 0;

    UPROPERTY(VisibleAnywhere, Category = "Objective")
    bool bTutorialComplete = false;
};
