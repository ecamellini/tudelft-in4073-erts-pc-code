#include <stdio.h>
#include <stdlib.h>
#include "protocol.h"

struct MsgNode {
	Message* message;
	struct MsgNode* next;
};

struct MsgNode* head = NULL;
struct MsgNode* tail = NULL;

void insert_into_ack_queue(Message *m){
	struct MsgNode* temp =
		(struct MsgNode*)malloc(sizeof(struct MsgNode));
	temp->message = m;
	temp->next = NULL;
	if(head == NULL && tail == NULL){
		tail = head = temp;
		return;
	}
	tail->next = temp;
	tail = temp;
}

Message *remove_ack_queue_head(){
  struct MsgNode* temp = head;
  Message *m;

	if(head == NULL) {
		return NULL;
	}
	if(head == tail) {
		head = tail = NULL;
	}
	else {
		head = head->next;
	}
  m = temp->message;
	free(temp);
  return m;
}

int is_ack_queue_empty(){
  if(head == NULL)
    return 1;
  else
    return 0;
}

void resend_ack_queue_head(){
  if(head != NULL){
    printf("Resending queue head:\n\r");
    send_message(head->message, 0);
  }
}

void print_ack_queue() {
	struct MsgNode* temp = head;
	while(temp != NULL) {
		dump_msg(temp->message);
		temp = temp->next;
	}
	printf("\n\r");
}
