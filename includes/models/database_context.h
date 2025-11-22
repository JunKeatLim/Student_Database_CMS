/**
 * @file database_context.h
 * @brief Context structure for managing application state and dependencies.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file defines the CLI_Context, which serves as a central object passed
 * to command handlers. It aggregates pointers to the core data structures
 * (tables, caches, metadata) and maintains global application state flags.
 */
#ifndef DATABASE_CONTEXT_COMMAND_H
#define DATABASE_CONTEXT_COMMAND_H
// #include "student_table.h"
// #include "hash_table.h"
#include "commands/undo_command.h"
#include "models/undostack.h"

// Forward declarations to avoid circular dependencies
typedef struct StudentTable StudentTable;
typedef struct HashTable HashTable;
typedef struct DatabaseMetaData DatabaseMetaData;
typedef struct StudentSortCache StudentSortCache;


/**
 * @brief The central context object for the CLI application.
 * * Passed to almost all command functions to provide access to shared resources
 * * without using global variables.
 */
typedef struct CLI_Context {
    StudentTable *student_table;    /**< Pointer to the dynamic array of student records. */
    HashTable *hash_table;          /**< Pointer to the hash table used for O(1) lookups. */
    DatabaseMetaData *db_metadata;  /**< Pointer to the loaded database metadata. */

    StudentSortCache *sort_cache;   /**< Pointer to the sort cache for optimization. */
    UndoStack undo_stack;           /**< The stack containing the history of operations for undo. */
    
    int is_database_open;           /**< Flag: 1 if a database file is currently open, 0 otherwise. */
    
    /**
     * @brief Flag indicating if an undo operation is currently executing.
     * * 0 = Normal command execution.
     * * 1 = Inside perform_undo() (prevents the undo logic from recording itself).
     */
    int is_undoing_command; 
} CLI_Context;

#endif