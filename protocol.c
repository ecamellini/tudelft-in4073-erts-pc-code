/*
 * protocol.c
 *
 *  Created on: Sep 4, 2015
 *      Author: eric
 */
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

#include "protocol.h"
#include "main.h"

int fd;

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

int main(int argc, char** argv){

	open_fpga();
	char c = 'a';
	write(fd, &c, 1);
}
