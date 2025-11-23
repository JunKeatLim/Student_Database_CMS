/**
 * @file commands.c
 * @brief Implementation of the command dispatch system.
 * @author P5-1 Team
 * @date 2025-11-23
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "commands/commands.h"
#include "utils.h"
#include "cli_tokenizer.h"
#include "commands/show/show_all_command.h"
#include "commands/show/show_sort_command.h"
#include "commands/show/show_statistics_command.h"
#include "commands/show/show_summary_command.h"
#include "commands/insert_command.h"
#include "commands/update_command.h"
#include "commands/delete_command.h"
#include "commands/query_command.h"
#include "commands/undo_command.h"
#include "commands/open_command.h"
#include "commands/save_command.h"
#include "models/database_meta.h"
#include "file_io.h"
#include "cli_parser.h"
#include "models/hash_table.h"

// flags for insert and update command parsers
#define FOUND_ID    (1 << 0)
#define FOUND_NAME  (1 << 1)
#define FOUND_PROG  (1 << 2)
#define FOUND_MARK  (1 << 3)
#define FOUND_HOURS (1 << 4)
#define ALL_FIELDS  (FOUND_ID | FOUND_NAME | FOUND_PROG | FOUND_MARK | FOUND_HOURS)



/**
 * @brief Parses raw user input and routes it to the appropriate handler.
 * * This function tokenizes the input string to find the command keyword (e.g., "INSERT").
 * It checks the `commands` array to find a match and verifies if the `userType`
 * has permission to execute that command.
 * * @param cmd The raw command string entered by the user.
 * @param userType The role of the current user ("Staff" or "Student").
 * @param cli_context The application context containing database pointers.
 */
void command_parser(const char *cmd, const char *userType, CLI_Context *cli_context){

    if (!cmd || strlen(cmd) == 0) return;

    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0'; // currently a single char cant be entered into our cli program because of this line.

    char *token = strtok(copy, " ");
    if (!token) return;

    // Iterate though the command table to find the command.
    for (int i = 0; commands[i].name != NULL; i++){
        
        if (strcasecmp(token, commands[i].name) == 0){
            if (strncmp(userType, "Staff", 5) == 0)
            {
                commands[i].func(cmd, cli_context);
            }
            else if (strncmp(userType, "Student", 7) == 0 && strncmp(commands[i].permissionLevel, "Student", 7) == 0)
            {
                commands[i].func(cmd, cli_context);
            }
            else
            {
                printf("Warning! You do not have access to this command.\n");
            }
            return;
        }

    }

    printf("CMS: Unknown command: %s\n",cmd);
}

