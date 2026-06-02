#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EBInventoryComponent.generated.h"

UCLASS(ClassGroup=(EscapeBackrooms), meta=(BlueprintSpawnableComponent))
class ESCAPEBACKROOMS_API UEBInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void AddItem(FName ItemId);

    UFUNCTION(BlueprintPure, Category = "Inventory")
    bool HasItem(FName ItemId) const;

private:
    UPROPERTY(VisibleAnywhere, Category = "Inventory")
    TSet<FName> Items;
};
