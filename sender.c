/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/

#include <stdlib.h>
#include "protocol.h"
#include "communication.h"
#include "status.h"
#include "gui.h"


/*__Author: Eric Camellini__
Sends a message with the current p, p1, p2 control paramters. */
void send_params(){
	PayloadParam *payload = new_payload_param(p, p1, p2);
	Message *m = new_message(MESSAGE_PARAM, payload);
	//dump_msg(m);
	send_message(m, 1); //Ack
}


/*__Author: Eric Camellini__
Sends a mode change message. */
void change_mode(uint8_t md){
	mode = md;
	PayloadMode *payload = new_payload_mode(md);
	Message *m = new_message(MESSAGE_MODE, payload);
	//dump_msg(m);
	send_message(m, 1); //Ack
}


/*__Author: Eric Camellini__
Send a message with the current lift, roll, pitch, yaw. */
void send_commands(){
	PayloadControl *payload = new_payload_control(lift + lift_trim, roll + roll_trim, pitch + pitch_trim, yaw + yaw_trim);
	Message *m = new_message(MESSAGE_CONTROL, payload);
	//dump_msg(m);
	send_message(m, 0); //No ack
}


/*__Author: Eric Camellini__
Sends a message to ask the fpga to start logging. */
void start_logging(){
	Message *m = new_message(MESSAGE_START_LOG, NULL);
	print_scroll("Sending LOG START message.", GREEN_BLACK);
	send_message(m, 1);
}


/*__Author: Eric Camellini__
Sends a message to request the log download action. */
void log_request(){
	Message *m = new_message(MESSAGE_REQUEST_LOG, NULL);
	print_scroll("Sending LOG REQUEST message.", GREEN_BLACK);
	send_message(m, 1);
}
