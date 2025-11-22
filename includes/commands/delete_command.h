/**
 * @file delete_command.h
 * @brief Interface for the DELETE command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for removing students, including user confirmation
 * and optimized "swap-and-pop" removal from the array.
 */
#ifndef DELETE_COMMAND_H
#define DELETE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"

typedef struct CLI_Context CLI_Context;

/**
 * @brief Executes the delete workflow for a specific student.
 * * 1. Verifies the student exists via Hash Table.
 * * 2. Prompts user for 'Y/N' confirmation (skipped during UNDO).
 * * 3. Removes the student from both StudentTable and Hash Table.
 * * 4. Pushes the deleted record to the UndoStack for potential recovery.
 * * @param cli_context The main application context.
 * @param student_ID The ID of the student to delete.
 * @return STATUS_OK on success, ERROR_STUDENT_NOT_FOUND if ID is invalid.
 */
StatusCode execute_delete_command(CLI_Context *cli_context, const char *student_ID);



#endif