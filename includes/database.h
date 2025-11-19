#ifndef DATABASE_H
#define DATABASE_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"


typedef struct DatabaseMetaData {
    char name_of_database[20]; // data should be P5_1-CMS.txt // For the CLI name
    char name_of_team[20]; // data should be P5_1 // The User name.
} DatabaseMetaData;
// name of team will be p5_1.
// name of database will be used as a constant for file IO and for the CLI.




typedef struct CLI_Context CLI_Context;
typedef struct StudentSortCache StudentSortCache;


// Add
int add_student_to_student_table(StudentTable *student_table, Student new_student);


void update_student_record(Student *updateStudent, HashTable *student_hashtable);


// All command function wrappers goes here

StatusCode execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata);

StatusCode execute_save_command(StudentTable *student_table);

#endif