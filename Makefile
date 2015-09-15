all:
	gcc -o pc protocol.c communication.c message_handler.c ack_queue.c main.c

clean:
	rm pc
