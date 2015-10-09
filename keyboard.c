/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <curses.h>
#include <stdlib.h>
#include "status.h"
#include "sender.h"
#include "gui.h"
#include "boot.h"
#include "main.h"

#define ESC 27
#define IS_ARROW '['
#define ARROW_UP 'A'
#define ARROW_DOWN 'B'
#define ARROW_RIGHT 'C'
#define ARROW_LEFT 'D'

#define KB_CHANGE_COMMAND 1 //How much the offset changes each keyboard hit for commands
#define KB_CHANGE_PARAMS 1 //How much the offset changes each keyboard hit for parameter settings

uint16_t lift_trim = 0;
int8_t roll_trim = 0;
int8_t pitch_trim = 0;
int8_t yaw_trim = 0;

int mode = 0;


/*__Author: Eric Camellini__
Calls the handler for each supported key. */
void handle_keyboard_input(int ch){
  switch(ch){
    case -1:
    break;

    //ESC OR ARROWS
    case ESC:
    if(getch() != IS_ARROW){
      end_program();
    } else switch(getch()){

      //ARROWS
      case ARROW_UP:
        //Arrow up
        if(pitch_trim >= MIN_COMMAND + KB_CHANGE_COMMAND){
          pitch_trim -= KB_CHANGE_COMMAND;
        } else {
          pitch_trim = MIN_COMMAND;
        }
        send_commands();
        break;

      case ARROW_DOWN:
        //Arrow down
        if(pitch_trim <= MAX_COMMAND - KB_CHANGE_COMMAND){
          pitch_trim += KB_CHANGE_COMMAND;
        } else {
          pitch_trim = MAX_COMMAND;
        }
        send_commands();
        break;

      case ARROW_RIGHT:
        //Arrow right
        if(roll_trim >= MIN_COMMAND + KB_CHANGE_COMMAND){
          roll_trim -= KB_CHANGE_COMMAND;
        } else {
          roll_trim = MIN_COMMAND;
        }
        send_commands();
        break;

      case ARROW_LEFT:
        //Arrow left
        if(roll_trim <= MAX_COMMAND - KB_CHANGE_COMMAND){
          roll_trim += KB_CHANGE_COMMAND;
        } else {
          roll_trim = MAX_COMMAND;
        }
        send_commands();
        break;
    }
    break;

    //MODES
    case '0':
      change_mode(SAFE_MODE);
      break;

    case '1':
      change_mode(PANIC_MODE);
      break;

    case '2':
      change_mode(MANUAL_MODE);
      break;

    case  '3':
      change_mode(CALIBRATION_MODE);
      break;

    case  '4':
      change_mode(YAW_CONTROL_MODE);
      break;

    case  '5':
      change_mode(FULL_CONTROL_MODE);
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
      if(lift_trim <= MAX_LIFT - KB_CHANGE_COMMAND){
        lift_trim += KB_CHANGE_COMMAND;
      } else {
        lift_trim = MAX_LIFT;
      }
      send_commands();
      break;

    case 'z':
      if(lift_trim >= MIN_LIFT + KB_CHANGE_COMMAND){
        lift_trim -= KB_CHANGE_COMMAND;
      } else {
        lift_trim = MIN_LIFT;
      }
      send_commands();
      break;

    case 'q':
      if(yaw_trim >= MIN_COMMAND + KB_CHANGE_COMMAND){
        yaw_trim -= KB_CHANGE_COMMAND;
      } else {
        yaw_trim = MIN_COMMAND;
      }
      send_commands();
      break;

    case 'w':
      if(yaw_trim <= MAX_COMMAND - KB_CHANGE_COMMAND){
        yaw_trim += KB_CHANGE_COMMAND;
      } else {
        yaw_trim = MAX_COMMAND;
      }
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
