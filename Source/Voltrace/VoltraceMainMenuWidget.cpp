#include "VoltraceMainMenuWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UVoltraceMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (PlayButton)
	{
		PlayButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnPlayClicked);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &UVoltraceMainMenuWidget::OnQuitClicked);
	}
}

void UVoltraceMainMenuWidget::OnPlayClicked()
{
	if (!GameLevel.IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, GameLevel);
	}
}

void UVoltraceMainMenuWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}