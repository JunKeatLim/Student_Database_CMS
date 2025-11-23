/**
 * @file login.h
 * @brief Authentication module interface.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines structures for User credentials and the LoginTable container.
 */

#include "constants.h"
#ifndef LOGIN_H
#define LOGIN_H
#include <stdint.h>

/**
 * @brief Structure representing a user login.
 */
typedef struct Login{
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char userType[MAX_STATUS_LENGTH];
} Login;

/**
 * @brief Dynamic array container for Login records.
 */
typedef struct LoginTable{
    int row_count;
    int capacity; // Size of the allocated array
    Login* login;
} LoginTable;

/**
 * @brief Initializes the login table with default capacity.
 * @param login_table Pointer to the LoginTable to initialize.
 * @return 0 on success, non-zero on failure.
 */
int init_login_table(LoginTable *login_table);
/**
 * @brief Adds a new login record to the login table.
 * Resizes the internal array if necessary.
 * @param login_table Pointer to the LoginTable.
 * @param new_login The Login record to add.
 * @return 0 on success, non-zero on failure.
 */
int add_login_to_login_table(LoginTable *login_table, Login new_login);
/**
 * @brief Checks the login credentials against the login table.
 * @param login_table Pointer to the LoginTable.
 * @param inputEmail The email input to check.
 * @param inputPassword The password input to check.
 * @return Pointer to the userType string if credentials match, NULL otherwise.
 */
char *check_login(LoginTable *login_table, char *inputEmail, char *inputPassword);

#endif