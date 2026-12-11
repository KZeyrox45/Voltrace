#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoltraceSwitch.generated.h"

class AVoltraceSwitch;
class UInteractableComponent;
class UMaterialInstanceDynamic;
class UPulseReceiverComponent;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSwitchChangedSignature, AVoltraceSwitch*, Switch, bool, bActive);

UENUM(BlueprintType)
enum class ESwitchTrigger : uint8
{
	Interact UMETA(DisplayName = "Interact (press E)"),
	Pulse UMETA(DisplayName = "Pulse gun")
};

UCLASS()
class VOLTRACE_API AVoltraceSwitch : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVoltraceSwitch();

	bool IsActive() const { return bActive; }

	// Latching switches (those that do not turn off automatically) are the only ones saved and restored
	bool IsLatching() const { return ResetTimeSeconds <= 0.f; }

	// Restores the 'active' state when loading from a save file (does not trigger events; doors are restored separately)
	void RestoreActive();

	// Emitted whenever the switch changes its on/off state
	UPROPERTY(BlueprintAssignable, Category = "Switch")
	FOnSwitchChangedSignature OnSwitchChanged;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void HandleInteract(AActor* Interactor);

	UFUNCTION()
	void HandlePulse(AActor* Shooter);

	void Activate();
	void Deactivate();
	void SetActive(bool bNewActive);
	void UpdateVisual();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UInteractableComponent> Interactable;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPulseReceiverComponent> PulseReceiver;

	// Way to activate the switch
	UPROPERTY(EditAnywhere, Category = "Switch")
	ESwitchTrigger Trigger = ESwitchTrigger::Interact;

	// After how many seconds the switch will turn off automatically. 0 = remains in the on state.
	UPROPERTY(EditAnywhere, Category = "Switch", meta = (ClampMin = "0.0"))
	float ResetTimeSeconds = 0.f;

private:
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> StateMaterial;

	bool bActive = false;
	FTimerHandle ResetTimerHandle;
};
