# Limitations

What the plugin does not do, or does with conditions. Read it before you decide to build a game with it.

---

## In general

- **One player.** The Camera and Cursor strategies always use the first player, and nothing is replicated. Do not use it
  for online games or split screen.
- **Unreal Engine 5.9.** The compiled plugin only opens in this version.
- **Windows.** It is the only platform where it has been tested, and the plugin is not compiled for others.
- **To package the game you need [Visual Studio](../README.md#requirements)**, also in a project that only has Blueprints,
  because Unreal has to compile the game with the plugin inside. It happens with any plugin that has code.
- **Updates.** A new major version, such as 2.0, can change names and leave your Blueprints with broken nodes. Read the
  [changelog](../CHANGELOG.md) before you update, and keep a copy of the project.

---

## By module

| Module | Limitation |
|---|---|
| [Character](Character.md) | It has no model and no animations. A change of the speeds during the game needs `SetSprinting`, and a change of the rest of the movement has to be made in the property of the engine |
| [Detection](Detection.md) | Position and Orientation do not know whether there is a wall in between. Do not call `UpdateDetection` or `ClearDetection` from a notice of the same detector |
| [Inspection](Inspection.md) | It inspects one object at a time, and the object has to be movable |
| [Blackboard](Blackboard.md) | The values are not saved to disk |
| [Signals](Signals.md) | They carry no data. If a subscriber cancels another while a signal is being sent, the other still receives it |
| [Pooling](Pooling.md) | Each level starts with an empty pool. The state of each actor is yours to reset |
| [Motion](Motion.md) | It moves the whole actor, not one of its components |
| [Logger](Logger.md) | In a game packaged in Shipping there is almost nothing to save |
| [Settings](Settings.md) | The saved language only comes back if the game is translated into it. In the editor it is not saved |
