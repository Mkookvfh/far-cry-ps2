# BLOOD ISLAND — Development Roadmap

> Platform: native PlayStation 2 (Emotion Engine / GS), C + PS2SDK  
> Working branch: `milestone-3-world-roadmap`  
> Planning rule: preserve the existing ELF/ISO build, make small reviewable changes, and verify each milestone with GitHub Actions. A successful build is not proof that the game has been visually tested on PCSX2 or real hardware.

## Current baseline (source review)

- The repository has a PS2SDK Makefile and a GitHub Actions workflow for ELF and ISO artifacts.
- The main loop polls the controller and updates the player, but currently draws the Foundation/HUD screen only.
- Terrain currently provides a height function; it does not yet submit a visible terrain mesh.
- The 3D prototype is separate from the main game loop.
- Player movement, jumping, stamina, and camera look are currently updated once per frame rather than scaled by elapsed time.
- The Milestone 2 task panel currently displays fixed green indicators instead of measured feature status.
- README controls and the in-game control panel need one consistent mapping.
- Visual behavior on PCSX2 and physical PS2 remains unverified.

## Development principles

1. Keep the game native to PS2SDK; do not introduce desktop-only dependencies.
2. Keep the existing `make`, `make iso`, and GitHub Actions artifact names working.
3. Prefer fixed-size buffers, bounded draw packets, and predictable memory use.
4. Implement one feature at a time and build after every milestone.
5. Do not mark a feature complete until its acceptance checks pass.
6. Prioritize exploration, navigation, environmental interaction, and stable controls.

## Milestones

### M0 — Stabilize and document the baseline
- Confirm the current source tree, Makefile object list, and workflow.
- Correct stale milestone labels and control documentation.
- Record the current build run and clearly distinguish build success from emulator/hardware testing.
- Add a concise known-issues list.

**Acceptance:** README matches the actual source; ELF and ISO jobs remain green.

### M1 — Frame timing and player correctness
- Pass a bounded delta-time value from the main loop into player and camera updates.
- Clamp unusually large frame deltas to avoid jumps after stalls.
- Make movement, look sensitivity, jump/gravity, stamina drain, and stamina recovery time-based.
- Move jump-edge tracking into the player state instead of a function-local static variable.
- Keep player coordinates within the island bounds and validate ground-height transitions.

**Acceptance:** identical input over the same elapsed time produces approximately consistent movement; no single-frame jump or stamina spikes after a pause; ELF/ISO build.

### M2 — Real 3D rendering foundation
- Add a small, explicit 3D camera/projection path compatible with the PS2 GS.
- Add bounded triangle submission and depth-buffer state management.
- Keep the existing 2D text and HUD path available as an overlay.
- Add diagnostic modes for wireframe/flat-color rendering where practical.
- Confirm packet capacity checks include all new geometry commands.

**Acceptance:** a test triangle and depth-order test render in the main executable; HUD remains readable; no packet overflow; ELF/ISO build.

### M3 — Visible island terrain
- Generate a coarse grid mesh from the existing terrain height function.
- Split the island into manageable patches so geometry can be culled or updated independently.
- Use flat-shaded color bands for beach, grassland, hills, and mountain regions before adding textures.
- Keep the ocean/outer boundary visually distinct.
- Add simple terrain bounds and a safe player spawn point.

**Acceptance:** the main game loop displays a recognizable island surface; the player remains above the terrain; stable frame time on the target configuration.

### M4 — Camera, navigation, and collision
- Connect the player position and camera orientation to the 3D view.
- Add ground following, slope limits, and simple obstacle collision.
- Prevent walking through the island boundary or falling through the terrain.
- Tune analog dead zones and look sensitivity.
- Keep a reliable fallback/reset position for invalid coordinates.

**Acceptance:** controller input visibly moves the camera through the world; terrain and obstacles block movement correctly.

### M5 — Exploration environment
- Add low-cost landmarks such as rocks, trees, paths, ruins, lookout points, and simple structures.
- Use distance-based visibility and reusable geometry to reduce GS workload.
- Add contextual interaction points and collectible/environmental discovery markers.
- Keep asset formats and memory budgets appropriate for PS2.

**Acceptance:** landmarks are visible and discoverable without exhausting packet or memory budgets.

### M6 — HUD, objectives, and save data
- Replace fixed task indicators with real feature/status values.
- Add a clean exploration HUD: location, objective, interaction prompt, and player condition.
- Make pause/settings screens consistent with the actual controller mapping.
- Define a versioned save structure and validate save data before loading.
- Document memory-card support only after the implementation is tested.

**Acceptance:** HUD reflects actual runtime state; controls match README; invalid save data cannot crash startup.

### M7 — Audio, atmosphere, and polish
- Add ambient environment audio and simple feedback for interactions.
- Add inexpensive sky/time-of-day color changes and optional weather effects.
- Add animation only where it fits the memory and performance budgets.
- Keep effects scalable or disableable for slower hardware.

**Acceptance:** visual/audio effects can be enabled without breaking controls, rendering, or build.

### M8 — Performance and release validation
- Profile CPU, GS packet usage, VRAM, and memory-card/RAM use.
- Reduce geometry and draw calls where necessary; add distance-based detail.
- Test repeated scene transitions, long sessions, controller disconnect/reconnect, and save/load.
- Run ELF and ISO builds from a clean checkout.
- Test on PCSX2 with a user-provided BIOS where available; separately record real-hardware results if tested.

**Acceptance:** clean ELF and ISO builds; no known critical runtime faults in the tested environment; release notes state exactly which environments were tested.

## Immediate priority queue

1. M0: update documentation to match the current source.
2. M1: implement delta-time updates and fix jump edge tracking.
3. M2: build a minimal 3D triangle/depth test in the main renderer.
4. M3: generate and display the first terrain grid.
5. M4: connect camera, player, terrain height, and collision.
6. Continue through M8 only after the prior acceptance checks pass.

## Known risks

- The GS is not a desktop GPU; a generic OpenGL-style renderer cannot be assumed.
- Z-buffer allocation alone does not prove that depth-tested 3D geometry is being drawn correctly.
- The current Foundation UI consumes draw-packet space; 3D geometry needs explicit packet budgeting.
- A green GitHub Actions run proves compilation/package steps only, not visual correctness or playability.
- The PS2 visual target must be tested in an emulator or on hardware before claiming completion.
