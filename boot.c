/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "joystick_handler.h"
#include "communication.h"
#include "gui.h"
#include "logger.h"
#include "status.h"
#include "sender.h"
#include "main.h"

#define INITIAL_DELAY 1 //Seconds
#define FINAL_DELAY 1 //Seconds

/*__Author: Eric Camellini__
This function calls all the operations
that must be performed at program startup */
void init_program(){
  load_status();
  init_logger();
	open_fpga();
  joystick_init();
  start_fpga_program();
  fprintf(stderr, "Starting application...");
  sleep(INITIAL_DELAY);
  gui_init();
  send_params();
}

/*__Author: Eric Camellini__
This function calls all the operations
that must be performed at program exit, after setting the
QR in safe mode. */
void end_program(){
  if(fpga_state == SAFE_MODE){
    print_scroll("Terminating program...", RED_BLACK);
    sleep(FINAL_DELAY);
    change_mode(EXIT_MODE);
  	print_scroll("Program terminated, press a key to exit.", RED_BLACK);
  	gui_exit();
  	close_fpga();
    close_joystick();
    exit_logger();
    save_status();
  	exit(0);
  }else{
    print_scroll("Go to safe mode before terminating the program.\n", RED_BLACK);
  }
}
