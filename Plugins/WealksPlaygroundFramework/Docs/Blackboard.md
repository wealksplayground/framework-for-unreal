# Blackboard

A place where the systems of the game leave data for others: the coins of the player, whether the power is on, or where the
enemy was last seen. Who writes a value and who reads it do not need to know each other.

**Use it** for a few values that several unrelated systems need.

**Do not use it** for the data of a single actor, which belongs in the actor, or to save the game: the values are lost when
the game closes. It has nothing to do with the Blackboard of the Behavior Trees of the engine.

---

## How it works

`UWPBlackboardSubsystem` exists by itself while the game is running, and keeps its values between levels. Each value has a
**gameplay tag** as its key: create them in **Project Settings > GameplayTags**.

| Function | What it does |
|---|---|
| `SetBool`, `SetInt`, `SetFloat`, `SetName`, `SetVector`, `SetRotator`, `SetGameplayTag`, `SetObject` | Save a value. It replaces the previous one, even if it had another type |
| `TryGetBool`, `TryGetInt`... one for each type | Give the value, and say whether there was one of that type |
| `Contains` | Says whether there is a value |
| `Remove`, `Clear` | Delete one value, or all of them |
| `OnValueChanged` | Says the key that has changed or has been deleted |

- Reading a value with another type returns `false` and leaves a warning in the log.
- An object that is saved stays in memory until you delete it from here. If it was destroyed, `TryGetObject` returns
  `false`.

---

## Example: a door that opens with three coins

Create the tag `Score.Coins` in **Project Settings > GameplayTags**.

### In Blueprint

The coin:

1. Create a Blueprint **Actor** called `BP_Coin`. Add a **Sphere Collision**, which notices who touches it, and a
   **Cylinder**, which is what you see, with **Scale** `0.5, 0.5, 0.05` and **Collision Presets** in **NoCollision**.
2. Select the sphere and add its event **On Component Begin Overlap**.
3. Add **Get WPBlackboardSubsystem** and, from it, **Try Get Int** with the key `Score.Coins`.
4. From the same subsystem, add **Set Int** with the same key. Its **Value** is **Out Value** plus 1: without coins,
   **Out Value** is 0.
5. End with **Destroy Actor**.

The door:

1. Create a Blueprint **Actor** called `BP_Door` with a **Cube**.
2. In **Event BeginPlay**, add **Get WPBlackboardSubsystem** and, from it, **Assign On Value Changed**.
3. In the event that it has created, add **Try Get Int** with the key `Score.Coins`.
4. Add a **Branch** with the condition **Out Value** `>=` 3, and in **True**, **Destroy Actor**.

### In C++

```cpp
// Coin.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Coin.generated.h"

class USphereComponent;
class UStaticMeshComponent;

/** Adds one to the coins when something touches it. Choose its model in a Blueprint or in the level. */
UCLASS()
class ACoin : public AActor
{
	GENERATED_BODY()

public:
	ACoin();

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	/** Key of the number of coins. */
	UPROPERTY(EditAnywhere, Category = "Coin")
	FGameplayTag CoinsKey;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, Category = "Coin")
	TObjectPtr<UStaticMeshComponent> Model;
};
```

```cpp
// Coin.cpp
#include "Coin.h"
#include "Blackboard/WPBlackboardSubsystem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"

ACoin::ACoin()
{
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	SetRootComponent(Collision);

	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Model"));
	Model->SetupAttachment(Collision);
	Model->SetCollisionProfileName(TEXT("NoCollision"));
}

void ACoin::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	UWPBlackboardSubsystem* Blackboard = GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>();

	// It stays at 0 if nobody has picked up a coin yet.
	int32 Coins = 0;
	Blackboard->TryGetInt(CoinsKey, Coins);
	Blackboard->SetInt(CoinsKey, Coins + 1);

	Destroy();
}
```

```cpp
// CoinDoor.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMeshActor.h"
#include "GameplayTagContainer.h"
#include "CoinDoor.generated.h"

/** Disappears when there are enough coins. */
UCLASS()
class ACoinDoor : public AStaticMeshActor
{
	GENERATED_BODY()

public:
	/** Key of the number of coins. */
	UPROPERTY(EditAnywhere, Category = "Door")
	FGameplayTag CoinsKey;

	UPROPERTY(EditAnywhere, Category = "Door")
	int32 Price = 3;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleValueChanged(FGameplayTag Key);
};
```

```cpp
// CoinDoor.cpp
#include "CoinDoor.h"
#include "Blackboard/WPBlackboardSubsystem.h"
#include "Engine/GameInstance.h"

void ACoinDoor::BeginPlay()
{
	Super::BeginPlay();
	GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>()->OnValueChanged.AddDynamic(this, &ACoinDoor::HandleValueChanged);
}

void ACoinDoor::HandleValueChanged(FGameplayTag Key)
{
	int32 Coins = 0;
	if (Key == CoinsKey && GetGameInstance()->GetSubsystem<UWPBlackboardSubsystem>()->TryGetInt(Key, Coins) && Coins >= Price)
	{
		Destroy();
	}
}
```

Drag three `Coin` and a `CoinDoor` to the level from **C++ Classes**, in the Content Browser. In the details of each one,
choose its model, and `Score.Coins` in **Coins Key**.
