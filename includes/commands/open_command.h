/**
 * @file open_command.h
 * @brief Interface for the OPEN command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for initializing the system by loading data 
 * from the persistent storage file into memory.
 */

#ifndef OPEN_COMMAND_H
#define OPEN_COMMAND_H
#include "errors.h"




typedef struct StudentTable StudentTable;
typedef struct HashTable HashTable;
typedef struct DatabaseMetaData DatabaseMetaData;

/**
 * @brief Orchestrates the opening and loading of the database.
 * * 1. Opens the file stream.
 * 2. Reads metadata headers.
 * 3. Initializes memory for StudentTable and HashTable.
 * 4. Parses and inserts all valid records from the file.
 * * @param student_table Pointer to the student array structure.
 * @param student_hash_table Pointer to the hash map structure.
 * @param db_metadata Pointer to the metadata structure.
 * @return STATUS_OK on success, or error codes like ERROR_FILE_NOT_FOUND.
 */
StatusCode execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata);



#endif