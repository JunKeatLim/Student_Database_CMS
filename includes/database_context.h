#ifndef DATABASE_CONTEXT_COMMAND_H
#define DATABASE_CONTEXT_COMMAND_H
// #include "student_table.h"
// #include "hash_table.h"
#include "database.h"
#include "commands/undo_command.h"


typedef struct StudentTable StudentTable;
typedef struct HashTable HashTable;
typedef struct DatabaseMetaData DatabaseMetaData;
typedef struct StudentSortCache StudentSortCache;
typedef struct UndoStack UndoStack;


typedef struct CLI_Context {
    StudentTable *student_table;
    HashTable *hash_table;
    DatabaseMetaData *db_metadata;

    StudentSortCache *sort_cache;
    UndoStack undo_stack;
    
    int is_database_open;
    int is_undoing_command; // 0 for normal command, 1 when inside perform_undo
} CLI_Context;

#endif