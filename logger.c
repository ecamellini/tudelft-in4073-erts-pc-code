#include <stdio.h>
#include "protocol.h"
#include "gui.h"

#define LOG_SENSORS_PATH "logs/log_sensors.csv"
#define LOG_CONSOLE_PATH "logs/log_console.txt"

FILE *log_sensors;
FILE *log_console;

void init_logger(){
  log_sensors = fopen(LOG_SENSORS_PATH,"w+");
  if(log_sensors == NULL){
    print_scroll("Error opening sensors log file.", YELLOW_BLACK);
  }
  log_console = fopen(LOG_CONSOLE_PATH,"w+");
  if(log_console == NULL){
    print_scroll("Error opening console log file.", YELLOW_BLACK);
  }
}

void log_sensors_line(PayloadLogSensors *p){
  //print_scroll("Printing sensors log line.", GREEN_BLACK);
  fprintf(log_sensors, "%d,", p->timestamp);
  fprintf(log_sensors, "%d,", p->s1);
  fprintf(log_sensors, "%d,", p->s2);
  fprintf(log_sensors, "%d,", p->s3);
  fprintf(log_sensors, "%d,", p->s4);
  fprintf(log_sensors, "%d,", p->s5);
  fprintf(log_sensors, "%d\n", p->s6);
}

void log_console_line(char *str){
  fprintf(log_console, "%s\n",str);
}

void exit_logger(){
  fclose(log_sensors);
  fclose(log_console);
}
