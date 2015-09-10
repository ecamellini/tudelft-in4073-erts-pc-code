#include "protocol.h"
#include "stdio.h"

void handle_message(Message *m){
	printf("RECEIVED MESSAGE:\n");
  dump_msg(m);
}
