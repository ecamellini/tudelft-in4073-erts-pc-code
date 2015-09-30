/*------------------------------------------------------------
* AUTHOR: Eric Camellini
*------------------------------------------------------------
*/
#include <stdlib.h>
#include <sys/time.h>
#include "status.h"
#include "main.h"


struct timeval current;


void start_timer(struct timeval *t){
  gettimeofday(t, NULL);
}


double timer_value_ms(struct timeval *t){
  gettimeofday(&current, NULL);
  double ret;
  ret = (current.tv_sec - t->tv_sec) * 1000.0;
  ret += (current.tv_usec - t->tv_usec) / 1000.0;
  return ret;
}


double timer_value_us(struct timeval *t){
  return timer_value_ms(t)*1000;
}


#define N_MEASUREMENTS 64 //ms
#define COMMUNICATION_TIME 2 //ms

int avg_system_response = 0;
int max_system_response = 0;

double time_measurements[N_MEASUREMENTS];
int current_measurement = 0;

void update_response_time(struct timeval *s){
  double t = timer_value_us(s);
	time_measurements[current_measurement] = t;
	current_measurement++;
	if(current_measurement == 63){
		current_measurement = 0;
	}

	double max = 0.0;
	double sum = 0.0;
	int i;
	for(i = 0; i < N_MEASUREMENTS; i++){
		if(time_measurements[i] > max){
			max = time_measurements[i];
		}
		sum += time_measurements[i];
	}

	max_system_response = (int) max + COMMUNICATION_TIME*1000 + max_control_loop_time + (COMMAND_PERIOD * 1000);
	avg_system_response = (int) sum/N_MEASUREMENTS + COMMUNICATION_TIME*1000 + avg_control_loop_time + (COMMAND_PERIOD * 1000)/2;

}
