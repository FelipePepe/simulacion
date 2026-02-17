# Project Guidelines

## Overview

Simulación interactiva 2D de sistemas complejos con tres pueblos (A, B, C) y relaciones dinámicas que pueden volverse irreversibles. Sistema de paso por turnos con eventos aleatorios y mecánicas de embargo, escaramuzas y guerra.

**Plataforma objetivo**: Raspberry Pi (uConsole, Linux ARM)  
**Lenguaje**: C (C99 estándar)  
**Renderizado**: SDL2 + OpenGL ES 2.0 (shaders)

## Architecture

### Modular Structure

```
src/
├── main.c              # Entry point, main loop
├── world.h/.c          # World state container (towns, relations, turn, logs)
├── town.h/.c           # Town entity: recursos, estabilidad, producción/consumo
├── relation.h/.c       # Relation: trust, trade, tension, state machine
├── simulation.h/.c     # Logic engine: consumption, production, trade, irreversibility
├── events.h/.c         # Random events (drought, energy crisis, etc.) + RNG
├── input.h/.c          # Keyboard handling (N=next turn, 1/2/3=select, H/P/C actions)
├── renderer.h/.c       # OpenGL ES 2.0 rendering setup and draw calls
└── gl_utils.h/.c       # Shader compilation, primitive drawing (circles, lines, rects)
```

**Key separation**:
- `world.*`: Pure data container, no logic
- `simulation.*`: All turn logic, irreversibility checks
- `events.*`: RNG deterministic (xorshift32), 8% chance per turn
- `renderer.*`: OpenGL state, no game logic

## Code Style

- **C99 standard**: Use `//` comments, but avoid C++ features
- **Naming**: `snake_case` for functions/variables, `PascalCase` for types/enums
- **Constants**: `#define` macros for thresholds (UPPERCASE)
- **Headers**: Always include guards, forward declarations when needed
- **No heap allocation**: Fixed arrays (3 towns, 3 relations, 10 log entries)

Example from [src/town.h](src/town.h):
```c
typedef struct {
    char name[32];
    float water, food, energy;
    float stability, prosperity, aggression;
    int low_resource_turns;
} Town;
```

## Build and Test

### Dependencies

Install on Raspberry Pi:
```bash
sudo apt-get install libsdl2-dev libgles2-mesa-dev
```

### Compilation

```bash
make                    # Build tres_pueblos
make clean              # Remove objects and binary
```

Makefile uses:
- `sdl2-config --cflags --libs` for SDL2 flags
- `-lGLESv2 -lm` for OpenGL ES 2.0 and math
- Target: ARM Linux (default on Raspberry Pi)

### Running

```bash
./tres_pueblos
```

Controls:
- `N`: Next turn (avanza simulación)
- `1/2/3`: Select town A/B/C
- `TAB`: Cycle through relations (AB → BC → CA)
- `H` → `W/F/E` → `1/2/3`: Help (send Water/Food/Energy to target town)
- `P`: Pact (reduce tension, cost energy)
- `C`: Close borders (+stability, -trust with neighbors)
- `R`: Reset world
- `ESC/Q`: Quit

## Simulation Rules (Criticals)

### Resource Management
- Base consumption per turn: water -2, food -2, energy -2
- Base production per turn: water +1.5, food +1.5, energy +1.0
- Production bonus: `+ (prosperity * 0.02)`
- Critical threshold: `< 20` triggers low_resource_turns counter

### Irreversibility (Core Mechanic)

**EMBARGO lock-in**:
```c
if (trust < 20) {
    state = EMBARGO;
    embargo_locked = 1;
}
// Recovery requires stable_recovery_turns >= 10
// where "stable" = tension < 35 AND no critical resources in both towns
```

**SKIRMISH escalation**:
```c
if (tension > 80 for 2 turns) → state = SKIRMISH
```

**WAR escalation**:
```c
if (skirmish_turns >= 3 OR (aggression > 85 AND critical_resources)) → state = WAR
// In WAR: trust → 0, tension → 100, production -70%, stability decays
```

See [src/relation.c](src/relation.c) for `relation_update_state()` implementation.

### Trade Rules

- Automatic trade only if: `trust > 55 AND tension < 50 AND state not in {EMBARGO, WAR}`
- Transfers 2 units from highest resource to lowest in partner
- Trade coefficient increases slowly during active trade, drops fast during conflict

## OpenGL ES 2.0 Specifics

### Context Setup
```c
SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
```

### Rendering Strategy

- **Shaders**: Flat color vertex/fragment shaders (see [src/gl_utils.c](src/gl_utils.c))
- **Primitives**:
  - Circles: Triangle fan (24-32 segments) for town nodes
  - Lines: Thick quads between towns (color varies by RelationState)
  - Rects: HUD bars for resources (water/food/energy/stability)
- **Color coding**:
  - Towns: Green (stable) → Yellow → Red (unstable)
  - Relations: Gray (NEUTRAL), Blue (ALLIANCE), Orange (EMBARGO), Red (SKIRMISH/WAR)

**No texture dependencies**: Avoid bitmap fonts to keep it lightweight; use colored rectangles for HUD.

## Project Conventions

### RNG Determinism
Always use `rng_next()` from [src/events.c](src/events.c) - xorshift32 algorithm. Seed stored in `world.rng_state`.

### Logging
- Circular buffer: 10 messages, `world.log_index` wraps around
- Format: `"Turn X: Event description"` (max 128 chars)
- Add via `world_add_log(world, message)`

### Constants (define in implementation files)
```c
// Resource thresholds
#define RESOURCE_CRITICAL 20.0f
#define RESOURCE_MAX 100.0f

// Trust/tension thresholds
#define TRUST_EMBARGO_THRESHOLD 20.0f
#define TENSION_SKIRMISH_THRESHOLD 80.0f
#define TENSION_STABLE_THRESHOLD 35.0f

// State transition counters
#define CRISIS_TURNS_THRESHOLD 3
#define EMBARGO_RECOVERY_TURNS 10
#define TENSION_HIGH_TURNS_FOR_SKIRMISH 2
#define SKIRMISH_TURNS_FOR_WAR 3
```

## Common Pitfalls

- **Don't mix game logic in renderer**: Keep `renderer_draw()` pure visualization
- **Clamp all float values**: Resources [0, 100], trust/tension/trade [0, 100]
- **Check state before actions**: Pact requires `trust > 40`, etc.
- **Handle SDL_QUIT event**: Properly clean up GL context and SDL before exit
- **Viewport on resize**: Call `glViewport()` when window size changes

## Memory Management

- **No malloc/free**: All structures on stack or static
- **Cleanup order**:
  1. `glDeleteProgram(shader_program)`
  2. `glDeleteBuffers(vbo)`
  3. `SDL_GL_DeleteContext(gl_context)`
  4. `SDL_DestroyWindow(window)`
  5. `SDL_Quit()`
