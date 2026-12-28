# Coming from Unity

What each part of the Wealk's Playground framework for Unity is in Unreal: a module of this plugin, or something that the
engine already has. It also helps if you have only used Unity.

---

## First ideas

| In Unity | In Unreal |
|---|---|
| GameObject | Actor |
| MonoBehaviour | Actor Component, or the actor itself |
| Prefab | Blueprint class |
| Prefab variant | Child Blueprint |
| ScriptableObject with data | Data Asset, or Data Table |
| Scene | Level |
| `Awake` and `Start` | `BeginPlay` |
| `Update` | `Tick` |
| `Destroy` | `Destroy`, or **Destroy Actor** in Blueprint |
| `DontDestroyOnLoad` and singletons | Game Instance and its subsystems |
| Layers of the collisions | Collision channels and presets |
| Inspector | Details panel |
| 1 unit is 1 meter, and Y is up | 1 unit is 1 centimeter, and Z is up |

---

## Modules

| Module in Unity | In Unreal |
|---|---|
| Blackboard | [Blackboard](Blackboard.md), with gameplay tags as keys |
| SignalHub | [Signals](Signals.md), with gameplay tags as names |
| Cameras, CharacterControllers | [Character](Character.md) |
| Logger | [Logger](Logger.md) |
| ObjectDetector | [Detection](Detection.md) |
| ObjectInspector | [Inspection](Inspection.md) |
| Pooling | [Pooling](Pooling.md) |
| Transformations | [Motion](Motion.md), and [several components of the engine](#transformations) |
| Project | [Settings](Settings.md) |

### Not included, because the engine has it

| Module in Unity | In the engine |
|---|---|
| Possession | `Possess` and `UnPossess` of the Controller |
| ServiceFactory | Subsystems |
| StateMachine | StateTree |
| Scheduler | Timers: **Set Timer by Event**, or `GetWorldTimerManager` |
| Interpolator | Timelines and curves |
| AnimatorObserver | Anim Notifies, and the events of the Montages |
| EasyPersistentSystem | Save Game |
| FileHandling, SerializeHandling | `FFileHelper` and `FJsonObjectConverter`, in C++ |
| Localizer | `FText` and the Localization Dashboard |

### Not included, and without a direct equivalent

| Module in Unity | The closest thing |
|---|---|
| Dialogue | A Data Table with the lines and a widget that shows them |
| TextEffects | Rich Text Block, with its own decorators |
| SceneTransition | **Open Level**, with an animated widget to hide the change |
| Flocking | Nothing in this plugin |

---

## Transformations

The engine already has most of them:

| Unity component | In Unreal |
|---|---|
| Rotate | `URotatingMovementComponent` |
| OrbitAround | `URotatingMovementComponent` on a pivot, with the object offset by the orbit radius |
| Translate | `UProjectileMovementComponent` without gravity, or `UInterpToMovementComponent` |
| MoveToTarget and FollowPath, with Loop, PingPong or OneShot | `UInterpToMovementComponent` with the matching `BehaviourType` |
| Path (curved), with orientation | `USplineComponent` and a Timeline that drives the distance along the spline |
| RotateToTarget and ScaleToTarget | Timeline with a float curve and its completion event |

The plugin adds the ones without a comfortable equivalent:

| Unity component | In the plugin |
|---|---|
| SinusoidalPosition, SinusoidalRotation and SinusoidalScale | `UWPSinusoidalComponent`, with the channel as a property |
| Shake | `UWPWanderComponent` |
| FollowTarget | `UWPFollowTargetComponent` |
| LookAt | `UWPLookAtComponent` |

---

## Cameras

Each camera is a character Blueprint, `BP_WPCharacter_<Camera>`, with its own rig. What a camera of the engine already does
is a property of the spring arm:

| Unity | In Unreal |
|---|---|
| Arm length, collision and follow smoothing | `TargetArmLength`, `bDoCollisionTest` and Camera Lag of `USpringArmComponent` |
| SetFocusOffset | `TargetOffset` of the spring arm, which the lag smooths |
| SetOrientation | `SetControlRotation` of the controller |
| SetTarget | `Possess` of the controller |
| Sensitivity, inverted Y and limits | **WP > Look** category of the character |
| Head-bob | `CS_HeadBob`, a camera shake |

The plugin adds a component for the rest:

| Unity | In the plugin |
|---|---|
| ShoulderCamera: SwapShoulder and SetShoulder | `UWPShoulderSwapComponent`, on **Q** with `IA_SwapShoulder` |
| FirstPersonCamera: breathing | `UWPBreathingComponent`, with `CS_Breathing` |
| ThirdPersonCamera: auto-recenter | `UWPCameraRecenterComponent`, off by default |
| TopDownCamera: SetArmLength, SetHorizontalAngle and SetVerticalAngle | `UWPTopDownArmComponent` |

The limits of the view have the opposite sign: in Unreal, a negative pitch looks down. `SetVerticalAngle` keeps
the sign of Unity: it goes from 1, almost horizontal, to 89, almost straight down.
