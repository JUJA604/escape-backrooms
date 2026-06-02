#include "EBFlickerLight.h"
#include "Components/RectLightComponent.h"

AEBFlickerLight::AEBFlickerLight()
{
    PrimaryActorTick.bCanEverTick = true;
    Light = CreateDefaultSubobject<URectLightComponent>(TEXT("Light"));
    SetRootComponent(Light);
    Light->SetMobility(EComponentMobility::Movable);
    Light->Intensity = BaseIntensity;
    Light->SourceWidth = 240.0f;
    Light->SourceHeight = 28.0f;
}

void AEBFlickerLight::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const float WorldTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
    const float Noise = FMath::PerlinNoise1D(WorldTime * 8.0f);
    const float Pulse = FMath::Max(0.0f, FMath::Sin(WorldTime * 19.0f));
    Light->Intensity = BaseIntensity + Noise * FlickerStrength - Pulse * 800.0f;
}
