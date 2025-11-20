#ifndef DELETE_COMMAND_H
#define DELETE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"



StatusCode execute_delete_command(CLI_Context *cli_context, const char *student_ID);



#endif