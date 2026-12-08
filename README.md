# Trajectory Preview

Standalone 3D projectile trajectory preview mod for **Minecraft Bedrock Edition `1.26.60.X`** (Android `arm64-v8a`, LeviLauncher / Preloader).

## Features

- **Real-time 3D trajectory arcs** calibrated to Bedrock `1.26.60.X` projectile physics:
  - **Bow** (live quadratic draw curve + sub-tick interpolation)
  - **Crossbow** (arrow, firework rocket, and **Multishot** 3-arc spread via NBT inspection)
  - **Trident** (automatic **Riptide** suppression via NBT)
  - **Throwables**: Ender Pearl, Snowball, Egg (including Blue/Brown variants), Splash Potion, Lingering Potion, Bottle o' Enchanting, Wind Charge
  - **Fishing Rod** (optional toggle)
  - **Offhand fallback** when main hand does not hold a projectile
- **Impact visualization**:
  - Solid, Dashed, and Dotted line styles with adjustable thickness, opacity, rainbow mode, and through-walls toggle
  - Surface-aligned block impact reticle + target block face highlight
  - Camera-facing entity targeting reticle + 3D bounding-box highlight with custom hit color
  - Optional *Only When Aiming* and *Only On Entity Hit* filters
- **Singleplayer and multiplayer support**:
  - The preview runs client-side and is available in local worlds and remote multiplayer servers.
  - It uses the local player's view, held item, nearby client-visible entities, and locally available block data; it does not change server physics or send aiming data to the server.
  - Servers with custom projectile physics, plugins, or modified collision rules may produce trajectories that differ from the preview.

## Building (Android `arm64-v8a`)

Requires [xmake](https://xmake.io/), Android NDK (`r28c`), and Python 3:

```bash
xmake f -y -p android -a arm64-v8a -m release --ndk="$ANDROID_NDK_HOME"
xmake -y
```

The packaged LeviLauncher mod is written to:
`build/android/arm64-v8a/release/TrajectoryPreview.levipack`

GitHub Actions (`.github/workflows/build.yml`) runs host tests and builds/uploads `TrajectoryPreview.levipack` on push, pull request, or manual dispatch.

## Running Host Tests

```bash
bash scripts/run_tests.sh
```

## Installation

Import `TrajectoryPreview.levipack` into **LeviLauncher** and toggle **Trajectory Preview** from the Mod Menu. Settings are saved to `/sdcard/games/TrajectoryPreview/config.json` (or the mod's LeviLauncher config directory).
