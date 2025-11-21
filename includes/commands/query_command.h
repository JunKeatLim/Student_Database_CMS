#ifndef QUERY_COMMAND_H
#define QUERY_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"

typedef struct StudentTable StudentTable;
typedef struct HashTable HashTable;

StatusCode execute_query_command(StudentTable *student_table, HashTable *hash_table, const char *student_ID);

#endif