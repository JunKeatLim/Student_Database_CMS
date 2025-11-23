#ifndef COMMANDS_H
#define COMMANDS_H
#include "login.h"
#include <stdio.h>
#include "models/database_context.h"
#include "errors.h"

/**
 * @file commands.h
 * @brief Central command dispatching registry.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file defines the structure for command mapping and the main parser logic.
 * It routes user input strings to specific command handler functions based on
 * the command name and user permission levels (Staff vs Student).
 */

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

void handle_undo_command(const char *user_cmd, CLI_Context *cli_context);

void open_login_database(LoginTable *login_table);

int update_command_parser(const char *raw_cmd, UpdateStudentParams *update_params);





#endif