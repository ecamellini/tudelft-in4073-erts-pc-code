/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <sys/time.h>
#include <curses.h>
#include <time.h>
#include "communication.h"
#include "message_handler.h"
#include "ack_queue.h"
#include "gui.h"
#include "keyboard.h"
#include "sender.h"
#include "status.h"
#include "joystick_handler.h"
#include "boot.h"

#define COMMAND_PERIOD 50 //ms
#define N_MEASUREMENTS 64 //ms
#define COMMUNICATION_TIME 2 //ms

int avg_system_response = 0;
int max_system_response = 0;

double time_measurements[N_MEASUREMENTS];
int current_measurement = 0;

void update_response_time(double t /*microseconds*/){
	time_measurements[current_measurement] = t;
	current_measurement++;
	if(current_measurement == 63){
		current_measurement = 0;
	}

	double max = 0.0;
	double sum = 0.0;
	int i;
	for(i = 0; i < N_MEASUREMENTS; i++){
		if(time_measurements[i] > max){
			max = time_measurements[i];
		}
		sum += time_measurements[i];
	}

	max_system_response = (int) max + COMMUNICATION_TIME*1000 + max_control_loop_time + (COMMAND_PERIOD * 1000);
	avg_system_response = (int) sum/N_MEASUREMENTS + COMMUNICATION_TIME*1000 + avg_control_loop_time + (COMMAND_PERIOD * 1000)/2;

}
/*__Author: Eric Camellini__
Main scheduler, runs the mainloop and calls the timed actions. */
int main(int argc, char** argv){

	char c;
	Message *m;

	init_program();

	struct timeval command_period_start, ack_period_start, no_connection_start, loop_start, current;
	double command_period_time;
	double ack_period_time;
	double no_connection_time;
	double loop_time;
	gettimeofday(&command_period_start, NULL);
	gettimeofday(&ack_period_start, NULL);
	gettimeofday(&no_connection_start, NULL);

	for (;;) {

		gettimeofday(&loop_start, NULL);

		if(fpga_connected){
			if ((c = fpga_getchar_nb()) != -1) {
				if(c == 'M'){ //New incoming message
					gettimeofday(&no_connection_start, NULL);
					m = receive_message();
					if(m == NULL){
						print_scroll("Invalid message, discarded.", YELLOW_BLACK);
					}else{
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

		//Connection timeout
		if(CONNECTION_TIMEOUT != 0) { //SET TO 0 TO DISABLE
			if((no_connection_time > CONNECTION_TIMEOUT) && fpga_connected){
				print_scroll("Connection lost...", RED_BLACK);
				end_program();
			}
		}

		//Joystick
		if(command_period_time > COMMAND_PERIOD){
			gettimeofday(&command_period_start, NULL);
			handle_joystick();
			send_commands();
		}

		//Message resending
		if(ack_period_time > ACK_TIMEOUT){
			resend_ack_queue();
			//print_ack_queue();
			gettimeofday(&ack_period_start, NULL);
		}

    print_status();

		//sleep(1);
		gettimeofday(&current, NULL);
		loop_time = (current.tv_sec - loop_start.tv_sec) * 1000.0;
		loop_time += (current.tv_usec - loop_start.tv_usec) / 1000.0;
		//print_scroll("%f", GREEN_BLACK, loop_time);
		update_response_time(loop_time * 1000 /*microseconds conversion*/ );
	}

	end_program();
}
