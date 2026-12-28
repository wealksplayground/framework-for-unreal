// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSampleButton.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UWPSampleButton::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	Button->OnClicked.AddDynamic(this, &UWPSampleButton::HandleClicked);
}

void UWPSampleButton::Setup(const FText& InLabel, EWPSampleButtonStyle InStyle, const FSimpleDelegate& InOnClicked)
{
	Style = InStyle;
	OnClicked = InOnClicked;
	SetLabel(InLabel);
	ApplyLook(Style);
}

void UWPSampleButton::SetActive(bool bNewActive)
{
	SetHighlighted(bNewActive);
	SetVisibility(bNewActive ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Visible);
}

void UWPSampleButton::SetHighlighted(bool bNewHighlighted)
{
	ApplyLook(bNewHighlighted ? EWPSampleButtonStyle::Primary : Style);
}

void UWPSampleButton::SetAvailable(bool bNewAvailable)
{
	Button->SetIsEnabled(bNewAvailable);
	Label->SetRenderOpacity(bNewAvailable ? 1.0f : 0.4f);
}

void UWPSampleButton::SetLabel(const FText& InLabel)
{
	Label->SetText(InLabel);
}

void UWPSampleButton::ApplyLook(EWPSampleButtonStyle NewStyle)
{
	const FWPSampleButtonLook* Look = Looks.Find(NewStyle);
	if (Look && CurrentStyle != NewStyle)
	{
		CurrentStyle = NewStyle;
		Button->SetStyle(Look->Button);
		Label->SetColorAndOpacity(Look->LabelColor);
	}
}

void UWPSampleButton::HandleClicked()
{
	OnClicked.ExecuteIfBound();
}
