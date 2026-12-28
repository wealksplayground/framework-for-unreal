# Wealk's Playground Framework for Unreal

A free gameplay framework for Unreal Engine 5.9, as a plugin. It covers what almost every game needs and the engine
leaves to you, and it works the same from Blueprint and from C++.

![Wealk's Playground Framework for Unreal](Plugins/WealksPlaygroundFramework/Docs/Images/Cover.png)

---

## Modules

Each module works on its own: use only the ones that you need. Its page has an example in Blueprint and another in C++.

| Module | What it does |
|---|---|
| [Character](Plugins/WealksPlaygroundFramework/Docs/Character.md) | Walk, sprint, crouch and jump, with four cameras: first person, over the shoulder, third person and top-down |
| [Detection](Plugins/WealksPlaygroundFramework/Docs/Detection.md) | Finds what the player looks at, what is under the cursor, or what is near or in front of an actor |
| [Inspection](Plugins/WealksPlaygroundFramework/Docs/Inspection.md) | Brings an object to the camera to turn it, zoom it and move it |
| [Blackboard](Plugins/WealksPlaygroundFramework/Docs/Blackboard.md) | Data that several systems share without knowing each other |
| [Signals](Plugins/WealksPlaygroundFramework/Docs/Signals.md) | Events without a sender or a receiver, identified by a gameplay tag |
| [Pooling](Plugins/WealksPlaygroundFramework/Docs/Pooling.md) | Reuses actors instead of creating and destroying them |
| [Motion](Plugins/WealksPlaygroundFramework/Docs/Motion.md) | Components that float, wander, follow and look at a target |
| [Logger](Plugins/WealksPlaygroundFramework/Docs/Logger.md) | Saves the log of each session of the game in a file that you can read back |
| [Settings](Plugins/WealksPlaygroundFramework/Docs/Settings.md) | Language of the player and options of the framework |

The tables of each page use the names of C++. The editor shows them with spaces and without the first `b`: `WalkSpeed` is
**Walk Speed**, and `bEnableLogger` is **Enable Logger**.

If you come from Unity, or from the [Unity version of this framework](https://github.com/wealksplayground/framework-for-unity),
read [Coming from Unity](Plugins/WealksPlaygroundFramework/Docs/ComingFromUnity.md).

---

## Requirements

- **Unreal Engine 5.9**, on **Windows**.
- **Visual Studio 2022** (17.14 or later) or **2026**, with the workload **Game development with C++**, only to write
  C++, to package the game or to open the [sample project](#sample-project): [Epic explains how to install it](https://dev.epicgames.com/documentation/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine).
  A Blueprint project opens and plays without it.

The plugin only uses parts of the engine: Engine Cameras, Enhanced Input and Gameplay Tags. Unreal switches them on by
itself.

---

## Installation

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

The assets of the plugin are in the Content Browser, in **Plugins > Wealk's Playground Framework**.

[Getting started](Plugins/WealksPlaygroundFramework/Docs/GettingStarted.md) goes on from here to a character that you can play.

---

## Sample project

The [repository](https://github.com/wealksplayground/framework-for-unreal) is a project with the plugin inside and two maps
for each module:

| Map | What it shows |
|---|---|
| `Lvl_<Module>_Overview` | Everything that the module can do, piece by piece |
| `Lvl_<Module>_Demo` | A real case, solved with the module |

It needs [Visual Studio](#requirements), because the samples have code.

1. Get the project, in one of these two ways:
   - Download [the ZIP of the project](https://github.com/wealksplayground/framework-for-unreal/archive/refs/heads/main.zip) and extract it.
   - Clone the repository with Git.
2. Open `FrameworkSamples.uproject`. The first time, it says that some modules are missing and asks to rebuild them:
   answer **Yes**. It takes a few minutes.
3. Open the maps in `Content/WealksPlayground/Samples` and press **Play**.

---

## Limitations

It is made for games with one player, and it does not replicate anything. The rest is in
[Limitations](Plugins/WealksPlaygroundFramework/Docs/Limitations.md).

---

## License

| What | License |
|---|---|
| The plugin, the samples and the documentation | [MIT](LICENSE): use it, change it and share it, also in commercial games. You only have to keep the license notice: in a game, the credits or a text file are enough |
| The models and the interface images of the sample project | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). They come from [Prototype Environment](https://github.com/wealksplayground/prototype-environment#license) and [Prototype UI](https://github.com/wealksplayground/prototype-ui#license), also by Wealk's Playground. If your game includes them, name the author, as their pages explain |
| The fonts of the sample project | [SIL Open Font License 1.1](https://openfontlicense.org) |

Questions and bugs: [issues](https://github.com/wealksplayground/framework-for-unreal/issues). Made by
[Wealk's Playground](https://wealksplayground.com).

Wealk's Playground Framework is not sponsored by or affiliated with Unity Technologies, Epic Games, Inc. or their
affiliates. Unity is a trademark or registered trademark of Unity Technologies or its affiliates in the U.S. and
elsewhere. Unreal is a trademark or registered trademark of Epic Games, Inc. in the United States of America and
elsewhere.
