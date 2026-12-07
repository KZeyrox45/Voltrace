#include "VoltraceCharacter.h"

#include "Blueprint/UserWidget.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "InteractableComponent.h"
#include "PulseGunComponent.h"
#include "TimerManager.h"
#include "VoltraceHUDWidget.h"

// Sets default values
AVoltraceCharacter::AVoltraceCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	PulseGun = CreateDefaultSubobject<UPulseGunComponent>(TEXT("PulseGun"));
}

// Called when the game starts or when spawned
void AVoltraceCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		if (DefaultMappingContext)
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}

		if (HUDWidgetClass)
		{
			HUDWidget = CreateWidget<UVoltraceHUDWidget>(PlayerController, HUDWidgetClass);
			if (HUDWidget)
			{
				HUDWidget->AddToViewport();
			}
		}
	}

	GetWorldTimerManager().SetTimer(FocusTimerHandlle, this, &AVoltraceCharacter::UpdateFocus, FocusCheckInterval, true);
}

void AVoltraceCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(FocusTimerHandlle);

	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
	}

	Super::EndPlay(EndPlayReason);
}

// Called to bind functionality to input
void AVoltraceCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		return;
	}

	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AVoltraceCharacter::Move);
	}
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AVoltraceCharacter::Look);
	}
	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
	if (InteractAction)
	{
		EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &AVoltraceCharacter::Interact);
	}
	if (FireAction && PulseGun)
	{
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Started, PulseGun.Get(), &UPulseGunComponent::Fire);
	}
}

void AVoltraceCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();
	AddMovementInput(GetActorForwardVector(), Input.Y);
	AddMovementInput(GetActorRightVector(), Input.X);
}

void AVoltraceCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();
	AddControllerYawInput(Input.X);
	AddControllerPitchInput(Input.Y);
}

void AVoltraceCharacter::Interact()
{
	if (UInteractableComponent* Interactable = FindInteractable(true))
	{
		Interactable->Interact(this);
	}
}

UInteractableComponent* AVoltraceCharacter::FindInteractable(bool bDrawDebug) const
{
	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector End = Start + FirstPersonCamera->GetForwardVector() * InteractionDistance;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

#if ENABLE_DRAW_DEBUG
	if (bDrawDebug)
	{
		DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End,
			bHit ? FColor::Green : FColor::Red, false, 2.f, 0, 1.f);
	}
#endif

	AActor* HitActor = bHit ? Hit.GetActor() : nullptr;
	if (!HitActor)
	{
		return nullptr;
	}

	UInteractableComponent* Interactable = HitActor->FindComponentByClass<UInteractableComponent>();
	return (Interactable && Interactable->CanInteract()) ? Interactable : nullptr;
}

void AVoltraceCharacter::UpdateFocus()
{
	UInteractableComponent* Found = FindInteractable(false);
	if (Found == FocusedInteractable.Get())
	{
		return;
	}

	FocusedInteractable = Found;

	if (!HUDWidget)
	{
		return;
	}

	if (Found)
	{
		HUDWidget->ShowPrompt(FText::Format(INVTEXT("[E] {0}"), Found->GetPromptText()));
	}
	else
	{
		HUDWidget->HidePrompt();
	}
}
