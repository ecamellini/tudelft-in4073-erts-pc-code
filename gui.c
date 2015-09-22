#include <curses.h>
#include <locale.h>
#include "gui.h"

n_scroll = 0;

WINDOW *scroll_win;
WINDOW *commands;

FILE *out_log;

void gui_init(){
  initscr();
  cbreak(); //raw() to disable CTRL-c or CTRL-z
  noecho();
  curs_set(FALSE);
  setlocale(LC_ALL, "");
  nodelay(stdscr, true);
  start_color();
  init_pair(RED_BLACK, COLOR_RED/*fg*/, COLOR_BLACK/*bg*/);
  init_pair(YELLOW_BLACK, COLOR_YELLOW/*fg*/, COLOR_BLACK/*bg*/);
  init_pair(GREEN_BLACK, COLOR_GREEN/*fg*/, COLOR_BLACK/*bg*/);
  init_pair(CYAN_BLACK, COLOR_CYAN/*fg*/, COLOR_BLACK/*bg*/);
  scroll_win = newwin(SCROLL_HEIGHT, SCROLL_WIDTH, SCROLL_Y, SCROLL_X);
  commands = newwin(COMMANDS_HEIGHT, COMMANDS_WIDTH, COMMANDS_Y, COMMANDS_X);
  out_log = fopen("logs/console_log.txt","w+");
}

void gui_exit(){
  endwin();
  close(out_log);
}

//http://stackoverflow.com/questions/4025891/create-a-function-to-check-for-key-press-in-unix-using-ncurses
int kbhit(){
    int ch = getch();

    if (ch != ERR) {
        ungetch(ch);
        return 1;
    } else {
        return 0;
    }
}

void update_scroll(){
  wrefresh(scroll_win);
  n_scroll++;
  if(n_scroll == SCROLL_HEIGHT){
    n_scroll = 0;
    wclear(scroll_win);
  }
}

void print_scroll(char *str, int color_pair_id){
  wattron(scroll_win, COLOR_PAIR(color_pair_id));
  mvwprintw(scroll_win, n_scroll, 0, str);
  wattroff(scroll_win, COLOR_PAIR(color_pair_id));
  update_scroll();
  fprintf(out_log, "%s\n\r", str);
}

WINDOW *get_status_window(){
  return commands;
}
