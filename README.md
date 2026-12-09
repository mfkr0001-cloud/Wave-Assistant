# Wave Assistant v1.1.0

A Geode mod for Geometry Dash 2.2091 (Geode SDK 6.1.0).

## Wave Spam Assist

- Live presses-per-second (CPS) estimate using a rolling one-second window.
- Configurable target CPS (4–20) as a visual rhythm reference.
- Timing feedback: `ON BEAT`, `SLOW`, or `FAST`.
- Timing stability percentage calculated from recent press intervals.
- Configurable timing tolerance, HUD size and vertical offset.
- Optional Wave Assistant icon beside the HUD, loaded from `resources/icon.png`.
- Android32 and Android64 GitHub Actions builds.

The mod only observes normal player input. It does not generate clicks, automate gameplay, alter Wave physics, or change input timing. CPS and timing values are visual estimates and can vary with frame rate.

## Build

Push the project to GitHub and run the included Actions workflow. It builds Android32 and Android64 using Geode SDK 6.1.0.
