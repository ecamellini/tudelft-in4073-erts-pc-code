/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <termios.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>
#include "protocol.h"
#include "communication.h"
#include "ack_queue.h"

/*------------------------------------------------------------
 * Communication setup
 *------------------------------------------------------------
 */
int fd_fpga;
bool fpga_connected = false;


/*__Author: Eric Camellini__
Opens RS232 channel to communicate with the fpga, and sets its parameters*/
void open_fpga(){
	struct termios	tty;

	//Fpga serial communication
	fd_fpga = open(USB, O_RDWR | O_NOCTTY);

	if(fd_fpga >=0){
		fpga_connected = true;

		tcgetattr(fd_fpga, &tty);

		tty.c_iflag = IGNBRK;
		tty.c_oflag = 0;
		tty.c_lflag = 0;

		tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;
		tty.c_cflag |= CLOCAL | CREAD;
		cfsetospeed(&tty, B115200);
		cfsetispeed(&tty, B115200);

		tty.c_cc[VMIN]  = 0;
		tty.c_cc[VTIME] = 0;

		tty.c_iflag &= ~(IXON|IXOFF|IXANY);

		tcsetattr (fd_fpga, TCSANOW, &tty); // non-canonical

		tcflush(fd_fpga, TCIOFLUSH); // flush I/O buffer

		//Sending start byte
		write(fd_fpga, "s\r", 2);
	}
}


/*__Author: Eric Camellini__
Closes the RS232 fpga channel.*/
void close_fpga(){
	close(fd_fpga);
}


/*------------------------------------------------------------
 * Fpga readings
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


/*------------------------------------------------------------
 * Message sending and receiving
 *------------------------------------------------------------
 */


 /*__Author: Eric Camellini__
 This function converts num in a little endian integer performing
 byte swapping. Size is the bit size of num.
 //http://stackoverflow.com/questions/19275955/convert-little-endian-to-big-endian
 */
int swap_endiannes(int num, int size){
  switch (size) {
    case 16:
      return (num>>8) | (num<<8);

    case 32:
      return ((num>>24)&0xff)    | // move byte 3 to byte 0
             ((num<<8)&0xff0000) | // move byte 1 to byte 2
             ((num>>8)&0xff00)   | // move byte 2 to byte 1
             ((num<<24)&0xff000000); // byte 0 to byte 3

		default:
			return -1;
  }
}


/*__Author: Eric Camellini__
 Sends the message struct pointed by *m */
void send_message(Message *m, int ack_enqueue){
	if(fpga_connected){
		write(fd_fpga, SEPARATOR, 1);
		write(fd_fpga, &m->type, 1);
		//write(fd_fpga, m->payload, payload_size[m->type]);
		int i;
		int n;
		if(payload_size[m->type] != 0){
			if(payload_size[m->type] == 1){
				write(fd_fpga, m->payload, 1);
			}else{
				/*Every message with payload_size != 1 contains 16-bits integers
					that must be written with the correct endiannes*/
				uint16_t *p = (uint16_t *) m->payload;
				for(i=0; i < payload_size[m->type]/2; i++) { //WRITE IN BIG ENDIAN
					n = swap_endiannes(p[i], 16);
					write(fd_fpga, &n, 2);
				}
			}
		}
		write(fd_fpga, &m->check, 1);

		if(ack_enqueue){
			insert_into_ack_queue(m);
		}
	}
}


/*__Author: Eric Camellini__
This function reads the payload in the correct way,
handling also the endiannes for the various integer values */
void *read_payload(int type){
	int size = payload_size[type];
	unsigned char *payload = malloc(size);
	int i;
	for(i=0; i < size; i++) {
		payload[i] = fpga_getchar();
	}

	if(type == MESSAGE_LOG_SENSORS){
		PayloadLogSensors *p = (PayloadLogSensors *) payload;
		p->timestamp = swap_endiannes(p->timestamp, 32);
		p->s1 = swap_endiannes(p->s1, 16);
		p->s2 = swap_endiannes(p->s2, 16);
		p->s3 = swap_endiannes(p->s3, 16);
		p->s4 = swap_endiannes(p->s4, 16);
		p->s5 = swap_endiannes(p->s5, 16);
		p->s6 = swap_endiannes(p->s6, 16);
		return p;

	} else if(type == MESSAGE_TELEMETRY){
		PayloadTelemetry *p = (PayloadTelemetry *) payload;
		p->avg_loop_time = swap_endiannes(p->avg_loop_time, 32);
		p->max_loop_time = swap_endiannes(p->max_loop_time, 32);
		p->state = swap_endiannes(p->state, 32);
		p->roll_response = swap_endiannes(p->roll_response, 16);
		p->pitch_response = swap_endiannes(p->pitch_response, 16);
		p->yaw_response = swap_endiannes(p->yaw_response, 16);
		p->ae1 = swap_endiannes(p->ae1, 16);
		p->ae2 = swap_endiannes(p->ae2, 16);
		p->ae3 = swap_endiannes(p->ae3, 16);
		p->ae4 = swap_endiannes(p->ae4, 16);
		return p;
	}

	return payload;
}


/*__Author: Eric Camellini__
 Reads the bytes of an incoming message, puts it in a Message struct and
  returns a pointer to it */
Message *receive_message(){
	Message *m = malloc(sizeof(Message));
	m->type = fpga_getchar();
	m->payload = read_payload(m->type);
	unsigned char checksum = fpga_getchar();
	m->check = calculate_checksum(m);
	if(m->check != checksum)
		return NULL; //Checksum mismatch
	else
		return m;
}
