# Fantasy Strategy Game

A mobile-first 3D fantasy strategy prototype built with Unreal Engine 5.6, targeting Android ARM64.

## Current prototype systems
- Elevated strategy camera with keyboard movement, mouse-wheel zoom, one-finger touch pan and two-finger pinch zoom.
- Expanded procedural 3D castle: layered keep, arrow slits, tower collars, crenellations, wall buttresses, gate arch, portcullis bars, royal banner and roadside lantern structures.
- Expanded battlefield scenery: layered pine canopies, boulders, standing-stone ruins, broken columns, distant mountain silhouettes, directional lighting and atmospheric fog.
- New torch and lantern lighting pass: gate and tower flames plus warm, non-shadow-casting point lights around the castle approach.
- More detailed primitive troop silhouettes with shoulder armor, shield and helmet crest.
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
This remains an early greybox prototype made from Unreal Engine primitive meshes. The new geometry adds depth and silhouette detail but is not equivalent to AAA art assets: it still needs authored PBR materials, detailed modular meshes, skeletal character rigs, animation sets, polished UI, VFX, sound, save/load, campaign progression and multiplayer networking. Visual appearance and performance must be validated in Unreal Editor on target Android hardware.

## Open and package
1. Install Unreal Engine 5.6 on a compatible Windows development computer.
2. Install the Android SDK/NDK versions supported by UE 5.6 and configure them in Project Settings > Platforms > Android.
3. Open `FantasyStrategyGame.uproject`, allow C++ modules to compile, then create a test level and set `StrategyGameMode` as its GameMode.
4. Package an ARM64 Development build for Android and test on a physical device.

## Important build limitation
GitHub stores the project source; a normal GitHub Actions runner does not include the proprietary Unreal Engine installation and Android toolchain needed to build this project. No APK is included or claimed to exist until a real Unreal Android package build completes successfully. The current changes have been committed but have not been compiled or tested in Unreal Engine.

## Next production milestones
- Replace primitive scenery and troop silhouettes with optimized, licensed high-detail assets and physically based materials; add skeletal animation, combat VFX and a command HUD.
- Replace primitive troops and buildings with licensed optimized skeletal/static meshes, PBR materials, LODs and animation blueprints.
- Add hero abilities, ranged units, siege units, campaign progression and save data.
- Add authenticated server-authoritative multiplayer only after the offline gameplay loop is stable.
- Profile on target Android devices and tune scalable quality presets.
