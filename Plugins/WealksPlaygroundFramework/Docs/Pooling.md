# Pooling

Keeps the actors that are not needed anymore, hidden and stopped, and gives them back when you ask for another one. It
avoids creating and destroying many actors in a short time.

**Use it** when the profiler says that creating actors slows the game down: bullets, impacts, waves of enemies.

**Do not use it** by default. For most actors, **Spawn Actor** and **Destroy Actor** are enough and simpler. Particles and
sounds do not need it either: Niagara and the audio engine reuse theirs.

---

## How it works

`UWPObjectPoolSubsystem` exists by itself in each world, and it is emptied when the level changes.

| Function | What it does |
|---|---|
| `AcquireAtTransform` | Gives an actor of that class in the place that you say: a kept one, or a new one if there is none |
| `Acquire` | The same, without moving it: a reused actor appears where it was |
| `Release` | Keeps the actor: hides it and stops its collision, its tick and its movement |
| `Prewarm` | Creates some actors in advance, already kept |
| `ClearClass`, `Clear` | Destroy the kept actors, of one class or of all of them |
| `MaxFreePerClass` | How many are kept for each class. The rest are destroyed. By default there is no limit |

An actor that is reused **does not go through Begin Play again**. To leave it as new, implement the interface
`IWPPoolable`:

- `OnAcquiredFromPool`: it has just come out of the pool.
- `OnReleasedToPool`: it has just been kept. Stop your timers and your effects here.

The classes have to match exactly: asking for a class does not give an actor of one that derives from it.

---

## Example: bullets that are reused

A bullet goes back to the pool when it hits something, or after three seconds.

The movement component needs help from `OnAcquiredFromPool` for two reasons: the pool stops it, and the engine disconnects
it from the actor when it hits something.

### In Blueprint

1. Create a Blueprint **Actor** called `BP_Bullet`. Add a **Sphere Collision**, call it `Collision` and drag it onto the
   root to replace it. Set its **Sphere Radius** to `5` and its **Collision Presets** to **BlockAllDynamic**.
2. Add a **Sphere** to it, called `Model`, which is what you see. Set its **Scale** to `0.1, 0.1, 0.1` and its **Collision
   Presets** to **NoCollision**.
3. Add a **Projectile Movement**, with `3000` in **Initial Speed** and **Max Speed**, and `0` in **Projectile Gravity
   Scale**.
4. In **Class Settings**, in **Implemented Interfaces**, add **WPPoolable**.
5. Add a custom event called `Finish`: **Get WPObjectPoolSubsystem** and, from it, **Release**, with **Self** in **Actor**.
6. Add **Event On Acquired from Pool** and connect, in this order:
   1. **Set Updated Component** of the movement, with `Collision` in **New Updated Component**.
   2. **Set Velocity** of the movement, with **Get Actor Forward Vector** multiplied by `3000`.
   3. **Set Timer by Function Name**, with **Self**, `Finish` and `3` seconds.
7. Add **Event On Released to Pool** and connect it to **Clear Timer by Function Name**, with **Self** and `Finish`.
8. Select the movement, add its event **On Projectile Stop** and connect it to `Finish`.

To shoot, from any other Blueprint: **Get WPObjectPoolSubsystem** and, from it, **Acquire at Transform**, with `BP_Bullet`
and the transform of the barrel.

### In C++

```cpp
// Bullet.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Actor.h"
#include "Pooling/WPPoolable.h"
#include "Bullet.generated.h"

class UProjectileMovementComponent;
class USphereComponent;
class UStaticMeshComponent;

/** Bullet that goes back to the pool when it hits something or after a time. Choose its model in a Blueprint. */
UCLASS()
class ABullet : public AActor, public IWPPoolable
{
	GENERATED_BODY()

public:
	ABullet();

	virtual void OnAcquiredFromPool_Implementation() override;
	virtual void OnReleasedToPool_Implementation() override;

	UPROPERTY(EditAnywhere, Category = "Bullet", meta = (Units = "s"))
	float Lifetime = 3.0f;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	TObjectPtr<UStaticMeshComponent> Model;

	UPROPERTY(VisibleAnywhere, Category = "Bullet")
	TObjectPtr<UProjectileMovementComponent> Movement;

private:
	UFUNCTION()
	void HandleStop(const FHitResult& Hit);

	void Finish();

	FTimerHandle LifetimeTimer;
};
```

```cpp
// Bullet.cpp
#include "Bullet.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Pooling/WPObjectPoolSubsystem.h"
#include "TimerManager.h"

ABullet::ABullet()
{
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(5.0f);
	Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	SetRootComponent(Collision);

	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Model"));
	Model->SetupAttachment(Collision);
	Model->SetCollisionProfileName(TEXT("NoCollision"));

	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->InitialSpeed = 3000.0f;
	Movement->MaxSpeed = 3000.0f;
	Movement->ProjectileGravityScale = 0.0f;
}

void ABullet::BeginPlay()
{
	Super::BeginPlay();
	Movement->OnProjectileStop.AddDynamic(this, &ABullet::HandleStop);
}

void ABullet::OnAcquiredFromPool_Implementation()
{
	// The engine disconnects the component when the bullet hits something, and the pool stops it.
	Movement->SetUpdatedComponent(Collision);
	Movement->Velocity = GetActorForwardVector() * Movement->InitialSpeed;

	GetWorldTimerManager().SetTimer(LifetimeTimer, this, &ABullet::Finish, Lifetime);
}

void ABullet::OnReleasedToPool_Implementation()
{
	GetWorldTimerManager().ClearTimer(LifetimeTimer);
}

void ABullet::HandleStop(const FHitResult& Hit)
{
	Finish();
}

void ABullet::Finish()
{
	GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>()->Release(this);
}
```

```cpp
// Gun.h
#pragma once

#include "CoreMinimal.h"
#include "Components/ArrowComponent.h"
#include "Gun.generated.h"

/** Shoots bullets in the direction of its arrow. Add it to the actor that shoots. */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UGun : public UArrowComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Gun")
	AActor* Fire();

	UPROPERTY(EditAnywhere, Category = "Gun")
	TSubclassOf<AActor> BulletClass;

	/** Bullets that are created when the game starts. */
	UPROPERTY(EditAnywhere, Category = "Gun")
	int32 InitialBullets = 20;

protected:
	virtual void BeginPlay() override;
};
```

```cpp
// Gun.cpp
#include "Gun.h"
#include "Engine/World.h"
#include "Pooling/WPObjectPoolSubsystem.h"

void UGun::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>()->Prewarm(BulletClass, InitialBullets);
}

AActor* UGun::Fire()
{
	const FTransform Barrel(GetComponentRotation(), GetComponentLocation());
	return GetWorld()->GetSubsystem<UWPObjectPoolSubsystem>()->AcquireAtTransform(BulletClass, Barrel);
}
```

1. Create a Blueprint with `Bullet` as its parent, and choose a small model in its component **Model**.
2. Add the component **Gun** to your character, and choose that Blueprint in its **Bullet Class**.
3. To shoot, call **Fire**.
