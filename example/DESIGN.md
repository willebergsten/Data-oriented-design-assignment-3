# Data layout

## Entities and storage

The game has one ship, seven asteroids, and one hundred bullet slots. Their capacities are compile-time constants. Slots remain allocated for the whole run; an `active` flag indicates whether each asteroid or bullet is currently in play.

All entities use parallel arrays in `PhysicsData`, indexed by entity. The first index is reserved for the ship, the next seven for asteroids, and the remaining indexes for bullets. No per-entity objects or allocations are used.

## Access patterns

The input and physics systems read the ship state every frame. Physics loops across active entities every frame. Collisions loop over the ship and asteroid ranges and then bullet and asteroid ranges. Drawing loops over active entities and reads their positions, type, and render scale.

## Fields by system

- **Input** writes thrust, steering, hyperspace, and fire requests.
- **Physics** reads and writes position, velocity, acceleration, rotation, angular velocity, type, and active state. Ship cooldown, invulnerability, and respawn timers are stored separately.
- **Collisions** reads active state, position, and radius; it deactivates hit entities and starts ship respawn.
- **Drawing** reads active state, type, position, rotation, and scale, plus the ship's invulnerability state.
