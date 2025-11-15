#ifndef COMMANDS_H
#define COMMANDS_H
#include "login.h"
#include <stdio.h>
#include "database.h"
#include "errors.h"

// Move these 2 structs somewhere else 
typedef struct StudentSortCache {

    char last_field[32];
    char last_order[5];
    Student **sorted_students;
    int num_students;
    int is_valid;

} StudentSortCache;

typedef struct CLI_Context {
    StudentTable *student_table;
    HashTable *hash_table;
    DatabaseMetaData *db_metadata;

    StudentSortCache *sort_cache;

    int is_database_open;
} CLI_Context;



typedef void (*CommandFunc)(const char *user_cmd, CLI_Context *cli_context);

typedef struct CommandEntry {
    const char *name;   // The command keyword
    const char *permissionLevel; // Permission level, student or staff
    CommandFunc func;   // Pointer to the handler of the function in the command table
} CommandEntry;

 // Function pointer!


extern CommandEntry commands[];


void command_parser(const char *user_cmd, const char *permission, CLI_Context *cli_context);

// Function prototypes for handling each command.
// Each handler will then call multiple helper functions to get the job done.
void handle_show_command(const char *user_cmd, CLI_Context *cli_context);

void handle_open_command(const char *user_cmd, CLI_Context *cli_context);

void handle_query_command(const char *user_cmd, CLI_Context *cli_context);

void handle_delete_command(const char *user_cmd, CLI_Context *cli_context);

void handle_insert_command(const char *user_cmd, CLI_Context *cli_context);

void handle_update_command(const char *user_cmd, CLI_Context *cli_context);

void handle_save_command(const char *user_cmd, CLI_Context *cli_context);

void open_login_database(LoginTable *login_table);

int update_command_parser(const char *raw_cmd, UpdateStudentParams *update_params);

StatusCode delete_and_query_cmd_parser(const char *raw_cmd, CLI_Context *cli_context, char *student_ID);




#endif