/**
 * @brief Handles the SHOW command and its subcommands.
 * * Routes to SHOW ALL, SHOW SUMMARY, or SHOW STATISTICS based on user input.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_show_command(const char *user_cmd,CLI_Context *cli_context){
    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!\n");
        return;
    }
    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, user_cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';
    

    char *cli_tokens[NUMBER_OF_TOKENS];
    int num_tokens = tokenize_cli_command(copy, cli_tokens, NUMBER_OF_TOKENS);
    

    if (num_tokens < 2){
        print_status_message(ERROR_INVALID_COMMAND, "SHOW command requires a subcommand: ALL, SUMMARY, or STATISTICS\n");
        return;
    }

    StatusCode status = STATUS_OK;

    if (strcasecmp(cli_tokens[1], "ALL") == 0){
        // SHOW ALL
        char *field = NULL;
        char *order = "ASC"; // default SORT

        if (num_tokens > 2){
            if (num_tokens < 5){
                print_status_message(ERROR_INVALID_FORMAT,"Expected: SHOW ALL SORT BY <FIELD> [ASC|DESC]\n");
                return;
            }

            if (strcasecmp(cli_tokens[2],"SORT") != 0 || strcasecmp(cli_tokens[3], "BY") != 0){
                print_status_message(ERROR_INVALID_COMMAND, "Expected: SHOW ALL SORT BY <FIELD> [ASC|DESC]\n");
                return;
            }

            field = cli_tokens[4];
            if (num_tokens >= 6){
                order = cli_tokens[5];
            }

            if (strcasecmp(order, "ASC") != 0 && strcasecmp(order, "DESC") != 0){
                print_status_message(ERROR_INVALID_COMMAND, "Sort order must be ASC or DESC.\n");
                return;
            }
        }

        if (field){
                status = execute_show_all_sorted(cli_context->student_table,cli_context->sort_cache ,field, order);
        }
        else{
                status = execute_show_all_students(cli_context->student_table);
        }
        
    }

    else if (strcasecmp(cli_tokens[1], "SUMMARY") == 0){
        if (num_tokens != 2){
            print_status_message(ERROR_INVALID_COMMAND, "Unexpected extra input.\n");
            return;
        }
        status = execute_show_student_summary(cli_context->student_table);

        printf("\n");
    }

    else if (strcasecmp(cli_tokens[1], "STATISTICS") == 0){
        if (num_tokens != 2) {
            print_status_message(ERROR_INVALID_COMMAND, "Unexpected extra input.\n");
            return;
        }
        status = execute_advanced_statistics(cli_context->student_table);

        printf("\n");
    }

    else{
        print_status_message(ERROR_INVALID_COMMAND, "Unknown SHOW option.\n");
        return;
    }

    if (status != STATUS_OK){
        print_status_message(status, "SHOW COMMAND FAILED\n");
    }

};

/**
 * @brief Handles the OPEN command to load a database file.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_open_command(const char *user_cmd,CLI_Context *cli_context){
    (void)user_cmd;
    StatusCode status = execute_open_command(cli_context->student_table, cli_context->hash_table, cli_context->db_metadata);
    
    if (status == STATUS_OK) {
        printf("CMS: " COLOR_GREEN "Database file opened successfully.\n\n" COLOR_RESET);
        cli_context->is_database_open = 1;
    } else {
        cli_context->is_database_open = 0;
        print_status_message(status, cli_context->db_metadata->name_of_database);
    }
};

/**
 * @brief Handles the SAVE command to write the database to file.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_delete_command(const char *user_cmd, CLI_Context *cli_context) {
    if (cli_context->is_database_open == 0) {
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!\n");
        return;
    }

    ParsedArgs args;
    char error_message[256] = {0};
    // Parse
    // We skip 7 characters for "DELETE "
    // Reason: we only want the key-value pairs hence we skip the 7 chars
    StatusCode parse_status = parse_kv_args(user_cmd + 7, &args, error_message);

    if (parse_status != STATUS_OK) {
        print_status_message(parse_status, error_message);
        return;
    }

    // Check for ID
    if (!(args.fields_present_flags & FIELD_ID)) {
        print_status_message(ERROR_MISSING_ARGUMENTS, "DELETE command requires an ID (e.g., ID=123)\n");
        return;
    }
    // Execute
    StatusCode status = execute_delete_command(cli_context, args.ID);
    
    if (status == STATUS_OK) {
        print_status_message(STATUS_OK, "Student deleted successfully.\n");
    } else {
        print_status_message(status, "Delete failed\n");
    }
}

/**
 * @brief Handles the INSERT command to add a new student record.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_insert_command(const char *user_cmd, CLI_Context *cli_context) {

    if (cli_context->is_database_open == 0) {
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!\n");
        return;
    }

    ParsedArgs args;
    char error_message[256] = {0};
    // Parse and Check for Formatting Errors (Garbage inputs)
    StatusCode parse_status = parse_kv_args(user_cmd + 7, &args, error_message); 
    if (parse_status != STATUS_OK) {
        print_status_message(parse_status, error_message);
        return;
    }

    // Check for Missing Arguments
    int required = FIELD_ID | FIELD_NAME | FIELD_PROGRAMME | FIELD_MARK;
    if ((args.fields_present_flags & required) != required) {
        print_status_message(ERROR_MISSING_ARGUMENTS, "INSERT requires all fields\n");
        return;
    }

    // Execute
    Student new_student = {0};
    strcpy(new_student.ID, args.ID);
    strcpy(new_student.name, args.name);
    strcpy(new_student.programme, args.programme);
    new_student.mark = args.mark;

    StatusCode status = execute_insert_command(cli_context ,&new_student);
    
    if (status == STATUS_OK) {
        print_status_message(STATUS_OK, "Student inserted successfully.\n");
    } else {
        print_status_message(status, args.ID);
    }
}

/**
 * @brief Handles the UPDATE command to modify an existing student record.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_update_command(const char *user_cmd, CLI_Context *cli_context) {
    if (cli_context->is_database_open == 0) {
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!\n");
        return;
    }
    ParsedArgs args;
    char error_message[256] = {0};

    // Parse and Validate (Checks for "Mark=abc" or "Mark=-5")
    // skip 7 characters for "UPDATE "
    StatusCode parse_status = parse_kv_args(user_cmd + 7, &args, error_message);
    
    if (parse_status != STATUS_OK) {
        if (strlen(error_message) > 0){
            print_status_message(parse_status, error_message);
        } else{
            print_status_message(parse_status, "UPDATE parsing failed (Unknown error).\n");
        }
        return;
    }

    // Check for Required ID
    if (!(args.fields_present_flags & FIELD_ID)) {
        print_status_message(ERROR_MISSING_ARGUMENTS, "UPDATE command requires an ID (e.g., ID=123)\n");
        return;
    }

    if (query_student_from_hashmap(args.ID, cli_context->hash_table) == -1) {
        print_status_message(ERROR_STUDENT_NOT_FOUND, "Update failed\n");
        return;
    }

    // Check that at least one updatable field is present
    int updateable_fields = FIELD_NAME | FIELD_PROGRAMME | FIELD_MARK;
    
    if (!(args.fields_present_flags & updateable_fields)) {
        print_status_message(ERROR_MISSING_ARGUMENTS, "Please input fields to update (Name, Programme, or Mark).\n");
        return;
    }

    // Map to Update Params
    UpdateStudentParams params = {0};
    strncpy(params.ID, args.ID, MAX_ID_LENGTH - 1);

    // Dynamically set flags based on what the user typed
    if (args.fields_present_flags & FIELD_NAME) {
        strncpy(params.name, args.name, MAX_NAME_LENGTH - 1);
        params.update_name_flag = 1;
    }
    if (args.fields_present_flags & FIELD_PROGRAMME) {
        strncpy(params.programme, args.programme, MAX_PROGRAMME_LENGTH - 1);
        params.update_programme_flag = 1;
    }
    if (args.fields_present_flags & FIELD_MARK) {
        params.mark = args.mark;
        params.update_mark_flag = 1;
    }

    // Execute
    StatusCode status = execute_update_student_command(cli_context, &params);
    
    if (status == STATUS_OK) {
        print_status_message(STATUS_OK, "Student record updated successfully.\n");
    } else {
        print_status_message(status, "Update failed\n");
    }
}

/**
 * @brief Handles the QUERY command to search for student records.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_query_command(const char *user_cmd, CLI_Context *cli_context){

    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!\n");
        return;
    }

    ParsedArgs args;
    char error_message[256] = {0};
    // Parse with universal parser
    // Skip "QUERY " (6 characters)
    // reason: we only want the key-value pairs hence we skip the 6 chars
    StatusCode parse_status = parse_kv_args(user_cmd + 6, &args, error_message);

    if (parse_status != STATUS_OK) {
        print_status_message(parse_status, error_message);
        return;
    }

    // Check if ID is present
    if (!(args.fields_present_flags & FIELD_ID)) {
        print_status_message(ERROR_MISSING_ARGUMENTS, "QUERY command requires an ID (e.g., QUERY ID=123)\n");
        return;
    }

    // Execute Query
    StatusCode status = execute_query_command(cli_context->student_table, cli_context->hash_table, args.ID);
    
    if(status == STATUS_OK){
        print_status_message(STATUS_OK, "QUERY command success\n");
    }
    else{
        print_status_message(status, "QUERY command failed.\n");
    }
}

/**
 * @brief Handles the SAVE command to write the database to file.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_save_command(const char *user_cmd,CLI_Context *cli_context){

    (void)user_cmd;
    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!\n");
        return;
    }
    StatusCode status = execute_save_command(cli_context->student_table);
    if (status == STATUS_OK) {
        print_status_message(STATUS_OK, "File is saved successfully.\n");
    } else {
        print_status_message(status, "Error saving file.\n");
    }
};

/**
 * @brief Handles the UNDO command to revert the last operation.
 * * @param user_cmd The full user command string.
 * @param cli_context The application context containing database pointers.
 */
