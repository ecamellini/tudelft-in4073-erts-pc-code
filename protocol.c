/*
 * protocol.c
 *
 *  Created on: Sep 4, 2015
 *      Author: Eric Camellini
 */
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include "protocol.h"
//int8_t sequence_number = (int8_t) 0;

int payload_size[2] = {0, 8};

int get_payload_size(uint8_t msg_type){
	return payload_size[msg_type];
}
PayloadCommand *new_payload_command(uint16_t lift, uint16_t roll, uint16_t pitch, uint16_t yaw){
	PayloadCommand *m = (PayloadCommand *) malloc(sizeof(PayloadCommand));
	m->lift = lift;
	m->roll = roll;
	m->pitch = pitch;
	m->yaw = yaw;
	return m;
}

//http://www.linuxquestions.org/questions/programming-9/calculating-checksum-of-a-structure-275434/
unsigned char calculate_checksum(Message *m){
	  unsigned char *p = (unsigned char *) m->payload;
		int i;
		unsigned char checksum = m->type;
		for(i=0; i < payload_size[m->type]; i++)
			checksum += p[i];
		return checksum;
}

Message *new_message(uint8_t type, void *payload){
	Message *m = (Message *) malloc(sizeof(Message));
	m->type = type;
	m->payload = payload;
	m->check = calculate_checksum(m);
	return m;
}

//http://www.linuxquestions.org/questions/programming-9/calculating-checksum-of-a-structure-275434/
void dump_msg(Message *m){
	unsigned char *p = (unsigned char *) m->payload;
  int i;
	printf("TYPE: %02X \n", m->type);
	printf("PAYLOAD:");
	for(i=0; i<payload_size[m->type]; i++){
    if((i&7)==0) printf("\n");
    printf("%02X ", p[i]);
  }
	printf("\nCHECKSUM: %02X", m->check);
  printf("\n");
}


/*------------------------------------------------------------
 * Test main
 *------------------------------------------------------------


int main(int argc, char** argv){
	term_initio();
	open_fpga();

	while (getchar() != 27) {
		if(getchar() == 'm'){
			PayloadCommand *p = new_payload_command(3130,2021,3010,1400);
			Message *m = new_message(MESSAGE_COMMAND, p);
			dump_msg(m);
			send_message(m);
		}
	}

	term_exitio();
	close_fpga();
}
*/
