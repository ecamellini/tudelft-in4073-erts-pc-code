#include <termios.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include "protocol.h"
#include "communication.h"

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

int	fpga_getchar_nb()
{
	int 		result;
	unsigned char 	c;
	result = read(fd, &c, 1);

	if (result == 0)
		return -1;
	else
	{
		if(result != 1)
			exit(0);
		return (int) c;
	}
}


int 	fpga_getchar()
{
	int 	c;
	while ((c = fpga_getchar_nb()) == -1)
		;
	return c;
}

/*------------------------------------------------------------
 * Message handling
 *------------------------------------------------------------
 */

void send_message(Message *m){
	write(fd, SEPARATOR, 1);
	write(fd, m->type, sizeof(m->type));
	write(fd, m->payload, get_payload_size(m->type));
	write(fd, m->check, 1);
}

/*------------------------------------------------------------
 * Test main
 *------------------------------------------------------------
 */

int main(int argc, char** argv){
	char c;

	term_initio();
	open_fpga();

	while (getchar() != 27) {
		if(getchar() == 'm'){
			PayloadCommand *p = new_payload_command(100,200,255,256);
			Message *m = new_message(MESSAGE_COMMAND, p);
			dump_msg(m);
			send_message(m);
		}

		if ((c = fpga_getchar_nb()) != -1) {
			printf("RECEIVED: %c\n", c);
			if(c == 'M')
			  printf("Message BEGINS received!");
				//Write function to process incoming message
		}

	}

	term_exitio();
	close_fpga();
}
