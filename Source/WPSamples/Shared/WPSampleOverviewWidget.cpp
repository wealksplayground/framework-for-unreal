// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSampleOverviewWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

namespace
{
	constexpr float Spacing = 8.0f;
	constexpr float GroupSpacing = 14.0f;
}

void UWPSampleOverviewWidget::Setup(const FText& Title, const FText& Description, const FText& StateTitle, float StateHeight, bool bShowMessages)
{
	TitleText->SetText(Title);
	DescriptionText->SetText(Description);
	StateTitleText->SetText(StateTitle);
	StateSize->SetHeightOverride(StateHeight);
	StateText->SetText(FText::GetEmpty());
	MessagesText->SetText(FText::GetEmpty());
	MessagesPanel->SetVisibility(bShowMessages ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}

void UWPSampleOverviewWidget::AddGroup(const FText& Title)
{
	UTextBlock* TitleBlock = WidgetTree->ConstructWidget<UTextBlock>();
	TitleBlock->SetText(Title.ToUpper());
	TitleBlock->SetFont(GroupFont);
	TitleBlock->SetColorAndOpacity(GroupColor);
	ControlsBox->AddChildToVerticalBox(TitleBlock)->SetPadding(FMargin(0.0f, GroupSpacing, 0.0f, 0.0f));
	AddRow();
}

void UWPSampleOverviewWidget::AddRow()
{
	CurrentRow = WidgetTree->ConstructWidget<UHorizontalBox>();
	ControlsBox->AddChildToVerticalBox(CurrentRow)->SetPadding(FMargin(0.0f, Spacing, 0.0f, 0.0f));
}

UWPSampleButton* UWPSampleOverviewWidget::AddButton(const FText& Label, const FSimpleDelegate& OnClicked, EWPSampleButtonStyle Style)
{
	UWPSampleButton* Button = CreateWidget<UWPSampleButton>(this, ButtonClass);
	Button->Setup(Label, Style, OnClicked);

	const bool bIsFirst = CurrentRow->GetChildrenCount() == 0;
	UHorizontalBoxSlot* ButtonSlot = CurrentRow->AddChildToHorizontalBox(Button);
	ButtonSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	ButtonSlot->SetPadding(FMargin(bIsFirst ? 0.0f : Spacing, 0.0f, 0.0f, 0.0f));
	return Button;
}

void UWPSampleOverviewWidget::SetState(const FString& State)
{
	StateText->SetText(FText::FromString(State));
}

void UWPSampleOverviewWidget::AddMessage(const FString& Message)
{
	Messages.Add(Message);
	if (Messages.Num() > MaxMessages)
	{
		Messages.RemoveAt(0);
	}
	MessagesText->SetText(FText::FromString(FString::Join(Messages, TEXT("\n"))));
}
