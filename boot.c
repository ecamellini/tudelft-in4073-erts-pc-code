#include <stdlib.h>
#include "joystick_handler.h"
#include "protocol.h"
#include "communication.h"
#include "gui.h"


void init_program(){
  gui_init();
	open_fpga();
	joystick_init();
}

void end_program(){
	print_scroll("Program terminated, press a key to exit.", RED_BLACK);
	gui_exit();
	close_fpga();
  close_joystick();
	exit(0);
}
