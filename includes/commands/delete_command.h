#ifndef DELETE_COMMAND_H
#define DELETE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"



StatusCode execute_delete_command(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID, StudentSortCache *sorted_student_cache);



#endif