# Sweet Spot Ability
 
This is a timing-based area ability written in Unreal Engine 5 (C++ and Blueprints), with swappable tuning presets, multi-target slows and stuns, and a minimal HUD.
 
https://github.com/user-attachments/assets/e16faa07-b295-4aea-a9b8-de10e5c0ab80

The ability is cast in two parts. The first press drops a zone where the crosshair is aimed, and anything inside it is slowed. Pressing again during a short gold timing window detonates the zone and stuns every target still standing in it. Recasting too early, or letting the zone expire, ends it without a stun.
 
## Features
- Ground-targeted cast aimed from the center crosshair, up to a configurable max range
- A zone that slows every target inside it while it charges
- A second press that stuns every target still inside if it lands in the gold window, with different feedback for recasting too early or missing the window
- Separate tracking for each target as it walks into or out of the zone
- Three tuning presets (`Default`, `Forgiving`, `Precise`) that can be swapped in the editor without recompiling
- A minimal HUD with a green center crosshair and a `Q` status indicator (`Q: Ready`, gold `Q: Recast`, or a cooldown countdown)
## Requirements
- Unreal Engine 5.8
- Visual Studio 2022 with the **Desktop development with C++** and **Game development with C++** workloads
- No external plugins or third-party dependencies
## Building and running
Clone the repository and open `SweetSpotAbility.uproject` in Unreal Editor. If Unreal asks to rebuild modules, click **Yes**. Alternatively, right-click `SweetSpotAbility.uproject`, select **Generate Visual Studio project files**, and build the `Development Editor` target from Visual Studio first.
 
Once the editor loads, open `Content/ThirdPerson/Lvl_ThirdPerson` and press **Alt + P** to play in the editor.
 
## Controls
- `W` `A` `S` `D` / Mouse / `Space` — move, aim, and jump
- `Q` (first press) — cast the zone at the crosshair
- `Q` (second press) — detonate the zone (stuns targets inside if timed during the gold window)
## Tuning presets
How a timing ability feels depends mostly on its sweet-spot window, radius, and cooldown, so those numbers live in a Data Table (`Content/SweetSpot/DT_SweetSpotPresets`) instead of being hardcoded.
 
To switch presets, select a row under **Sweet Spot → Tuning Preset** on the `SweetSpotAbility` component of `BP_ThirdPersonCharacter`:
 
| Preset | Profile |
| :--- | :--- |
| `Default` | The standard timing window, radius, and cooldown |
| `Forgiving` | A wider gold window, so recasts are easier to time |
| `Precise` | A tighter gold window that takes sharper timing |
 
If no row is selected, the component uses its built-in `DefaultConfig` values instead.
 
## Testing
`Lvl_ThirdPerson` has two practice dummies (`BP_PracticeDummy`) that patrol back and forth out of sync with each other, since the second one has a different speed and patrol distance. Each dummy changes color to show whether it's normal, slowed, or stunned, so it's easy to check stunning both dummies at once, a dummy walking out of the zone before detonation, and recasting too early or too late.
 
## Design Decisions
 
**Gameplay is in C++, everything visual is in Blueprints.** The ability component and the zone handle the actual logic: targeting, timers, tracking which targets are inside the zone, and cooldowns. The materials, practice dummies, tuning presets, and HUD are all Blueprints or data assets, so changing how the ability looks or feels doesn't require a C++ rebuild.
 
**The ability is a component, not part of the character.** All of the ability's state and targeting live in `USweetSpotAbilityComponent`, so the character Blueprint only does two things: pass the `Q` input to the component, and create the HUD when the game starts. The same component could be added to any other pawn without copying code from the character.
 
**The ability code doesn't know the HUD exists.** The component only exposes three getters: whether a zone is active, whether the ability is on cooldown, and how much cooldown is left. The HUD reads those values every frame. The HUD depends on the ability, but the ability doesn't depend on the HUD, so it works exactly the same with no HUD at all.
 
**Targets are tracked as they move, not just when the zone is cast.** Checking who's inside only once, when the zone spawns, would miss targets that walk in or out while it's charging. Instead, the zone keeps track of targets as they enter and leave, so the slow turns on and off as they move, and a gold recast only stuns the targets that are still inside when it goes off.
 
## Limitations
- Single-player only, with no multiplayer support.
- Placeholder visuals: it uses the UE5 mannequin, a tinted disc for the zone, and simple practice dummies instead of custom animations, effects, or sound.
- The HUD checks the ability's state every frame instead of being notified when it changes. That keeps a single indicator simple, but it wouldn't scale well to a full ability bar.
- The ability is bound directly to `Q`, with no way to remap it in-game.
 
