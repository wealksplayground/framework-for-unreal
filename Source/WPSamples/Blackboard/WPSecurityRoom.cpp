// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Blackboard/WPSecurityRoom.h"
#include "Blackboard/WPBlackboardSubsystem.h"
#include "Components/CapsuleComponent.h"
#include "Components/LightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/PointLight.h"
#include "Engine/World.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "TimerManager.h"

UE_DEFINE_GAMEPLAY_TAG(TAG_Samples_LastKnownPosition, "Samples.Blackboard.LastKnownPosition");

AWPIntruder::AWPIntruder()
{
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->InitCapsuleSize(35.0f, 80.0f);
	Capsule->SetCollisionProfileName(TEXT("Pawn"));
	SetRootComponent(Capsule);

	Movement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Movement"));
	Movement->MaxSpeed = 450.0f;
}

void AWPIntruder::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const FVector2D Input = GetMoveInput();
	AddMovementInput(FVector(Input.Y, Input.X, 0.0));

	FVector Location = GetActorLocation();
	Location.X = FMath::Clamp(Location.X, -Limits.X, Limits.X);
	Location.Y = FMath::Clamp(Location.Y, -Limits.Y, Limits.Y);
	SetActorLocation(Location);
}

AWPSecurityCamera::AWPSecurityCamera()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	Head->SetupAttachment(RootComponent);

	Zone = CreateDefaultSubobject<USphereComponent>(TEXT("Zone"));
	Zone->SetupAttachment(RootComponent);
	Zone->SetSphereRadius(350.0f);
	Zone->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
}

void AWPSecurityCamera::BeginPlay()
{
	Super::BeginPlay();
	Zone->OnComponentBeginOverlap.AddDynamic(this, &AWPSecurityCamera::HandleZoneBeginOverlap);
	Zone->OnComponentEndOverlap.AddDynamic(this, &AWPSecurityCamera::HandleZoneEndOverlap);
}

void AWPSecurityCamera::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ForgetIntruder();
	Super::EndPlay(EndPlayReason);
}

void AWPSecurityCamera::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (const AActor* Seen = Intruder.Get())
	{
		Head->SetWorldRotation((Seen->GetActorLocation() - Head->GetComponentLocation()).Rotation());
		GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>()->SetVector(TAG_Samples_LastKnownPosition, Seen->GetActorLocation());
	}
}

void AWPSecurityCamera::HandleZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Intruder = OtherActor;
	GetWorldTimerManager().ClearTimer(MemoryTimer);
}

void AWPSecurityCamera::HandleZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
	Intruder.Reset();
	GetWorldTimerManager().SetTimer(MemoryTimer, this, &AWPSecurityCamera::ForgetIntruder, MemoryDuration);
}

void AWPSecurityCamera::ForgetIntruder()
{
	GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>()->Remove(TAG_Samples_LastKnownPosition);
}

AWPGuardDrone::AWPGuardDrone()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AWPGuardDrone::BeginPlay()
{
	Super::BeginPlay();
	BaseLocation = GetActorLocation();
}

void AWPGuardDrone::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	FVector Destination;
	if (GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>()->TryGetVector(TAG_Samples_LastKnownPosition, Destination))
	{
		// The drones fly at their own height, whatever the one of the intruder is.
		Destination = FVector(Destination.X, Destination.Y, 0.0) + FormationOffset;
	}
	else
	{
		Destination = BaseLocation;
	}

	const FVector Direction = Destination - GetActorLocation();
	SetActorLocation(FMath::VInterpConstantTo(GetActorLocation(), Destination, DeltaSeconds, Speed));
	if (Direction.SizeSquared2D() > 100.0)
	{
		SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(), FRotator(0.0, Direction.Rotation().Yaw, 0.0), DeltaSeconds, 360.0f));
	}
}

void AWPSecurityRoomDemo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	FVector Position;
	const bool bAlert = GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>()->TryGetVector(TAG_Samples_LastKnownPosition, Position);
	AlertLight->GetLightComponent()->SetVisibility(bAlert && FMath::Fmod(GetWorld()->GetTimeSeconds(), 0.6) < 0.4);
	SetBanner(bAlert ? FString::Printf(TEXT("INTRUDER AT %.0f, %.0f"), Position.X / 100.0, Position.Y / 100.0) : FString(TEXT("ALL CLEAR")));
}
