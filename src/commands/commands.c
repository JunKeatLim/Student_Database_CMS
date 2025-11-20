#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "commands.h"
#include "utils.h"
#include "cli_tokenizer.h"
#include <ctype.h>
#include "commands/show/show_all_command.h"
#include "commands/show/show_sort_command.h"
#include "commands/show/show_statistics_command.h"
#include "commands/show/show_summary_command.h"
#include "commands/insert_command.h"
#include "commands/update_command.h"
#include "commands/delete_command.h"
#include "commands/query_command.h"
#include "file_io.h"

// flags for insert and update command parsers
#define FOUND_ID    (1 << 0)
#define FOUND_NAME  (1 << 1)
#define FOUND_PROG  (1 << 2)
#define FOUND_MARK  (1 << 3)
#define FOUND_HOURS (1 << 4)
#define ALL_FIELDS  (FOUND_ID | FOUND_NAME | FOUND_PROG | FOUND_MARK | FOUND_HOURS)

// TODO
// COMPARE CLI_TOKENIZER FUNCTION WITH THE DIFFERENT COMMAND PARSERS CAUSE ITS FUKCING MESSY RN XD


// Command parsers
void command_parser(const char *cmd, const char *userType, CLI_Context *cli_context){

    if (!cmd || strlen(cmd) == 0) return;

    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0'; // currently a single char cant be entered into our cli program because of this line.

    char *token = strtok(copy, " ");
    if (!token) return;

    // Iterate though the command table to find the command.
    for (int i = 0; commands[i].name != NULL; i++){
        
        if (strcmp(token, commands[i].name) == 0){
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

int update_command_parser(const char *raw_cmd, UpdateStudentParams *update_params){
    char command[256];
    strncpy(command, raw_cmd, 255);
    command[255] = '\0';

    char *pos = command;
    
    // Skip "UPDATE" keyword
    if (strncmp(pos, "UPDATE", 6) != 0){
        return 1; // Fail
    }
    pos += 6;

    char key[64];
    char value[128];

    while (*pos != '\0'){
        // Skip whitespace
        while (*pos && isspace((unsigned char)*pos)) pos++;
        if (*pos == '\0') break;

        // Extract key
        char *eq_pos = strchr(pos, '=');
        if (!eq_pos) break;

        int key_len = eq_pos - pos;
        if (key_len >= 64) key_len = 63;
        strncpy(key, pos, key_len);
        key[key_len] = '\0';

        pos = eq_pos + 1;

        char *value_end = pos;
        while (*value_end != '\0') {
            if (isspace((unsigned char)*value_end)) {
                char *temp = value_end + 1;
                while (*temp && isspace((unsigned char)*temp)) temp++;
                
                char *eq_check = strchr(temp, '=');
                if (eq_check) {
                    char *space_check = temp;
                    while (space_check < eq_check && !isspace((unsigned char)*space_check)) {
                        space_check++;
                    }
                    if (space_check == eq_check) {
                        break;
                    }
                }
            }
            value_end++;
        }

        // Trim trailing spaces from value
        while (value_end > pos && isspace((unsigned char)*(value_end - 1))) {
            value_end--;
        }

        int value_len = value_end - pos;
        if (value_len >= 128) value_len = 127;
        if (value_len > 0) {
            strncpy(value, pos, value_len);
            value[value_len] = '\0';
        } else {
            value[0] = '\0';
        }

        // Process the key-value pair
        if (strcmp(key, "ID") == 0){
            strncpy(update_params->ID, value, MAX_ID_LENGTH-1);
            update_params->ID[MAX_ID_LENGTH-1] = '\0';
        }
        else if (strcmp(key, "Name") == 0){
            strncpy(update_params->name, value, MAX_NAME_LENGTH-1);
            update_params->name[MAX_NAME_LENGTH-1] = '\0';
            update_params->update_name_flag = 1;
        }
        else if (strcmp(key, "Programme") == 0) {
            strncpy(update_params->programme, value, MAX_PROGRAMME_LENGTH-1);
            update_params->programme[MAX_PROGRAMME_LENGTH-1] = '\0';
            update_params->update_programme_flag = 1;
        } 
        else if (strcmp(key, "Mark") == 0) {
            update_params->mark = atof(value);
            update_params->update_mark_flag = 1;
        } 
        else if (strcmp(key, "Study_hours") == 0) {
            update_params->study_hours = atof(value);
            update_params->update_study_hours_flag = 1;
        }

        pos = value_end;
    }
    
    return 0; // Update success
}

StatusCode delete_and_query_cmd_parser(const char *raw_cmd, CLI_Context *cli_context, char *student_ID){
    (void)cli_context;
    if (!raw_cmd || !student_ID){
        return ERROR_NULL_POINTER; // Change it to null or make another error command.
    }
    char command[MAX_COMMAND_LENGTH];
    strncpy(command, raw_cmd, MAX_COMMAND_LENGTH - 1);
    command[MAX_COMMAND_LENGTH - 1] = '\0';

    char *token = strtok(command, " ");
    
    if (!token || (strcmp(token, "DELETE") != 0 && strcmp(token, "QUERY") != 0)){
        return ERROR_INVALID_COMMAND;
    }

    char key[MAX_COMMAND_LENGTH];
    char value[MAX_COMMAND_LENGTH];
    bool id_found = false;

    while ((token = strtok(NULL, " ")) != NULL){
        
        if(sscanf(token, "%69[^=]=%69s", key, value) != 2){
            printf("CMS: Do not leave spaces between the equal sign.\n");
            continue;
        } 
        
        if (strcmp(key, "ID") == 0){
            if (strlen(value) >= MAX_ID_LENGTH){
                printf("CMS: ID value too long. %s\n",value); // make it yellow.
                return ERROR_INVALID_FORMAT;
            }

            strncpy(student_ID, value, MAX_ID_LENGTH - 1);
            student_ID[MAX_ID_LENGTH - 1] = '\0';
            id_found = true;
        }
        else{
            printf("CMS: Unknown argument key: %s\n", key);
            return ERROR_INVALID_FORMAT;
        }

    }
    
    if (!id_found){
        return ERROR_MISSING_ARGUMENTS;
    }

    return STATUS_OK;
}

// int insert_cmd_parser(const char *user_cmd, char *student_ID_buffer) {
    // if (sscanf(user_cmd, "INSERT ID=%19[^ \n]", student_ID_buffer) == 1) {
        // return 0;
    // } else {
        // return 1;
    // }
// }

static int insert_command_parser(const char *raw_cmd, Student *new_student){
    char command[256];
    strncpy(command, raw_cmd, 255);
    command[255] = '\0';
    char *token = strtok(command, " ");
    if (token == NULL || strcmp(token, "INSERT") != 0){
        return 1; // Fail
    }
    int fields_found = 0;
    char key[64];
    char value[128];

    while ((token = strtok(NULL, " ")) != NULL){
        if(sscanf(token, "%63[^=]=%127s", key, value) != 2){
            printf("CMS: Do not leave spaces between the equal sign.\n");
            continue;
        }
        if (strcmp(key, "ID") == 0) {
            strncpy(new_student->ID, value, MAX_ID_LENGTH - 1);
            new_student->ID[MAX_ID_LENGTH - 1] = '\0';
            fields_found |= FOUND_ID;

        } else if (strcmp(key, "Name") == 0) {
            strncpy(new_student->name, value, MAX_NAME_LENGTH - 1);
            new_student->name[MAX_NAME_LENGTH - 1] = '\0';
            fields_found |= FOUND_NAME;

        } else if (strcmp(key, "Programme") == 0) {
            strncpy(new_student->programme, value, MAX_PROGRAMME_LENGTH - 1);
            new_student->programme[MAX_PROGRAMME_LENGTH - 1] = '\0';
            fields_found |= FOUND_PROG;

        } else if (strcmp(key, "Mark") == 0) {
            char *end; 
            double mark_val = strtod(value, &end);
            if (end == value || *end != '\0') { // 1. end == value: Means no number was read (e.g., "abc")
                                                // 2. *end != '\0': Means there was random words at the end (e.g., "123.45abc")
                return 1;
            }
            new_student->mark = (float)mark_val;
            fields_found |= FOUND_MARK;

        } else if (strcmp(key, "Study_hours") == 0) {
            char *end;
            double hours_val = strtod(value, &end);
            if (end == value || *end != '\0') {
                return 1;
            }
            new_student->study_hours = (float)hours_val;
            fields_found |= FOUND_HOURS;
        }
    }

    printf("DEBUG: fields_found=%d, ALL_FIELDS=%d\n", fields_found, ALL_FIELDS);

    if (fields_found == ALL_FIELDS){
        return 0;
    } else {
        return 1; 
    }
}



// This will handle SORT commands as well.
void handle_show_command(const char *user_cmd,CLI_Context *cli_context){
    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!");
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

    if (strcmp(cli_tokens[1], "ALL") == 0){
        // SHOW ALL
        char *field = NULL;
        char *order = "ASC"; // default SORT

        if (num_tokens > 2){
            if (num_tokens < 5){
                print_status_message(ERROR_INVALID_FORMAT,"Expected: SHOW ALL SORT BY <FIELD> [ASC|DESC]\n");
                printf("going wrong here!");
                return;
            }

            if (strcmp(cli_tokens[2],"SORT") != 0 || strcmp(cli_tokens[3], "BY") != 0){
                print_status_message(ERROR_INVALID_COMMAND, "Expected: SHOW ALL SORT BY <FIELD> [ASC|DESC]\n");
                printf("going wrong here!222");
                return;
            }

            field = cli_tokens[4];
            if (num_tokens >= 6){
                order = cli_tokens[5];
            }

            if (strcmp(order, "ASC") != 0 && strcmp(order, "DESC") != 0){
                print_status_message(ERROR_INVALID_COMMAND, "Sort order must be ASC or DESC.\n");
                return;
            }
        }

        if (field){
                printf("Show all sorted executed!\n");
                status = execute_show_all_sorted(cli_context->student_table,cli_context->sort_cache ,field, order);
        }
        else{
                status = execute_show_all_students(cli_context->student_table);
        }
        
    }

    else if (strcmp(cli_tokens[1], "SUMMARY") == 0){
        if (num_tokens != 2){
            print_status_message(ERROR_INVALID_COMMAND, "Unexpected extra input.\n");
            return;
        }
        printf("Executing summary");

        status = execute_show_student_summary(cli_context->student_table);
    }

    else if (strcmp(cli_tokens[1], "STATISTICS") == 0){
        if (num_tokens != 2) {
            print_status_message(ERROR_INVALID_COMMAND, "Unexpected extra input.\n");
            return;
        }
        printf("Executing stats");

        status = execute_advanced_statistics(cli_context->student_table);
    }

    else{
        print_status_message(ERROR_INVALID_COMMAND, "Unknown SHOW option.\n");
        return;
    }

    if (status != STATUS_OK){
        print_status_message(status, "SHOW COMMAND FAILED\n");
    }

};


void handle_open_command(const char *user_cmd,CLI_Context *cli_context){
    (void)user_cmd;
    StatusCode status = execute_open_command(cli_context->student_table, cli_context->hash_table, cli_context->db_metadata);
    
    if (status == STATUS_OK) {
        printf("CMS: " COLOR_GREEN "Database file opened successfully.\n" COLOR_RESET);
        cli_context->is_database_open = 1;
    } else {
        cli_context->is_database_open = 0;
        print_status_message(status, cli_context->db_metadata->name_of_database);
    }
};


void handle_delete_command(const char *user_cmd,CLI_Context *cli_context){

    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!");
        return;
    }
    StatusCode status = STATUS_OK;

    char student_ID[MAX_ID_LENGTH] = {0};
    status = delete_and_query_cmd_parser(user_cmd, cli_context, student_ID);
    if(status == STATUS_OK){
        printf("Testing testing this is supposed to only happen if it works\n");
        // DELETE ID=12 works but the error msg that displays is somewhat wrong/correct lol.
        status = execute_delete_command(cli_context->student_table, cli_context->hash_table, student_ID, cli_context->sort_cache);
        print_status_message(status, "DELETE command success\n");
        // Bug CMS: Error - Student not found: DELETE command success
    }
    else{
        print_status_message(status, "DELETE command failed\n");
    };


}


void handle_insert_command(const char *user_cmd,CLI_Context *cli_context){

    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!");
        return;
    }

    Student new_student = {0};
    
    if (insert_command_parser(user_cmd, &new_student) == 0){
        StatusCode status = execute_insert_command(cli_context->student_table, cli_context->hash_table, &new_student, cli_context->sort_cache);
        if(status == STATUS_OK){
            print_status_message(STATUS_OK, "INSERT command success. Student inserted.");
        }
        else{
            print_status_message(status, new_student.ID);
        }
    }
    else{
        print_status_message(ERROR_INVALID_FORMAT, "INSERT command failed. Correct format: INSERT ID=... Name=... Programme=... Mark=... Study_hours=...\n");
    }
}

void handle_update_command(const char *user_cmd,CLI_Context *cli_context){

    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!");
        return;
    }
    UpdateStudentParams update_params = {0};
    if(!update_command_parser(user_cmd, &update_params)){
        // Success
        StatusCode status = execute_update_student_command(cli_context->student_table, cli_context->hash_table, &update_params, cli_context->sort_cache);
        if(status == STATUS_OK){
            print_status_message(STATUS_OK, "UPDATE command success. Student updated.");
        }
        else{
            print_status_message(status, "UPDATE command failed.");
        }
    }
    else{
        print_status_message(ERROR_INVALID_FORMAT, "UPDATE command failed. Correct format: UPDATE ID=<student_ID> [Name=<name>] [Programme=<programme>] [Mark=<mark>] [Study_hours=<study_hours>]\n");
    }

}


