#include "main.h"

#define USB "/dev/ttyUSB0"

#define SEPARATOR "\x4D"
//#define ZERO '\x00'

#define MESSAGE_COMMAND 1
#define MESSAGE_TYPE_2 2
//define message types...

typedef struct {
  //int8_t separator;
  //int8_t sequence_number;
  int8_t type;
  void *payload;
  unsigned char check;
} Message;

typedef struct {
  int16_t lift;
  int16_t roll;
  int16_t pitch;
  int16_t yaw;
} PayloadCommand;

int payload_size[2] = {0, 8};
