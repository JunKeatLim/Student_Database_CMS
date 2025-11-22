/**
 * @file save_command.h
 * @brief Interface for the SAVE command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for persisting memory state to the physical disk file.
 */
#ifndef SAVE_COMMAND_H
#define SAVE_COMMAND_H
#include "errors.h"


typedef struct StudentTable StudentTable;


/**
 * @brief Persists all current student records to the database file.
 * * Writes the standard CMS header followed by tab-separated student records.
 * * @param student_table Pointer to the table containing records to save.
 * @return STATUS_OK on success, or file I/O error codes (e.g., ERROR_FILE_WRITE_ERROR).
 */
StatusCode execute_save_command(StudentTable *student_table);

#endif