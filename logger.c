#include <stdio.h>
#include "protocol.h"
#include "gui.h"

FILE *sensors_log;

void init_logger(){
  sensors_log = fopen("logs/sensors_log.csv","w+");
  if(sensors_log == NULL){
    print_scroll("Error opening sensors log file.", YELLOW_BLACK);
  }
}
void log_sensors_line(PayloadLogSensors *p){
  print_scroll("Printing sensors log line.", GREEN_BLACK);
  fprintf(sensors_log, "%d,", p->timestamp);
  fprintf(sensors_log, "%d,", p->s1);
  fprintf(sensors_log, "%d,", p->s2);
  fprintf(sensors_log, "%d,", p->s3);
  fprintf(sensors_log, "%d,", p->s4);
  fprintf(sensors_log, "%d,", p->s5);
  fprintf(sensors_log, "%d\n", p->s6);
}

void exit_logger(){
  fclose(sensors_log);
}
/*
//TEST main
#include <stdlib.h>

int main(int argc, char** argv){
  	PayloadLogSensors *p = (PayloadLogSensors *) malloc(sizeof(PayloadLogSensors));
  	p->timestamp = 100000000;
  	p->s1 = 30000;
  	p->s2 = 30000;
    p->s3 = 30000;
    p->s4 = 30000;
    p->s5 = 30000;
    p->s6 = 30000;
  	log_sensors_line(p);
}
*/
