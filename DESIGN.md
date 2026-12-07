# Design questions

## Entities
* There's going to be 1 ship and 7 asteroids and there will be 7 bullets.

## Constants?
* The ship, asteroids and bullets data is stored inside constant arrays according to the amount listed on the Entity question.

## How often data is accessed 
* The data for the ship is accessed every time you do an input.
* The data for the asteroids is accessed every frame to update position and rotation.
* The data for the bullets is accessed every frame after input and is not accessed after the deletion of all bullets on screen.

## Data in bursts, loops?
* The physics, collisions and drawing functions loop over arrays therefore accessing data every frame.

## Which fields each system has
* The Physics system needs the positions, velocity, rotation and accelaration. 
* The Drawing system needs the position, texture(PNG), scale and rotation.
* The Collision system needs the position and radius.
