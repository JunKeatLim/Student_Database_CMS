#ifndef COMMANDS_H
#define COMMANDS_H
#include "login.h"
#include <stdio.h>
#include "database.h"
#include "error.h"



typedef struct CLI_Context {
    StudentTable *student_table;
    HashTable *hash_table;
    DatabaseMetaData *db_metadata;
    int is_database_open;
} CLI_Context;

typedef void (*CommandFunc)(const char *user_cmd, CLI_Context *cli_context);

typedef struct CommandEntry {
    const char *name;   // The command keyword
    CommandFunc func;   // Pointer to the handler of the function in the command table

} CommandEntry;

 // Function pointer!


extern CommandEntry commands[];


void command_parser(const char *user_cmd, CLI_Context *cli_context);

void handle_show_command(const char *user_cmd, CLI_Context *cli_context);

void handle_open_command(const char *user_cmd, CLI_Context *cli_context);

void handle_query_command(const char *user_cmd, CLI_Context *cli_context);

void handle_delete_command(const char *user_cmd, CLI_Context *cli_context);

void handle_insert_command(const char *user_cmd, CLI_Context *cli_context);

void handle_update_command(const char *user_cmd, CLI_Context *cli_context);

void handle_save_command(const char *user_cmd, CLI_Context *cli_context);


// Open cmd
StatusCode execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata);

// Show cmd variants
void execute_show_student_summary(StudentTable *student_table);

void execute_show_all_students(StudentTable *student_table);

void execute_advanced_statistics(StudentTable *student_table);

// Insert cmd
void execute_insert_student();

// Query cmd
void execute_query_command(StudentTable *student_table, HashTable *hash_table, const char *student_ID);

// Update cmd
void execute_update_student_command(StudentTable *student_table, HashTable *student_hash_table, UpdateStudentParams *update_params);

// Delete cmd
void execute_delete_command(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID);

// Save cmd
StatusCode execute_save_command(StudentTable *student_table);


void open_login_database(LoginTable *login_table);


int update_command_parser(const char *raw_cmd, UpdateStudentParams *update_params);

int delete_and_query_cmd_parser(const char *raw_cmd, CLI_Context *cli_context, char *student_ID);




#endif