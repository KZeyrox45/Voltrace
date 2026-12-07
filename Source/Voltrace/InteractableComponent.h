#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractableComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractSignature, AActor*, Interactor);

UCLASS(ClassGroup = (Voltrace), meta = (BlueprintSpawnableComponent))
class VOLTRACE_API UInteractableComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractableComponent();

	/** Gọi bởi người chơi khi nhấn nút tương tác. */
	void Interact(AActor* Interactor);

	bool CanInteract() const { return bInteractionEnabled; }
	void SetInteractionEnabled(bool bEnabled) { bInteractionEnabled = bEnabled; }
	const FText& GetPromptText() const { return PromptText; }

	/** Blueprint hoặc C++ khác đăng ký lắng nghe sự kiện này. */
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractSignature OnInteract;

	/** Dòng chữ gợi ý hiện lên khi nhìn vào vật. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	FText PromptText;

private:
	bool bInteractionEnabled = true;
};