#include "ball.h"

#include <ncurses.h>

// Implementation of the Ball class, which represents the ball in the game.
Ball::Ball(int startX, int startY, int fieldWidth, int fieldHeight)
    : x(startX), y(startY), maximumX(fieldWidth - 2), maximumY(fieldHeight - 2),
      startX(startX), startY(startY) {
  setRandomDirection();
}
// Sets a random initial direction for the ball.
void Ball::setRandomDirection() {
  // Generate a random initial direction for the ball.
  std::uniform_int_distribution<int> direction(0, 1);
  // If the random number is 0, set the velocity to -1, otherwise set it to 1.
  velocityX = direction(randomEngine) == 0 ? -1 : 1;
  velocityY = direction(randomEngine) == 0 ? -1 : 1;
} 

// Updates the ball's position and handles collisions with the boundaries.
void Ball::update() {
  // Update the ball's position based on its current velocity.
  x += velocityX;
  y += velocityY;
  // Check for collision with the top and bottom boundaries and reverse the
  // vertical velocity if necessary.
  if (y <= 1 || y >= maximumY) {
    velocityY = -velocityY;
  }
}

void Ball::bounceFromRacket() {
  // Reverse the horizontal velocity to simulate bouncing off a racket.
  velocityX = -velocityX;
}

void Ball::draw() const {
  // mvaddch moves the cursor to the specified position and adds a character.
  mvaddch(y, x, 'o');
}

int Ball::positionX() const { return x; }

int Ball::positionY() const { return y; }

bool Ball::isOut() const {
  // Check if the ball has gone out of the horizontal boundaries.
  return x < 1 || x > maximumX;
}

void Ball::reset() {
  // Reset the ball's position to the starting coordinates and set a new random
  // direction.
  x = startX;
  y = startY;
  setRandomDirection();
}
