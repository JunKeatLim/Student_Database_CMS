/**
 * @file errors.h
 * @brief Central error code definitions.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Enumerates all possible return statuses for the application,
 * covering File I/O, Logic, Parsing, and System errors.
 */
#ifndef ERRORS_H
#define ERRORS_H

/**
 * @brief Status codes for various operations.
 */
typedef enum {
    STATUS_OK = 0,               // Success

    // File I/O Errors
    ERROR_FILE_NOT_FOUND,        // For OPEN
    ERROR_FILE_PERMISSION_DENIED,  // For SAVE
    ERROR_FILE_READ_ERROR,       // Corrupt file
    ERROR_FILE_WRITE_ERROR,      // For SAVE
    ERROR_FILE_CANNOT_WRITE,    // Disk full, etc.
    ERROR_NOT_ENOUGH_DATA,      // Not enough data to perform operation
    
    // Logic Errors
    ERROR_STUDENT_ALREADY_EXISTS, // For INSERT
    ERROR_STUDENT_NOT_FOUND,     // For QUERY, DELETE, UPDATE
    ERROR_DATABASE_FULL,         // For INSERT
    ERROR_DATABASE_NOT_OPEN,    // For operations when DB is not open

    // Parsing Errors
    ERROR_INVALID_COMMAND,       // e.g., "INSRT"
    ERROR_INVALID_FORMAT,        // e.g., "INSERT 12345" (missing fields)
    ERROR_MISSING_ARGUMENTS,     // e.g., "INSERT ID=" (missing value)


    // System Errors
    ERROR_MALLOC_FAILED,          // For memory allocation
    ERROR_UNKNOWN,                 // Catch-all for unknown errors
    ERROR_NULL_POINTER

} StatusCode;



#endif