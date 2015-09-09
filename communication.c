#include <termios.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>
#include <linux/input.h>
#include <string.h>
#include "protocol.h"
#include "communication.h"

/*------------------------------------------------------------
 * Communication setup
 *------------------------------------------------------------
 */
int fd_board;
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
	fd_board = open(USB, O_RDWR | O_NOCTTY); //Fpga serial communication
	//fd_board = 1; //Test using stdout
	if(fd_board >= 0)
		printf("Fpga communication successfully opened.\n");
	else{
		printf("Communication error");
		exit(1);
	}

	tcgetattr(fd_board, &tty);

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

	tcsetattr (fd_board, TCSANOW, &tty); // non-canonical

	tcflush(fd_board, TCIOFLUSH); // flush I/O buffer

}

void close_fpga(){
	close(fd_board);
}

int	fpga_getchar_nb()
{
	int 		result;
	unsigned char 	c;
	result = read(fd_board, &c, 1);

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
	write(fd_board, SEPARATOR, 1);
	write(fd_board, &m->type, 1);
	write(fd_board, m->payload, get_payload_size(m->type));
	write(fd_board, &m->check, 1);
}

/*------------------------------------------------------------
 * Test main
 *------------------------------------------------------------
 */

//For keyboard handling:
//http://stackoverflow.com/questions/20943322/accessing-keys-from-linux-input-device

#define RELEASED 0
#define PRESSED 1
#define REPEATED 2


static const char *const evval[3] = {
     "RELEASED",
     "PRESSED ",
     "REPEATED"
};


int main(int argc, char** argv){
	/*
	char c;

	term_initio();
	open_fpga();
  while (1) {
		 //if( kbhit()){
			if(getch() == 'm'){
				PayloadCommand *p = new_payload_command(100,200,255,256);
				Message *m = new_message(MESSAGE_COMMAND, p);
				dump_msg(m);
				send_message(m);
			}

		  if( getch() == 27)
				break;
		//}

		if ((c = fpga_getchar_nb()) != -1) {
			printf("%c", c);
			if(c == 'M')
				printf("Message BEGIN received!");
				//Write function to process incoming message
		}
	}

	term_exitio();
	close_fpga();
	*/

	term_initio();
	open_fpga();
	char c;
	const char *dev = "/dev/input/by-path/platform-i8042-serio-0-event-kbd";
	struct input_event ev;
  ssize_t n;

	int fd_key;
	fd_key = open(dev, O_RDONLY);

  if (fd_key == -1) {
  	fprintf(stderr, "Cannot open %s: %s.\n", dev, strerror(errno));
  	return EXIT_FAILURE;
  }

	while (1) {
      n = read(fd_key, &ev, sizeof ev);
        if (n == (ssize_t)-1) {
            if (errno == EINTR)
                continue;
            else
                break;
        } else
        if (n != sizeof ev) {
            errno = EIO;
            break;
  			}
				if (ev.type == EV_KEY && ev.value >= 0 && ev.value <= 2){
            //printf("%s 0x%04x (%d)\n", evval[ev.value], (int)ev.code, (int)ev.code);
						//ev.code: KEY_*, key identifier; see complete list in /usr/include/linux/input.h

						if(ev.value == PRESSED){

							if(ev.code == KEY_ESC)
								break;

							if(ev.code == KEY_M){
								PayloadCommand *p = new_payload_command(100,200,255,256);
								Message *m = new_message(MESSAGE_COMMAND, p);
								dump_msg(m);
								send_message(m);
							}
						}

				}

				//FPGA BYTES RECEIVAL
				if ((c = fpga_getchar_nb()) != -1) {
					printf("%c", c);
					if(c == 'M')
						printf("Message BEGIN received!");
						//Write function to process incoming message
				}

    }

    fflush(stdout);
    fprintf(stderr, "%s.\n", strerror(errno));

		close_fpga();
		term_exitio();

    return EXIT_FAILURE;

}
