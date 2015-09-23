#include <curses.h>
#include <locale.h>
#include <fcntl.h>
#include <unistd.h>
#include "gui.h"
#include "status.h"

int n_scroll = 0;

WINDOW *scroll_win;
WINDOW *win_status;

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
  win_status = newwin(STATUS_HEIGHT, STATUS_WIDTH, STATUS_Y, STATUS_X);
  out_log = fopen("logs/console_log.txt","w+");
}

void gui_exit(){
  nodelay(stdscr, false);
	getch();
  endwin();
  fclose(out_log);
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

void print_status(){
	mvwprintw(win_status,0,0,"Lift: %d, Roll: %d, Pitch: %d, Yaw: %d\n\r",(int16_t)lift,(int16_t)roll,(int16_t)pitch,(int16_t)yaw);
	mvwprintw(win_status,1,0,"Lift trim: %d, Roll trim: %d, Pitch trim: %d, Yaw trim: %d\n\r",(int16_t)lift_trim,(int16_t)roll_trim,(int16_t)pitch_trim,(int16_t)yaw_trim);
	mvwprintw(win_status,2,0,"p: %d, p1: %d, p1: %d\n\r",p,p1,p2);
	mvwprintw(win_status,3,0,"Mode: %d\n\r", mode);
 	mvwprintw(win_status,5,0,"Fpga Connected: %s", fpga_connected == 1 ? "Yes" : "No");
	mvwprintw(win_status,6,0,"Joystick Connected: %s", joystick_connected ? "Yes" : "No");
	wrefresh(win_status);
	//print_telemetry();
}
