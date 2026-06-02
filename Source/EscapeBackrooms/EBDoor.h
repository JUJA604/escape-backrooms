#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBInteractable.h"
#include "EBDoor.generated.h"

class UStaticMeshComponent;

UCLASS()
class ESCAPEBACKROOMS_API AEBDoor : public AActor, public IEBInteractable
{
    GENERATED_BODY()

public:
    AEBDoor();

    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionText_Implementation() const override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Door")
    TObjectPtr<USceneComponent> Root;

    UPROPERTY(VisibleAnywhere, Category = "Door")
    TObjectPtr<UStaticMeshComponent> DoorMesh;

    UPROPERTY(EditAnywhere, Category = "Door")
    bool bLocked = true;

    UPROPERTY(EditAnywhere, Category = "Door")
    FName RequiredItem = TEXT("ExitKey");

    UPROPERTY(EditAnywhere, Category = "Door")
    int32 ObjectiveStepOnOpen = 3;

    UPROPERTY(VisibleAnywhere, Category = "Door")
    bool bOpen = false;
};
