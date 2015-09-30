/*------------------------------------------------------------
 * AUTHOR: Eric Camellini
 *------------------------------------------------------------
 */

#include <stdio.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>
#include "status.h"
#include "gui.h"

#define STATUS_FILE_PATH "saved_status.csv"
#define SAVED_VALUES 3 /*p p1 p2*/

FILE *status_file;

//Control parameters
uint16_t p = P_INIT;
uint16_t p1 = P1_INIT;
uint16_t p2 = P2_INIT;


/*__Author: Eric Camellini__
Loads the saved control parameters if the corresponding file exists. */
void load_status(){
  char *line;
  size_t len;
  ssize_t read;

  int values[SAVED_VALUES];
  status_file = fopen(STATUS_FILE_PATH,"r");
  int i = 0;
  if(status_file != NULL){
    while((read = getline(&line, &len, status_file)) != -1){
      values[i++] = atoi(line);
    }
    p = values[0];
    p1 = values[1];
    p2 = values[2];
    fclose(status_file);
  }
}


/*__Author: Eric Camellini__
Saves the current control parameters in a file. */
void save_status(){
  status_file = fopen(STATUS_FILE_PATH,"w+");
  if(status_file == NULL){
    print_scroll("Error saving status.", YELLOW_BLACK);
  } else {
    fprintf(status_file, "%d\n%d\n%d\n", p, p1, p2);
  }
  fclose(status_file);
}
