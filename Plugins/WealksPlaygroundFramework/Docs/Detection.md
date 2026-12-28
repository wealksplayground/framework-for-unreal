# Detection

Finds the actors that matter at each moment: the one that the player looks at, the one under the cursor, or those that are
near or in front of another. It tells each actor when it is found and when it is lost.

**Use it** for interactions, highlighted objects, pickups or what an enemy sees.

**Do not use it** when a collision is enough, such as a door that opens when somebody steps in front of it: an overlap is
cheaper. For enemies that also hear or remember, use the AI Perception of the engine.

---

## How it works

1. The actor that searches has a `UWPObjectDetectorComponent`, with a **Strategy** that says how it searches.
2. The actors that can be found implement the interface `IWPDetectable`.
3. The component calls `OnDetected` and `OnLostDetection` on them, once each time.

### Strategies

| Strategy | What it finds | Properties |
|---|---|---|
| **Camera** | What is in the center of the screen | `Distance` 1000 cm. `bSingleHit`: only the first actor, or all of them in a line |
| **Cursor** | What is under the mouse | `bTraceComplex`: uses the triangles of the model instead of its collision |
| **Position** | What is near | `Radius`, `MaxDistanceXY` and `MaxDistanceZ`, 500 cm each |
| **Orientation** | What is near and in front | Those of Position and `FOV`, 90° |

To search in another way, create a Blueprint with **WP Detection Strategy** as its parent, or a C++ class that derives
from `UWPDetectionStrategy`, and override its function `DetectObjects`. In the Blueprint, connect **Detector** to the
**World Context Object** of the nodes that ask for it.

---

## Properties

In `UWPObjectDetectorComponent`, in the category **WP > Detection**:

| Property | By default | What it does |
|---|---|---|
| `Strategy` | None | How it searches. Without one, it finds nothing |
| `DetectionChannel` | Visibility | Collision channel of the search |
| `bUpdateOnTick` | Yes | Searches in every frame. Without it, call `UpdateDetection` when you need to |

| Function or event | What it does |
|---|---|
| `UpdateDetection` | Searches now |
| `ClearDetection` | Forgets all the actors, and tells them |
| `GetDetectedActors` | The actors that are found now |
| `OnActorDetected`, `OnActorLost` | The same notices as those of the interface, for whoever has the component |

- An actor needs a collision that answers to the channel, blocking or overlapping it. With **Camera** and only the first
  actor, and with **Cursor**, it has to block it.
- Position and Orientation measure the distance to the location of the actor, not to its surface.
- Do not call `UpdateDetection` or `ClearDetection` from one of the notices: some could be repeated.

---

## Example: a lamp that turns on when you look at it

### In Blueprint

1. In your character, add the component **WPObject Detector** and choose **Camera** in its **Strategy**.
2. Create a Blueprint **Actor** called `BP_Lamp`, with a **Cube** and a **Point Light** at `0, 0, 100`. Untick **Visible** in
   the light.
3. In **Class Settings**, in **Implemented Interfaces**, add **WPDetectable**.
4. In **My Blueprint > Interfaces**, open **Can be Detected** and tick its **Return Value**.
5. In the event graph, add **Event On Detected** and connect it to **Set Visibility** of the light, with **New Visibility**
   ticked.
6. Add **Event On Lost Detection** and connect it to another **Set Visibility** of the light, without ticking it.

Put a lamp in the level and look at it.

### In C++

```cpp
// Lamp.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Detection/WPDetectable.h"
#include "Lamp.generated.h"

class UPointLightComponent;
class UStaticMeshComponent;

/** Turns on while it is detected. Choose its model in a Blueprint or in the level. */
UCLASS()
class ALamp : public AActor, public IWPDetectable
{
	GENERATED_BODY()

public:
	ALamp();

	virtual bool CanBeDetected_Implementation() const override;
	virtual void OnDetected_Implementation() override;
	virtual void OnLostDetection_Implementation() override;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Lamp")
	TObjectPtr<UStaticMeshComponent> Model;

	UPROPERTY(VisibleAnywhere, Category = "Lamp")
	TObjectPtr<UPointLightComponent> Light;
};
```

```cpp
// Lamp.cpp
#include "Lamp.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"

ALamp::ALamp()
{
	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Model"));
	SetRootComponent(Model);

	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetupAttachment(Model);
	Light->SetRelativeLocation(FVector(0.0, 0.0, 100.0));
	Light->SetVisibility(false);
}

bool ALamp::CanBeDetected_Implementation() const
{
	return true;
}

void ALamp::OnDetected_Implementation()
{
	Light->SetVisibility(true);
}

void ALamp::OnLostDetection_Implementation()
{
	Light->SetVisibility(false);
}
```

The detector can also be added in C++, in the constructor of the character:

```cpp
// LampFinder.h
#pragma once

#include "CoreMinimal.h"
#include "Character/WPCharacterBase.h"
#include "LampFinder.generated.h"

class UWPObjectDetectorComponent;

/** Character that detects what it looks at. */
UCLASS(Abstract)
class ALampFinder : public AWPCharacterBase
{
	GENERATED_BODY()

public:
	ALampFinder(const FObjectInitializer& ObjectInitializer);

protected:
	UPROPERTY(VisibleAnywhere, Category = "Detection")
	TObjectPtr<UWPObjectDetectorComponent> Detector;
};
```

```cpp
// LampFinder.cpp
#include "LampFinder.h"
#include "Detection/WPCameraDetectionStrategy.h"
#include "Detection/WPObjectDetectorComponent.h"

ALampFinder::ALampFinder(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	UWPCameraDetectionStrategy* Strategy = CreateDefaultSubobject<UWPCameraDetectionStrategy>(TEXT("Strategy"));
	Strategy->Distance = 500.0f;

	Detector = CreateDefaultSubobject<UWPObjectDetectorComponent>(TEXT("Detector"));
	Detector->Strategy = Strategy;
}
```

Create a Blueprint from this character to choose its input, as in [Getting started](GettingStarted.md#4-the-same-in-c).
