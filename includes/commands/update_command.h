#ifndef UPDATE_COMMAND_H
#define UPDATE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"





StatusCode execute_update_student_command(CLI_Context *cli_context , UpdateStudentParams *update_params);



#endif