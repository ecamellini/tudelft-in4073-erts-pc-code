#define USB "/dev/ttyUSB0"
#define CONNECTION_TIMEOUT 10000 //ms

void	term_initio();
void	term_exitio();
void open_fpga();
void close_fpga();
int	fpga_getchar_nb();
//int 	fpga_getchar();
//int	term_getchar_nb();
//int	term_getchar();
void send_message(Message *m, int ack_enqueue);
Message *receive_message();
int kbhit();
int getch();
int fpga_connected();
