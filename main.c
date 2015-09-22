#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include "protocol.h"
#include "communication.h"
#include "message_handler.h"
#include "joystick.h"
#include "ack_queue.h"
#include "gui.h"

#define JOYSTICK "/dev/input/js0"
#define COMMAND_PERIOD 50 //milliseconds
#define ACTUATOR_MAX 0x03ff
#define KB_CHANGE_COMMAND 50 //how much the offset changes each keyboard hit for commands
#define KB_CHANGE_PARAMS 1 //how much the offset changes each keyboard hit for parameter settings

uint16_t p = 50;
uint16_t p1 = 20;
uint16_t p2 = 30;

//Static command trims
uint16_t k_lift = 0;
uint16_t k_roll = 0;
uint16_t k_pitch = 0;
uint16_t k_yaw = 0;

//Joystick commands
uint16_t j_lift = 0;
uint16_t j_roll = 0;
uint16_t j_pitch = 0;
uint16_t j_yaw = 0;

int mode = 0;

bool j_conn = 1;

int	axis[6];
int	button[12];

int joystick_connected(){
	return j_conn;
}
void send_params(){
	PayloadParam *payload = new_payload_param(p, p1, p2);
	Message *m = new_message(MESSAGE_PARAM, payload);
	//dump_msg(m);
	send_message(m, 1); //Ack
}
void change_mode(uint8_t md){
	mode = md;
	PayloadMode *payload = new_payload_mode(md);
	Message *m = new_message(MESSAGE_MODE, payload);
	//dump_msg(m);
	send_message(m, 1); //Ack
}

void send_commands(){
	PayloadControl *payload = new_payload_control(j_lift + k_lift, j_roll + k_roll, j_pitch + k_pitch, j_yaw + k_yaw);
	Message *m = new_message(MESSAGE_CONTROL, payload);
	//dump_msg(m);
	send_message(m, 0); //No ack
}

void start_logging(){
	Message *m = new_message(MESSAGE_START_LOG, NULL);
	print_scroll("Sending LOG START message.", GREEN_BLACK);
	send_message(m, 1);
}

void log_request(){
	Message *m = new_message(MESSAGE_REQUEST_LOG, NULL);
	print_scroll("Sending LOG REQUEST message.", GREEN_BLACK);
	send_message(m, 1);
}

/*
void print_joystick_readings(){
	int i;
	//printf("%5d   ",t); time
	for (i = 0; i < 6; i++) {
		printf("%6d ",axis[i]);
	}
	printf(" |  ");
	for (i = 0; i < 12; i++) {
		printf("%d ",button[i]);
	}
}
*/

void print_status(){
	mvwprintw(get_status_window(),0,0,"Lift: %d, Roll: %d, Pitch: %d, Yaw: %d\n\r",(int16_t)j_lift,(int16_t)j_roll,(int16_t)j_pitch,(int16_t)j_yaw);
	mvwprintw(get_status_window(),1,0,"Lift trim: %d, Roll trim: %d, Pitch trim: %d, Yaw trim: %d\n\r",(int16_t)k_lift,(int16_t)k_roll,(int16_t)k_pitch,(int16_t)k_yaw);
	mvwprintw(get_status_window(),2,0,"p: %d, p1: %d, p1: %d\n\r",p,p1,p2);
	mvwprintw(get_status_window(),3,0,"Mode: %d\n\r", mode);
 	mvwprintw(get_status_window(),5,0,"Fpga Connected: %s", fpga_connected() == 1 ? "Yes" : "No");
	mvwprintw(get_status_window(),6,0,"Joystick Connected: %s", joystick_connected() == 1 ? "Yes" : "No");
	wrefresh(get_status_window());
	//print_telemetry();
}

void end(){
	print_scroll("Prigram terminated, press a key to exit.", RED_BLACK);
	nodelay(stdscr, false);
	getch();
	gui_exit();
	close_fpga();
	exit(0);
}

