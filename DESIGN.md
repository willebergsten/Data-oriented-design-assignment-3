# Design Document
* 1 ship 20 asteroids and 20 bullets that can be on the screen at once.
* The ship count stays at 1, while the numbers of asteroids and bullets change during the game.
* There can be 0 to 20 active asteroids and 0 to 20 active bullets.
* Input and active entities are checked every frame; bullets are created when firing and removed when they hit or expire.
* Systems loop through the entity pools and skip inactive entries.
* Input uses control flags; physics uses position, velocity, acceleration, and rotation; collisions use position, radius, and alive state; drawing uses position, radius, and rotation.
