//#define ZERO '\x00'
#include <stdint.h>

#define MESSAGE_COMMAND 1
#define MESSAGE_TYPE_2 2
//define message types...

typedef struct {
  //int8_t separator;
  //int8_t sequence_number;
  unsigned char type;
  void *payload;
  unsigned char check;
} Message;

typedef struct {
  uint16_t lift;
  uint16_t roll;
  uint16_t pitch;
  uint16_t yaw;
} PayloadCommand;

int get_payload_size(uint8_t msg_type);
void dump_msg(Message *m);
Message *new_message(uint8_t type, void *payload);
unsigned char calculate_checksum(Message *m);
PayloadCommand *new_payload_command(uint16_t lift, uint16_t roll, uint16_t pitch, uint16_t yaw);
