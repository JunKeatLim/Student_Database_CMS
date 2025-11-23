/**
 * @file utils.c
 * @brief Implementation of utility functions.
 * @author P5-1 Team
 * @date 2025-11-23
 */

#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "models/student_table.h"

// util functions

void print_declaration_of_non_plagiarism(void){
    
    printf("                       DECLARATION                            \n");
    printf("%s"
        ,"SIT's policy on copying does not allow the students to copy source as\n"
        "well as assessment solutions from another person AI or other places.\n"
        "It is the student's responsibility to guarantee that their assessment\n"
        "solutions are their own work. Meanwhile, the students must also ensure\n"
        "that their work is not accessible by others. Where such plagiarism is\n"
        "detected, both of the assessments involved will received ZERO mark.\n"
        "\nWe hereby declare that:\n"
        "\u2022 We fully understand and agree to the abovementioned plagiarism policy.\n"
        "\u2022 We did not copy any code from others or from other places.\n"
        "\u2022 we did not share our codes with others or upload to any other places for public access and will not do that in the future \n"
        "\u2022 we agree that our project will receive Zero mark if there is any plagiarism detected.\n"
        "\u2022 We agree that we will not disclose any information or material of the group project to others or upload to any other places for public access.\n"
        "\u2022 We agree that we did not copy any code directly from AI generated sources\n"
        "\nDeclared by P5-1\n"
        "Team members:\n"
        "1. Erfan\n"
        "2. Chee Long\n"
        "3. Jun Keat\n"
        "4. Joel\n"
        "5. Jia Rong"
        "\nDate: (please insert the date when you submit your group project)\n"
    );
}

/**
 * @brief Safely reads a line of input from stdin.
 * Removes trailing newlines and handles buffer overflows by clearing the input buffer.
 */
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
    if (len == size - 1 && buffer[len-1] != '\n'){
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf("CMS: " COLOR_RED "Input too long (max %zu chars). Try again.\n" COLOR_RESET, size-1);
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';

}


/**
 * @brief Prints student information in a formatted manner.
 * @param label A label to prefix the output (e.g., "Highest Mark").
 * @param student Pointer to the Student whose info is to be printed.
 * @param count Number of students sharing this mark (for ties).
 */
void print_mark_info(const char* label, const Student *student, int count){
    printf("%s %d\n",label, count);
    if (count == 1) {
        printf("%s: %s (%.1f)\n", label, student->name, student->mark);
    } else {
        printf("%s: %s (%.1f) and %d others\n", label, student->name, student->mark, count - 1);
    }

}

/**
 * @brief Prints a status message based on the StatusCode.
 * @param status The StatusCode to interpret.
 * @param context Additional context for the message (e.g., filename).
 */
void print_status_message(StatusCode status, const char *context){
    switch (status) {
        case STATUS_OK:
            printf("\nCMS: "COLOR_GREEN "Success" COLOR_RESET " - %s\n", context);
            break;
        case ERROR_FILE_NOT_FOUND:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - File not found: %s\n", context);
            break;
        case ERROR_FILE_PERMISSION_DENIED:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Permission denied for file: %s\n", context);
            break;
        case ERROR_FILE_READ_ERROR:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - File read error: %s\n", context);
            break;
        case ERROR_FILE_WRITE_ERROR:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - File write error: %s\n", context);
            break;
        case ERROR_FILE_CANNOT_WRITE:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Cannot write to file: %s\n", context);
            break;
        case ERROR_NOT_ENOUGH_DATA:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Not enough data to perform operation: %s\n", context);
            break;
        case ERROR_STUDENT_ALREADY_EXISTS:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Student already exists: %s\n", context);
            break;
        case ERROR_STUDENT_NOT_FOUND:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Student not found: %s\n", context);
            break;
        case ERROR_DATABASE_FULL:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Database full: %s\n", context);
            break;
        case ERROR_DATABASE_NOT_OPEN:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Database not open: %s\n", context);
            break;
        case ERROR_INVALID_COMMAND:
            printf("\nCMS: "COLOR_YELLOW "Error" COLOR_RESET " - Invalid command: %s\n", context);
            break;
        case ERROR_INVALID_FORMAT:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Invalid format: %s\n", context);
            break;
        case ERROR_MISSING_ARGUMENTS:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Missing arguments: %s\n", context);
            break;
        case ERROR_MALLOC_FAILED:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Memory allocation failed: %s\n", context);
            break;
        case ERROR_NULL_POINTER:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " -One or more required data structures are not initialized: %s\n", context);
            break;
        case ERROR_UNKNOWN:
        default:
            printf("\nCMS: "COLOR_RED "Error" COLOR_RESET " - Unknown error occurred: %s\n", context);
            break;
    }
    printf(COLOR_RESET);
}


/**
 * @brief Compares two strings in a case-insensitive manner.
 * @param a First string.
 * @param b Second string.
 * @return true if equal (ignoring case), false otherwise.
 */
bool is_student_table_null(const StudentTable *student_table){
    
    if (student_table == NULL){
        return true;
    }
    return false;

}

/**
 * @brief Checks if the hash table is NULL.
 * @param hash_table Pointer to the HashTable.
 * @return true if NULL, false otherwise.
 */
bool is_hash_table_null(const HashTable *hash_table){
    
    if (hash_table == NULL){
        return true;
    }
    return false;
}

/**
 * @brief Checks if the student table is empty (zero records).
 * @param student_table Pointer to the StudentTable.
 * @return true if empty, false otherwise.
 */
bool is_student_table_empty(const StudentTable *student_table){
    if(student_table->row_count == 0){
        return true;
    }
    return false;
}

/**
 * @brief Compares two floating-point numbers.
 * @param a Pointer to the first float.
 * @param b Pointer to the second float.
 * @return Negative value if a < b, zero if a == b, positive if a > b.
 */
int compare_floats(const void *a, const void *b){
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}

