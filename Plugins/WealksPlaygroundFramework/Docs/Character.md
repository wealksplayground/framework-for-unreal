# Character

A character that walks, sprints, crouches and jumps, with four cameras to choose from. It is built on `ACharacter` and its
movement component, so what you already know about them still applies.

**Use it** to start a game in first person, over the shoulder, in third person or top-down.

**Do not use it** for vehicles, or for a game where the character flies or swims most of the time.

---

## The four characters

They are in **Plugins > Wealk's Playground Framework > Blueprints**. They share the movement and only change the camera.

| Blueprint | Camera | The character turns |
|---|---|---|
| `BP_WPCharacter_FirstPerson` | In its eyes, with head-bob and breathing | With the view |
| `BP_WPCharacter_Shoulder` | 150 cm behind, over one shoulder. **Q** changes the shoulder | With the view |
| `BP_WPCharacter_ThirdPerson` | 400 cm behind. It can go back behind the character by itself | Towards where it walks |
| `BP_WPCharacter_TopDown` | Fixed, 900 cm away and looking 50° down | Towards where it walks |

None of them has a model: [Getting started](GettingStarted.md#3-change-the-camera) explains how to give them a body.

The last three hold the camera with a **Spring Arm**, a component of the engine. The distance, the collision and the
smoothing of the camera are there.

---

## Controls

| Action | Keyboard and mouse | Gamepad |
|---|---|---|
| Move | **W**, **A**, **S**, **D** | Left stick |
| Look | Mouse | Right stick |
| Jump, higher if you hold it | **Space** | Bottom button |
| Crouch, while you hold it | **Left Ctrl** | Right button |
| Sprint, while you hold it | **Left Shift** | Press the left stick |
| Change the shoulder | **Q** | |

They are in `IMC_Player`, in the folder **Inputs** of the plugin. To change the keys, copy `IMC_Player` to your project,
edit the copy and choose it in the **Default Mapping Context** of your character.

---

## Properties

### Movement

In the component **Character Movement**, in the category **WP > Movement**:

| Property | By default | What it does |
|---|---|---|
| `WalkSpeed` | 400 cm/s | Speed when it walks |
| `RunSpeed` | 650 cm/s | Speed when it sprints |
| `CrouchSpeed` | 200 cm/s | Speed when it is crouched |
| `GroundAcceleration` | 2048 cm/s² | How soon it reaches its speed |
| `GroundBraking` | 2048 cm/s² | How soon it stops |
| `JumpVelocity` | 450 cm/s | Force of the jump |
| `JumpHoldTime` | 0.2 s | How long the jump goes on rising while you hold the button |
| `AirControlAmount` | 0.35 | Control in the air, from 0 to 1 |
| `CrouchTransitionTime` | 0.2 s | How long the camera takes to go down and up |

Edit these and not the ones of the engine, such as `MaxWalkSpeed` or `JumpZVelocity`: when the game starts, they are
copied on top of them. During the game, a new `WalkSpeed` or `RunSpeed` is applied by the next call to `SetSprinting`. For
the others, change the property of the engine.

### View

In the character, in the category **WP > Look**:

| Property | By default | What it does |
|---|---|---|
| `LookSensitivity` | 1 | Multiplies the mouse and the stick |
| `bInvertLookY` | No | Inverts up and down |
| `MinLookPitch`, `MaxLookPitch` | −80°, 80° | How far it can look down and up |
| `bLimitLookYaw` | No | Limits also how far it can look to the sides |
| `MinLookYaw`, `MaxLookYaw` | −90°, 90° | Those limits, in the axes of the world |

The limits are applied when the player takes control of the character. Each Blueprint has its own angles.

### Functions and events

| Name | What it gives |
|---|---|
| `GetNormalizedSpeed` | The speed from 0 to 1, for animations and camera effects |
| `IsGrounded` | Whether it is on the ground |
| `GetWPCharacterMovement` | The movement component, with `SetSprinting`, `IsSprinting` and `GetCrouchProgress` |
| `OnJumpedEvent` | It has jumped |
| `OnCrouchProgress` | How crouched it is, from 0 to 1, while that changes |

### Components for the cameras

The four characters already have the one that they need. You can also add them to your own.

| Component | What it does |
|---|---|
| `UWPBreathingComponent` | Moves the camera a little when the character is still |
| `UWPShoulderSwapComponent` | Takes the camera to the other shoulder: `SwapShoulder`, `SetRightShoulder` |
| `UWPCameraRecenterComponent` | Takes the camera back behind the character when the player stops looking around. Switch it on with `bRecenter` |
| `UWPTopDownArmComponent` | Changes the distance and the angles of the camera smoothly: `SetArmLength`, `SetHorizontalAngle`, `SetVerticalAngle` |

---

## Example: mud that slows down

### In Blueprint

1. Create a Blueprint **Actor** called `BP_Mud`. Add a **Box Collision**, which notices who steps on it, with
   `200, 200, 50` in **Box Extent**, and a **Plane**, which is what you see, with **Location** `0, 0, 1`, **Scale**
   `4, 4, 1` and **Collision Presets** in **NoCollision**.
2. Select the box and add its event **On Component Begin Overlap**.
3. From **Other Actor**, add **Cast To WPCharacterBase**, and from the character, **Get WPCharacter Movement**.
4. From the movement, add **Set Walk Speed** and **Set Run Speed**, both with `150`.
5. Add **Set Sprinting**, with **Is Sprinting** of the same movement in **New Sprinting**. This applies the new speed.
6. Do the same in **On Component End Overlap**, with the normal speeds: `400` and `650`.

### In C++

```cpp
// Mud.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "Mud.generated.h"

/** Slows down the characters that step on it. */
UCLASS()
class AMud : public ATriggerBox
{
	GENERATED_BODY()

public:
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

	/** Part of their speed that the characters keep. */
	UPROPERTY(EditAnywhere, Category = "Mud", meta = (ClampMin = "0.1", ClampMax = "1.0"))
	float SpeedScale = 0.4f;

private:
	static void ScaleSpeed(AActor* Actor, float Scale);
};
```

```cpp
// Mud.cpp
#include "Mud.h"
#include "Character/WPCharacterBase.h"

void AMud::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	ScaleSpeed(OtherActor, SpeedScale);
}

void AMud::NotifyActorEndOverlap(AActor* OtherActor)
{
	Super::NotifyActorEndOverlap(OtherActor);
	ScaleSpeed(OtherActor, 1.0f / SpeedScale);
}

void AMud::ScaleSpeed(AActor* Actor, float Scale)
{
	const AWPCharacterBase* Character = Cast<AWPCharacterBase>(Actor);
	if (Character == nullptr)
	{
		return;
	}

	UWPCharacterMovementComponent* Movement = Character->GetWPCharacterMovement();
	Movement->WalkSpeed *= Scale;
	Movement->RunSpeed *= Scale;

	// It applies the new speed.
	Movement->SetSprinting(Movement->IsSprinting());
}
```

Drag it to the level from **C++ Classes**, in the Content Browser, and give it the size of your mud with its scale. It is a
trigger, so it is not seen during the game.
