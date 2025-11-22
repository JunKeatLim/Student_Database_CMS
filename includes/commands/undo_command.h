/**
 * @file undo_command.h
 * @brief Interface for the UNDO command and Stack management.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the stack operations (push/pop) and the command reversal logic.
 */
#ifndef UNDO_COMMAND_H
#define UNDO_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "errors.h"
 // Remove this

typedef struct CLI_Context CLI_Context;
typedef struct UndoEntry UndoEntry;
typedef struct UndoStack UndoStack;

/**
 * @brief Pushes a new operation state onto the Undo Stack.
 * * If the stack is full, the oldest entry may be discarded or the push rejected
 * * (implementation dependent).
 * * @param stack Pointer to the UndoStack.
 * @param entry Pointer to the UndoEntry containing the command details.
 */
void push_undo(UndoStack *stack, UndoEntry *entry);


/**
 * @brief Pops the most recent operation from the Undo Stack.
 * * @param stack Pointer to the UndoStack.
 * @param entry Pointer to store the retrieved data.
 */
void pop_undo(UndoStack *stack, UndoEntry *entry);


/**
 * @brief Checks if the undo stack is currently empty.
 * * @param stack Pointer to the UndoStack.
 * @return 1 (true) if empty, 0 (false) otherwise.
 */
int is_undo_empty(UndoStack *stack);


/**
 * @brief Executes the reversal of the last performed action.
 * * Identifies the command type (INSERT/DELETE/UPDATE) from the stack top
 * * and calls the inverse command function (e.g., Delete -> Insert).
 * * Sets `is_undoing_command = 1` during execution to prevent recursion.
 * * @param cli_context The main application context.
 */
void perform_undo(CLI_Context *cli_context);


#endif