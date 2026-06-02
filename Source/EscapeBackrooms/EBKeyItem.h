#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBInteractable.h"
#include "EBKeyItem.generated.h"

class UStaticMeshComponent;

UCLASS()
class ESCAPEBACKROOMS_API AEBKeyItem : public AActor, public IEBInteractable
{
    GENERATED_BODY()

public:
    AEBKeyItem();

    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionText_Implementation() const override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Item")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditAnywhere, Category = "Item")
    FName ItemId = TEXT("ExitKey");

    UPROPERTY(EditAnywhere, Category = "Item")
    FText DisplayName = NSLOCTEXT("EscapeBackrooms", "ExitKey", "Exit key");

    UPROPERTY(EditAnywhere, Category = "Item")
    int32 ObjectiveStepOnPickup = 2;
};