void handle_query_command(const char *user_cmd, CLI_Context *cli_context){

    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!");
        return;
    }
    StatusCode status = STATUS_OK;
    char student_ID[MAX_ID_LENGTH] = {0};

    status = delete_and_query_cmd_parser(user_cmd, cli_context, student_ID);
    if(status == STATUS_OK){
        status = execute_query_command(cli_context->student_table, cli_context->hash_table, student_ID);
        print_status_message(status, "QUERY command success\n");
    }
    else{
        print_status_message(status, "QUERY command failed.\n");
    }
    
    
}


void handle_save_command(const char *user_cmd,CLI_Context *cli_context){

    (void)user_cmd;
    if (cli_context->is_database_open == 0){
        print_status_message(ERROR_DATABASE_NOT_OPEN, "Do OPEN first!");
        return;
    }
    StatusCode status = execute_save_command(cli_context->student_table);
    if (status == STATUS_OK) {
        print_status_message(STATUS_OK, "File is saved successfully.");
    } else {
        print_status_message(status, "Error saving file.");
    }
};



CommandEntry commands[] = {

    {.name="SHOW", .permissionLevel="Student", .func=handle_show_command},
    {.name="OPEN", .permissionLevel="Student",.func=handle_open_command},
    {.name="SAVE", .permissionLevel="Staff",.func=handle_save_command},
    {.name="UPDATE",.permissionLevel="Staff", .func=handle_update_command},
    {.name="INSERT",.permissionLevel="Staff", .func=handle_insert_command},
    {.name="DELETE", .permissionLevel="Staff",.func=handle_delete_command},
    {.name="QUERY", .permissionLevel="Student", .func=handle_query_command},
    {.name=NULL,.func=NULL}
    
};

#include "login.h"

void open_login_database(LoginTable *login_table)
{
    FILE* login_file_ptr = open_login_file();

    if (!login_file_ptr)
    {
        printf("CMS: "COLOR_RED "Failed" COLOR_RESET "to open login file\n");
    }

    if(init_login_table(login_table))
    {
        perror("Error: failed to initialize login table\n");
    }

    Login temp_login;

    while(!(file_io_read_login_data(&temp_login, login_file_ptr)))
    {
        if (add_login_to_login_table(login_table, temp_login) != 0)
        {
            printf("CMS: Failed to add login - error.\n");
        }
    }
    fclose(login_file_ptr );
    printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET);
}