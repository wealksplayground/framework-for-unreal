// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSampleDemoWidget.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/TextBlock.h"

void UWPSampleDemoWidget::Setup(const FText& Title, const FText& Instructions)
{
	TitleText->SetText(Title);
	InstructionsText->SetText(Instructions);
	SetBanner(FText::GetEmpty());
	SetBarTitle(FText::GetEmpty());
	SetBarVisible(false);
}

void UWPSampleDemoWidget::SetBanner(const FText& Text)
{
	BannerText->SetText(Text);
	BannerPanel->SetVisibility(Text.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

UWPSampleButton* UWPSampleDemoWidget::AddButton(const FText& Label, const FSimpleDelegate& OnClicked, EWPSampleButtonStyle Style)
{
	UWPSampleButton* Button = CreateWidget<UWPSampleButton>(this, ButtonClass);
	Button->Setup(Label, Style, OnClicked);
	BarBox->AddChildToHorizontalBox(Button)->SetPadding(FMargin(5.0f, 0.0f));
	SetBarVisible(true);
	return Button;
}

void UWPSampleDemoWidget::SetBarVisible(bool bNewVisible)
{
	BarPanel->SetVisibility(bNewVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}

void UWPSampleDemoWidget::SetBarTitle(const FText& Text)
{
	BarTitleText->SetText(Text);
	BarTitleText->SetVisibility(Text.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}
