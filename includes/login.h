#include "constants.h"
#ifndef LOGIN_H
#define LOGIN_H
#include <stdint.h>

typedef struct Login{
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char userType[MAX_STATUS_LENGTH];
} Login;

typedef struct LoginTable{
    int row_count;
    int capacity; // Size of the allocated array
    Login* login;
} LoginTable;

int init_login_table(LoginTable *login_table);
int add_login_to_login_table(LoginTable *login_table, Login new_login);
char *check_login(LoginTable *login_table, char *inputEmail, char *inputPassword);

#endif