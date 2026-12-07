#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VoltraceCharacter.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UInteractableComponent;
class UPulseGunComponent;
class UVoltraceHUDWidget;
struct FInputActionValue;

UCLASS()
class VOLTRACE_API AVoltraceCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AVoltraceCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Interact();

	// Returns the interactive object currently in view (or null)
	UInteractableComponent* FindInteractable(bool bDrawDebug) const;

	// Updates the hint line based on the object being viewed
	void UpdateFocus();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UPulseGunComponent> PulseGun;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

	// Reach, in cm (250 = 2.5 meters)
	UPROPERTY(EditDefaultsOnly, Category = "Interaction", meta = (ClampMin = "50.0"))
	float InteractionDistance = 250.f;

	// The time period for checking the object being viewed, in seconds
	UPROPERTY(EditDefaultsOnly, Category = "Interaction", meta = (ClampMin = "0.02"))
	float FocusCheckInterval = 0.1f;

	// The HUD widget will be created when gameplay begins
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UVoltraceHUDWidget> HUDWidgetClass;

private:
	UPROPERTY(Transient)
	TObjectPtr<UVoltraceHUDWidget> HUDWidget;

	TWeakObjectPtr<UInteractableComponent> FocusedInteractable;
	FTimerHandle FocusTimerHandlle;
};
