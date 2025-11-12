#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "commands.h"
#include "utils.h"
#include "file_io.h"




// Command parsers
void command_parser(const char *cmd, CLI_Context *cli_context){

    if (!cmd || strlen(cmd) == 0) return;

    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0'; // currently a single char cant be entered into our cli program because of this line.

    char *token = strtok(copy, " ");
    if (!token) return;

    // Iterate though the command table to find the command.
    for (int i = 0; commands[i].name != NULL; i++){
        
        if (strcmp(token, commands[i].name) == 0){
            commands[i].func(cmd, cli_context);
            return;
        }

    }

    printf("CMS: Unknown command: %s\n",cmd);
}

int update_command_parser(const char *raw_cmd, UpdateStudentParams *update_params){

    char command[256];
    strncpy(command, raw_cmd, 255);
    command[255] = '\0';

    char *token = strtok(command, " ");

    if (token == NULL || strcmp(token, "UPDATE") != 0){
        return 1; // Fail
    }

    char key[64];
    char value[128];

    while ((token = strtok(NULL, " ")) != NULL){
        //printf("%s token\n",token);

        sscanf(token, "%63[^=]=%127s", key, value); // Error validate this + check the size of char and vALUE . basically change the char and value
        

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

    }
    return 0; // Update sucess proceed with update database func

}

int delete_and_query_cmd_parser(const char *raw_cmd, CLI_Context *cli_context, char *student_ID){
    (void)cli_context;
    char command[256];
    strncpy(command, raw_cmd, 255);
    command[255] = '\0';

    char *token = strtok(command, " ");
    
    if (token == NULL || (strcmp(token, "DELETE") != 0 && strcmp(token, "QUERY") != 0)){
        return 1; // Fail
    }

    char key[64];
    char value[128];

    while ((token = strtok(NULL, " ")) != NULL){
        //printf("%s token\n",token);

        if(sscanf(token, "%63[^=]=%127s", key, value) != 2){
            continue;
        } // Error validate this + check the size of char and vALUE . basically change the char and value
        
        if (strcmp(key, "ID") == 0){
            strncpy(student_ID, value, MAX_ID_LENGTH - 1);
            student_ID[MAX_ID_LENGTH - 1] = '\0';
        }

    }
    return (student_ID[0] == '\0') ? 1: 0; // 
}

int insert_cmd_parser(const char *user_cmd, char *student_ID_buffer) {
    if (sscanf(user_cmd, "INSERT ID=%19[^ \n]", student_ID_buffer) == 1) {
        return 0;
    } else {
        return 1;
    }
}

int delete_command_parser(){

    // Need to validate user input. 
    // need to ensure user inserts every field


}



void handle_show_command(const char *user_cmd,CLI_Context *cli_context){
    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, user_cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';

    char *token = strtok(copy, " ");
    token = strtok(NULL, " ");

    if (!token){
        printf("CMS: "COLOR_YELLOW "Please provide a subcommand (ALL, SUMMARY, STATISTICS)" COLOR_RESET "\n");
        return;
    }

    if (strcmp(token, "ALL") == 0){
        execute_show_all_students(cli_context->student_table);
    }
    else if (strcmp(token, "SUMMARY") == 0){
        execute_show_student_summary(cli_context->student_table);
    }
    else if (strcmp(token, "STATISTICS") == 0){
        execute_advanced_statistics(cli_context->student_table);
    }
    else {
        printf("CMS: Unknown SHOW subcommand: %s\n",token);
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

    char student_ID[MAX_ID_LENGTH] = {0};
    if(!delete_and_query_cmd_parser(user_cmd, cli_context, student_ID)){
        
        printf("DELETE AND QUERY PARSER WORKING\n");
        printf("Student ID!!:%s\n",student_ID);

        // Exec DB logic to delete
        execute_delete_command(cli_context->student_table, cli_context->hash_table, student_ID);
        //delete_student_record(cli_context->student_table,cli_context->hash_table,student_ID);

    }
    else{
        printf("Parser failed\n");
    };


}


void handle_insert_command(const char *user_cmd,CLI_Context *cli_context){

    // delete_command_parser()
    // Put the insert function from database.c here.
    // Reference handle update command.

    char student_ID[MAX_ID_LENGTH] = {0};

    if(!insert_cmd_parser(user_cmd, student_ID)) {
        execute_insert_command(cli_context->student_table, cli_context->hash_table, student_ID);
    
    } else {
        printf("Parser failed. Expected format: INSERT ID=<student_id>\n");
    }

};


void handle_update_command(const char *user_cmd,CLI_Context *cli_context){

    UpdateStudentParams update_params = {0};
    if(!update_command_parser(user_cmd, &update_params)){
        // Success

        printf("Its working here: %s %f %s %s \n", update_params.ID, update_params.mark, update_params.name, update_params.programme);
    }

    execute_update_student_command(cli_context->student_table, cli_context->hash_table, &update_params);


};


void handle_query_command(const char *user_cmd, CLI_Context *cli_context){


    char student_ID[MAX_ID_LENGTH] = {0};
    if(!delete_and_query_cmd_parser(user_cmd, cli_context, student_ID)){
        execute_query_command(cli_context->student_table, cli_context->hash_table, student_ID);
    }


};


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

    {.name="SHOW", .func=handle_show_command},
    {.name="OPEN", .func=handle_open_command},
    {.name="SAVE", .func=handle_save_command},
    {.name="UPDATE", .func=handle_update_command},
    {.name="INSERT", .func=handle_insert_command},
    {.name="DELETE", .func=handle_delete_command},
    {.name="QUERY", .func=handle_query_command},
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
        int login_index = login_table->row_count -1;
    }
    fclose(login_file_ptr );
    printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET);
}