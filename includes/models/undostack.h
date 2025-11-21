#ifndef UNDO_STACK_MODEL_H
#define UNDO_STACK_MODEL_H
#include "student_table.h"



#define MAX_UNDO 2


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

#endif