# BlastThat

**Systems-Driven Breakout-Style Game | Unreal Engine 5.6 | C++**

BlastThat is a Breakout-inspired arcade game built in **Unreal Engine 5.6 using C++**, with a focus on deterministic gameplay behavior, collision response, procedural wave generation, modular power-ups, and clean separation between local actor behavior and global game state.

Rather than relying entirely on Unreal's built-in rigid-body simulation, the project implements its own ball movement and bounce behavior to provide direct control over trajectory, paddle influence, speed modifiers, and collision response.

The project explores several core gameplay-programming concepts:

* custom kinematic ball simulation,
* swept collision detection,
* contact-driven bounce calculation,
* Enhanced Input,
* configurable wave generation,
* polymorphic power-ups,
* transient gameplay modifiers,
* dynamic material instances,
* centralized score and wave progression,
* and persistent game state across levels.

---

# Technical Highlights

| System                       | Implementation                                         | Engineering Focus          |
| ---------------------------- | ------------------------------------------------------ | -------------------------- |
| **Ball Simulation**          | Manual velocity integration using swept actor movement | Deterministic gameplay     |
| **Collision Response**       | Reflection against collision normals                   | Vector mathematics         |
| **Paddle Bounce**            | Contact-position-based directional control             | Game feel                  |
| **Paddle Influence**         | Paddle velocity modifies outgoing ball trajectory      | Responsive interaction     |
| **Wave Generator**           | Grid, Random and Pyramid brick patterns                | Procedural gameplay        |
| **Wave Scaling**             | Increasing brick count per wave                        | Progression                |
| **Power-Up Framework**       | Base actor + specialized collection behavior           | Polymorphism               |
| **Timed Effects**            | Unreal TimerManager for temporary modifiers            | State restoration          |
| **Score System**             | GameMode-owned score + multicast delegate              | Event-driven communication |
| **Persistent Score**         | Custom GameInstance                                    | Cross-level state          |
| **Enhanced Input**           | Dedicated PlayerController → Pawn interaction          | Responsibility separation  |
| **Runtime Visual Variation** | Dynamic Material Instances                             | Data-driven presentation   |

---

# Custom Ball Simulation

One of the central systems in BlastThat is the ball movement implementation.

Instead of enabling full rigid-body simulation and allowing Unreal's physics solver to determine the ball's behavior, the ball maintains its own velocity:

```text
Ball
 │
 ├── Velocity
 ├── Move Speed
 ├── Stuck State
 └── Paddle Reference
```

Each frame, movement is calculated explicitly:

```text
Current Position
      +
Velocity × DeltaTime
      ↓
Swept World Movement
      ↓
Collision?
   ┌─────┴─────┐
   No         Yes
   │           │
Continue    Handle Hit
```

The actor uses swept movement so that collisions are still detected while the gameplay code maintains control over the resulting trajectory.

This provides deterministic behavior while still using Unreal's collision system for world interaction.

---

# Collision-Normal Reflection

When the ball collides with walls or bricks, its movement direction is reflected using the collision surface normal.

Conceptually:

```text
Incoming Velocity
        \
         \
          ●──── Surface
         │
         │ Normal
         ↑

             ↓

Mirror Velocity Around Normal

             ↓

Outgoing Velocity
```

The response is derived from:

```cpp
ImpactNormal
Velocity
MirrorVectorByNormal()
```

The resulting direction is normalized and multiplied by the current ball speed.

This maintains consistent gameplay speed while allowing the collision geometry to determine the new trajectory.

---

# Paddle-Controlled Bounce Direction

Paddle collisions are handled differently from ordinary wall collisions.

A Breakout-style game needs the player to have meaningful influence over the ball rather than simply receiving a mathematically perfect reflection.

BlastThat calculates where the ball hit relative to the paddle's center:

```text
-1.0             0              +1.0

 LEFT          CENTER           RIGHT
   │              │               │
   ▼              ▼               ▼
┌─────────────────────────────────────┐
│                PADDLE               │
└─────────────────────────────────────┘
```

The offset is normalized:

```text
Ball Y - Paddle Y
        ↓
Divide by Paddle Half Width
        ↓
Clamp [-1, +1]
```

That normalized contact position is converted into a bounce angle.

The maximum deflection is approximately:

```text
        75°
         \
          \
-----------●----------- Forward
          /
         /
       -75°
```

This means:

