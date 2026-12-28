// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Detection/WPSentryTurret.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Detection/WPObjectDetectorComponent.h"
#include "Detection/WPOrientationDetectionStrategy.h"
#include "GameFramework/RotatingMovementComponent.h"

AWPPatrolDrone::AWPPatrolDrone()
{
	Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Body"));
	Body->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SetRootComponent(Body);

	AlertLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("AlertLight"));
	AlertLight->SetupAttachment(Body);
	AlertLight->SetIntensityUnits(ELightUnits::Candelas);
	AlertLight->SetVisibility(false);

	Movement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("Movement"));
}

void AWPPatrolDrone::OnDetected_Implementation()
{
	AlertLight->SetVisibility(true);
}

void AWPPatrolDrone::OnLostDetection_Implementation()
{
	AlertLight->SetVisibility(false);
}

AWPSentryTurret::AWPSentryTurret()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	Detector = CreateDefaultSubobject<UWPObjectDetectorComponent>(TEXT("Detector"));
	Detector->Strategy = CreateDefaultSubobject<UWPOrientationDetectionStrategy>(TEXT("Strategy"));
}

void AWPSentryTurret::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (const AActor* Target = FindNearestTarget())
	{
		const FRotator Goal(0.0, (Target->GetActorLocation() - GetActorLocation()).Rotation().Yaw, 0.0);
		SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(), Goal, DeltaSeconds, FollowSpeed));
	}
	else
	{
		AddActorWorldRotation(FRotator(0.0, SweepSpeed * DeltaSeconds, 0.0));
	}
}

int32 AWPSentryTurret::GetNumTargets() const
{
	return Detector->GetDetectedActors().Num();
}

const AActor* AWPSentryTurret::FindNearestTarget() const
{
	const AActor* Nearest = nullptr;
	double NearestDistance = TNumericLimits<double>::Max();
	for (const AActor* Actor : Detector->GetDetectedActors())
	{
		const double Distance = FVector::DistSquared(GetActorLocation(), Actor->GetActorLocation());
		if (Distance < NearestDistance)
		{
			Nearest = Actor;
			NearestDistance = Distance;
		}
	}
	return Nearest;
}

void AWPSentryTurretDemo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const int32 NumTargets = Turret->GetNumTargets();
	SetBanner(NumTargets == 0 ? FString(TEXT("SEARCHING")) : FString::Printf(TEXT("TARGETS  %d"), NumTargets));
}
