#ifndef DELETE_COMMAND_H
#define DELETE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"

typedef struct CLI_Context CLI_Context;


StatusCode execute_delete_command(CLI_Context *cli_context, const char *student_ID);



#endif