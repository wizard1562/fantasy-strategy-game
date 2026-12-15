# Fantasy Strategy Game

A mobile-first 3D fantasy strategy prototype built with Unreal Engine 5.6, targeting Android ARM64.

## Current prototype systems
- Strategy camera pawn with keyboard movement, mouse-wheel zoom, one-finger touch pan and two-finger pinch zoom.
- Procedurally assembled castle, gatehouse, walls, forest, rocks, distant mountains, directional lighting and atmospheric fog.
- Spawned blue and red troop squads.
- Basic unit health, target acquisition, pursuit and automatic melee combat.
- Troop units expose a move-destination function for future player command/selection input.

## Current visual and gameplay status
This is an early greybox prototype using Unreal Engine primitive meshes. It is not a finished AAA game: it does not yet include authored high-detail PBR environment assets, skeletal character rigs, animation sets, VFX, sound, UI, save/load, multiplayer networking or a compiled APK. The primitive troop appearance and material tint depend on the default engine material's exposed parameters and should be visually validated in Unreal Editor.

## Open and package
1. Install Unreal Engine 5.6 on a compatible Windows development machine.
2. Install the Android SDK/NDK versions supported by UE 5.6 and configure them in Project Settings > Platforms > Android.
3. Open `FantasyStrategyGame.uproject`, allow C++ modules to compile, then create a test level and set `StrategyGameMode` as its GameMode.
4. Package an ARM64 Development build for Android and test on a physical device.

## Important build limitation
GitHub stores the project source; a normal GitHub Actions runner does not include the proprietary Unreal Engine installation and Android toolchain needed to build this project. No APK is included or claimed to exist until a real Unreal Android package build completes successfully.

## Next production milestones
- Add tap-to-select, formation movement, unit health bars and command UI.
- Replace primitive troops and buildings with licensed optimized skeletal/static meshes, PBR materials, LODs and animation blueprints.
- Add hero abilities, ranged units, siege units, campaign progression and save data.
- Add authenticated server-authoritative multiplayer only after the offline gameplay loop is stable.
- Profile on target Android devices and tune scalable quality presets.
