#include "playfield.h"

#include <ncurses.h>

void Playfield::draw() {
  for (int x = 0; x < width_; x++) {
    mvaddch(0, x, '-');
    mvaddch(height_ - 1, x, '-');
  }

  for (int y = 0; y < height_; y++) {
    mvaddch(y, 0, '|');
    mvaddch(y, width_ - 1, '|');
  }

  mvaddch(0, 0, '+');
  mvaddch(0, width_ - 1, '+');
  mvaddch(height_ - 1, 0, '+');
  mvaddch(height_ - 1, width_ - 1, '+');
}

void Playfield::update() { draw(); }

void Playfield::reset() {}

int Playfield::innerHeight() const { return height_ - 2; }

int Playfield::width() const { return width_; }

int Playfield::height() const { return height_; }
