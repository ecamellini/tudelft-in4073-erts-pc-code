/*
 * protocol.c
 *
 *  Created on: Sep 4, 2015
 *      Author: eric
 */
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <termios.h>
#include "protocol.h"
//int8_t sequence_number = (int8_t) 0;

/*------------------------------------------------------------
 * Communication setup
 *------------------------------------------------------------
 */
int fd;
struct termios 	savetty;

void	term_initio()
{
	struct termios tty;

	tcgetattr(0, &savetty);
	tcgetattr(0, &tty);

	tty.c_lflag &= ~(ECHO|ECHONL|ICANON|IEXTEN);
	tty.c_cc[VTIME] = 0;
	tty.c_cc[VMIN] = 0;

	tcsetattr(0, TCSADRAIN, &tty);
}

void	term_exitio()
{
	tcsetattr(0, TCSADRAIN, &savetty);
}

void open_fpga(){
	struct termios	tty;
	//fd = open(USB, O_RDWR | O_NOCTTY); //Fpga serial communication
	fd = 1; //Test using stdout
	if(fd >= 0)
		printf("Fpga communication successfully opened.\n");
	else{
		printf("Communication error");
		exit(1);
	}

	tcgetattr(fd, &tty);

	tty.c_iflag = IGNBRK; /* ignore break condition */
	tty.c_oflag = 0;
	tty.c_lflag = 0;

	tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8; /* 8 bits-per-character */
	tty.c_cflag |= CLOCAL | CREAD;
	cfsetospeed(&tty, B115200);
	cfsetispeed(&tty, B115200);

	tty.c_cc[VMIN]  = 0;
	tty.c_cc[VTIME] = 0;

	tty.c_iflag &= ~(IXON|IXOFF|IXANY);

	tcsetattr (fd, TCSANOW, &tty); /* non-canonical */

	tcflush(fd, TCIOFLUSH); /* flush I/O buffer */
}

void close_fpga(){
	close(fd);
}

/*------------------------------------------------------------
 * Message handling
 *------------------------------------------------------------
 */

PayloadCommand *new_payload_command(int16_t lift, int16_t roll, int16_t pitch, int16_t yaw){
	PayloadCommand *m = (PayloadCommand *) malloc(sizeof(PayloadCommand));
	m->lift = lift;
	m->roll = roll;
	m->pitch = pitch;
	m->yaw = yaw;
	return m;
}

void send_message(Message *m){
		write(fd, SEPARATOR, 1);
		write(fd, m->type, sizeof(m->type));
		write(fd, m->payload, payload_size[m->type]);
		write(fd, m->check, 1);
}

//http://www.linuxquestions.org/questions/programming-9/calculating-checksum-of-a-structure-275434/
unsigned char calculate_checksum(Message *m){
	  unsigned char *p = (unsigned char *) m->payload;
		int i;
		unsigned char checksum = 0;
		for(i=0; i < payload_size[m->type]; i++)
			checksum += p[i];
		return checksum;
}

Message *new_message(int8_t type, void *payload){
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
 */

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
