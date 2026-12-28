// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Motion/WPObstacleCourse.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "Components/InterpToMovementComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/GameplayStatics.h"

const FName AWPCourseRunner::TrapTag = TEXT("Trap");
const FName AWPCourseRunner::CoinTag = TEXT("Coin");

AWPSawTrap::AWPSawTrap()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Disc = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Disc"));
	Disc->SetupAttachment(RootComponent);

	Travel = CreateDefaultSubobject<UInterpToMovementComponent>(TEXT("Travel"));
	Travel->BehaviourType = EInterpToBehaviourType::PingPong;

	Spin = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("Spin"));
	Spin->SetUpdatedComponent(Disc);
}

AWPCourseRunner::AWPCourseRunner()
{
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->InitCapsuleSize(27.0f, 63.0f);
	Capsule->SetCollisionProfileName(TEXT("NoCollision"));
	SetRootComponent(Capsule);
}

void AWPCourseRunner::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
}

void AWPCourseRunner::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bFinished)
	{
		FVector Location = GetActorLocation();
		Location.Y = FMath::Max(Location.Y + GetMoveInput().X * Speed * DeltaSeconds, StartLocation.Y);
		SetActorLocation(Location);
		CheckOverlaps();
		bFinished = GetActorLocation().Y - StartLocation.Y >= FinishDistance;
	}
}

void AWPCourseRunner::CheckOverlaps()
{
	// A query with the exact shape of the models, because some traps only collide with their triangles.
	FCollisionQueryParams Params(SCENE_QUERY_STAT(WPCourseRunner), true, this);
	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByObjectType(Overlaps, GetActorLocation(), FQuat::Identity, FCollisionObjectQueryParams::AllObjects, Capsule->GetCollisionShape(), Params);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Actor = Overlap.GetActor();
		if (Actor && Actor->ActorHasTag(TrapTag))
		{
			ReturnToStart();
			return;
		}
		if (Actor && Actor->ActorHasTag(CoinTag) && !CollectedCoins.Contains(Actor))
		{
			Collect(*Actor);
		}
	}
}

void AWPCourseRunner::Collect(AActor& Coin)
{
	Coin.SetActorHiddenInGame(true);
	CollectedCoins.Add(&Coin);
}

void AWPCourseRunner::ReturnToStart()
{
	SetActorLocation(StartLocation);
	++NumAttempts;
	for (AActor* Coin : CollectedCoins)
	{
		Coin->SetActorHiddenInGame(false);
	}
	CollectedCoins.Reset();
}

void AWPObstacleCourseDemo::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Coins;
	UGameplayStatics::GetAllActorsWithTag(this, AWPCourseRunner::CoinTag, Coins);
	NumCoins = Coins.Num();
}

void AWPObstacleCourseDemo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	SetBanner(Runner->IsFinished() ? FString(TEXT("FINISH!"))
		: FString::Printf(TEXT("COINS  %d / %d     ATTEMPT  %d"), Runner->GetNumCollectedCoins(), NumCoins, Runner->GetNumAttempts()));
}
