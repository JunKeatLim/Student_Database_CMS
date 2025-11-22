/**
 * @file update_command.h
 * @brief Interface for the UPDATE command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for modifying existing student records.
 */
#ifndef UPDATE_COMMAND_H
#define UPDATE_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"


typedef struct CLI_Context CLI_Context;
typedef struct UpdateStudentParams UpdateStudentParams;

/**
 * @brief Updates specific fields of an existing student record.
 * * Uses the flags in `update_params` to determine which fields (Name, Programme, Mark)
 * * to modify. Creates a snapshot of the old data for the UndoStack before applying changes.
 * * @param cli_context The main application context.
 * @param update_params Struct containing the target ID and new values/flags.
 * @return STATUS_OK on success, or error code (e.g., ERROR_STUDENT_NOT_FOUND).
 */
StatusCode execute_update_student_command(CLI_Context *cli_context , UpdateStudentParams *update_params);



#endif