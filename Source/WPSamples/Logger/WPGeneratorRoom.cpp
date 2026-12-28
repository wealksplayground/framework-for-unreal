// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Logger/WPGeneratorRoom.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/PointLightComponent.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Logger/WPLoggerSubsystem.h"
#include "Shared/WPSampleButton.h"

DEFINE_LOG_CATEGORY_STATIC(LogWPGenerator, Log, All);

namespace
{
	// The name is also written as text, because a game packaged in Shipping does not have the category.
	constexpr const TCHAR* GeneratorCategory = TEXT("LogWPGenerator");
}

AWPOverheatingGenerator::AWPOverheatingGenerator()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Body = CreateDefaultSubobject<USceneComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);

	AlarmLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("AlarmLight"));
	AlarmLight->SetupAttachment(RootComponent);
}

void AWPOverheatingGenerator::BeginPlay()
{
	Super::BeginPlay();
	Temperature = RoomTemperature;
	StartGenerator();
}

void AWPOverheatingGenerator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Temperature = FMath::FInterpConstantTo(Temperature, bRunning ? MaxTemperature : RoomTemperature, DeltaSeconds, HeatingSpeed);
	if (bRunning)
	{
		CheckTemperature();
	}

	const float Shake = bRunning ? FMath::Sin(GetWorld()->GetTimeSeconds() * 60.0f) * Temperature / MaxTemperature : 0.0f;
	Body->SetRelativeRotation(FRotator(0.0f, 0.0f, Shake));
}

void AWPOverheatingGenerator::StartGenerator()
{
	if (!bRunning)
	{
		bRunning = true;
		SetWarned(false);
		UE_LOG(LogWPGenerator, Log, TEXT("Generator started at %.0f °C"), Temperature);
	}
}

void AWPOverheatingGenerator::CoolDown()
{
	if (bRunning)
	{
		Temperature = RoomTemperature;
		SetWarned(false);
		UE_LOG(LogWPGenerator, Log, TEXT("The operator cooled the generator down"));
	}
}

void AWPOverheatingGenerator::CheckTemperature()
{
	if (!bWarned && Temperature >= WarningTemperature)
	{
		SetWarned(true);
		UE_LOG(LogWPGenerator, Warning, TEXT("High temperature: %.0f °C"), Temperature);
	}
	if (Temperature >= MaxTemperature)
	{
		bRunning = false;
		UE_LOG(LogWPGenerator, Error, TEXT("Emergency stop: the generator is too hot"));
	}
}

void AWPOverheatingGenerator::SetWarned(bool bNewWarned)
{
	bWarned = bNewWarned;
	AlarmLight->SetVisibility(bNewWarned);
}

void UWPLogViewerWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	const auto AddButton = [this](const FText& Label, void (UWPLogViewerWidget::*Function)(), EWPSampleButtonStyle Style)
	{
		UWPSampleButton* Button = CreateWidget<UWPSampleButton>(this, ButtonClass);
		Button->Setup(Label, Style, FSimpleDelegate::CreateUObject(this, Function));
		UHorizontalBoxSlot* ButtonSlot = ButtonsBox->AddChildToHorizontalBox(Button);
		ButtonSlot->SetPadding(FMargin(5.0f, 0.0f));
		ButtonSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	};
	AddButton(INVTEXT("Previous"), &UWPLogViewerWidget::ShowPrevious, EWPSampleButtonStyle::Secondary);
	AddButton(INVTEXT("Next"), &UWPLogViewerWidget::ShowNext, EWPSampleButtonStyle::Secondary);
	AddButton(INVTEXT("Close"), &UWPLogViewerWidget::Close, EWPSampleButtonStyle::Primary);
	Close();
}

void UWPLogViewerWidget::Open()
{
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	UWPLoggerSubsystem* Logger = GetLogger();
	if (!Logger)
	{
		SessionText->SetText(INVTEXT("The logger is off"));
		LinesBox->ClearChildren();
		AddLine(TEXT("Switch it on in Project Settings > Wealk's Playground > WP Project and play again."), LineColor);
		return;
	}

	// The messages of this session may still be in memory, so they are written first.
	Logger->Flush();
	Sessions = Logger->GetSessions();
	Sessions.Sort();
	ShowSession(Sessions.Num() - 1);
}

void UWPLogViewerWidget::Close()
{
	SetVisibility(ESlateVisibility::Collapsed);
}

void UWPLogViewerWidget::ShowPrevious()
{
	ShowSession(FMath::Max(SessionIndex - 1, 0));
}

void UWPLogViewerWidget::ShowNext()
{
	ShowSession(FMath::Min(SessionIndex + 1, Sessions.Num() - 1));
}

void UWPLogViewerWidget::ShowSession(int32 Index)
{
	const UWPLoggerSubsystem* Logger = GetLogger();
	if (!Logger || !Sessions.IsValidIndex(Index))
	{
		return;
	}

	SessionIndex = Index;
	SessionText->SetText(FText::FromString(FString::Printf(TEXT("Session %d of %d"), Index + 1, Sessions.Num())));

	// A session has the messages of the whole game, and the terminal only shows the ones of the generator.
	TArray<FWPLogMessage> Messages = Logger->GetSession(Sessions[Index]);
	Messages.RemoveAll([](const FWPLogMessage& Message) { return Message.Category != GeneratorCategory; });

	LinesBox->ClearChildren();
	if (Messages.IsEmpty())
	{
		AddLine(TEXT("The generator did not work in this session"), LineColor);
	}
	for (int32 Line = FMath::Max(Messages.Num() - MaxLines, 0); Line < Messages.Num(); ++Line)
	{
		const FWPLogMessage& Message = Messages[Line];
		AddLine(FString::Printf(TEXT("%s  %s"), *Message.Timestamp.ToString(TEXT("%H:%M:%S")), *Message.Message), Message.Level >= EWPLogLevel::Warning ? WarningColor : LineColor);
	}
}

void UWPLogViewerWidget::AddLine(const FString& Line, const FLinearColor& Color)
{
	UTextBlock* Text = NewObject<UTextBlock>(this);
	Text->SetText(FText::FromString(Line));
	Text->SetFont(LineFont);
	Text->SetColorAndOpacity(Color);
	Text->SetAutoWrapText(true);
	LinesBox->AddChildToVerticalBox(Text)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 9.0f));
}

UWPLoggerSubsystem* UWPLogViewerWidget::GetLogger() const
{
	return GetGameInstance()->GetSubsystem<UWPLoggerSubsystem>();
}

void AWPGeneratorRoomDemo::BuildControls(UWPSampleDemoWidget& Controls)
{
	Viewer = CreateWidget<UWPLogViewerWidget>(GetWorld()->GetFirstPlayerController(), ViewerClass);
	Viewer->AddToViewport();

	Controls.AddButton(INVTEXT("Start"), FSimpleDelegate::CreateUObject(Generator.Get(), &AWPOverheatingGenerator::StartGenerator));
	Controls.AddButton(INVTEXT("Cool it down"), FSimpleDelegate::CreateUObject(Generator.Get(), &AWPOverheatingGenerator::CoolDown), EWPSampleButtonStyle::Primary);
	Controls.AddButton(INVTEXT("Open the log"), FSimpleDelegate::CreateUObject(Viewer.Get(), &UWPLogViewerWidget::Open), EWPSampleButtonStyle::Dark);
}

void AWPGeneratorRoomDemo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	SetBanner(FString::Printf(TEXT("%.0f °C%s"), Generator->GetTemperature(), Generator->IsRunning() ? TEXT("") : TEXT("  ·  STOPPED")));
}
