#ifndef UPDATE_COMMAND_H
#define UPDATE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"


typedef struct CLI_Context CLI_Context;
typedef struct UpdateStudentParams UpdateStudentParams;


StatusCode execute_update_student_command(CLI_Context *cli_context , UpdateStudentParams *update_params);



#endif