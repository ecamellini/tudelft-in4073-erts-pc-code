/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/

#include <stdlib.h>
#include "joystick_handler.h"
#include "communication.h"
#include "gui.h"
#include "logger.h"
#include "status.h"

/*__Author: Eric Camellini__
This function calls all the operations
that must be performed at program startup */
void init_program(){
  load_status();
  gui_init();
  init_logger();
	open_fpga();
	joystick_init();
}

/*__Author: Eric Camellini__
This function calls all the operations
that must be performed at program exit */
void end_program(){
	print_scroll("Program terminated, press a key to exit.", RED_BLACK);
	gui_exit();
	close_fpga();
  close_joystick();
  exit_logger();
  save_status();
	exit(0);
}
