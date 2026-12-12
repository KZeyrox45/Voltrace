#include "VoltraceHUDWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UVoltraceHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	HidePrompt();
	ShowDeathMessage(false);
}

void UVoltraceHUDWidget::ShowPrompt(const FText& Text)
{
	if (PromptText)
	{
		PromptText->SetText(Text);
		PromptText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void UVoltraceHUDWidget::HidePrompt()
{
	if (PromptText)
	{
		PromptText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UVoltraceHUDWidget::SetHealthPercent(float Percent)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(FMath::Clamp(Percent, 0.f, 1.f));
	}
}

void UVoltraceHUDWidget::ShowDeathMessage(bool bShow)
{
	if (DeathText)
	{
		DeathText->SetVisibility(bShow ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}
