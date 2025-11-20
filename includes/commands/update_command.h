#ifndef DATABASE_COMMAND_H
#define DATABASE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"





StatusCode execute_update_student_command(StudentTable *student_table, HashTable *student_hash_table, UpdateStudentParams *update_params, StudentSortCache *sorted_student_cache);



#endif