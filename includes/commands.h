#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdio.h>
#include "database.h"


void execute_open_command(StudentTable *student_table, HashTable *hash_table, DatabaseMetaData *db_metadata);

void execute_show_student_summary(StudentTable *student_table);

void execute_show_all_students(StudentTable *student_table);

void execute_insert_student();

void execute_query_command();

void execute_update_command();

void execute_delete_command();

void execute_save_command();

void execute_advanced_statistics(StudentTable *student_table);
#endif