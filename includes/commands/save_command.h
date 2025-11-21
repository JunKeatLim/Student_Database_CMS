#ifndef SAVE_COMMAND_H
#define SAVE_COMMAND_H
#include "errors.h"


typedef struct StudentTable StudentTable;

StatusCode execute_save_command(StudentTable *student_table);

#endif