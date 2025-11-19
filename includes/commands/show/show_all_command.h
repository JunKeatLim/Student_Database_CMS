#ifndef SHOW_ALL_COMMAND_H
#define SHOW_ALL_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"

StatusCode execute_show_all_students(StudentTable *student_table);


#endif