#include "protocol.h"
#include "stdio.h"
#include "ack_queue.h"

//Telemetry params tel1 resp_time....

void set_telemetry_params(Message *m){
	//Set them...
}

void print_telemetry(){
	printf("TELEMETRY DATA...\n\r");
}

void write_log(Message *m){
	//WRITE LOG TO FILE...
}

void handle_ack(Message *m){
	Message *acked = acknowledge(((PayloadAck *) m->payload)->ack_type);
	if(acked != NULL){
		printf("Ack received for: \n\r");
		//dump_msg(acked);
	}else
		printf("Unexpected ack, ignored\n\r");
}

void handle_message(Message *m){
	//printf("RECEIVED MESSAGE:\n\r");
  //dump_msg(m);

	switch (m->type) {

		case MESSAGE_TELEMETRY:
			set_telemetry_params(m);
			break;

		case MESSAGE_ACK:
		  handle_ack(m);
			break;

		case MESSAGE_LOG:
			write_log(m);
			break;

		case MESSAGE_DEBUG:
			printf("%s", (char *) m->payload);
	}
}
