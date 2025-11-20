#ifndef INSERT_COMMAND_H
#define INSERT_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"
#include "database_context.h"



// StatusCode execute_insert_command(StudentTable *student_table, HashTable *student_hash_table, const Student *new_student, StudentSortCache *sorted_student_cache);

StatusCode execute_insert_command(CLI_Context *cli_context ,const Student *new_student);


#endif