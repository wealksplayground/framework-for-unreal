// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Shared/WPSampleLabel.h"
#include "Components/TextBlock.h"
#include "Components/WidgetComponent.h"

void UWPSampleLabelWidget::Setup(const FText& Text, const FLinearColor& Color, bool bBodyFont, float WrapWidth)
{
	LabelText->SetText(Text);
	LabelText->SetFont(bBodyFont ? BodyFont : TitleFont);
	LabelText->SetColorAndOpacity(Color);
	LabelText->SetJustification(bBodyFont ? ETextJustify::Left : ETextJustify::Center);
	LabelText->SetWrapTextAt(WrapWidth);
}

AWPSampleLabel::AWPSampleLabel()
{
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	WidgetComponent->SetDrawAtDesiredSize(true);
	WidgetComponent->SetBlendMode(EWidgetBlendMode::Transparent);
	WidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WidgetComponent->SetCastShadow(false);
	SetRootComponent(WidgetComponent);
}

void AWPSampleLabel::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	Refresh();
}

void AWPSampleLabel::BeginPlay()
{
	Super::BeginPlay();
	Refresh();
}

void AWPSampleLabel::SetText(const FText& NewText)
{
	if (!Text.EqualTo(NewText))
	{
		Text = NewText;
		Refresh();
	}
}

void AWPSampleLabel::Refresh()
{
	WidgetComponent->InitWidget();
	if (UWPSampleLabelWidget* Label = Cast<UWPSampleLabelWidget>(WidgetComponent->GetUserWidgetObject()))
	{
		Label->Setup(Text, Color, bBodyFont, WrapWidth);
	}
}
