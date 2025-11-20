#ifndef UNDO_COMMAND_H
#define UNDO_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "errors.h"
 // Remove this

typedef struct CLI_Context CLI_Context;

#define MAX_UNDO 15

typedef enum {
    CMD_INSERT,
    CMD_DELETE,
    CMD_UPDATE,
} CommandType;

typedef struct UndoEntry {
    CommandType command_type;
    Student old_value;
    Student new_value;
} UndoEntry;


typedef struct UndoStack {
    UndoEntry undo_entries[MAX_UNDO];
    int top;  // -1 will be considered empty
} UndoStack;

void push_undo(UndoStack *stack, UndoEntry *entry);

void pop_undo(UndoStack *stack, UndoEntry *entry);

int is_undo_empty(UndoStack *stack);

void perform_undo(CLI_Context *cli_context);

#endif