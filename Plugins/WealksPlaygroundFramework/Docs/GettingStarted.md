# Getting started

From an empty project to a character that you can play, first in Blueprint and then in C++.

---

## 1. Install the plugin

You need Unreal Engine 5.9 on Windows.

1. Close the editor.
2. Download [WealksPlaygroundFramework-UE5.9.zip](https://github.com/wealksplayground/framework-for-unreal/releases/latest/download/WealksPlaygroundFramework-UE5.9.zip).
3. Extract it in the `Plugins` folder of your project. If there is none, create it next to the `.uproject` file:

   ```text
   MyProject/
   ├── MyProject.uproject
   └── Plugins/
       └── WealksPlaygroundFramework/
           └── WealksPlaygroundFramework.uplugin
   ```

4. Open the project and select **Edit > Plugins**. In the category **Wealk's Playground**, tick
   **Wealk's Playground Framework** and select **Restart Now**.

The assets of the plugin are in the Content Browser, in **Plugins > Wealk's Playground Framework**. If you do not see
that folder, tick **Plugin Content** in the **Settings** of the Content Browser.

---

## 2. Play with a character

1. Create a level with **File > New Level... > Basic**, and save it.
2. In the Content Browser, select **Add > Blueprint Class > Game Mode Base** and call it `BP_MyGameMode`.
3. Open it. In **Class Defaults**, set **Default Pawn Class** to `BP_WPCharacter_FirstPerson`. Compile and save.
4. Open **Window > World Settings** and set **GameMode Override** to `BP_MyGameMode`.
5. Press **Play**.

| Action | Keyboard and mouse | Gamepad |
|---|---|---|
| Move | **W**, **A**, **S**, **D** | Left stick |
| Look | Mouse | Right stick |
| Jump, higher if you hold it | **Space** | Bottom button |
| Crouch, while you hold it | **Left Ctrl** | Right button |
| Sprint, while you hold it | **Left Shift** | Press the left stick |

---

## 3. Change the camera

There are three more characters, with the same controls: `BP_WPCharacter_Shoulder`, `BP_WPCharacter_ThirdPerson` and
`BP_WPCharacter_TopDown`. They see the character from outside, and it is invisible until you give it a body, because
the plugin does not include any model. A cylinder is enough to try them:

1. Select **Add > Blueprint Class**, open **All Classes** and choose `BP_WPCharacter_ThirdPerson`. Call the new Blueprint
   `BP_MyCharacter`.
2. Open it, select **Capsule Component** in **Components** and add a **Cylinder** to it.
3. In the details of the cylinder, set **Scale** to `0.6, 0.6, 1.7` and **Collision Presets** to **NoCollision**.
4. Compile, save, and set `BP_MyCharacter` as the **Default Pawn Class** of `BP_MyGameMode`.
5. Press **Play**.

To use a model with a skeleton instead, select the component **Mesh** of the character and choose your **Skeletal Mesh
Asset** and your **Anim Class**. Most models need a **Location** of `0, 0, -88` and a **Rotation** of `0, 0, -90`.

[Character](Character.md) explains the speeds, the jump and the options of each camera.

---

## 4. The same in C++

This needs [Visual Studio](../README.md#requirements), and a project with C++ code: if yours has none, **Tools > New C++
Class...** adds it. Then, with the editor closed:

1. Add the module of the plugin to the `.Build.cs` file of your game:

   ```csharp
   PublicDependencyModuleNames.AddRange(new string[] { "WPFramework", "GameplayTags" });
   ```

2. Create a character with its own camera:

   ```cpp
   // MyCharacter.h
   #pragma once

   #include "CoreMinimal.h"
   #include "Character/WPCharacterBase.h"
   #include "MyCharacter.generated.h"

   class UCameraComponent;

   /** Character in first person. The Blueprint that derives from it chooses the input. */
   UCLASS(Abstract)
   class AMyCharacter : public AWPCharacterBase
   {
   	GENERATED_BODY()

   public:
   	AMyCharacter(const FObjectInitializer& ObjectInitializer);

   private:
   	UPROPERTY(VisibleAnywhere, Category = "Camera")
   	TObjectPtr<UCameraComponent> Camera;
   };
   ```

   ```cpp
   // MyCharacter.cpp
   #include "MyCharacter.h"
   #include "Camera/CameraComponent.h"

   AMyCharacter::AMyCharacter(const FObjectInitializer& ObjectInitializer)
   	: Super(ObjectInitializer)
   {
   	// The anchor goes down when the character crouches, and the camera with it.
   	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
   	Camera->SetupAttachment(CameraAnchor);
   	Camera->bUsePawnControlRotation = true;
   }
   ```

3. Compile and open the project.
4. Create a Blueprint with `MyCharacter` as its parent. In its **Class Defaults**, in the category **WP > Input**, choose
   the assets of the plugin:

   | Property | Asset |
   |---|---|
   | **Default Mapping Context** | `IMC_Player` |
   | **Move Action** | `IA_Move` |
   | **Look Action** | `IA_Look` |
   | **Jump Action** | `IA_Jump` |
   | **Crouch Action** | `IA_Crouch` |
   | **Sprint Action** | `IA_Sprint` |

5. Set that Blueprint as the **Default Pawn Class** of your game mode, as in the second step, and press **Play**.

The assets are chosen in a Blueprint so that the code has no paths to files.

---

## What to read next

- The page of each module that you want to use, from the [README](../README.md#modules). Their tables use the names of C++:
  the editor shows `WalkSpeed` as **Walk Speed**, and `bEnableLogger` as **Enable Logger**.
- [Limitations](Limitations.md), before you decide to build a game with it.
- [Coming from Unity](ComingFromUnity.md), if that is your case.
