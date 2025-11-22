#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "login.h"
#include "commands/commands.h"

int init_login_table(LoginTable *login_table){


    login_table->row_count = 0;
    login_table->capacity = 10;
    login_table->login = malloc(login_table->capacity * sizeof(Student));

    if (!login_table->login){
        perror("malloc failed for login array in login table");
        return 1;
    }

   return 0;

}

int add_login_to_login_table(LoginTable *login_table, Login new_login){

    if (!login_table) return 1;

    // Check for resize first
    if (login_table->row_count >= login_table->capacity){

        // Double the the capacity
        int new_capacity = login_table->capacity * GROWTH_FACTOR;
        Login *new_array = realloc(login_table->login, new_capacity * sizeof(Login));

        if (!new_array){
            perror("realloc failed for login array");
            return 1; // Error
        }

        login_table->login = new_array;
        login_table->capacity = new_capacity;
    }

    // Add Login to Login array in logintable
    login_table->login[login_table->row_count] = new_login;
    login_table->row_count++;

    return 0; // Success

}

//Function for login
char *check_login(LoginTable *login_table, char *inputEmail, char *inputPassword)
{
    _Bool emailFound = 0;
    int index;
    for (int i = 0; i < login_table->row_count; i++) 
    {
        if (strcmp(login_table->login[i].email, inputEmail) == 0)
        {
            emailFound = 1;
            index = i;
            break;
        }
    }
    if (emailFound)
    {
        if(strcmp(login_table->login[index].password, inputPassword) == 0)
        {
            printf("\nWelcome %s!\n", login_table->login[index].name);
            printf("\n");
            if (strncmp(login_table->login[index].userType, "Staff", 5) == 0)
            {
                printf("As staff, you will have access to the following commands\n");
                printf("    %-15s -> %s\n", "OPEN", "Open/Load database file");
                printf("    %-15s -> %s\n", "SAVE", "Save changes to file");
                printf("    %-15s -> %s\n", "SHOW ALL", "Display all records (supports SORT BY)");
                printf("    %-15s -> %s\n", "SHOW SUMMARY", "Show basic summary statistics");
                printf("    %-15s -> %s\n", "SHOW STATISTICS", "Show advanced statistics (Median/Var/SD/Histogram)");
                printf("    %-15s -> %s\n", "INSERT", "Add new record");
                printf("    %-15s -> %s\n", "QUERY", "Search for a specific record by ID");
                printf("    %-15s -> %s\n", "UPDATE", "Modify an existing record");
                printf("    %-15s -> %s\n", "DELETE", "Delete a record");
                printf("    %-15s -> %s\n", "UNDO", "Undo the last INSERT/UPDATE/DELETE");
                printf("    %-15s -> %s\n", "LOGOUT", "Logout of current account");
                printf("    %-15s -> %s\n", "0", "Exit program");
                printf("\n");
                return login_table->login[index].userType;
            }
            else
            {
                printf("As a student, you will only be able to use the following commands\n");
                printf("    %-15s -> %s\n", "OPEN", "Open/Load database file");
                printf("    %-15s -> %s\n", "SHOW ALL", "Display all records");
                printf("    %-15s -> %s\n", "SHOW SUMMARY", "Show basic summary statistics");
                printf("    %-15s -> %s\n", "SHOW STATISTICS", "Show advanced statistics (Median/Var/SD/Histogram)");
                printf("    %-15s -> %s\n", "QUERY", "Search for a specific record by ID");
                printf("    %-15s -> %s\n", "LOGOUT", "Logout of current account");
                printf("    %-15s -> %s\n", "0", "Exit program");
                printf("\n");
                return login_table->login[index].userType;
            }
        }
        else
        {
            printf("You have entered the wrong email or password. Please try again.\n");
            return NULL;
        }
    }
    else
    {
        printf("This email is not registered. Please try again.\n");
        return NULL;
    }
}