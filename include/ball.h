#pragma once

#include <random>

class Ball {
public:
  // Constructor for the Ball class, which initializes its position and the
  // playing field boundaries.
  Ball(int startX, int startY, int fieldWidth, int fieldHeight);

  // Methods to update the ball's state, handle collisions, draw it, and check
  // if it's out of bounds.
  void update();
  void bounceFromRacket();
  void draw() const;
  bool isOut() const;
  void reset();

  int positionX() const;
  int positionY() const;

private:
  // Helper method to set a random initial direction for the ball.
  void setRandomDirection();

  // Current position of the ball.
  int x;
  int y;
  // Velocity of the ball.
  int velocityX = 1;
  int velocityY = 1;
  // Maximum boundaries of the playing field.
  int maximumX;
  int maximumY;
  // Starting position of the ball.
  int startX;
  int startY;

  // Random number generator for setting the ball's initial direction.
  std::mt19937 randomEngine{std::random_device{}()};
};