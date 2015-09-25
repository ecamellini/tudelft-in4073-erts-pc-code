#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include "joystick.h"
#include "status.h"
#include "gui.h"
#include "boot.h"

uint16_t lift = 0;
uint16_t roll = 0;
uint16_t pitch = 0;
uint16_t yaw = 0;

bool joystick_connected = false;
bool joystick_neutral = false;

int	axis[6];
int	button[12];

#define JOYSTICK "/dev/input/js0"

struct js_event js;
int fd_joy;

void joystick_init(){
  if ((fd_joy = open(JOYSTICK, O_RDONLY)) >= 0) {
    joystick_connected = true;
    fcntl(fd_joy, F_SETFL, O_NONBLOCK);
  }
}

uint16_t lift_pre_process(int axis_value){
  return -(axis_value/2 + 1) + 16384;
  /*if(x < 8000)
    return 0.5*x;
  else
    return 1.5*(x - 8000) + 4000;*/
}

void handle_joystick(){
  if(joystick_connected){
    while (read(fd_joy, &js, sizeof(struct js_event)) == sizeof(struct js_event))  {

      // register data
      switch(js.type & ~JS_EVENT_INIT) {
      case JS_EVENT_BUTTON:
        button[js.number] = js.value;
        break;
      case JS_EVENT_AXIS:
        axis[js.number] = js.value;
        break;
      }
    }

    if (errno != EAGAIN) {
      print_scroll("joystick: error reading (EAGAIN)", YELLOW_BLACK);
    } else {
      //print_joystick_readings();
      lift = lift_pre_process(axis[3]);
      roll = -axis[0];
      pitch = axis[1];
      yaw = axis[2];


      if((lift != 0) || (yaw != 0) || (pitch != 0) || (roll != 0)){
        joystick_neutral = false;
      } else {
        joystick_neutral =  true;
      }
      

      if(button[0]){
        end_program();
      }
    }

  }
}

void close_joystick(){
  close(fd_joy);
}
