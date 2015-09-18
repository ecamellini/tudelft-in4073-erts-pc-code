/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/

#include <stdio.h>
#include <stdlib.h>
#include "protocol.h"

#define QUEUE_SIZE 2

/*------------------------------------------------------------
* The queue can contain only one message for every type, because only the most
* recent is relevant. There are only 2 kinds of messages that must be
* acknowledged by the fpga: MODE and PARAM.
* Control messages don't need to be acknowledged because they are periodic.
*------------------------------------------------------------
*/
Message* queue[QUEUE_SIZE] = {NULL /*MESSAGE_MODE slot*/,
                              NULL /*MESSAGE_PARAM slot*/};

int queue_slot[MESSAGE_TYPES + 1] =  {-1 /*nothing*/,
																		  -1 /*control*/,
																			 0 /*mode*/,
																			 1 /*param*/,
																			-1 /*debug*/,
																			-1 /*telemetry ??? */,
																			-1 /*ack*/,
																			-1 /*start log*/,
																		  -1 /*request log*/,
																		 	-1 /*log sensors*/};


/*__Author: Eric Camellini__
Puts a message in the correct ack waiting slot determined by its type*/
void insert_into_ack_queue(Message *m){
	queue[queue_slot[m->type]] = m;
}


/*__Author: Eric Camellini__
Removes a message of a specific type from the queue, because the related
acknowledgement arrived.*/
Message *acknowledge(uint8_t type){
  Message *t = queue[queue_slot[type]];
  queue[queue_slot[type]] = NULL;
  return t;
}


/*__Author: Eric Camellini__
Returns 1 if there are no messages that must be acknowledged.*/
int is_ack_queue_empty(){
  int i;
  for(i = 0; i < QUEUE_SIZE; i++)
    if(queue[i] != NULL)
      return 0;

  return 1;
}


/*__Author: Eric Camellini__
Resends all the unacknowledged messages.*/
void resend_ack_queue(){
  if(!is_ack_queue_empty){
    printf("Resending ack queue.\n\r");
    int i;
    for(i = 0; i < QUEUE_SIZE; i++)
      if(queue[i] != NULL)
        send_message(queue[i], 0);
  }
}


/*__Author: Eric Camellini__
Prints the messages that are in the ack queue.*/
void print_ack_queue() {
  int i;
  for(i = 0; i < QUEUE_SIZE; i++) {
    //if(queue[i] != NULL)
      //dump_msg(queue[i]);
  }
}
