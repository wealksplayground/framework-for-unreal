# Signals

Events that anybody can send and anybody can hear, with a gameplay tag as their name: `Event.Alarm`, `Level.Finished`. Who
sends them does not know who listens, and the other way round.

**Use them** for things that several unrelated systems have to know.

**Do not use them** between two actors that already know each other: a function or an Event Dispatcher is clearer. They do
not carry data either. If the receiver needs some, leave it in the [Blackboard](Blackboard.md) before sending the signal.

---

## How it works

`UWPSignalSubsystem` exists by itself while the game is running, also when the level changes. Create the tags in
**Project Settings > GameplayTags**.

| Function | What it does |
|---|---|
| `Subscribe` | Calls your function each time that the signal is sent. It returns a handle, to unsubscribe |
| `Unsubscribe` | Stops calling it |
| `Broadcast` | Sends the signal to all its subscribers |
| `ClearSticky` | Forgets that the signal was sent |
| `Clear` | Deletes all the subscriptions and all the signals that were kept |

A **sticky** signal is kept: whoever subscribes later also receives it, at once. It suits things that go on being true,
such as an alarm that is still ringing. To subscribe without it, untick **Replay Sticky**.

- Only that exact tag is heard: a subscription to `Event` does not receive `Event.Alarm`.
- An actor that is destroyed stops receiving its signals, but unsubscribe in **End Play** to keep the list clean.
- If a subscriber cancels the subscription of another while a signal is being sent, the other still receives that one.

---

## Example: an alarm that turns on the lights

Create the tag `Event.Alarm` in **Project Settings > GameplayTags**.

### In Blueprint

The button:

1. Create a Blueprint **Actor** called `BP_AlarmButton`. Add a **Box Collision**, which notices who touches it, and a
   **Cube**, which is what you see, with **Scale** `0.6, 0.6, 0.1` and **Collision Presets** in **NoCollision**.
2. Select the box and add its event **On Component Begin Overlap**.
3. Add **Get WPSignalSubsystem** and, from it, **Broadcast**. Choose `Event.Alarm` in **Signal** and tick **Sticky**.

The light:

1. Create a Blueprint **Actor** called `BP_AlarmLight` with a **Point Light**, and untick its **Visible**.
2. Add a custom event called `TurnOn`, and connect it to **Set Visibility** of the light, with **New Visibility** ticked.
3. In **Event BeginPlay**, add **Get WPSignalSubsystem** and, from it, **Subscribe**. Choose `Event.Alarm` in **Signal**, and
   connect the red square of `TurnOn` to **Callback**.
4. Right-click **Return Value** and select **Promote to Variable**. Call it `Handle`.
5. In **Event End Play**, add **Get WPSignalSubsystem** and, from it, **Unsubscribe** with `Handle`.

### In C++

```cpp
// AlarmButton.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "GameplayTagContainer.h"
#include "AlarmButton.generated.h"

/** Sends the alarm when something touches it. */
UCLASS()
class AAlarmButton : public ATriggerBox
{
	GENERATED_BODY()

public:
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	UPROPERTY(EditAnywhere, Category = "Alarm")
	FGameplayTag AlarmSignal;
};
```

```cpp
// AlarmButton.cpp
#include "AlarmButton.h"
#include "Engine/GameInstance.h"
#include "Signals/WPSignalSubsystem.h"

void AAlarmButton::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	// Sticky, so that the lights that appear later also turn on.
	GetGameInstance()->GetSubsystem<UWPSignalSubsystem>()->Broadcast(AlarmSignal, true);
}
```

```cpp
// AlarmLight.h
#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Signals/WPSignalSubsystem.h"
#include "AlarmLight.generated.h"

class UPointLightComponent;

/** Turns on with the alarm. */
UCLASS()
class AAlarmLight : public AActor
{
	GENERATED_BODY()

public:
	AAlarmLight();

	UPROPERTY(EditAnywhere, Category = "Alarm")
	FGameplayTag AlarmSignal;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, Category = "Alarm")
	TObjectPtr<UPointLightComponent> Light;

private:
	UFUNCTION()
	void TurnOn();

	FWPSignalHandle Handle;
};
```

```cpp
// AlarmLight.cpp
#include "AlarmLight.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameInstance.h"

AAlarmLight::AAlarmLight()
{
	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetVisibility(false);
	SetRootComponent(Light);
}

void AAlarmLight::BeginPlay()
{
	Super::BeginPlay();

	FWPSignalDelegate Callback;
	Callback.BindDynamic(this, &AAlarmLight::TurnOn);
	Handle = GetGameInstance()->GetSubsystem<UWPSignalSubsystem>()->Subscribe(AlarmSignal, Callback);
}

void AAlarmLight::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetGameInstance()->GetSubsystem<UWPSignalSubsystem>()->Unsubscribe(Handle);
	Super::EndPlay(EndPlayReason);
}

void AAlarmLight::TurnOn()
{
	Light->SetVisibility(true);
}
```

Drag both to the level from **C++ Classes**, in the Content Browser, and choose `Event.Alarm` in the **Alarm Signal** of each
one. The button is a trigger, so it is not seen during the game: put it where the button of your level is.
