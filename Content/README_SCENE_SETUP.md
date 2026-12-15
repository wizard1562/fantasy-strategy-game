# First Kingdom Scene — UE5 Editor Setup

This source milestone adds a working RTS-style camera pawn and game mode. The visible kingdom environment still needs to be assembled in Unreal Editor with art assets.

## Create the first playable map
1. Open `FantasyStrategyGame.uproject` in Unreal Engine 5.6.
2. Create a new level named `L_KingdomPrototype` and save it under `Content/Maps`.
3. Add a large Landscape (start around 8x8 components) and sculpt a broad valley with a raised castle plateau.
4. Add a directional light with a warm low-angle sun, Sky Atmosphere, Sky Light and Exponential Height Fog. Bake/static-light where practical for Android.
5. Add a castle kit, modular stone walls, a gatehouse, towers, conifer trees, rocks and ground foliage from properly licensed assets.
6. Use PBR materials; keep texture sizes and material complexity within mobile budgets. Add LODs and collision to every major mesh.
7. In World Settings, set GameMode Override to `StrategyGameMode`. Set the map as the Editor Startup Map and Game Default Map in Project Settings.
8. Press Play. Use **W/A/S/D** to pan the strategy camera and the mouse wheel to zoom.

## Mobile controls and performance
The current camera bindings are desktop/editor prototype controls. Add an on-screen touch joystick and pinch/drag gesture input before shipping to Android. Profile on the actual target phone, use device profiles and scalable quality settings, and keep expensive desktop rendering features disabled unless the device supports them.

## Asset and build status
No third-party castle, landscape, foliage, character, animation or sound assets are bundled yet. Add assets with appropriate redistribution rights. This is a source-code milestone, not a compiled APK.
