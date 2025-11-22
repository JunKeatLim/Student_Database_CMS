/**
 * @file insert_command.h
 * @brief Interface for the INSERT command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for adding new students to the database, including
 * duplicate checking and undo history management.
 */
#ifndef INSERT_COMMAND_H
#define INSERT_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct CLI_Context CLI_Context;
typedef struct Student Student;


/**
 * @brief Inserts a new student into the database.
 * * 1. Checks if the student ID already exists (Duplicate Check).
 * * 2. Adds the student to the StudentTable and Hash Table.
 * * 3. Invalidates the sort cache (since data order changed).
 * * 4. Pushes the operation to the UndoStack (if not currently undoing).
 * * @param cli_context The main application context containing tables and stack.
 * @param new_student Pointer to the Student struct containing data to insert.
 * @return STATUS_OK on success, or error code (e.g., ERROR_STUDENT_ALREADY_EXISTS).
 */
StatusCode execute_insert_command(CLI_Context *cli_context ,const Student *new_student);


#endif