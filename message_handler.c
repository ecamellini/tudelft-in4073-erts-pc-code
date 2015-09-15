#include "protocol.h"
#include "stdio.h"

void handle_message(Message *m){
	printf("RECEIVED MESSAGE:\n\r");
  dump_msg(m);
}
