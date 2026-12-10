#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VoltraceMenuPlayerController.generated.h"

class UVoltraceMainMenuWidget;

UCLASS()
class VOLTRACE_API AVoltraceMenuPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
	void ApplyMenuInputMode();

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UVoltraceMainMenuWidget> MainMenuWidgetClass;

private:
	UPROPERTY(Transient)
	TObjectPtr<UVoltraceMainMenuWidget> MainMenuWidget;
};
