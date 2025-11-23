#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commands/undo_command.h"
#include "file_io.h"
#include "utils.h"
#include "commands/commands.h"
#include "constants.h"
#include "login.h"
#include "models/student_table.h"
#include "models/hash_table.h"
#include "models/database_meta.h"
#include "models/database_context.h"


/**
 * @file main.c
 * @brief Application Entry Point.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file contains the main execution loop of the Student Management System (CMS).
 * It handles:
 * 1. Initialization of core data structures (StudentTable, HashTable, etc.).
 * 2. The user login workflow.
 * 3. The Read-Eval-Print Loop (REPL) for processing CLI commands.
 * 4. Graceful shutdown and memory cleanup.
 */

int main(){
    DatabaseMetaData db_metadata = {0};
    StudentTable student_table = {0};
    HashTable student_hash_table = {0};
    StudentSortCache student_sort_cache = {0};
    LoginTable login_table = {0};
    CLI_Context cli_context = { 
        .student_table = &student_table
        ,.hash_table = &student_hash_table,
        .sort_cache = &student_sort_cache,
        .db_metadata = &db_metadata,
        .is_database_open=0 };
    
    cli_context.undo_stack.top = -1;

    _Bool endProgram = 0;

    print_declaration_of_non_plagiarism();
    open_login_database(&login_table);
    char *userType = NULL;
    while (!endProgram)
    {
        if (userType == NULL)
        {
            printf(COLOR_YELLOW "\n\n ____  _             _            _        \n");
            printf("/ ___|| |_ _   _  __| | ___ _ __ | |_      \n");
            printf("\\___ \\| __| | | |/ _` |/ _ \\ '_ \\| __|     \n");
            printf(" ___) | |_| |_| | (_| |  __/ | | | |_      \n");
            printf("|____/ \\__|\\__,_|\\__,_|\\___|_| |_|\\__|        ____ __  __ ____ \n");
            printf("|  _ \\  __ _| |_ __ _| |__   __ _ ___  ___   / ___|  \\/  / ___|\n");
            printf("| | | |/ _` | __/ _` | '_ \\ / _` / __|/ _ \\ | |   | |\\/| \\___ \\\n");
            printf("| |_| | (_| | || (_| | |_) | (_| \\__ \\  __/ | |___| |  | |___) |\n");
            printf("|____/ \\__,_|\\__\\__,_|_.__/ \\__,_|___/\\___|  \\____|_|  |_|____/\n\n" COLOR_RESET);

            printf("To begin, please login to access the database or enter 0 to quit.");

            char inputEmail[MAX_EMAIL_LENGTH];
            char inputPassword[MAX_PASSWORD_LENGTH];
            printf("\nEnter your email: ");
            if(fgets(inputEmail, sizeof(inputEmail), stdin) == NULL){
                printf("\nDEBUG: EOF detected during login. Exiting.\n");
                break;
            }

            inputEmail[strcspn(inputEmail, "\r\n")] = '\0';
            //printf("DEBUG: Email read as: '[%s]'\n", inputEmail);

            if (strcmp(inputEmail, "0") == 0)
            {
                printf("Program ended. CMS shutting down.\n");
                free_student_table(&student_table);
                free_hash_table(&student_hash_table);
                endProgram = 1;
                break;
            }

            printf("\nEnter your password: ");
            if(fgets(inputPassword, sizeof(inputPassword), stdin) == NULL){
                printf("\nDEBUG: EOF detected during login. Exiting.\n");
                break;
            }

            inputPassword[strcspn(inputPassword, "\r\n")] = '\0';
            //printf("DEBUG: Password read as: '[%s]'\n", inputPassword);
            userType = check_login(&login_table, inputEmail, inputPassword);
        }
        
        if (userType != NULL)
        {
            char cmd[MAX_COMMAND_LENGTH] = {0};

            printf("CMS: Please enter a 0 to stop the program or type LOGOUT to logout of current account.\n");
            printf("P5_1:");

            safe_read_command(cmd, sizeof(cmd));

            if (cmd[0] == '\0'){
                printf("CMS: Error - Empty input detected.\n");
                continue;  // If safe read command func determine that input is wrong this will execute too
            }

            if (strcmp(cmd, "0") == 0){
                printf("Program ended. CMS shutting down.\n");
                free_student_table(&student_table);
                free_hash_table(&student_hash_table);
                endProgram = 1;
                break;
            }
            if (strcasecmp(cmd, "LOGOUT") == 0)
            {
                printf("Logging out...");
                userType = NULL;
                continue;
            }
            
            command_parser(cmd, userType, &cli_context);
        }

    }



    return 0;
}


