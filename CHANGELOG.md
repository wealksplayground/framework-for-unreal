# Changelog

The plugin follows [Semantic Versioning](https://semver.org). A new major version can change names.

## [1.0.0] - 2026-12-31

First public version.

### Added

- **Character**: a base for characters that walk, sprint, crouch and jump, and four Blueprints with different cameras.
- **Detection**: finds actors with the camera, with the cursor, by distance or by direction.
- **Inspection**: brings an object to the camera to turn it, zoom it and move it.
- **Blackboard**: values that several systems share, with gameplay tags as keys.
- **Signals**: events without data, with gameplay tags as names.
- **Pooling**: reuses actors instead of creating and destroying them.
- **Motion**: components that oscillate, wander, follow and look at a target.
- **Logger**: a log file for each session, which the game can read.
- **Settings**: the language of the player and the options of the framework.
- Documentation of each module, with an example in Blueprint and another in C++.
- Automated tests of every module.
