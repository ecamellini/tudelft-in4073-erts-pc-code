/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <termios.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/select.h>
#include <string.h>
#include "protocol.h"
#include "communication.h"
#include "ack_queue.h"

/*------------------------------------------------------------
 * Communication setup
 *------------------------------------------------------------
 */
int fd_fpga;
int conn = 0;

struct termios 	savetty;

/*__Author: Eric Camellini__
Initializes the terminal to receive user direct input (without the need
to press enter).*/
void	term_initio()
{
	struct termios tty;

	tcgetattr(0, &savetty);
	memcpy(&tty, &savetty, sizeof(tty));

	//tty.c_lflag &= ~ECHO;
	atexit(term_exitio);
	cfmakeraw(&tty);
	tcsetattr(0, TCSANOW, &tty);
	/*
	tty.c_lflag &= ~ICANON;
	tty.c_cc[VTIME] = 0; //Enable polling read
	tty.c_cc[VMIN] = 0;

	tcsetattr(0, TCSANOW, &tty);
	 */
}


/*__Author: Eric Camellini__
Goes back to the default terminal settings.*/
void	term_exitio()
{
	tcsetattr(0, TCSANOW, &savetty);
}


/*__Author: Eric Camellini__
checks if a key was pressed by the user.
Source: //http://stackoverflow.com/questions/448944/c-non-blocking-keyboard-input*/
int kbhit()
{
	struct timeval tv = { 0L, 0L };
	fd_set fds;
	FD_ZERO(&fds);
	FD_SET(0, &fds);
	return select(1, &fds, NULL, NULL, &tv);
}


/*__Author: Eric Camellini__
Gets the char corresponding to the key that the user pressed.
Source: //http://stackoverflow.com/questions/448944/c-non-blocking-keyboard-input*/
int getch()
{
	int r;
	unsigned char c;
	if ((r = read(0, &c, sizeof(c))) < 0) {
		return r;
	} else {
		return c;
	}
}


/*__Author: Eric Camellini__
Opens RS232 channel to communicate with the fpga, and sets its parameters*/
void open_fpga(){
	struct termios	tty;
	//Fpga serial communication
	fd_fpga = open(USB, O_RDWR | O_NOCTTY);

	if(fd_fpga < 0){
		printf("Fpga communication error.\n\r");
		fd_fpga = 2;
		printf("Using stderr instead.\n\r");
	}else{
		printf("Fpga communication successfully opened.\n\r");
		conn = 1;


		tcgetattr(fd_fpga, &tty);

		tty.c_iflag = IGNBRK; // ignore break condition
		tty.c_oflag = 0;
		tty.c_lflag = 0;

		tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8; // 8 bits-per-character
		tty.c_cflag |= CLOCAL | CREAD;
		cfsetospeed(&tty, B115200);
		cfsetispeed(&tty, B115200);

		tty.c_cc[VMIN]  = 0;
		tty.c_cc[VTIME] = 0;

		tty.c_iflag &= ~(IXON|IXOFF|IXANY);

		tcsetattr (fd_fpga, TCSANOW, &tty); // non-canonical

		tcflush(fd_fpga, TCIOFLUSH); // flush I/O buffer
	}
}


/*__Author: Eric Camellini__
Closes the RS232 fpga channel.*/
void close_fpga(){
	close(fd_fpga);
}


/*------------------------------------------------------------
 * Communication
 *------------------------------------------------------------
 */

/*__Author: Eric Camellini__
Reads a byte sent by the fpga over the RS232 channel in a non blocking way.*/
int	fpga_getchar_nb()
{
	int 		result;
	unsigned char 	c;
	result = read(fd_fpga, &c, 1);

	if (result == 0)
		return -1;
	else
	{
		if(result != 1)
			exit(0);
		return (int) c;
	}
}


/*__Author: Eric Camellini__
Reads a byte sent by the fpga over the RS232 channel in a blocking way.*/
int 	fpga_getchar()
{
	int 	c;
	while ((c = fpga_getchar_nb()) == -1)
		;
	return c;
}


/*__Author: Eric Camellini__
Returns 1 if the connection with the fpga is established correctly.*/
int fpga_connected(){
	return conn;
}

/*------------------------------------------------------------
 * Message sending and receiving
 *------------------------------------------------------------
 */
void send_message(Message *m, int ack_enqueue){
	write(fd_fpga, SEPARATOR, 1);
	write(fd_fpga, &m->type, 1);
	//write(fd_fpga, m->payload, get_payload_size(m->type));
	int i;
	if(get_payload_size(m->type) != 0){
		if(get_payload_size(m->type) == 1){
			write(fd_fpga, m->payload, 1);
		}else{
			unsigned char *p = (unsigned char *) m->payload;
			for(i=0; i < get_payload_size(m->type); i = i+2) { //WRITE IN BIG ENDIAN
				write(fd_fpga, &p[i+1], 1);
				write(fd_fpga, &p[i], 1);
			}
		}
	}
	write(fd_fpga, &m->check, 1);
	//if(m->type == MESSAGE_MODE || m->type == MESSAGE_PARAM)
	if(ack_enqueue)
		insert_into_ack_queue(m);
}

Message *receive_message(){
	Message *m = malloc(sizeof(Message));
	m->type = fpga_getchar();
	int size = get_payload_size(m->type);
	unsigned char *payload = malloc(size);
	int i;

	for(i=0; i < size; i++)
		payload[i] = fpga_getchar();

	m->payload = payload;
	unsigned char checksum = fpga_getchar();
	m->check = calculate_checksum(m);
	if(m->check != checksum)
		return NULL; //Checksum mismatch
	else
		return m;
}

/*------------------------------------------------------------
 * Test main
 *------------------------------------------------------------
 */
/*
int main(int argc, char** argv){

}
 */
