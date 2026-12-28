# Inspection

Brings an object to the camera so that the player can turn it, zoom it and move it, and then puts it back in its place.

**Use it** for clues, items of the inventory, trophies or notes.

**Do not use it** to carry or throw objects: during the inspection, the player only controls the object.

---

## How it works

The inspector, `BP_WPObjectInspector`, is a pawn with a camera. While the player possesses it, their input moves the object
instead of the character. So an inspection has four steps:

1. The player controller **possesses** the inspector.
2. **Start Inspection** brings the object to the place that you choose, in front of the inspector.
3. **End Inspection** takes it back.
4. When it is back, **On Inspection Finished** says so, and the player controller possesses the character again.

The object has to be **Movable**. If something destroys it in the middle, the inspection ends by itself.

### Controls

| Action | Mouse | Gamepad |
|---|---|---|
| Turn | Move with the left button held | Right stick |
| Move | Move with the right button held | Left stick |
| Zoom | Wheel | Triggers |

They are in `IMC_Inspector`, in the folder **Inputs** of the plugin.

---

## Properties

In the inspector, in **Configuration**:

| Property | By default | What it does |
|---|---|---|
| `Navigation` | All | What the player can do: rotate, zoom and pan |
| `TransitionDuration` | 0.25 s | How long the object takes to come and to go back |
| `RotationSmooth`, `ZoomSmooth`, `PanSmooth` | 12 | How soon the object follows the input: more is sooner, and 0 leaves it still |
| `bClampPitch`, `PitchRange` | No, −80° to 80° | Limits how far it turns up and down |
| `bClampYaw`, `YawRange` | No, −180° to 180° | Limits how far it turns to the sides |
| `PanXRange`, `PanYRange` | −50 to 50 cm | How far it moves |
| `ScaleRange` | −0.5 to 0.5 | How much the zoom adds to the scale that the object has in front of the camera |
| `bInvertPitch`, `bInvertYaw` | No | Inverts each direction |

`GetState` says the step of the inspection: `None`, `Starting`, `Inspecting` or `Finishing`. An inspection only starts from
`None`.

`SetRotationInput`, `SetZoomInput` and `SetPanInput` move the object from your own code, such as the buttons of a menu.

---

## Example: look at an object with a key

### In Blueprint

1. Put three things in a level: a `BP_WPObjectInspector`, a **Target Point** two meters in front of it, and a **Cube** in any
   place, with its **Mobility** in **Movable**.
2. Select the inspector and open the Level Blueprint. Right-click, and select **Create a Reference to
   BP_WPObjectInspector**. Do the same with the other two.
3. In **Event BeginPlay**, from the inspector, add **Assign On Inspection Finished**.
4. Create a variable called `Character`, of the type **Pawn**.
5. In the event that **Assign** has created, add **Get Player Controller** and, from it, **Possess**, with the variable
   `Character` in **In Pawn**.
6. Add the keyboard event **E**. From the inspector, add **Get State** and **Switch on EWPInspectorState**.
7. In **None**: set `Character` to the **Get Player Pawn**, and then **Possess** the inspector and **Start Inspection**. Its
   **Object** is the cube, and its three anchors are the location, the rotation and the scale of the target point.
8. In **Inspecting**: **End Inspection**.

Press **E** to look at the cube, and again to put it back.

### In C++

```cpp
// Showcase.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Showcase.generated.h"

class AWPObjectInspectorPawn;

/** Shows an object to the player. It has to be in front of the inspector, because the object comes to it. */
UCLASS()
class AShowcase : public AActor
{
	GENERATED_BODY()

public:
	AShowcase();

	/** Brings the object, or takes it back if it is already here. */
	UFUNCTION(BlueprintCallable, Category = "Showcase")
	void Toggle();

	/** Pawn with the camera of the inspection. */
	UPROPERTY(EditInstanceOnly, Category = "Showcase")
	TObjectPtr<AWPObjectInspectorPawn> Inspector;

	/** Object of the level to show. It has to be movable. */
	UPROPERTY(EditInstanceOnly, Category = "Showcase")
	TObjectPtr<AActor> Item;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleInspectionFinished();

	/** Pawn that the player had before the inspection. */
	UPROPERTY(Transient)
	TObjectPtr<APawn> PreviousPawn;
};
```

```cpp
// Showcase.cpp
#include "Showcase.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Inspection/WPObjectInspectorPawn.h"

AShowcase::AShowcase()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AShowcase::BeginPlay()
{
	Super::BeginPlay();

	if (Inspector != nullptr)
	{
		Inspector->OnInspectionFinished.AddDynamic(this, &AShowcase::HandleInspectionFinished);
	}
}

void AShowcase::Toggle()
{
	if (Inspector == nullptr || Item == nullptr)
	{
		return;
	}

	if (Inspector->GetState() == EWPInspectorState::None)
	{
		APlayerController* Player = GetWorld()->GetFirstPlayerController();
		PreviousPawn = Player->GetPawn();
		Player->Possess(Inspector);
		Inspector->StartInspection(Item, GetActorLocation(), GetActorRotation(), GetActorScale3D());
	}
	else
	{
		Inspector->EndInspection();
	}
}

void AShowcase::HandleInspectionFinished()
{
	GetWorld()->GetFirstPlayerController()->Possess(PreviousPawn);
}
```

Drag it to the level from **C++ Classes**, in the Content Browser, and put it two meters in front of a
`BP_WPObjectInspector`. In its details, choose the **Inspector** and the **Item**, and call **Toggle** from your code or from
the Level Blueprint.
