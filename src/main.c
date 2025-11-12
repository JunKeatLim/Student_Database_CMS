#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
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
    LoginTable login_table;
    CLI_Context cli_context = { .student_table=&student_table, .hash_table=&student_hash_table, .db_metadata=&db_metadata };
    cli_context.is_database_open = 0;

    print_declaration_of_non_plagiarism();
    open_login_database(&login_table);
    int status;
    while (1)
    {
        char inputEmail[MAX_EMAIL_LENGTH];
        char inputPassword[MAX_PASSWORD_LENGTH];
        printf("\nPlease enter your email: ");
        fgets(inputEmail, sizeof(inputEmail), stdin);
        inputEmail[strcspn(inputEmail, "\n")] = '\0';
        printf("Please enter your password: ");
        fgets(inputPassword, sizeof(inputPassword), stdin);
        inputPassword[strcspn(inputPassword, "\n")] = '\0';
        status = check_login(&login_table, inputEmail, inputPassword);
        if(status != 0)
        {
            break;
        }
    }

    while (1){

        char cmd[MAX_COMMAND_LENGTH] = {0};

        
        printf("CMS: Please enter a 0 to stop the program\n");
        printf("P5_1:");

        safe_read_command(cmd, sizeof(cmd));

        if (cmd[0] == '\0'){
            continue;  // If safe read command func determine that input is wrong this will execute too
        }

        if (strcmp(cmd, "0") == 0 || strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0){
            printf("Program ended. CMS shutting down.\n");
            free_student_table(&student_table);
            free_hash_table(&student_hash_table);
            break;
        }
        
        command_parser(cmd, &cli_context);


    }


    return 0;
}


