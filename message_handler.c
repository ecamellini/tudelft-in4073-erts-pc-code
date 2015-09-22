#include "protocol.h"
#include "stdio.h"
#include "ack_queue.h"
#include "logger.h"
#include "gui.h"

//Telemetry params tel1 resp_time....
int n_tel = 0;

void set_telemetry_params(Message *m){
	n_tel++;
}

void print_telemetry(){
	printf("TELEMETRY MESSAGES RECEIVED: %d\n\r", n_tel);
}

void handle_ack(Message *m){
	Message *acked = acknowledge(((PayloadAck *) m->payload)->ack_type);
	if(acked != NULL){
		printf("Ack received for msg type %d \n\r", acked->type);
		//dump_msg(acked);
	}else{
		printf("Unexpected ack, ignored\n\r");
	}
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

		case MESSAGE_LOG_SENSORS:
			log_sensors_line((PayloadLogSensors *) m->payload);
			break;

		case MESSAGE_DEBUG:
			//printf("%s", (char *) m->payload);
			print_scroll((char *) m->payload, YELLOW_BLACK);
	}
}
