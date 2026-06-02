#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBExitTrigger.generated.h"

class UBoxComponent;

UCLASS()
class ESCAPEBACKROOMS_API AEBExitTrigger : public AActor
{
    GENERATED_BODY()

public:
    AEBExitTrigger();

private:
    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UPROPERTY(VisibleAnywhere, Category = "Exit")
    TObjectPtr<UBoxComponent> Box;
};
