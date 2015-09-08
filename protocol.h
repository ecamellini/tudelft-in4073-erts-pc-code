#include "main.h"

#define USB "/dev/ttyUSB0"
#define TEST "test"

#define MESSAGE_COMMAND 1
#define MESSAGE_TYPE_2 2
//define message types...

#define SEPARATOR "\x4D"
//#define ZERO '\x00'

typedef struct {
  //int8_t separator;
  //int8_t sequence_number;
  int8_t msg_id;
  void *payload;
  int8_t check;
} Message;

typedef struct {
  int16_t lift;
  int16_t roll;
  int16_t pitch;
  int16_t yaw;
} PayloadCommand;
