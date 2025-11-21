#ifndef UNDO_COMMAND_H
#define UNDO_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"
 // Remove this

typedef struct CLI_Context CLI_Context;
typedef struct UndoEntry UndoEntry;
typedef struct UndoStack UndoStack;


void push_undo(UndoStack *stack, UndoEntry *entry);

void pop_undo(UndoStack *stack, UndoEntry *entry);

int is_undo_empty(UndoStack *stack);

void perform_undo(CLI_Context *cli_context);

#endif