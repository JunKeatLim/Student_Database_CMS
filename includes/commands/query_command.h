#ifndef QUERY_COMMAND_H
#define QUERY_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"



StatusCode execute_query_command(StudentTable *student_table, HashTable *hash_table, const char *student_ID);

#endif