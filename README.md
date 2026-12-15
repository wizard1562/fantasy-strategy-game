# Fantasy Strategy Game

A mobile-first 3D fantasy strategy prototype built with Unreal Engine 5.6, targeting Android ARM64.

## Current prototype systems
- Elevated strategy camera with keyboard movement, mouse-wheel zoom, one-finger touch pan and two-finger pinch zoom.
- Procedurally assembled castle, gatehouse, walls, forest, rocks, distant mountains, directional lighting and atmospheric fog.
- Five blue and five red troops spawned at match start.
- Basic unit health, target acquisition, pursuit and automatic melee combat.
- Tap/click a blue troop to select it; a visible ground ring marks the selected unit.
- Tap/click terrain to issue a move order to the selected blue troop.
- Floating health-bar geometry above each troop, updated as it takes damage.
- Player-controller input supports both mouse and touch.

## Basic controls
- **Mobile:** drag with one finger to pan the camera; pinch with two fingers to zoom; tap a blue soldier to select; tap the ground to move the selected soldier.
- **Desktop testing:** WASD to pan, mouse wheel to zoom, left-click to select a blue soldier or issue a move order on the ground.
- Blue and red troops automatically seek and attack nearby opposing troops.

## Current visual and gameplay status
This is an early greybox prototype using Unreal Engine primitive meshes. It is not a finished AAA game: it does not yet include authored high-detail PBR environment assets, skeletal character rigs, animation sets, polished UI, VFX, sound, save/load, campaign progression or multiplayer networking. Health bars and team appearance use primitive/default engine materials and need visual validation in Unreal Editor.

## Open and package
1. Install Unreal Engine 5.6 on a compatible Windows development computer.
2. Install the Android SDK/NDK versions supported by UE 5.6 and configure them in Project Settings > Platforms > Android.
3. Open `FantasyStrategyGame.uproject`, allow C++ modules to compile, then create a test level and set `StrategyGameMode` as its GameMode.
4. Package an ARM64 Development build for Android and test on a physical device.

## Important build limitation
GitHub stores the project source; a normal GitHub Actions runner does not include the proprietary Unreal Engine installation and Android toolchain needed to build this project. No APK is included or claimed to exist until a real Unreal Android package build completes successfully. The current changes have been committed but have not been compiled or tested in Unreal Engine.

## Next production milestones
- Add squad selection and formation commands, minimap and in-game command HUD.
- Replace primitive troops and buildings with licensed optimized skeletal/static meshes, PBR materials, LODs and animation blueprints.
- Add hero abilities, ranged units, siege units, campaign progression and save data.
- Add authenticated server-authoritative multiplayer only after the offline gameplay loop is stable.
- Profile on target Android devices and tune scalable quality presets.
