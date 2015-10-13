/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "joystick_handler.h"
#include "communication.h"
#include "gui.h"
#include "logger.h"
#include "status.h"
#include "sender.h"
#include "main.h"

#define INITIAL_DELAY 1 //Seconds
#define FINAL_DELAY 1 //Seconds

#define UPLOAD_SUCCESS_STRING "\b\b\b\bDone!\n"
#define UPLOAD_SCRIPT "./fpga_upload 2>&1" //Script, with stderr redir to stdout


/*__Author: Eric Camellini__
Function that calls the script to upload the fpga proram and checks
if the operation was successful.*/
bool fpga_upload(){
  FILE *fp;
  char line[256];
  bool success = false;

  fp = popen(UPLOAD_SCRIPT, "r");
  if (fp == NULL) {
    printf("Failed to run the fpga_upload script.\n" );
    exit(1);
  }

  while (fgets(line, sizeof(line), fp) != NULL) {
    printf("%s", line);
    if(strcmp(line, UPLOAD_SUCCESS_STRING) == 0){
      success = true;
    }
  }

  /* close */
  pclose(fp);

  return success;
}


/*__Author: Eric Camellini__
This function calls all the operations
that must be performed at program startup */
void init_program(){
  //Fpga: open communication, firmware upload
  open_fpga();
  if(fpga_connected){
    if(!fpga_upload()){
      fprintf(stderr, "Failed to upload the qr firmware: program terminated.\n");
      exit(0);
    }
  }else{
    fprintf(stderr, "Fpga non connected, running in test mode.\n");
  }
  //Open joystick communication, check neutral position
  joystick_init();
  handle_joystick();
  if(!joystick_neutral){
    fprintf(stderr, "Joystick position must be neutral at program startup: program terminated.\n");
    exit(0);
  }
  load_status(); //Restore saved control parameters
  init_logger();
  start_fpga_program();
  fprintf(stderr, "Starting application...\n");
  sleep(INITIAL_DELAY);
  gui_init();
}

/*__Author: Eric Camellini__
This function calls all the operations
that must be performed at program exit, after setting the
QR in safe mode. */
void end_program(){
  if(fpga_state == SAFE_MODE){
    print_scroll("Terminating program...", RED_BLACK);
    change_mode(EXIT_MODE);
    sleep(0.1);
    change_mode(EXIT_MODE);
    sleep(0.1);
    change_mode(EXIT_MODE);
    sleep(0.1);
    sleep(FINAL_DELAY);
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
