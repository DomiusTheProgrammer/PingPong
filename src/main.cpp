#include "ball.h"
#include "playfield.h"
#include "racket.h"

#if defined(_WIN32) || defined(_WIN64)
#include <conio.h>
#include <windows.h>

// Windows-specific initialization if needed
#endif

// ncurses library for terminal handling
#include <ncurses.h>

int main() {
  // Create playfield, rackets, and ball
  Playfield playfield(21, 10);
  Racket racket1(4, 1, playfield.innerHeight());
  Racket racket2(4, 19, playfield.innerHeight());
  Ball ball(10, 5, playfield.width(), playfield.height());

  int score1 = 0;
  int score2 = 0;

#if defined(_WIN32) || defined(_WIN64)

#endif

#if !defined(_WIN32) && !defined(_WIN64)
  // init struct and start ncurses mode
  initscr();
  // No echoing of typed characters and input is sent directly to the program
  noecho();
  // Disable line buffering, sends input immediately to the program
  cbreak();
  // Hide the cursor with curs_set(0)
  curs_set(0);
  // Enable function keys and arrow keys
  keypad(stdscr, TRUE);
  // Make getch non-blocking and return ERR if no input is available
  // stdscr is the default window for ncurses functions
  nodelay(stdscr, TRUE);

  // Game loop
  while (true) {
    // Get user input for this frame
    const int key = getch();

    // Process user input for this frame
    // Player 1 controls
    if (key == 'w') {
      racket1.moveUp();
    }
    if (key == 's') {
      racket1.moveDown();
    }
    // Player 2 controls
    if (key == KEY_UP) {
      racket2.moveUp();
    }
    if (key == KEY_DOWN) {
      racket2.moveDown();
    }
    // By pressing q the console game will exit
    if (key == 'q') {
      break;
    }
    // Update ball position and check for collisions
    ball.update();
    // Check for collision with racket 1
    if (ball.positionX() == racket1.positionX() &&
        ball.positionY() == racket1.positionY() + 1) {
      ball.bounceFromRacket();
    }
    // Check for collision with racket 2
    if (ball.positionX() == racket2.positionX() &&
        ball.positionY() == racket2.positionY() + 1) {
      ball.bounceFromRacket();
    }
    // Checking goal and scoring
    // Check if the ball is out of bounds and update the score accordingly
    if (ball.isOut()) {
      if (ball.positionX() < 1) {
        score2++;
        // Ball went out on the left side, point for player 2
        if (score2 == 20 && score1 < 20) {
          mvprintw(playfield.height() + 2, 0, "Matchball");
        } else if (score2 >= 21) {
          mvprintw(playfield.height() + 2, 0, "Player 2 wins!");
          refresh();
          napms(2000);
          break;
        }
      } else {
        score1++;
        // Ball went out on the right side, point for player 1
        if (score1 == 20 && score2 < 20)
          mvprintw(playfield.height() + 2, 0, "Matchball");
        if (score1 >= 21) {
          mvprintw(playfield.height() + 2, 0, "Player 1 wins!");
          refresh();
          napms(2000);
          break;
        }
      }
      // Reset ball to middle of the field
      ball.reset();
    }
    // Delete previous frame from the screen
    clear();
    // Redraw all and display the updated game state
    playfield.draw();
    racket1.drawRacket();
    racket2.drawRacket();
    ball.draw();
    // Display the score again
    mvprintw(playfield.height() + 1, 0, "Score: %d - %d", score1, score2);
    // Refresh the screen to show the updated game state
    refresh();
    // Wait for a short period before the next frame
    napms(200);
  }

#endif
  endwin();
  return 0;
}
