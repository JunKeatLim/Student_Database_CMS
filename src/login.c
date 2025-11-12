#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "login.h"
#include "commands.h"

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

int check_login(LoginTable *login_table, char *inputEmail, char *inputPassword)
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
            printf("Welcome %s!\n", login_table->login[index].name);
            if (strncmp(login_table->login[index].status, "Staff", 5) == 0)
            {
                printf("As a staff, you will be able to use the following commands\n");
                printf("1) SHOW ALL\n");
                printf("2) INSERT\n");
                printf("3) QUERY\n");
                printf("4) UPDATE\n");
                printf("5) DELETE\n");
                printf("6) SAVE\n");
                return 1;
            }
            else
            {
                printf("As a student, you will only be able to use the following commands\n");
                printf("1) QUERY\n");
                return 2;
            }
        }
        else
        {
            printf("You have entered the wrong email or password. Please try again.\n");
            return 0;
        }
    }
    else
    {
        printf("This email is not registered. Please try again.\n");
        return 0;
    }
}