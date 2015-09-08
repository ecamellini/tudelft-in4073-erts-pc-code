#include "main.h"

#define USB "/dev/ttyUSB0"
#define TEST "test"

#define MESSAGE_COMMAND 1
#define MESSAGE_TYPE_2 2
//define message types...

struct Message{
  Byte separator;
  Byte sequence_number;
  Byte msg_id;
  Byte *payload;
  Byte check;
};

struct MessageCommand{
  int16_t lift;
  int16_t roll;
  int16_t pitch;
  int16_t yaw;
};
