#include <curses.h>

void gui_init();
void gui_exit();
int kbhit();
WINDOW *get_status_window();
void print_scroll(char *str, int color_pair_id);

#define COMMANDS_X 60
#define COMMANDS_Y 1
#define COMMANDS_WIDTH 60
#define COMMANDS_HEIGHT 7

#define SCROLL_X 1
#define SCROLL_Y 1
#define SCROLL_WIDTH 50
#define SCROLL_HEIGHT 20

#define RED_BLACK 1
#define YELLOW_BLACK 2
#define GREEN_BLACK 3
#define CYAN_BLACK 4
