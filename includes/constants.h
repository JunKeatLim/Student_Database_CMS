/**
 * @file constants.h
 * @brief Global configuration constants.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines magic numbers, file names, buffer sizes, and ANSI color codes.
 */

#ifndef CONSTANTS_H
#define CONSTANTS_H

// ANSI COLOR CODES FOR CLI
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_RESET "\033[0m"


// TEXT FILE CONSTANTS
#define TXT_FILE_DATABASE "P5_1-CMS.txt"
#define AUTHORS "Erfan, Chee Long, Jun Keat, Joel, Jia Rong"
#define TABLE_NAME "StudentRecords"

// DATABASE CONSTANTS
#define MIN_MARK 0.0
#define MAX_MARK 100.0


#define MAX_ID_LENGTH 8
#define MAX_NAME_LENGTH 75
#define MAX_PROGRAMME_LENGTH 100

//LOGIN CONSTANTS
#define MAX_EMAIL_LENGTH 50
#define MAX_PASSWORD_LENGTH 20
#define MAX_STATUS_LENGTH 10
#define TXT_FILE_LOGIN "P5_1-Login.txt"

// DATA STRUCTURE CONSTANTS
#define INITIAL_STUDENT_TABLE_CAPACITY 10
#define GROWTH_FACTOR 2 // for dynamic array resizing

// SORT CACHE CONSTANTS
#define MAX_SORT_ORDER_LENGTH 5
#define MAX_SORT_FIELD_LENGTH 20

// CLI CONSTANTS
#define MAX_COMMAND_LENGTH 256
#define NUMBER_OF_TOKENS 64



#endif
