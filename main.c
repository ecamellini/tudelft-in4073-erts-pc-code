/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <sys/time.h>
#include <curses.h>
#include "communication.h"
#include "message_handler.h"
#include "ack_queue.h"
#include "gui.h"
#include "keyboard.h"
#include "sender.h"
#include "status.h"
#include "joystick_handler.h"
#include "boot.h"
#include "timer.h"
#include "main.h"


/*__Author: Eric Camellini__
Main scheduler, runs the mainloop and calls the timed actions. */
int main(int argc, char** argv){

	char c;
	Message *m;

	init_program();

	struct timeval t_command_period, t_ack_period, t_no_connection_time, t_loop_time;
	/*double command_period_time;
	double ack_period_time;
	double no_connection_time;
	double loop_time;
	gettimeofday(&command_period_start, NULL);
	gettimeofday(&ack_period_start, NULL);
	gettimeofday(&no_connection_start, NULL);*/
	start_timer(&t_command_period);
	start_timer(&t_ack_period);
	start_timer(&t_no_connection_time);

	for (;;) {

		start_timer(&t_loop_time);

		if(fpga_connected){
			if ((c = fpga_getchar_nb()) != -1) {
				if(c == 'M'){ //New incoming message
					start_timer(&t_no_connection_time);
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
		/*
		gettimeofday(&current, NULL);
		command_period_time = (current.tv_sec - command_period_start.tv_sec) * 1000.0;
		command_period_time += (current.tv_usec - command_period_start.tv_usec) / 1000.0;

		ack_period_time = (current.tv_sec - ack_period_start.tv_sec) * 1000.0;
		ack_period_time += (current.tv_usec - ack_period_start.tv_usec) / 1000.0;

		no_connection_time = (current.tv_sec - no_connection_start.tv_sec) * 1000.0;
		no_connection_time += (current.tv_usec - no_connection_start.tv_usec) / 1000.0;
*/
		//Connection timeout
		if(CONNECTION_TIMEOUT != 0) { //SET TO 0 TO DISABLE
			if((timer_value_ms(&t_no_connection_time) > CONNECTION_TIMEOUT) && fpga_connected){
				print_scroll("Connection lost...", RED_BLACK);
				end_program();
			}
		}

		//Joystick
		if(timer_value_ms(&t_command_period) > COMMAND_PERIOD){
			handle_joystick();
			send_commands();
			start_timer(&t_command_period);
		}

		//Message resending
		if(timer_value_ms(&t_ack_period) > ACK_TIMEOUT){
			resend_ack_queue();
			//print_ack_queue();
			start_timer(&t_ack_period);
		}

    print_status();

		//sleep(1);
		//print_scroll("%f", GREEN_BLACK, loop_time);
		update_response_time(&t_loop_time);
	}

	end_program();
}