void handle_undo_command(const char *user_cmd, CLI_Context *cli_context){
    (void)user_cmd;
    perform_undo(cli_context);

}

/**
 * @brief Registry of available commands.
 * Maps command strings to their handler functions and required permission levels.
 */
CommandEntry commands[] = {

    {.name="SHOW", .permissionLevel="Student", .func=handle_show_command},
    {.name="OPEN", .permissionLevel="Student",.func=handle_open_command},
    {.name="SAVE", .permissionLevel="Staff",.func=handle_save_command},
    {.name="UPDATE",.permissionLevel="Staff", .func=handle_update_command},
    {.name="INSERT",.permissionLevel="Staff", .func=handle_insert_command},
    {.name="DELETE", .permissionLevel="Staff",.func=handle_delete_command},
    {.name="QUERY", .permissionLevel="Student", .func=handle_query_command},
    {.name="UNDO", .permissionLevel="Staff", .func=handle_undo_command},
    {.name=NULL,.func=NULL}
    
};

#include "login.h"

/**
 * @brief Opens the login database file and loads login data into the login table.
 * * @param login_table Pointer to the login table structure.
 */
void open_login_database(LoginTable *login_table)
{
    FILE* login_file_ptr = open_login_file();

    if (!login_file_ptr)
    {
        //printf("CMS: "COLOR_RED "Failed" COLOR_RESET "to open login file\n");
        print_status_message(ERROR_FILE_NOT_FOUND, "login file\n");
        return;
    }

    if(init_login_table(login_table))
    {
        //perror("Error: failed to initialize login table\n");
        print_status_message(ERROR_MALLOC_FAILED, "Failed to initialize login table\n");
        return;
    }

    Login temp_login;

    while(!(file_io_read_login_data(&temp_login, login_file_ptr)))
    {
        if (add_login_to_login_table(login_table, temp_login) != 0)
        {
            //printf("CMS: Failed to add login - error.\n");
            print_status_message(ERROR_MALLOC_FAILED, "Failed to add login\n");
            continue;
        }
    }
    fclose(login_file_ptr );
    printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET);
}