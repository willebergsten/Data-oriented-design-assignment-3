# Assignment 3: Asteroids

This assignment can be done in groups of two, or individually.

This assignment has the following objectives:

* Design the game around **data** instead of around classes
* Split data by how it is used, not by what the objects *are*
* Practice writing simple systems that transform data in a loop

## Build and Run

The repository has the same structure as the previous assignments:

```
w0039e-a3/
├── main.cpp           # starting point: opens a window and draws to it
├── data/sprites/      # ship.png, asteroid.png (put your sprites here)
├── ext/raylib/        # raylib headers and the prebuilt library
├── bin/               # build output (ignored by git)
├── .vscode/           # build and debug tasks
└── .gitignore         # List of files/directories that cannot be added to the git repo.
```

Build and run the same way as before:

```bash
g++ main.cpp -o bin/asteroids -Iext/raylib/include -Lext/raylib/lib -lraylib -lm -lX11 -ldl -lrt -pthread
./bin/asteroids
```

When your code is split across several files, list every `.cpp` file on the command line and do not compile `.h` files. `Ctrl + Shift + B` builds and `F5` debugs in VS Code.

The same troubleshooting notes as assignment 1 apply - the prebuilt `ext/raylib/lib/libraylib.a` is a Linux static library built against a newer glibc, so `undefined reference to __isoc23_...` means you need your distribution's `libraylib-dev` package or a raylib built from source.

# ASTEROIDS

Your task is to implement some aspects of the classic game **Asteroids**.

The resulting game should look something like this:

![Asteroids](asteroids.gif)

Sprites: [ship.png](data/sprites/ship.png), [asteroid.png](data/sprites/asteroid.png). Place them in the `data/sprites/` folder and load them with `LoadTexture()`. Note that raylib resolves paths relative to the working directory, so either run from the repository root or use `../data/sprites/ship.png` when running from `bin/`. Drawing the entities with `DrawTextureRotated()` or with plain shapes (`DrawCircle()`, `DrawTriangle()`) are both fine.

You do not need menus, sound, high scores saved to disk, or similar features.

## The rules for this assignment

These are the rules that make this a data-oriented assignment:

* **No inheritance and no polymorphism.** No base classes, no `virtual` methods, no dynamic dispatch.
* **No per-entity allocation.** No `new` for asteroids, bullets or the ship. Entities are rows in a table of data.
* **No methods that work on one object.** Work is done by functions that iterate over the data - a physics system, a collision system, a draw system.
* **Fixed-size arrays allocated once** at startup. Nothing is reallocated inside the game loop.
* **`main.cpp` contains only `main()`.** The frame is three calls: input, update, draw. Everything else lives in its own `.h`/`.cpp` pair.

## Task Breakdown

### 1. Describe the data before writing code

Before you write the game, write down what data exists and how it is used. Answer these questions:

* How many entities are there? One ship, ten asteroids, a hundred bullets?
* Is that number constant, or does it change during the game?
* Is it a span? Between which numbers?
* How often is each piece of data accessed - every frame, or only when something happens?
* Is the data accessed in bursts (a loop over everything), or sporadically (one entity at a time)?
* Which fields does each system actually need?

Put your answers in a comment block at the top of `main.cpp`, or in a short `DESIGN.md`. This is part of the submission, and it is what your layout should be justified by.

### 2. Structure your data

Structure your data according to your answers to the questions above.

>
> Do *not* write `class Asteroid { Vector2 position; Vector2 velocity; float radius; int spriteId; Color color; };`. That would end up an array of objects: the physics system then reads memory that only the drawing system cares about, which adds a coupling between unrelated data.

### 3. Systems are functions that transform data

Write one function per transform, and let each function loop over the rows it needs. E.g.:

```c++
void HandleInput(const InputData& input, ShipData& ship);
void UpdatePhysics(PhysicsData* data, int count, float timeStep);
void CheckCollisions(const PhysicsData* data, int count);
void Draw(const PhysicsData* physics, const RenderData* render, int count);
```

`main()` then becomes a loop that calls the systems in order. Nothing else.

### 4. Input

* Thrust: `Up` arrow or `W`.
* Rotate clockwise / counter-clockwise: `Right`/`Left` arrows or `D`/`A`.
* Hyperspace: `Space`.

Input should not move the ship directly. It should write to the data - an acceleration, an angular velocity or rotation, or a request for a teleport - and the physics system applies it.

### 5. Physics

Each frame, for every entity:

```
if thrust is applied (ship only)
{
    acceleration.x += shipThrust * sin(shipHeading) * timeStep;
    acceleration.y -= shipThrust * cos(shipHeading) * timeStep;
}

position        += velocity * timeStep;
velocity        += acceleration * timeStep;
rotation        += angularVelocity * timeStep;
acceleration     = 0;
```

The time step is the elapsed time between frames (`GetFrameTime()` or the delta you compute yourself). Multiplying by the time step is what keeps the game from being frame-rate dependent, so the player does not experience the game speeding up or slowing down.

Asteroids should get a random velocity, scale and rotational speed when they are created.

### 6. Screen wrapping

When an entity leaves the screen on one side, it comes back on the opposite side. Check the position against the screen bounds and move the entity to the other edge. Do this in the physics system, not in the draw system.

### 7. Hyperspace

Pressing `Space` teleports the ship to a random position on the screen. Give it a short cooldown so it cannot be spammed, and a brief period of invulnerability after the jump. Keep the cooldown as data (a timer per entity), not as a member of a `Ship` class.

### 8. Shooting

Bullets are entities in the same table as the asteroids. When the player fires:

* Add a physics simulated body, its position to the nose of the ship, and its velocity to the ship heading times a bullet speed.
* remove it when it leaves the screen or hits an asteroid.

A bullet that hits an asteroid destroys both. Splitting the asteroid into two smaller ones is encouraged once the rest works.

### 9. Collisions, death and respawn

Collisions are a system that loops over the data and compares them. Two circles overlap when the distance between their centres is smaller than the sum of their radii; the same test as in assignment 2.

* Ship hits asteroid: the ship dies, and respawns at the centre of the screen after a short delay with zero velocity.
* Bullet hits asteroid: both are removed.

## Requirements

* Data layout is justified by the design questions in step 1.
* No classes, no inheritance, no virtual functions, no per-entity `new/delete`.
* At least four systems: input, physics, collisions, draw.
* Screen wrapping, hyperspace, shooting, death and respawn.
* Comment your code where necessary to explain important decisions.

---

# Delivery

Submit your code to the Gscept VCS (Git) and submit your repository link to Canvas.

## Submission

* Repository URL
* Commit hash
* Git username

Do not commit binaries or temporary files. `bin/` and `build/` are already in `.gitignore`, so build output should not be committed.

A good idea is to re-clone your repository into a separate folder after you have pushed, and make sure that it compiles and runs without errors - or ask a fellow student to test it.

> **Note:** Remember to comment your code thoroughly. Make sure you build, run and test your submission *before* handing it in.
