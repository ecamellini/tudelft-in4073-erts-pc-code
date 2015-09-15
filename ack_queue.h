
void insert_into_ack_queue(Message *m);
Message *remove_ack_queue_head();
void resend_ack_queue_head();
int is_ack_queue_empty();
void print_ack_queue();
