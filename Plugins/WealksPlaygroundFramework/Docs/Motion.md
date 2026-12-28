# Motion

Four components that move the actor that has them, without writing code: one makes it oscillate, another wander, another
follow a target and another look at it.

**Use it** for platforms, pickups that float, drones that follow you or turrets that aim.

**Do not use it** for what the engine already does: to spin all the time, **Rotating Movement**; to go between several
points, **Interp to Movement**; and for the camera of a character, the lag of its **Spring Arm**.
[Coming from Unity](ComingFromUnity.md#transformations) has the whole list.

---

## Components

All of them move the root of the actor, so its **Mobility** has to be **Movable**. Their properties are in the category
**WP > Motion**.

### WPSinusoidal

`UWPSinusoidalComponent` takes the actor from one side to the other around its initial place, following a sine wave.

| Property | By default | What it does |
|---|---|---|
| `Channel` | Position | What oscillates: the position, the rotation or the scale |
| `Direction` | Up | In which direction |
| `Speed` | 180 °/s | How fast it goes. With 360, once per second |
| `Amplitude` | 50 | How far it goes: in centimeters, in degrees or in units of scale. For the scale, try 0.1 |
| `bOneSided` | No | It only goes to one side of its initial place |

It keeps the initial place when the game starts. `Direction` and that place are not read again later.

### WPWander

`UWPWanderComponent` goes to random points near its initial place, one after another.

| Property | By default | What it does |
|---|---|---|
| `Radius` | 50 cm | How far it goes |
| `Speed` | 50 cm/s | How fast it goes |
| `FrozenAxes` | None | Axes that do not move |

`Deactivate` stops it and takes the actor back to its place. `Activate` starts again.

### WPFollow Target

`UWPFollowTargetComponent` follows another actor smoothly.

| Property | By default | What it does |
|---|---|---|
| `Target` | None | Who it follows. Without a target, it does not move |
| `Offset` | 0, 0, 0 | Distance that it keeps, in the axes of the world |
| `InterpSpeed` | 5 | How soon it follows: more is sooner, and 0 goes at once |

### WPLook at

`UWPLookAtComponent` turns towards another actor smoothly.

| Property | By default | What it does |
|---|---|---|
| `Target` | None | Who it looks at. Without a target, it does not turn |
| `FrozenAxes` | None | Axes that do not turn: X is the roll, Y the pitch and Z the yaw. At least one has to be free |
| `RotationSpeed` | 5 | How soon it turns: more is sooner, and 0 turns at once |

---

## Example: a coin that floats and a drone that follows the player

### In Blueprint

The coin:

1. Create a Blueprint **Actor** with a **Cylinder**, with **Scale** `0.5, 0.5, 0.05`.
2. Add **WPSinusoidal**, with **Amplitude** `20`.
3. Add **Rotating Movement**, which is from the engine and turns it.

The drone:

1. Create a Blueprint **Actor** with a **Cube**, with **Scale** `0.3, 0.3, 0.3` and **Collision Presets** in **NoCollision**.
2. Add **WPFollow Target**, with `-100, 0, 150` in **Offset**, and **WPLook at**.
3. In **Event BeginPlay**, set the **Target** of both to **Get Player Pawn**.

### In C++

```cpp
// FloatingCoin.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FloatingCoin.generated.h"

class URotatingMovementComponent;
class UStaticMeshComponent;
class UWPSinusoidalComponent;

/** Goes up and down while it turns. Choose its model in a Blueprint or in the level. */
UCLASS()
class AFloatingCoin : public AActor
{
	GENERATED_BODY()

public:
	AFloatingCoin();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<UStaticMeshComponent> Model;

	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<UWPSinusoidalComponent> Floating;

	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<URotatingMovementComponent> Turning;
};
```

```cpp
// FloatingCoin.cpp
#include "FloatingCoin.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Motion/WPSinusoidalComponent.h"

AFloatingCoin::AFloatingCoin()
{
	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Model"));
	SetRootComponent(Model);

	Floating = CreateDefaultSubobject<UWPSinusoidalComponent>(TEXT("Floating"));
	Floating->Amplitude = 20.0f;

	Turning = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("Turning"));
}
```

```cpp
// Drone.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Drone.generated.h"

class UStaticMeshComponent;
class UWPFollowTargetComponent;
class UWPLookAtComponent;

/** Flies near the player and looks at them. Choose its model in a Blueprint or in the level. */
UCLASS()
class ADrone : public AActor
{
	GENERATED_BODY()

public:
	ADrone();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Drone")
	TObjectPtr<UStaticMeshComponent> Model;

	UPROPERTY(VisibleAnywhere, Category = "Drone")
	TObjectPtr<UWPFollowTargetComponent> Follow;

	UPROPERTY(VisibleAnywhere, Category = "Drone")
	TObjectPtr<UWPLookAtComponent> LookAt;
};
```

```cpp
// Drone.cpp
#include "Drone.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Motion/WPFollowTargetComponent.h"
#include "Motion/WPLookAtComponent.h"

ADrone::ADrone()
{
	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Model"));
	Model->SetCollisionProfileName(TEXT("NoCollision"));
	SetRootComponent(Model);

	Follow = CreateDefaultSubobject<UWPFollowTargetComponent>(TEXT("Follow"));
	Follow->Offset = FVector(-100.0, 0.0, 150.0);

	LookAt = CreateDefaultSubobject<UWPLookAtComponent>(TEXT("LookAt"));
}

void ADrone::BeginPlay()
{
	Super::BeginPlay();

	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	Follow->Target = Player;
	LookAt->Target = Player;
}
```
