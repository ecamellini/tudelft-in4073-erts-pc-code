#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/time.h>
#include <curses.h>
#include "protocol.h"
#include "communication.h"
#include "message_handler.h"
#include "joystick.h"
#include "ack_queue.h"
#include "gui.h"
#include "keyboard.h"
#include "sender.h"
#include "status.h"
#include "joystick_handler.h"
#include "boot.h"

#define COMMAND_PERIOD 50 //milliseconds

int main(int argc, char** argv){

	char c;
	Message *m;
	bool safety_check = false;

	init_program();

	struct timeval command_period_start, ack_period_start, no_connection_start, current;
	double command_period_time;
	double ack_period_time;
	double no_connection_time;
	gettimeofday(&command_period_start, NULL);
	gettimeofday(&ack_period_start, NULL);
	gettimeofday(&no_connection_start, NULL);

	for (;;) {

/*
		if(!safety_check){
			print_scroll("Joystick values must be zero!", RED_BLACK);
			while(1){
				handle_joystick();
				if(joystick_neutral){
					break;
				}
			}
			safety_check = true;
			print_scroll("Starting program.", GREEN_BLACK);
		}
*/

		if(CONNECTION_TIMEOUT != 0) { //SET TO 0 TO DISABLE
			if((no_connection_time > CONNECTION_TIMEOUT) && fpga_connected){
				print_scroll("Connection lost...", RED_BLACK);
				end_program();
			}
		}

		if(fpga_connected){
			if ((c = fpga_getchar_nb()) != -1) {
				if(c == 'M'){ //New incoming message
					gettimeofday(&no_connection_start, NULL);
					m = receive_message();
					if(m == NULL)
						print_scroll("Invalid message, discarded.", YELLOW_BLACK);
					else{
						handle_message(m);
						m = NULL;
					}
				}
			}
		}

		if(kbhit()){
			handle_keyboard_input(getch());
		}


		//Timers
		gettimeofday(&current, NULL);
		command_period_time = (current.tv_sec - command_period_start.tv_sec) * 1000.0;
		command_period_time += (current.tv_usec - command_period_start.tv_usec) / 1000.0;

		ack_period_time = (current.tv_sec - ack_period_start.tv_sec) * 1000.0;
		ack_period_time += (current.tv_usec - ack_period_start.tv_usec) / 1000.0;

		no_connection_time = (current.tv_sec - no_connection_start.tv_sec) * 1000.0;
		no_connection_time += (current.tv_usec - no_connection_start.tv_usec) / 1000.0;

		if(ack_period_time > ACK_TIMEOUT){
			resend_ack_queue();
			//print_ack_queue();
			gettimeofday(&ack_period_start, NULL);
		}

		//Joystick
		if(command_period_time > COMMAND_PERIOD){
			gettimeofday(&command_period_start, NULL);
			handle_joystick();
			send_commands();
		}

    print_status();
    //system("clear");

	}

	end_program();
}
