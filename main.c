#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "protocol.h"
#include "communication.h"
#include "message_handler.h"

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

    switch(ch = getchar()){

      case 27:
        term_exitio();
        close_fpga();
        exit(0);
      case 'm':
        printf("Pressed m");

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
PayloadCommand *p = new_payload_command(100,200,255,256);
Message *m = new_message(MESSAGE_COMMAND, p);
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
