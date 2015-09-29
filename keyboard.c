/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <curses.h>
#include <stdlib.h>
#include "status.h"
#include "sender.h"
#include "gui.h"
#include "protocol.h"
#include "communication.h"
#include "boot.h"
#include "logger.h"

#define KB_CHANGE_COMMAND 50 //How much the offset changes each keyboard hit for commands
#define KB_CHANGE_PARAMS 1 //How much the offset changes each keyboard hit for parameter settings

uint16_t lift_trim = 0;
uint16_t roll_trim = 0;
uint16_t pitch_trim = 0;
uint16_t yaw_trim = 0;

//Control parameters
uint16_t p = 20;
uint16_t p1 = 30;
uint16_t p2 = 40;

int mode = 0;


/*__Author: Eric Camellini__
Calls the handler for each supported key. */
void handle_keyboard_input(int ch){
  switch(ch){
    case -1:
    break;

    //ESC OR ARROWS
    case 27:
    if(getch() != '['){
      end_program();
    } else switch(getch()){

    //ARROWS
    case 'A':
      //Arrow up
      pitch_trim -= KB_CHANGE_COMMAND;
      send_commands();
      break;
    case 'B':
      //Arrow down
      pitch_trim += KB_CHANGE_COMMAND;
      send_commands();
      break;
    case 'C':
      roll_trim -= KB_CHANGE_COMMAND;
      send_commands();
      //Arrow right
      break;
    case 'D':
      //Arrow left
      roll_trim += KB_CHANGE_COMMAND;
      send_commands();
      break;
    }
    break;

    //MODES
    case '0':
      change_mode(0);
      break;
    case '1':
      change_mode(1);
      break;
    case '2':
      change_mode(2);
      break;
    case  '3':
      change_mode(3);
      break;
    case  '4':
      change_mode(4);
      break;
    case  '5':
      change_mode(5);
      break;

    //LOGGING
    case  '8':
      start_logging();
      break;

    case  '9':
      log_request();
      break;

    //LIFT, YAW
    case 'a':
      lift_trim += KB_CHANGE_COMMAND;
      send_commands();
      break;
    case 'z':
      lift_trim -= KB_CHANGE_COMMAND;
      send_commands();
      break;
    case 'q':
      yaw_trim -= KB_CHANGE_COMMAND;
      send_commands();
      break;
    case 'w':
      yaw_trim += KB_CHANGE_COMMAND;
      send_commands();
      break;

      //CONTROL PARAMS
    case 'u':
      p += KB_CHANGE_PARAMS;
      send_params();
      break;
    case 'j':
      p -= KB_CHANGE_PARAMS;
      send_params();
      break;
    case 'i':
      p1 += KB_CHANGE_PARAMS;
      send_params();
      break;
    case 'k':
      p1 -= KB_CHANGE_PARAMS;
      send_params();
      break;
    case 'o':
      p2 += KB_CHANGE_PARAMS;
      send_params();
      break;
    case 'l':
      p2 -= KB_CHANGE_PARAMS;
      send_params();
      break;

    /*
    case 't':
      //Testing button:
      break;
    */

      //OTHER BUTTONS
    default:
        print_scroll("Invalid key: %d.", YELLOW_BLACK, ch);
        break;
  }
}
