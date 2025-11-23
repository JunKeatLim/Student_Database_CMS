/**
 * @file utils.h
 * @brief General utility functions.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Contains shared helper functions for input safety, null checking,
 * printing formatted status messages, and the academic declaration.
 */
#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>
#include <stddef.h>
#include "errors.h"



typedef struct StudentTable StudentTable; 

typedef struct Student Student;

typedef struct HashTable HashTable;


// documentation comments for each function in utils.c

void print_declaration_of_non_plagiarism();

void print_mark_info(const char* label, const Student *student, int count);

void print_status_message(StatusCode status, const char *context);

void safe_read_command(char *buffer, size_t size);

bool is_student_table_null(const StudentTable *student_table);

bool is_hash_table_null(const HashTable *hash_table);

bool is_student_table_empty(const StudentTable *student_table);

int compare_floats(const void *a, const void *b);


#endif