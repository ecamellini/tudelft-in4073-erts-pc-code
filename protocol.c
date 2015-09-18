/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/
#include <stdlib.h>
#include <stdio.h>
#include "protocol.h"

int payload_size[MESSAGE_TYPES + 1] = {0 /*nothing*/,
																			 8 /*control*/,
																			 1 /*mode*/,
																			 6 /*param*/,
																			 30 /*debug*/,
																			 1 /*telemetry ??? */,
																			 1 /*ack*/,
																			 0 /*start log*/,
																		   0 /*request log*/,
																		 	 16 /*log sensors*/};


/*__Author: Eric Camellini__
Returns the size of the payload for a message with type msg_type*/
int get_payload_size(uint8_t msg_type){
	return payload_size[msg_type];
}


/*__Author: Eric Camellini__
Creates a new PayloadControl structure and returns a pointer to it.*/
PayloadControl *new_payload_control(uint16_t lift, uint16_t roll, uint16_t pitch, uint16_t yaw){
	PayloadControl *m = (PayloadControl *) malloc(sizeof(PayloadControl));
	m->lift = lift;
	m->roll = roll;
	m->pitch = pitch;
	m->yaw = yaw;
	//printf("Created payload control\n\r");
	//printf("Expected size: %d, size of the struct: %d\n\r", payload_size[MESSAGE_CONTROL], (int) sizeof(m));
	return m;
}


/*__Author: Eric Camellini__
Creates a new PayloadMode structure and returns a pointer to it.*/
PayloadMode *new_payload_mode(uint8_t mode){
  PayloadMode *p = (PayloadMode *) malloc(sizeof(PayloadMode));
	p->mode = mode;
	//printf("Created payload mode\n\r");
	//printf("Expected size: %d, size of the struct: %d\n\r", payload_size[MESSAGE_MODE], (int) sizeof(p));
	return p;
}


/*__Author: Eric Camellini__
Creates a new PayloadParam structure and returns a pointer to it.*/
PayloadParam *new_payload_param(uint16_t p, uint16_t p1, uint16_t p2){
	PayloadParam *m = (PayloadParam *) malloc(sizeof(PayloadParam));
	m->p = p;
	m->p1 = p1;
	m->p2 = p2;
	//printf("Created payload control\n\r");
	//printf("Expected size: %d, size of the struct: %d\n\r", payload_size[MESSAGE_CONTROL], (int) sizeof(m));
	return m;
}


/*__Author: Eric Camellini__
Calculates the checksum of a the message ponted by *m.
http://www.linuxquestions.org/questions/programming-9/calculating-checksum-of-a-structure-275434/*/
unsigned char calculate_checksum(Message *m){
	  unsigned char *p = (unsigned char *) m->payload;
		int i;
		unsigned char checksum = m->type;
		for(i=0; i < payload_size[m->type]; i++)
			checksum += p[i];
		return checksum;
}


/*__Author: Eric Camellini__
Creates a new message structure and returns a pointer to it.*/
Message *new_message(uint8_t type, void *payload){
	Message *m = (Message *) malloc(sizeof(Message));
	m->type = type;
	m->payload = payload;
	m->check = calculate_checksum(m);
	return m;
}


/*__Author: Eric Camellini__
Prints the bytes of a the message pointed by *m using hexadecimal notation.
http://www.linuxquestions.org/questions/programming-9/calculating-checksum-of-a-structure-275434/*/
void dump_msg(Message *m){
	unsigned char *p = (unsigned char *) m->payload;
  int i;
	printf("TYPE: %02X \n\r", m->type);
	printf("PAYLOAD:");
	for(i=0; i<payload_size[m->type]; i++){
    if((i&7)==0) printf("\n\r");
    printf("%02X ", p[i]);
  }
	printf("\n\rCHECKSUM: %02X", m->check);
  printf("\n\r");
}


/*------------------------------------------------------------
 * Test main
 *------------------------------------------------------------
int main(int argc, char** argv){
	term_initio();
	open_fpga();

	while (getchar() != 27) {
		if(getchar() == 'm'){
			PayloadControl *p = new_payload_control(3130,2021,3010,1400);
			Message *m = new_message(MESSAGE_CONTROL, p);
			dump_msg(m);
			send_message(m);
		}
	}

	term_exitio();
	close_fpga();
}
*/
