# Wave Assistant

A standalone Geode mod for Geometry Dash 2.2091.

## Version 1.1.0

- Displays the current Wave input state (`UP` / `DOWN`) above the player.
- Optional hold meter while the input is held.
- Configurable HUD response sensitivity, scale, and vertical offset.
- Supports Android32 and Android64 builds through GitHub Actions.
- Does not synthesize inputs, automate gameplay, or modify player physics.

## Important note about sensitivity

Wave input in Geometry Dash is digital: the player is either holding or releasing the input. The `HUD Response Sensitivity` setting changes only how quickly the visual meter fills. It does **not** change the game's actual Wave control physics or input timing.

## Build

The included GitHub Actions workflow builds both Android32 and Android64 using Geode SDK 6.1.0. Push the project to a GitHub repository and check the **Actions** tab. Each target is uploaded as a separate workflow artifact.

## Project details

- Game version: 2.2091 (Android)
- Geode SDK: 6.1.0
- C++ standard: C++23
- Mod ID: `mfkr0001.wave-assistant`
