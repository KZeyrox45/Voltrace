#include "InteractableComponent.h"

UInteractableComponent::UInteractableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PromptText = FText::FromString(TEXT("Interact"));
}

void UInteractableComponent::Interact(AActor* Interactor)
{
	if (!bInteractionEnabled)
	{
		return;
	}

	OnInteract.Broadcast(Interactor);
}