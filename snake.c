#include <curses.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
  initscr(); // initializes screen
  cbreak();
  noecho();
  curs_set(0);

  int hud_width = 18;
  int scr_height = 20;
  int scr_width = 40;

  int posX = scr_width / 2; // places snake at center of the window
  int posY = scr_height / 2;

  int foodX = 1 + rand() % (scr_width - 2); // % 20 limits the random position from exceeding 20, i think?
  int foodY = 1 + rand() % (scr_height - 2);

  int dirX = 1; // makes the snake start going right
  int dirY = 0; // prevents snake from moving up at startup

  int score = 0;
  int dead = 0;

  WINDOW* win = newwin(scr_height, scr_width, 0, 0);
  WINDOW* hud = newwin(scr_height, hud_width, 0, scr_width);
  refresh(); 
  keypad(win,true);
  nodelay(win, true);

  box(win, 0, 0);
  box(hud, 0, 0);
  wrefresh(win);
  mvwprintw(hud, 1, 2, "Score: %d", score);
  wrefresh(hud);

  while (1) { // 1 = true, i dont want to include another library...
    int pressed = wgetch(win); 

    if (pressed == 'q') {
      break;
    }
    if (dead) {
     if (pressed == KEY_BACKSPACE || pressed == 127 || pressed == '\b') {
      dirX = 1;
      dirY = 0;
      foodX = 1 + rand() % (scr_width - 2);;
      foodY = 1 + rand() % (scr_height - 2);;
      posX = scr_width / 2;
      posY = scr_height /2;
      score = 0;
      dead = 0;

      box(hud, 0, 0);
      mvwprintw(hud, 1, 2, "Score: %d", score);
      wrefresh(hud);
     } 
    } else {
    if (pressed == KEY_LEFT) {
        dirX = -1; // changes dir to left
        dirY = 0;
     } else if (pressed == KEY_RIGHT) {
        dirX = 1; // changes dir to right
        dirY = 0;
     } else if (pressed == KEY_UP) {
        dirX = 0;
        dirY = -1; // changes dir to up
     } else if (pressed == KEY_DOWN) {
        dirX = 0;
        dirY = 1; // changes dir to down
     }
         posX += dirX; // X position of snake is the sum of the initial position with the dir
    posY += dirY; // Y position of snake is the sum of the initial position with the dir
    
    if (posX <= 0 || posX >= scr_width - 1 || posY <= 0 || posY >= scr_height - 1) {
      dead = 1; // if you go out of bounds, you die
    } else if (posX == foodX && posY == foodY){
      score++;
        do {
          foodX = 1 + rand() % (scr_width - 2); // just regular shit
          foodY = 1 + rand() % (scr_height - 2);
        } while (foodX == posX && foodY == posY);
        mvwprintw(hud, 1, 2, "Score: %d", score);
        wrefresh(hud);
      }
    }
    werase(win); 
    box(win, 0, 0);

    if (dead) {
      mvwprintw(win, scr_height / 2 - 1, 3, "You died");
      mvwprintw(win, scr_height / 2, 3, "Backspace to restart");
    } else {
      mvwaddch(win, foodY, foodX, '&');
      mvwaddch(win, posY, posX, '*');
    }

    wrefresh(win);

    usleep(125000);
  }
  delwin(hud); 
  delwin(win);
  endwin();

}
