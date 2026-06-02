#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EBPlayerCharacter.generated.h"

class UCameraComponent;
class USpotLightComponent;
class UEBInventoryComponent;

UCLASS()
class ESCAPEBACKROOMS_API AEBPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AEBPlayerCharacter();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintPure, Category = "Interaction")
    FText GetInteractionPrompt() const { return InteractionPrompt; }

    UFUNCTION(BlueprintPure, Category = "Inventory")
    UEBInventoryComponent* GetInventory() const { return Inventory; }

protected:
    virtual void BeginPlay() override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Interact();
    void ToggleFlashlight();
    void UpdateInteractionTarget();

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpotLightComponent> Flashlight;

    UPROPERTY(VisibleAnywhere, Category = "Inventory")
    TObjectPtr<UEBInventoryComponent> Inventory;

    UPROPERTY(EditAnywhere, Category = "Interaction")
    float InteractionDistance = 350.0f;

    UPROPERTY(VisibleAnywhere, Category = "Interaction")
    TObjectPtr<AActor> CurrentInteractable;

    UPROPERTY(VisibleAnywhere, Category = "Interaction")
    FText InteractionPrompt;
};
