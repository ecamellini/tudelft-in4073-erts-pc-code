#ifndef LOGGER_H
#define LOGGER_H

#include "protocol.h"

void init_logger();
void log_sensors_line(PayloadLogSensors *p);
void log_console_line(char *str);
void exit_logger();

#endif
