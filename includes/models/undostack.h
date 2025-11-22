/**
 * @file undostack.h
 * @brief Data models for the Undo system.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file defines the structures required to implement the Undo feature,
 * including the command types, the history entries, and the fixed-size stack.
 */

#ifndef UNDO_STACK_MODEL_H
#define UNDO_STACK_MODEL_H
#include "student_table.h"


/**
 * @brief Maximum depth of the undo history.
 */
#define MAX_UNDO 5


/**
 * @brief Enumeration of commands that can be undone.
 */
typedef enum {
    CMD_INSERT, /**< Represents an INSERT operation. */
    CMD_DELETE, /**< Represents a DELETE operation. */
    CMD_UPDATE, /**< Represents an UPDATE operation. */
} CommandType;

/**
 * @brief Represents a single action in the undo history.
 * * Stores the type of command and the state of the student record
 * * before and after the operation.
 */
typedef struct UndoEntry {
    CommandType command_type; /**< The type of command performed. */
    Student old_value;        /**< The state of the student record BEFORE the operation (for DELETE/UPDATE). */
    Student new_value;        /**< The state of the student record AFTER the operation (for INSERT/UPDATE). */
} UndoEntry;

/**
 * @brief A fixed-size stack container for Undo entries.
 * * Used to store the last MAX_UNDO operations.
 */
typedef struct UndoStack {
    UndoEntry undo_entries[MAX_UNDO]; /**< Array storage for history entries. */
    int top;                          /**< Index of the top element. -1 indicates an empty stack. */
} UndoStack;

#endif