#include <stdint.h>
#include <stdbool.h>

//Static command trims
extern uint16_t lift_trim;
extern uint16_t roll_trim;
extern uint16_t pitch_trim;
extern uint16_t yaw_trim;

//Control parameters
extern uint16_t p;
extern uint16_t p1;
extern uint16_t p2;

extern int mode;

//Joystick
extern uint16_t lift;
extern uint16_t roll;
extern uint16_t pitch;
extern uint16_t yaw;

extern bool joystick_connected;
extern bool fpga_connected;
