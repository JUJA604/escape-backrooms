#include "EBTutorialHUD.h"
#include "EBObjectiveManager.h"
#include "EBPlayerCharacter.h"
#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

void AEBTutorialHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas)
    {
        return;
    }

    const FVector2D Center(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.5f);
    FCanvasTileItem CrosshairH(Center + FVector2D(-6.0f, 0.0f), FVector2D(12.0f, 1.0f), FLinearColor::White);
    FCanvasTileItem CrosshairV(Center + FVector2D(0.0f, -6.0f), FVector2D(1.0f, 12.0f), FLinearColor::White);
    Canvas->DrawItem(CrosshairH);
    Canvas->DrawItem(CrosshairV);

    AEBObjectiveManager* ObjectiveManager = AEBObjectiveManager::FindObjectiveManager(this);
    const FString Objective = ObjectiveManager ? ObjectiveManager->GetCurrentObjective().ToString() : TEXT("Explore the backrooms.");
    FCanvasTextItem ObjectiveText(FVector2D(32.0f, 32.0f), FText::FromString(Objective), GEngine->GetSmallFont(), FLinearColor(0.95f, 0.9f, 0.72f));
    ObjectiveText.Scale = FVector2D(1.25f, 1.25f);
    Canvas->DrawItem(ObjectiveText);

    if (const AEBPlayerCharacter* Player = Cast<AEBPlayerCharacter>(GetOwningPawn()))
    {
        const FText Prompt = Player->GetInteractionPrompt();
        if (!Prompt.IsEmpty())
        {
            FCanvasTextItem PromptText(Center + FVector2D(-110.0f, 36.0f), FText::Format(NSLOCTEXT("EscapeBackrooms", "PromptFormat", "E - {0}"), Prompt), GEngine->GetSmallFont(), FLinearColor::White);
            PromptText.Scale = FVector2D(1.2f, 1.2f);
            Canvas->DrawItem(PromptText);
        }
    }

    if (ObjectiveManager && ObjectiveManager->IsTutorialComplete())
    {
        FCanvasTextItem ClearText(Center + FVector2D(-150.0f, -48.0f), NSLOCTEXT("EscapeBackrooms", "ClearText", "TUTORIAL COMPLETE"), GEngine->GetMediumFont(), FLinearColor(0.72f, 1.0f, 0.82f));
        ClearText.Scale = FVector2D(1.8f, 1.8f);
        Canvas->DrawItem(ClearText);
    }
}
