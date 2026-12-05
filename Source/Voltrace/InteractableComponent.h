// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractableComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractSignature, AActor*, Interactor);


UCLASS( ClassGroup=(Voltrace), meta=(BlueprintSpawnableComponent) )
class VOLTRACE_API UInteractableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInteractableComponent();

	// Called by the player when the interaction button is pressed
	void Interact(AActor* Interactor);

	// Blueprint or other C++ register to listen to this event
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractSignature OnInteract;

	// Suggested text
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	FText PromptText;
};
