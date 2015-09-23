#include <string.h>
#include "protocol.h"
#include "stdio.h"
#include "ack_queue.h"
#include "logger.h"
#include "gui.h"

//Telemetry params tel1 resp_time....
int n_tel = 0;
char buf[SCROLL_WIDTH];
char *str;

void set_telemetry_params(Message *m){
	n_tel++;
}

void print_telemetry(){
	/*
	sprintf(&buf, "TELEMETRY MESSAGES RECEIVED: %d", n_tel);
	print_scroll(&buf, GREEN_BLACK);
	*/
}

void handle_ack(Message *m){
	Message *acked = acknowledge(((PayloadAck *) m->payload)->ack_type);
	if(acked != NULL){
		sprintf(((char *) &buf), "Ack received for msg type %d.", acked->type);
		print_scroll(((char *) &buf), GREEN_BLACK);
		//dump_msg(acked);
	}else{
		print_scroll("Unexpected ack, ignored.", YELLOW_BLACK);
	}
}

void handle_message(Message *m){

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
		  str = ((char *) m->payload);
			print_scroll(str, CYAN_BLACK);
	}
}