* center hits send the ball mostly forward,
* edge hits generate aggressive lateral trajectories,
* the player can intentionally control the next bounce.

The collision system therefore contributes directly to **game feel**, rather than merely preventing actors from intersecting.

---

# Paddle Momentum Influence

The paddle's own movement also affects the outgoing ball.

After calculating the contact-based bounce direction, the system samples the paddle's velocity and adds part of its lateral movement to the ball.

```text
Contact Position
       +
Paddle Velocity
       ↓
Final Bounce Direction
```

This creates a lightweight form of momentum transfer.

Moving the paddle while hitting the ball therefore produces a different result than remaining stationary.

The interaction gives the player another layer of control without requiring a full physical simulation.

---

# Ball Launch State

The ball initially begins attached to the paddle.

```text
Paddle
   │
   └── Ball
       bStuck = true
```

While attached, its position follows the paddle.

When the player launches:

```text
Launch Input
     ↓
Paddle
     ↓
Calculate Launch Direction
     ↓
Ball::Launch()
     ↓
bStuck = false
     ↓
Gameplay Simulation Begins
```

This keeps the launch lifecycle explicit rather than making it dependent on physics state.

---

# Enhanced Input Architecture

Input is implemented using Unreal Engine's **Enhanced Input** framework.

The PlayerController is responsible for:

```text
Input Mapping
     ↓
Input Actions
     ↓
Translate Input Intent
```

while the paddle handles the actual gameplay operation.

```text
Enhanced Input
      ↓
Player Controller
      ↓
Paddle
   ├── Move()
   └── LaunchBall()
```

This separates:

```text
"What did the player request?"
```

from:

```text
"How does the paddle perform it?"
```

The controller therefore does not contain the underlying movement implementation.

---

# Collision-Safe Paddle Movement

Paddle movement is also explicitly calculated in gameplay code.

```text
Input
  ↓
Movement Speed
  ↓
DeltaTime
  ↓
World-Space Movement Delta
  ↓
Swept Movement
```

Using swept movement prevents the paddle from simply teleporting through blocking geometry when moving at higher speeds.

---

# Procedural Wave Generation

Brick placement is controlled by a dedicated spawning system rather than manually placing every gameplay brick.

The spawner supports multiple patterns:

```text
EBrickPattern

├── Grid
├── Random
└── Pyramid
```

Pattern selection rotates according to the current wave.

```text
Wave 1 → Pattern A
Wave 2 → Pattern B
Wave 3 → Pattern C
Wave 4 → Pattern A
...
```

This keeps level variation inside a reusable generation system rather than requiring a separate manually authored map for each wave.

---

# Grid Pattern

Grid generation uses configurable:

```text
Rows
Columns
Brick Spacing
Spawn Area
```

to construct organized formations.

```text
■■■■■■■■
■■■■■■■■
■■■■■■■■
■■■■■■■■
■■■■■■■■
```

The generator calculates positions relative to its configured spawn region and clamps placements against the available bounds.

---

# Random Pattern

The random generator samples positions within the configured spawn volume.

```text
■       ■
    ■
         ■
  ■
       ■
■
```

This creates less predictable layouts using the same brick actor type and spawn pipeline.

---

# Pyramid Pattern

The pyramid generator progressively increases the number of bricks per row.

```text
       ■
      ■ ■
     ■ ■ ■
    ■ ■ ■ ■
   ■ ■ ■ ■ ■
```

All three patterns ultimately flow through the same brick gameplay architecture.

The layout algorithm changes without requiring the brick itself to know anything about level generation.

---

# Wave Scaling

The number of bricks increases according to wave progression.

Conceptually:

```text
Total Bricks =
Base Brick Count
+
Bricks Per Wave × (Current Wave - 1)
```

This gives the spawner a lightweight difficulty/progression mechanism without requiring separate hardcoded levels.

Important generation values are exposed through Unreal properties, including:

```text
Grid Rows
Grid Columns
Base Brick Count
Bricks Per Wave
Brick Spacing
Pattern Rotation
Spawn Area
```

making the wave system configurable without changing the core spawning implementation.

---

# Dynamic Brick Appearance

Spawned bricks receive individual **Dynamic Material Instances**.

```text
Brick
  ↓
Create Dynamic Material Instance
  ↓
Generate Random Color
  ↓
Set BrickColor Parameter
  ↓
Apply Material
```

This allows visually distinct bricks to share the same base material and actor implementation.

