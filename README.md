# Fantasy Strategy Game

A mobile-first 3D fantasy strategy game built with **Unreal Engine 5**, targeting Android.

## Visual direction
- Realistic dark-fantasy kingdoms, castles, forests and battlefields.
- Physically based materials (PBR), carefully authored lighting, atmospheric fog and post-processing.
- Detailed hero and troop characters with animation-driven combat.
- Strategic camera with touch-friendly controls.

## Android performance targets
- ARM64 Android build.
- Vulkan and OpenGL ES 3.1 compatibility paths.
- Scalable Low / Medium / High quality presets.
- Mobile-friendly materials, LODs, texture streaming and instanced foliage.
- Nanite and Lumen are not baseline requirements for Android; evaluate only on supported devices after profiling.

## Open the project
1. Install a compatible Unreal Engine 5 release through Epic Games Launcher on a Windows development computer.
2. Install the Android Studio, SDK and NDK versions required by that Unreal release.
3. Open `FantasyStrategyGame.uproject` and generate project files.
4. Build the Editor target and configure Android SDK paths in Unreal's Android settings.
5. Package an ARM64 Android Development build for device testing.

## Current status
This repository contains an initial Unreal project scaffold and Android-oriented configuration only. It does **not** yet contain finished AAA character/environment assets, playable gameplay systems, multiplayer services, or a compiled APK. A compatible Unreal build environment and art assets are required to create and test the APK.

## Next milestones
1. Add the playable strategy map, touch camera controls and unit selection.
2. Add optimized environment and hero assets with LODs and collision.
3. Implement troop movement, combat, health and ability systems.
4. Add save/load and single-player progression.
5. Add server-authoritative multiplayer once the core loop is stable.
6. Profile on target Android devices and tune quality tiers.
