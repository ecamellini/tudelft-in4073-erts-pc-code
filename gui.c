/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */
 
#include <curses.h>
#include <locale.h>
#include <fcntl.h>
#include <unistd.h>
#include "gui.h"
#include "status.h"
#include "protocol.h"
#include "logger.h"

int n_scroll = 0;

WINDOW *scroll_win;
WINDOW *win_status;


/*__Author: Eric Camellini__
Initializes the GUI. */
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
}


/*__Author: Eric Camellini__
Restores the terminal default status and closes the GUI. */
void gui_exit(){
  nodelay(stdscr, false);
	getch();
  endwin();
}


//http://stackoverflow.com/questions/4025891/create-a-function-to-check-for-key-press-in-unix-using-ncurses
/*Checks if a key was pressed. */
int kbhit(){
    int ch = getch();

    if (ch != ERR) {
        ungetch(ch);
        return 1;
    } else {
        return 0;
    }
}


/*__Author: Eric Camellini__
Refreshes the scroll window, clears it if it is full. */
void update_scroll(){
  wrefresh(scroll_win);
  n_scroll++;
  if(n_scroll == SCROLL_HEIGHT){
    n_scroll = 0;
    wclear(scroll_win);
  }
}


/*__Author: Eric Camellini__
Prints the string pointed by *str to the scroll window, with the colors
indicated by the color_pair_id (ids are defined in gui.h) */
void print_scroll(char *str, int color_pair_id){
  wattron(scroll_win, COLOR_PAIR(color_pair_id));
  mvwprintw(scroll_win, n_scroll, 0, str);
  wattroff(scroll_win, COLOR_PAIR(color_pair_id));
  update_scroll();
  log_console_line(str);
}


/*__Author: Eric Camellini__
Prints the status of the system in the status window. */
void print_status(){
  //Readings and pc code status
	mvwprintw(win_status,0,0,"Lift: %d, Roll: %d, Pitch: %d, Yaw: %d\n\r",(int16_t)lift,(int16_t)roll,(int16_t)pitch,(int16_t)yaw);
	mvwprintw(win_status,1,0,"Lift trim: %d, Roll trim: %d, Pitch trim: %d, Yaw trim: %d\n\r",(int16_t)lift_trim,(int16_t)roll_trim,(int16_t)pitch_trim,(int16_t)yaw_trim);
	mvwprintw(win_status,2,0,"p: %d, p1: %d, p1: %d\n\r",p,p1,p2);
	mvwprintw(win_status,3,0,"Mode: %d\n\r", mode);

  //Connection info
 	mvwprintw(win_status,5,0,"Fpga Connected: %s\n\r", fpga_connected == 1 ? "Yes" : "No");
	mvwprintw(win_status,6,0,"Joystick Connected: %s\n\r", joystick_connected ? "Yes" : "No");

  //Fpga telemetry data
  mvwprintw(win_status,8,0,"Fpga state: %d\n\r", fpga_state);
  mvwprintw(win_status,9,0,"Avg loop time: %d, Max loop time: %d\n\r", avg_control_loop_time, max_control_loop_time);
  mvwprintw(win_status,10,0,"System response: %d\n\r", system_response); //To Do
  mvwprintw(win_status,11,0,"Roll response: %d\n\r", roll_response);
  mvwprintw(win_status,12,0,"Pitch response: %d\n\r", pitch_response);
  mvwprintw(win_status,13,0,"Yaw response: %d\n\r", yaw_response);
  mvwprintw(win_status,14,0,"ae1: %d, ae2: %d, ae3: %d, ae4: %d\n\r", ae1, ae2, ae3, ae4);
	wrefresh(win_status);
}


/*__Author: Eric Camellini__
Prints the bytes of a the message pointed by *m using hexadecimal notation.
http://www.linuxquestions.org/questions/programming-9/calculating-checksum-of-a-structure-275434/*/
void dump_msg(Message *m){
	unsigned char *p = (unsigned char *) m->payload;
  int i;
	char buf[SCROLL_WIDTH];
	sprintf(((char *) &buf), "TYPE: %02X", m->type);
	print_scroll(((char *) &buf), GREEN_BLACK);
	print_scroll("PAYLOAD:", GREEN_BLACK);
	for(i=0; i<payload_size[m->type]; i++){
    //if((i&7)==0) printf("\n\r");
		sprintf(((char *) &buf), "%02X", p[i]);
    print_scroll(((char *) &buf), GREEN_BLACK);
  }
	sprintf(((char *) &buf), "CHECKSUM: %02X", m->check);
	print_scroll(((char *) &buf), GREEN_BLACK);
}