The variation is created at runtime rather than requiring a separate material asset for every brick color.

---

# Modular Brick Behavior

Bricks are responsible for their own local gameplay state:

```text
Brick
 │
 ├── Health
 ├── Power-Up Drop Chance
 ├── Power-Up Pool
 └── Spawner Reference
```

When hit:

```text
Ball Collision
     ↓
Brick::TakeHit()
     ↓
Reduce Health
     ↓
Health <= 0?
   ┌────┴────┐
   No       Yes
             ↓
      Evaluate Power-Up Drop
             ↓
       Notify Spawner
             ↓
          Destroy
```

This keeps hit-point and drop behavior local to the brick while global wave progression remains outside of it.

---

# Data-Driven Power-Up Drops

Destroyed bricks can optionally produce a power-up.

The brick exposes:

```text
PowerUpPool
PowerUpDropChance
```

and randomly selects from the configured subclasses.

```text
Brick Destroyed
      ↓
Roll Drop Chance
      ↓
Choose Power-Up Class
      ↓
Spawn At Brick Location
```

New power-up classes can therefore participate in the brick-drop system without changing the brick's destruction pipeline.

---

# Polymorphic Power-Up Framework

Power-ups derive from a shared base actor.

```text
ABThat_PowerUpBase
       │
       ├── Speed Boost
       │
       └── Ball Slowdown
```

The base class handles common behavior:

```text
Mesh
Collision Setup
Overlap Detection
Falling Movement
Lifetime
Collection
```

while subclasses specialize:

```cpp
OnCollected()
```

This avoids duplicating collision and pickup lifecycle logic for every effect.

---

# Paddle Speed Boost

The speed power-up modifies the paddle's movement speed.

```text
Collect Speed Boost
       ↓
BaseMoveSpeed × BoostMultiplier
       ↓
Temporary Increased Speed
       ↓
Timer Expires
       ↓
Restore Base Speed
```

The system also temporarily changes the paddle's material to provide visual feedback that the effect is active.

---

# Ball Slowdown

Another power-up modifies active balls.

```text
Collect Slowdown
       ↓
Find Active Ball Actors
       ↓
ApplySlow()
       ↓
BaseSpeed × SlowMultiplier
       ↓
Timer
       ↓
Restore BaseSpeed
```

The slowdown also swaps the ball's material while the modifier is active.

The effect therefore has both:

```text
Gameplay State
+
Visual State
```

and both are restored when the timer expires.

---

# Timer-Based Temporary Effects

Temporary power-ups use Unreal's `TimerManager` rather than depending on per-frame countdown state.

```text
Effect Applied
      ↓
Clear Existing Timer
      ↓
Set Modified State
      ↓
Schedule Reset Callback
      ↓
Timer Expires
      ↓
Restore Original State
```

Clearing an existing timer before starting another also gives repeated pickups predictable behavior.

---

# Centralized Game State

Global match state is owned by the GameMode.

The GameMode tracks:

```text
Score
Brick Count
Brick Spawner
```

This produces a clean flow:

```text
Brick Destroyed
      ↓
Spawner
      │
      ├── Add Score
      │
      └── Unregister Brick
                ↓
             GameMode
                ↓
       Remaining Bricks?
          ┌─────┴─────┐
         Yes          No
          │            ↓
       Continue    Spawn Next Wave
```

Individual bricks therefore do not decide when a wave ends.

---

# Event-Driven Score Updates

Score changes are exposed through a dynamic multicast delegate:

```cpp
FOnScoreChanged
```

When points are awarded:

```text
GameMode::AddScore()
       ↓
Update Score
       ↓
Broadcast OnScoreChanged
       ↓
Interested Consumers
```

This provides an event-driven integration point for systems such as UI without requiring the GameMode to know the implementation details of each listener.

---

# Persistent Score Across Levels

The active gameplay score belongs to the GameMode, while a custom GameInstance preserves the result when transitioning out of gameplay.

```text
Gameplay Level
     │
     ▼
GameMode Score
     │
 Player Dies
     ▼
GameInstance::PersistentScore
     │
     ▼
End Level
```

This demonstrates the distinction between:

```text
Per-Level State
```

and:

```text
Application-Lifetime State
```

within Unreal's gameplay framework.

---

# Death and Level Transition Flow

When the ball enters the death area:

```text
Ball
  ↓
Death Trigger
  ↓
GameMode::HandleDeath()
  ↓
Persist Score
  ↓
Short Timer
  ↓
Open End Level
```

