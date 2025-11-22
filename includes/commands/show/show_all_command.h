/**
 * @file show_all_command.h
 * @brief Interface for the SHOW ALL command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the function to display all student records in the database.
 */
#ifndef SHOW_ALL_COMMAND_H
#define SHOW_ALL_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct StudentTable StudentTable;

/**
 * @brief Iterates through the student table and prints every record.
 * * Displays data in a formatted table structure with headers.
 * * @param student_table Pointer to the table containing student records.
 * @return STATUS_OK on success, ERROR_NULL_POINTER if table is null.
 */
StatusCode execute_show_all_students(StudentTable *student_table);


#endif