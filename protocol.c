/*
 * protocol.c
 *
 *  Created on: Sep 4, 2015
 *      Author: eric
 */
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "protocol.h"

int fd;
//int8_t sequence_number = (int8_t) 0;

void open_fpga(){
	//fd = open(USB, O_RDWR); //Fpga serial communication
	fd = 1; //Test using stdout
	if(fd >= 0)
		printf("Fpga communication successfully opened.\n");
	else{
		printf("Communication error");
		exit(1);
	}
}

void close_fpga(){
	close(fd);
}

PayloadCommand *new_payload_command(int16_t lift, int16_t roll, int16_t pitch, int16_t yaw){
	PayloadCommand *m = (PayloadCommand *) malloc(sizeof(PayloadCommand));
	m->lift = lift;
	m->roll = roll;
	m->pitch = pitch;
	m->yaw = yaw;
}

Message *send_message(int8_t type, void *payload){
		//sequence_number++;
		//Message *m = (Message *) malloc(sizeof(Message));
		write(fd, SEPARATOR, 1);
		//write(fd, &sequence_number, 1);
		write(fd, type, sizeof(type));
		if(type == MESSAGE_COMMAND)
			write(fd, (PayloadCommand *) payload, sizeof(PayloadCommand));

		int8_t check = 123; //Calculate checksum
		write(fd, &check, 1);
}

//Test main
int main(int argc, char** argv){
	//char *c = "Test string message.\n";
	//write(fd, c, strlen(c));
	open_fpga();
	PayloadCommand *p = new_payload_command(100,200,300,400);
	send_message(MESSAGE_COMMAND, p);
	p = new_payload_command(200,300,400,500);
	send_message(MESSAGE_COMMAND, p);
	p = new_payload_command(1030,2020,3021,400);
	//write(fd, m, sizeof(PayloadCommand));
	send_message(MESSAGE_COMMAND, p);
	p = new_payload_command(1001,500,400,400);
	//write(fd, m, sizeof(PayloadCommand));
	send_message(MESSAGE_COMMAND, p);
	close_fpga();
}
