#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "database_context.h"
#include "commands/undo_command.h" // Seriously go and put the undo struct somewhere else.
#include "file_io.h"
#include "utils.h"
#include "commands.h"
#include "constants.h"
#include "login.h"
#include "student_table.h"


void safe_read_command(char *buffer, size_t size){

    if (fgets(buffer, size, stdin) == NULL){
        if (feof(stdin)){
            printf("\nCMS: EOF detected. Exiting gracefully.\n");
            exit(0);
        }
        else{
            perror("CMS: Error reading input");
            clearerr(stdin);
        }
        buffer[0] = '\0';
        return;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] != '\n'){
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf("CMS: " COLOR_RED "Input too long (max %zu chars). Try again.\n" COLOR_RESET, size-1);
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

}


int main(){

    // TODO: Literally every function is not error handled. Please fix
    // Text file is split by tabs for each row.


    DatabaseMetaData db_metadata;
    StudentTable student_table;
    HashTable student_hash_table;
    StudentSortCache student_sort_cache;
    LoginTable login_table;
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
            fgets(inputEmail, sizeof(inputEmail), stdin);
            inputEmail[strcspn(inputEmail, "\n")] = '\0';
            if (strcmp(inputEmail, "0") == 0 || strcmp(inputEmail, "exit") == 0 || strcmp(inputEmail, "quit") == 0)
            {
                printf("Program ended. CMS shutting down.\n");
                free_student_table(&student_table);
                free_hash_table(&student_hash_table);
                endProgram = 1;
                break;
            }
            printf("Enter your password: ");
            fgets(inputPassword, sizeof(inputPassword), stdin);
            inputPassword[strcspn(inputPassword, "\n")] = '\0';
            userType = check_login(&login_table, inputEmail, inputPassword);
        }
        
        if (userType != NULL)
        {
            char cmd[MAX_COMMAND_LENGTH] = {0};

            printf("CMS: Please enter a 0 to stop the program or type LOGOUT to logout of current account.\n");
            printf("P5_1:");

            safe_read_command(cmd, sizeof(cmd));

            if (cmd[0] == '\0'){
                printf("test wrong input\n");
                continue;  // If safe read command func determine that input is wrong this will execute too
            }

            if (strcmp(cmd, "0") == 0 || strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0){
                printf("Program ended. CMS shutting down.\n");
                free_student_table(&student_table);
                free_hash_table(&student_hash_table);
                endProgram = 1;
                break;
            }
            if (strcmp(cmd, "LOGOUT") == 0)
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


