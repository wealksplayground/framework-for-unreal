// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#include "Motion/WPMotionOverview.h"
#include "Components/SplineComponent.h"
#include "Components/TimelineComponent.h"
#include "Curves/CurveFloat.h"
#include "Engine/World.h"
#include "Components/InterpToMovementComponent.h"
#include "Motion/WPFollowTargetComponent.h"
#include "Motion/WPLookAtComponent.h"
#include "TimerManager.h"

AWPTimelineMotion::AWPTimelineMotion()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	Item = CreateDefaultSubobject<USceneComponent>(TEXT("Item"));
	Item->SetupAttachment(RootComponent);

	Path = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
	Path->SetupAttachment(RootComponent);

	Timeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("Timeline"));
}

void AWPTimelineMotion::BeginPlay()
{
	Super::BeginPlay();

	FOnTimelineFloat Progress;
	Progress.BindDynamic(this, &AWPTimelineMotion::HandleProgress);
	Timeline->AddInterpFloat(Curve, Progress);

	FOnTimelineEvent Finished;
	Finished.BindDynamic(this, &AWPTimelineMotion::HandleFinished);
	Timeline->SetTimelineFinishedFunc(Finished);

	// The curve lasts one second, so the play rate sets the duration. The end starts the next lap to notify each one.
	Timeline->SetPlayRate(1.0f / Duration);
	Timeline->PlayFromStart();
}

void AWPTimelineMotion::HandleProgress(float Alpha)
{
	if (bFollowPath)
	{
		const float Distance = Alpha * Path->GetSplineLength();
		Item->SetWorldLocationAndRotation(Path->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World),
			Path->GetRotationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World));
	}
	else
	{
		Item->SetRelativeRotation(FinalRotation * Alpha);
	}
	Item->SetRelativeScale3D(FVector(FMath::Lerp(1.0f, FinalScale, Alpha)));
}

void AWPTimelineMotion::HandleFinished()
{
	OnFinished.ExecuteIfBound();
	if (bLoop)
	{
		Timeline->PlayFromStart();
	}
}

void AWPMotionOverview::BeginPlay()
{
	ActiveFamilies.SetNum(Families.Num());
	Super::BeginPlay();
	Toggle(0);
}

void AWPMotionOverview::BuildControls(UWPSampleOverviewWidget& Controls)
{
	const auto AddFamilies = [this, &Controls](const FText& GroupTitle, bool bFramework)
	{
		Controls.AddGroup(GroupTitle);
		int32 Count = 0;
		for (int32 Family = 0; Family < Families.Num(); ++Family)
		{
			if (Families[Family].bFramework == bFramework)
			{
				if (Count > 0 && Count % 2 == 0)
				{
					Controls.AddRow();
				}
				ActiveFamilies[Family].Button = Controls.AddButton(Families[Family].Title, FSimpleDelegate::CreateUObject(this, &AWPMotionOverview::Toggle, Family));
				++Count;
			}
		}
	};

	AddFamilies(INVTEXT("Components of the framework"), true);
	AddFamilies(INVTEXT("Components of the engine"), false);
}

FString AWPMotionOverview::GetState() const
{
	return FString::Join(Events, TEXT("\n"));
}

void AWPMotionOverview::Toggle(int32 Family)
{
	FActiveFamily& Active = ActiveFamilies[Family];
	Active.bVisible = !Active.bVisible;
	Active.Button->SetHighlighted(Active.bVisible);

	const float Interval = Families[Family].RestartInterval;
	if (Active.bVisible)
	{
		Show(Family);
		if (Interval > 0.0f)
		{
			GetWorldTimerManager().SetTimer(Active.RestartTimer, FTimerDelegate::CreateUObject(this, &AWPMotionOverview::Show, Family), Interval, true);
		}
	}
	else
	{
		Hide(Family);
		GetWorldTimerManager().ClearTimer(Active.RestartTimer);
	}
}

void AWPMotionOverview::Show(int32 Family)
{
	// The components keep the initial pose when the actor begins to play, so each time the actors are new.
	Hide(Family);
	TArray<TWeakObjectPtr<AActor>>& Actors = ActiveFamilies[Family].Actors;
	for (const FWPMotionExhibit& Exhibit : Families[Family].Exhibits)
	{
		const FTransform Place(Exhibit.Stand->GetActorLocation() + Exhibit.ActorOffset);
		const FTransform CompanionPlace(Exhibit.Stand->GetActorLocation() + Exhibit.CompanionOffset);
		AActor* Companion = Exhibit.CompanionClass ? GetWorld()->SpawnActor<AActor>(Exhibit.CompanionClass, CompanionPlace) : nullptr;
		if (Companion)
		{
			Actors.Add(Companion);
		}

		// The target has to be set before the actor begins to play.
		AActor* Actor = GetWorld()->SpawnActorDeferred<AActor>(Exhibit.ActorClass, Place);
		if (UWPFollowTargetComponent* FollowTarget = Actor->FindComponentByClass<UWPFollowTargetComponent>())
		{
			FollowTarget->Target = Companion;
		}
		if (UWPLookAtComponent* LookAt = Actor->FindComponentByClass<UWPLookAtComponent>())
		{
			LookAt->Target = Companion;
		}
		Actor->FinishSpawning(Place);
		Actors.Add(Actor);
		Subscribe(*Actor);
	}
}

void AWPMotionOverview::Hide(int32 Family)
{
	for (const TWeakObjectPtr<AActor>& Actor : ActiveFamilies[Family].Actors)
	{
		if (Actor.IsValid())
		{
			Actor->Destroy();
		}
	}
	ActiveFamilies[Family].Actors.Reset();
}

void AWPMotionOverview::Subscribe(AActor& Actor)
{
	if (UInterpToMovementComponent* InterpTo = Actor.FindComponentByClass<UInterpToMovementComponent>())
	{
		InterpTo->OnInterpToStop.AddDynamic(this, &AWPMotionOverview::HandleInterpToStop);
		InterpTo->OnInterpToReverse.AddDynamic(this, &AWPMotionOverview::HandleInterpToReverse);
		InterpTo->OnResetDelegate.AddDynamic(this, &AWPMotionOverview::HandleInterpToReset);
	}
	if (AWPTimelineMotion* Motion = Cast<AWPTimelineMotion>(&Actor))
	{
		FString Name = Actor.GetClass()->GetName();
		Name.RemoveFromStart(TEXT("BP_"));
		Name.RemoveFromEnd(TEXT("_C"));
		Motion->OnFinished = FSimpleDelegate::CreateUObject(this, &AWPMotionOverview::AddEvent, FString::Printf(TEXT("%s: finished"), *Name));
	}
}

void AWPMotionOverview::AddEvent(FString Event)
{
	Events.Add(MoveTemp(Event));
	if (Events.Num() > MaxEvents)
	{
		Events.RemoveAt(0);
	}
}

void AWPMotionOverview::HandleInterpToStop(const FHitResult& ImpactResult, float Time)
{
	AddEvent(TEXT("InterpToMovement: OnInterpToStop"));
}

void AWPMotionOverview::HandleInterpToReverse(const FHitResult& ImpactResult, float Time)
{
	AddEvent(TEXT("InterpToMovement: OnInterpToReverse"));
}

void AWPMotionOverview::HandleInterpToReset(const FHitResult& ImpactResult, float Time)
{
	AddEvent(TEXT("InterpToMovement: OnResetDelegate"));
}
