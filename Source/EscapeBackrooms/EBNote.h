#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBInteractable.h"
#include "EBNote.generated.h"

class UStaticMeshComponent;

UCLASS()
class ESCAPEBACKROOMS_API AEBNote : public AActor, public IEBInteractable
{
    GENERATED_BODY()

public:
    AEBNote();

    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionText_Implementation() const override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Note")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditAnywhere, Category = "Note")
    int32 ObjectiveStepOnRead = 1;
};
