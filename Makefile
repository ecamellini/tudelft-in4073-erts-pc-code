all:
	gcc -o pc protocol.c communication.c message_handler.c main.c

clean:
	rm pc	
