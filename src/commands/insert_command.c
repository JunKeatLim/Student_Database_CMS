/**
 * @file insert_command.c
 * @brief Implementation of the INSERT command logic.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "models/database_context.h"
#include "utils.h"
#include "constants.h"
#include "commands/undo_command.h"






/**
 * @brief Internal Helper: Validates that the database context is initialized.
 * * Ensures student_table and hash_table are not NULL before attempting insert.
 * * @param student_table Pointer to student table.
 * @param student_hash_table Pointer to hash table.
 * @return true if valid, false if pointers are NULL.
 */
static bool validate_insert_input(const StudentTable *student_table, const HashTable *student_hash_table){

    if (!student_table || !student_hash_table){
        printf("CMS: Invalid parameters for insert operation.\n");
        return false;
    }

    return true;
}

StatusCode execute_insert_command(CLI_Context *cli_context, const Student *new_student){
    
    if (!validate_insert_input(cli_context->student_table, cli_context->hash_table)) {
        return ERROR_UNKNOWN; 
    }

    // 2. Check for duplicate using the ID from the struct
    if (query_student_from_hashmap(new_student->ID, cli_context->hash_table) >= 0) {
        return ERROR_STUDENT_ALREADY_EXISTS;
    }

    int new_index =  cli_context->student_table->row_count;

    // 4. Add the student
    insert_student_into_hashentry(new_student->ID, new_index, cli_context->hash_table);
    add_student_to_student_table(cli_context->student_table, *new_student);
    cli_context->sort_cache->is_valid = false;
    cli_context->sort_cache->num_students++;

    // Add Undo
    if (cli_context->is_undoing_command == 0){
        UndoEntry entry;
        entry.command_type = CMD_INSERT;
        entry.new_value = *new_student;
        
        memset(&entry.old_value, 0, sizeof(Student));
        push_undo(&cli_context->undo_stack, &entry);
    }
    

    return STATUS_OK;
}