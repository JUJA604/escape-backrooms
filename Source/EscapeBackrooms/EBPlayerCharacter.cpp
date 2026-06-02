#include "EBPlayerCharacter.h"
#include "EBInteractable.h"
#include "EBInventoryComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

AEBPlayerCharacter::AEBPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    GetCharacterMovement()->MaxWalkSpeed = 360.0f;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(GetCapsuleComponent());
    Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    Camera->bUsePawnControlRotation = true;

    Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
    Flashlight->SetupAttachment(Camera);
    Flashlight->Intensity = 9000.0f;
    Flashlight->AttenuationRadius = 1400.0f;
    Flashlight->InnerConeAngle = 18.0f;
    Flashlight->OuterConeAngle = 34.0f;

    Inventory = CreateDefaultSubobject<UEBInventoryComponent>(TEXT("Inventory"));
}

void AEBPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* Controller = Cast<APlayerController>(GetController()))
    {
        Controller->bShowMouseCursor = false;
        Controller->SetInputMode(FInputModeGameOnly());
    }
}

void AEBPlayerCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateInteractionTarget();
}

void AEBPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AEBPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AEBPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AEBPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AEBPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AEBPlayerCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("ToggleFlashlight"), IE_Pressed, this, &AEBPlayerCharacter::ToggleFlashlight);
}

void AEBPlayerCharacter::MoveForward(float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        AddMovementInput(GetActorForwardVector(), Value);
    }
}

void AEBPlayerCharacter::MoveRight(float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        AddMovementInput(GetActorRightVector(), Value);
    }
}

void AEBPlayerCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AEBPlayerCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AEBPlayerCharacter::Interact()
{
    if (CurrentInteractable && CurrentInteractable->GetClass()->ImplementsInterface(UEBInteractable::StaticClass()))
    {
        IEBInteractable::Execute_Interact(CurrentInteractable, this);
    }
}

void AEBPlayerCharacter::ToggleFlashlight()
{
    Flashlight->ToggleVisibility();
}

void AEBPlayerCharacter::UpdateInteractionTarget()
{
    CurrentInteractable = nullptr;
    InteractionPrompt = FText::GetEmpty();

    FVector Start = Camera->GetComponentLocation();
    FVector End = Start + Camera->GetForwardVector() * InteractionDistance;
    FHitResult Hit;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractionTrace), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        AActor* HitActor = Hit.GetActor();
        if (HitActor && HitActor->GetClass()->ImplementsInterface(UEBInteractable::StaticClass()))
        {
            CurrentInteractable = HitActor;
            InteractionPrompt = IEBInteractable::Execute_GetInteractionText(HitActor);
        }
    }
}
