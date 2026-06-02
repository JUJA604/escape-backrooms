#include "EBTutorialGameMode.h"
#include "EBPlayerCharacter.h"
#include "EBTutorialHUD.h"

AEBTutorialGameMode::AEBTutorialGameMode()
{
    DefaultPawnClass = AEBPlayerCharacter::StaticClass();
    HUDClass = AEBTutorialHUD::StaticClass();
}
