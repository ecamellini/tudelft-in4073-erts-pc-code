/*
 * protocol.c
 *
 *  Created on: Sep 4, 2015
 *      Author: eric
 */
#include <fcntl.h>

#define USB "/dev/ttyUSB0"
int fd;

void open_serial(){
	fd = open(USB, O_RDWR);
}

int main(int argc, char** argv){

	open_serial();
	char c = 'a';
	write(fd, &c, 1);
}
