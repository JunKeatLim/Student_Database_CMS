#ifndef SHOW_ALL_COMMAND_H
#define SHOW_ALL_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct StudentTable StudentTable;


StatusCode execute_show_all_students(StudentTable *student_table);


#endif