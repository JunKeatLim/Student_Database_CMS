/**
 * @file undo_command.c
 * @brief Implementation of the UNDO command for the CLI-based student management system.
 *
 * This file contains the logic to revert the last operation performed on the student database,
 * including INSERT, DELETE, and UPDATE commands. It utilizes an undo stack to keep track of
 * previous states and allows users to undo their last action.
 *
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "constants.h"
#include "models/student_table.h"
#include "models/undostack.h"
#include "models/database_context.h"
#include "commands/undo_command.h"
#include "commands/insert_command.h"
#include "commands/delete_command.h"
#include "commands/update_command.h"
#include "commands/undo_command.h"




void push_undo(UndoStack *stack, UndoEntry *entry){

    if (stack->top >= MAX_UNDO - 1){
        
        for (int i = 0; i < MAX_UNDO - 1; i++){
            stack->undo_entries[i] = stack->undo_entries[i + 1];
        }
        stack->top--;
    }

    stack->undo_entries[++stack->top] = *entry; // <- use ->
}

void pop_undo(UndoStack *stack, UndoEntry *entry){
    if (stack->top < 0) return; // empty stack
    *entry = stack->undo_entries[stack->top--]; // <- use ->
    printf("\nCMS: Undo-ing last command! \n\n");
}

int is_undo_empty(UndoStack *stack){
    return stack->top < 0; // <- use ->
}

void perform_undo(CLI_Context *cli_context){
    if (is_undo_empty(&cli_context->undo_stack)){ // <- pass pointer
        printf("\nCMS: Nothing to undo.\n\n");
        return;
    }

    UndoEntry entry;
    pop_undo(&cli_context->undo_stack, &entry); // <- pass pointer

    cli_context->is_undoing_command = 1;

    switch (entry.command_type){
        case CMD_INSERT:
            execute_delete_command(cli_context, entry.new_value.ID);
            break;
        case CMD_UPDATE:
            // TODO: Initialize UpdateParams from entry.old_value/new_value
            UpdateStudentParams params;
            memset(&params, 0, sizeof(UpdateStudentParams));
            strcpy(params.ID, entry.old_value.ID);
            
            strcpy(params.name, entry.old_value.name);
            params.update_name_flag = 1;

            strcpy(params.programme, entry.old_value.programme);
            params.update_programme_flag = 1;

            params.mark = entry.old_value.mark;
            params.update_mark_flag = 1;

            execute_update_student_command(cli_context, &params);

            

            break;
        case CMD_DELETE:
            execute_insert_command(cli_context, &entry.old_value);
            break;
    }

    // Clear the flag after the rollback is complete
    cli_context->is_undoing_command = 0;
}
