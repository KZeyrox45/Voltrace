// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableComponent.h"

// Sets default values for this component's properties
UInteractableComponent::UInteractableComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	PromptText = FText::FromString(TEXT("Interact"));
}

void UInteractableComponent::Interact(AActor* Interactor)
{
	OnInteract.Broadcast(Interactor);
}

