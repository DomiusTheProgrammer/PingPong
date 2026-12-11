#include "racket.h"

#include <algorithm>
#include <ncurses.h>

Racket::Racket(int initialY, int initialX, int fieldHeight)
    : maximumY(std::max(0, fieldHeight - 1)),
      y(std::clamp(initialY, 0, maximumY)), x(initialX) {}

void Racket::drawRacket() const { mvaddch(y + 1, x, '|'); }
void Racket::moveUp() {
  if (y > 0) {
    y--;
  }
}

void Racket::moveDown() {
  if (y < maximumY) {
    y++;
  }
}

int Racket::positionX() const { return x; }

int Racket::positionY() const { return y; }

void Racket::updatePos() { y = std::clamp(y, 0, maximumY); }