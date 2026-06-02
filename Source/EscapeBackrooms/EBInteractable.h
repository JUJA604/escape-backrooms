#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "EBInteractable.generated.h"

UINTERFACE(BlueprintType)
class UEBInteractable : public UInterface
{
    GENERATED_BODY()
};

class ESCAPEBACKROOMS_API IEBInteractable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
    void Interact(AActor* Interactor);

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
    FText GetInteractionText() const;
};
