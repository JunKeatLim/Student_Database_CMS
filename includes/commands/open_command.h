#ifndef OPEN_COMMAND_H
#define OPEN_COMMAND_H
#include "errors.h"




typedef struct StudentTable StudentTable;
typedef struct HashTable HashTable;
StatusCode execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata);



#endif