#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "EBTutorialHUD.generated.h"

UCLASS()
class ESCAPEBACKROOMS_API AEBTutorialHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
