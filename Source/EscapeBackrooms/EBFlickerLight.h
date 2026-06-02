#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EBFlickerLight.generated.h"

class URectLightComponent;

UCLASS()
class ESCAPEBACKROOMS_API AEBFlickerLight : public AActor
{
    GENERATED_BODY()

public:
    AEBFlickerLight();
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Light")
    TObjectPtr<URectLightComponent> Light;

    UPROPERTY(EditAnywhere, Category = "Light")
    float BaseIntensity = 4200.0f;

    UPROPERTY(EditAnywhere, Category = "Light")
    float FlickerStrength = 1800.0f;
};
