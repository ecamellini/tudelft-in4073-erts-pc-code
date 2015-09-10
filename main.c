#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "protocol.h"
#include "communication.h"
#include "message_handler.h"

uint16_t p = 50;
uint16_t p1 = 20;
uint16_t p2 = 30;

//Static command trims
uint16_t k_lift = 1;
uint16_t k_roll = 1;
uint16_t k_pitch = 1;
uint16_t k_yaw = 1;

//Joystick commands
uint16_t j_lift = 0;
uint16_t j_roll = 0;
uint16_t j_pitch = 0;
uint16_t j_yaw = 0;


void send_params(){
  PayloadParam *payload = new_payload_param(p, p1, p2);
  Message *m = new_message(MESSAGE_PARAM, payload);
  printf("SENT MESSAGE:\n");
  dump_msg(m);
  send_message(m);
}
void change_mode(uint8_t mode){
  PayloadMode *payload = new_payload_mode(mode);
  Message *m = new_message(MESSAGE_MODE, payload);
  printf("SENT MESSAGE:\n");
  dump_msg(m);
  send_message(m);
}

void send_commands(){
  PayloadControl *payload = new_payload_control(j_lift + k_lift, j_roll + k_roll, j_pitch + k_pitch, j_yaw + k_yaw);
  Message *m = new_message(MESSAGE_CONTROL, payload);
  printf("SENT MESSAGE:\n");
  dump_msg(m);
  send_message(m);
}

int main(int argc, char** argv){
  char c;
  char ch;
  Message *m;

  term_initio();
  open_fpga();
  for (;;) {

    if ((c = fpga_getchar_nb()) != -1) {
      //printf("%c", c);
      if(c == 'M'){ //New incoming message
        printf("Processing incoming message...\n");
        m = receive_message();
        if(m == NULL)
        printf("Invalid message, discarded.\n");
        else{
          printf("Valid message passed to message handler.\n");
          handle_message(m);
          m = NULL;
        }
      }
    }

    switch(getchar()){
      case -1:
        break;

      //ESC OR ARROWS
      case 27:
        if(getchar() != '['){
          term_exitio();
          close_fpga();
          exit(0);
        } else switch(getchar()){

          //ARROWS
          case 'A':
            //Arrow up
            k_pitch--;
            send_commands();
            break;
          case 'B':
            //Arrow down
            k_pitch++;
            send_commands();
            break;
          case 'C':
            k_roll--;
            send_commands();
            //Arrow right
            break;
          case 'D':
            //Arrow left
            k_roll++;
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

      //LIFT, YAW
      case 'a':
        k_lift++;
        send_commands();
        break;
      case 'z':
        k_lift--;
        send_commands();
        break;
      case 'q':
        k_yaw--;
        send_commands();
        break;
      case 'w':
        k_yaw++;
        send_commands();

      //CONTROL PARAMS
      case 'u':
        p++;
        send_params();
        break;
      case 'j':
        p--;
        send_params();
        break;
      case 'i':
        p1++;
        send_params();
        break;
      case 'k':
        p1--;
        send_params();
        break;
      case 'o':
        p2++;
        send_params();
        break;
      case 'l':
        p2--;
        send_params();
        break;

      //OTHER BUTTONS
      default:
        printf("Invalid key: %d\n", ch);
        break;

    }
  }
}


/*------------------------------------------------------------
* Alternative keyboard handling
*------------------------------------------------------------
*/
//http://stackoverflow.com/questions/20943322/accessing-keys-from-linux-input-device
/*

#include <linux/input.h>

#define RELEASED 0
#define PRESSED 1
#define REPEATED 2


static const char *const evval[3] = {
"RELEASED",
"PRESSED ",
"REPEATED"
};

int main(int argc, char** argv){

term_initio();
open_fpga();
char c;
const char *dev = "/dev/input/by-path/platform-i8042-serio-0-event-kbd";
struct input_event ev;
ssize_t n;

int fd_key;
fd_key = open(dev, O_RDONLY);

if (fd_key == -1) {
fprintf(stderr, "Cannot open %s: %s.\n", dev, strerror(errno));
return EXIT_FAILURE;
}

while (1) {
n = read(fd_key, &ev, sizeof ev);
if (n == (ssize_t)-1) {
if (errno == EINTR)
continue;
else
break;
} else
if (n != sizeof ev) {
errno = EIO;
break;
}
if (ev.type == EV_KEY && ev.value >= 0 && ev.value <= 2){
//printf("%s 0x%04x (%d)\n", evval[ev.value], (int)ev.code, (int)ev.code);
//ev.code: KEY_*, key identifier; see complete list in /usr/include/linux/input.h

if(ev.value == PRESSED){

if(ev.code == KEY_ESC)
break;

if(ev.code == KEY_M){
PayloadControl *p = new_payload_control(100,200,255,256);
Message *m = new_message(MESSAGE_CONTROL, p);
dump_msg(m);
send_message(m);
}
}

}

//FPGA BYTES RECEIVAL
if ((c = fpga_getchar_nb()) != -1) {
printf("%c", c);
if(c == 'M')
printf("Message BEGIN received!");
//Write function to process incoming message
}

}

fflush(stdout);
fprintf(stderr, "%s.\n", strerror(errno));

close_fpga();
term_exitio();

return EXIT_FAILURE;
}
*/
