#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#define SEPARATOR "\x4D"

#define MESSAGE_TYPES 9

#define MESSAGE_CONTROL 1
#define MESSAGE_MODE 2
#define MESSAGE_PARAM 3
#define MESSAGE_DEBUG 4
#define MESSAGE_TELEMETRY 5
#define MESSAGE_ACK 6
#define MESSAGE_START_LOG 7
#define MESSAGE_REQUEST_LOG 8
#define MESSAGE_LOG_SENSORS 9
//define message types...

#define ACK_TIMEOUT 100 //milliseconds

extern int payload_size[MESSAGE_TYPES + 1];

//Messages to send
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
} PayloadControl;

typedef struct {
  uint8_t mode;
} PayloadMode;

typedef struct {
  uint16_t p;
  uint16_t p1;
  uint16_t p2;
} PayloadParam;

//Messages to receive
typedef struct {
  char debug[30];
} PayloadDebug;

typedef struct {
  uint8_t ack_type;
} PayloadAck;

typedef struct {
  uint32_t timestamp;
  int16_t s1;
  int16_t s2;
  int16_t s3;
  int16_t s4;
  int16_t s5;
  int16_t s6;
} PayloadLogSensors;


typedef struct {
  unsigned int avg_loop_time;
  unsigned int max_loop_time;
  unsigned int state;
  uint16_t roll_response;
  uint16_t pitch_response;
  uint16_t yaw_response;
  uint16_t ae1;
  uint16_t ae2;
  uint16_t ae3;
  uint16_t ae4;
} PayloadTelemetry;

/*
typedef struct {

} PayloadTelemetry;
*/

void dump_msg(Message *m);
Message *new_message(uint8_t type, void *payload);
unsigned char calculate_checksum(Message *m);
PayloadControl *new_payload_control(uint16_t lift, uint16_t roll, uint16_t pitch, uint16_t yaw);
PayloadMode *new_payload_mode(uint8_t mode);
PayloadParam *new_payload_param(uint16_t p, uint16_t p1, uint16_t p2);

#endif