int main(int argc, char** argv){

	//JOYSTICK INIT
	struct js_event js;
	int fd_joy;
	//--------------

	char c;
	char ch;
	char buf[SCROLL_WIDTH];
	Message *m;

	//term_initio();
	gui_init();
	open_fpga();

	if(fpga_connected()){
		//mvprintw(0,1,"Fpga connected.");
		send_start_byte();
	}else{
		//print_scroll("Fpga not connected.", RED_BLACK);
	}

	if ((fd_joy = open(JOYSTICK, O_RDONLY)) < 0) {
		//print_scroll("Joystick not connected.", RED_BLACK);
		j_conn = false;
	} else {
		//mvprintw(1,1,"Joystick connected.");
	}

	fcntl(fd_joy, F_SETFL, O_NONBLOCK);
	struct timeval command_period_start, ack_period_start, no_connection_start, current;
	double command_period_time;
	double ack_period_time;
	double no_connection_time;
	gettimeofday(&command_period_start, NULL);
	gettimeofday(&ack_period_start, NULL);
	gettimeofday(&no_connection_start, NULL);

	for (;;) {

		if(CONNECTION_TIMEOUT != 0) { //SET TO 0 TO DISABLE
			if((no_connection_time > CONNECTION_TIMEOUT) && fpga_connected()){
				print_scroll("Connection lost...", RED_BLACK);
				end();
			}
		}

		if(fpga_connected()){
			if ((c = fpga_getchar_nb()) != -1) {
				if(c == 'M'){ //New incoming message
					m = receive_message();
					if(m == NULL)
						print_scroll("Invalid message, discarded.", YELLOW_BLACK);
					else{
						handle_message(m);
						m = NULL;
					}
					gettimeofday(&no_connection_start, NULL);
				}
			}
		}

		if(kbhit())
			switch(ch = getch()){
			case -1:
				break;

				//ESC OR ARROWS
			case 27:
				if(getch() != '['){
					end();
				} else switch(getch()){

				//ARROWS
				case 'A':
					//Arrow up
					k_pitch -= KB_CHANGE_COMMAND;
					send_commands();
					break;
				case 'B':
					//Arrow down
					k_pitch += KB_CHANGE_COMMAND;
					send_commands();
					break;
				case 'C':
					k_roll -= KB_CHANGE_COMMAND;
					send_commands();
					//Arrow right
					break;
				case 'D':
					//Arrow left
					k_roll += KB_CHANGE_COMMAND;
					send_commands();
					break;
				}
				break;

				//MODES
				case '0':
					change_mode(0);
					break;
				case '1':
					change_mode(1);
					break;
				case '2':
					change_mode(2);
					break;
				case  '3':
					change_mode(3);
					break;
				case  '4':
					change_mode(4);
					break;
				case  '5':
					change_mode(5);
					break;

				//LOGGING
				case  '8':
					start_logging();
					break;

				case  '9':
					log_request();
					break;

				//LIFT, YAW
				case 'a':
					k_lift += KB_CHANGE_COMMAND;
					send_commands();
					break;
				case 'z':
					k_lift -= KB_CHANGE_COMMAND;
					send_commands();
					break;
				case 'q':
					k_yaw -= KB_CHANGE_COMMAND;
					send_commands();
					break;
				case 'w':
					k_yaw += KB_CHANGE_COMMAND;
					send_commands();
					break;

					//CONTROL PARAMS
				case 'u':
					p += KB_CHANGE_PARAMS;
					send_params();
					break;
				case 'j':
					p -= KB_CHANGE_PARAMS;
					send_params();
					break;
				case 'i':
					p1 += KB_CHANGE_PARAMS;
					send_params();
					break;
				case 'k':
					p1 -= KB_CHANGE_PARAMS;
					send_params();
					break;
				case 'o':
					p2 += KB_CHANGE_PARAMS;
					send_params();
					break;
				case 'l':
					p2 -= KB_CHANGE_PARAMS;
					send_params();
					break;

					//OTHER BUTTONS
				default:
					sprintf(&buf, "Invalid key: %d", ch);
					print_scroll(&buf, YELLOW_BLACK);
					break;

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
			if(joystick_connected()){
				while (read(fd_joy, &js, sizeof(struct js_event)) == sizeof(struct js_event))  {

					// register data
					switch(js.type & ~JS_EVENT_INIT) {
					case JS_EVENT_BUTTON:
						button[js.number] = js.value;
						break;
					case JS_EVENT_AXIS:
						axis[js.number] = js.value;
						break;
					}
				}
				if (errno != EAGAIN) {
					print_scroll("joystick: error reading (EAGAIN)", YELLOW_BLACK);
					exit (1);
				}

				//print_joystick_readings();
				j_lift = -(axis[3]/2 + 1) + 16384;
				j_roll = -axis[0];
				j_pitch = axis[1];
				j_yaw = axis[2];

				if(button[0]){
					end();
				}
			}
			move(20,20);
			send_commands();
		}

    print_status();
    //system("clear");

	}
}
