// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Signals/WPLockdown.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

UE_DEFINE_GAMEPLAY_TAG(TAG_Samples_AlarmRaised, "Samples.Signals.AlarmRaised");
UE_DEFINE_GAMEPLAY_TAG(TAG_Samples_AlarmCleared, "Samples.Signals.AlarmCleared");

AWPAlarmLever::AWPAlarmLever()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	ClickArea = CreateDefaultSubobject<UBoxComponent>(TEXT("ClickArea"));
	ClickArea->SetupAttachment(RootComponent);
	ClickArea->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	Handle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Handle"));
	Handle->SetupAttachment(RootComponent);
}

void AWPAlarmLever::BeginPlay()
{
	Super::BeginPlay();
	OnClicked.AddDynamic(this, &AWPAlarmLever::HandleClicked);
}

void AWPAlarmLever::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const FRotator Target(bRaised ? -PulledAngle : PulledAngle, 0.0, 0.0);
	Handle->SetRelativeRotation(FMath::RInterpConstantTo(Handle->GetRelativeRotation(), Target, DeltaSeconds, 360.0f));
}

void AWPAlarmLever::HandleClicked(AActor* TouchedActor, FKey ButtonPressed)
{
	bRaised = !bRaised;
	GetGameInstance()->GetSubsystem<UWPSignalSubsystem>()->Broadcast(bRaised ? TAG_Samples_AlarmRaised : TAG_Samples_AlarmCleared);
}

AWPAlarmDevice::AWPAlarmDevice()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AWPAlarmDevice::BeginPlay()
{
	Super::BeginPlay();

	UWPSignalSubsystem* Signals = GetGameInstance()->GetSubsystem<UWPSignalSubsystem>();
	FWPSignalDelegate Raised;
	Raised.BindDynamic(this, &AWPAlarmDevice::HandleAlarmRaised);
	RaisedHandle = Signals->Subscribe(TAG_Samples_AlarmRaised, Raised);

	FWPSignalDelegate Cleared;
	Cleared.BindDynamic(this, &AWPAlarmDevice::HandleAlarmCleared);
	ClearedHandle = Signals->Subscribe(TAG_Samples_AlarmCleared, Cleared);
}

void AWPAlarmDevice::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UWPSignalSubsystem* Signals = GetGameInstance()->GetSubsystem<UWPSignalSubsystem>();
	Signals->Unsubscribe(RaisedHandle);
	Signals->Unsubscribe(ClearedHandle);
	Super::EndPlay(EndPlayReason);
}

void AWPAlarmDevice::HandleAlarmRaised()
{
	bAlarmRaised = true;
}

void AWPAlarmDevice::HandleAlarmCleared()
{
	bAlarmRaised = false;
}

AWPAlarmGate::AWPAlarmGate()
{
	Curtain = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Curtain"));
	Curtain->SetupAttachment(RootComponent);
}

void AWPAlarmGate::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	FVector Scale = Curtain->GetRelativeScale3D();
	Scale.Z = FMath::FInterpConstantTo(Scale.Z, IsAlarmRaised() ? 1.0f : OpenScale, DeltaSeconds, Speed);
	Curtain->SetRelativeScale3D(Scale);
}

AWPAlarmBeacon::AWPAlarmBeacon()
{
	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetupAttachment(RootComponent);
	Light->SetIntensityUnits(ELightUnits::Candelas);
	Light->SetVisibility(false);
}

void AWPAlarmBeacon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Light->SetVisibility(IsAlarmRaised() && FMath::Fmod(GetWorld()->GetTimeSeconds(), 0.6) < 0.35);
}

AWPAlarmTurret::AWPAlarmTurret()
{
	Yoke = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Yoke"));
	Yoke->SetupAttachment(RootComponent);
}

void AWPAlarmTurret::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const double Angle = IsAlarmRaised() ? FMath::Sin(GetWorld()->GetTimeSeconds() * SweepSpeed) * SweepAngle : 0.0;
	Yoke->SetRelativeRotation(FMath::RInterpConstantTo(Yoke->GetRelativeRotation(), FRotator(0.0, Angle, 0.0), DeltaSeconds, 180.0f));
}

void AWPLockdownDemo::BeginPlay()
{
	Super::BeginPlay();
	HandleAlarmCleared();

	UWPSignalSubsystem* Signals = GetGameInstance()->GetSubsystem<UWPSignalSubsystem>();
	FWPSignalDelegate Raised;
	Raised.BindDynamic(this, &AWPLockdownDemo::HandleAlarmRaised);
	RaisedHandle = Signals->Subscribe(TAG_Samples_AlarmRaised, Raised);

	FWPSignalDelegate Cleared;
	Cleared.BindDynamic(this, &AWPLockdownDemo::HandleAlarmCleared);
	ClearedHandle = Signals->Subscribe(TAG_Samples_AlarmCleared, Cleared);
}

void AWPLockdownDemo::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UWPSignalSubsystem* Signals = GetGameInstance()->GetSubsystem<UWPSignalSubsystem>();
	Signals->Unsubscribe(RaisedHandle);
	Signals->Unsubscribe(ClearedHandle);
	Super::EndPlay(EndPlayReason);
}

void AWPLockdownDemo::HandleAlarmRaised()
{
	SetBanner(TEXT("LOCKDOWN"));
}

void AWPLockdownDemo::HandleAlarmCleared()
{
	SetBanner(TEXT("ALL CLEAR"));
}
