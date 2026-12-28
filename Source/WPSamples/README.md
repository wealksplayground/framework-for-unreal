# Samples

Each module of the framework has two maps in `Content/WealksPlayground/Samples/<Module>/`:

- **Overview** (`Lvl_<Module>_Overview`) shows everything that the module can do, with a button for each operation.
- **Demo** (`Lvl_<Module>_Demo`) solves a real case with only the part of the module that it needs.

| Module | Overview | Demo |
|---|---|---|
| Blackboard | Shared data that three objects read | Security room: a camera writes where the intruder is and the drones read it |
| Character | The four characters, with sprint, crouch, jump and the options of each camera | Maze: find the treasure with the third person character |
| Detection | The four strategies on the same detector | Sentry turret that follows the drones |
| Inspection | Limits, smoothing and allowed interactions of the inspector | Museum: pick up an item, turn it and put it back |
| Logger | Messages of each level and the saved sessions | Generator room, with a terminal that reads its log |
| Motion | The components of the framework next to the ones of the engine | Obstacle course where every trap moves with components |
| Pooling | Actors that are created, reused and destroyed | Shooting range that reuses its projectiles |
| Settings | Settings of the project and language of the player | Title screen that changes the language |
| Signals | Subscriptions and sticky signals | Lockdown: a lever that the whole room answers |

The logic of each sample is in its folder of `Source/WPSamples/`, and its Blueprints only reference
assets and hold tuning. `Shared/` has the base classes, the interface and the input that all of them use.

---

## Before playing

- **Logger** is on in this project, although the plugin leaves it off. It is in **Project Settings > Wealk's Playground >
  WP Project**. Without it, both maps still work and say how to switch it on.
- **Settings** uses the languages of **Included Languages**, in the same page.

---

## Files that the samples create

| Samples | Where they write | How the files are deleted |
|---|---|---|
| Any, with the logger on | `Saved/WPLogger/`, a file for each session of the game | The module keeps the last ones, as many as **Max Sessions** |
| Settings | The language, in `GameUserSettings.ini`. Inside the editor nothing is saved, and the editor gets its language back when the map stops | Choose another language |

---

## Shared assets

The maps use the models of `Content/PrototypeEnvironment/` and the interface of `Content/PrototypeUI/`. Nothing depends
on the samples, so `Content/WealksPlayground/Samples/` and the folders of `Source/WPSamples/` can be deleted when the project
does not need them, together with the module dependencies that are left without use in `WPSamples.Build.cs`.