The ball does not directly manage level loading.

Instead, it reports the gameplay event to the system responsible for global match flow.

---

# System Responsibilities

The project is divided into focused gameplay responsibilities:

```text
                    BlastThat
                        │
       ┌────────────────┼─────────────────┐
       │                │                 │
     INPUT           GAMEPLAY         PROGRESSION
       │                │                 │
PlayerController      Paddle            GameMode
       │               Ball                │
Enhanced Input        Brick            Spawner
                       │                  │
                    PowerUps          GameInstance
```

The intent is to prevent a single actor from becoming responsible for every part of the game.

---

# Source Structure

```text
Source/BreakThat/
│
├── Private/
│   │
│   ├── Ball/
│   │   └── BThat_Ball.cpp
│   │
│   ├── Breakable/
│   │   └── BThat_Brick.cpp
│   │
│   ├── End/
│   │   └── BThat_Death.cpp
│   │
│   ├── GI/
│   │   └── BThat_GameInstance.cpp
│   │
│   ├── GameMode/
│   │   └── BlastThat_GameModeBase.cpp
│   │
│   ├── Player/
│   │   ├── BThat_Paddle.cpp
│   │   └── BThat_PlayerController.cpp
│   │
│   ├── Powerups/
│   │   ├── BThat_PowerUpBase.cpp
│   │   ├── MyBThat_Slowdown.cpp
│   │   └── MyBThat_SpeedBoost.cpp
│   │
│   ├── Spawner/
│   │   └── BThat_Spawner.cpp
│   │
│   └── Wall/
│       └── BThat_Wall.cpp
│
└── Public/
    ├── Ball/
    ├── Breakable/
    ├── End/
    ├── GI/
    ├── GameMode/
    ├── Player/
    ├── Powerups/
    ├── Spawner/
    └── Wall/
```

---

# Technology

* **Unreal Engine 5.6**
* **C++**
* **Enhanced Input**
* Unreal collision and swept movement
* Unreal TimerManager
* Dynamic Material Instances
* Dynamic Multicast Delegates
* Unreal GameMode / GameInstance architecture

---

# Game Programming Concepts Demonstrated

### Custom Movement Simulation

Ball trajectory is maintained explicitly rather than outsourced completely to the physics engine.

### Vector Mathematics

Collision normals, velocity reflection, normalized contact offsets, trigonometric bounce angles, and normalized movement vectors contribute directly to gameplay behavior.

### Separation of Responsibilities

Input, actor behavior, spawning, scoring and cross-level state are owned by different systems.

### Polymorphism

Power-up subclasses specialize collection effects while sharing common pickup behavior.

### Event-Driven Design

Score changes are broadcast through a multicast delegate.

### Data-Driven Configuration

Wave parameters, brick counts, pattern rotations, power-up pools, effect durations and movement values can be configured independently from their algorithms.

### Runtime State Management

Temporary effects use timers and restore original movement/material state when complete.

---

# What This Project Demonstrates

BlastThat is intentionally smaller in scope than a large systems-heavy game, but its implementation demonstrates several important gameplay-programming fundamentals:

* implementing deterministic movement rather than depending blindly on engine defaults,
* reasoning about collision normals and reflection vectors,
* turning collision location into player-facing game feel,
* combining paddle motion with ball trajectory,
* separating input handling from pawn execution,
* using swept movement for collision-aware manual motion,
* designing reusable wave-generation algorithms,
* exposing generation parameters for iteration,
* creating runtime material variation with Dynamic Material Instances,
* designing a reusable base class for gameplay pickups,
* implementing temporary effects with safe state restoration,
* separating local actor behavior from global match progression,
* using Unreal delegates for event-driven state changes,
* and using GameInstance appropriately for data that must survive level transitions.

The project demonstrates how even a mechanically straightforward arcade game can benefit from **explicit gameplay architecture, controllable simulation, reusable systems, and deliberate game-feel engineering**.

---

# Running the Project

## Requirements

* Unreal Engine **5.6**
* Visual Studio or another Unreal-compatible C++ development environment

## Clone

```bash
git clone https://github.com/WARL0RD-11/BlastThat.git
```

Open:

```text
BreakThat.uproject
```

with Unreal Engine 5.6 and compile the C++ module when prompted.

---

## Repository

**BlastThat**
Unreal Engine 5.6 / C++ Gameplay Programming Project
