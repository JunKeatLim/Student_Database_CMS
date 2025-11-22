/**
 * @file query_command.h
 * @brief Interface for the QUERY command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file defines the function for retrieving specific student records
 * via their unique ID using the O(1) Hash Table lookup.
 */
#ifndef QUERY_COMMAND_H
#define QUERY_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"

typedef struct StudentTable StudentTable;
typedef struct HashTable HashTable;

/**
 * @brief Searches for a student by ID and displays their record.
 * * Uses the Hash Table to find the index of the student in the StudentTable.
 * * If found, prints the student's details formatted to the console.
 * * @param student_table Pointer to the main student storage.
 * @param hash_table Pointer to the hash table index.
 * @param student_ID The ID string to query.
 * @return STATUS_OK if found, ERROR_STUDENT_NOT_FOUND if the ID does not exist.
 */
StatusCode execute_query_command(StudentTable *student_table, HashTable *hash_table, const char *student_ID);

#endif