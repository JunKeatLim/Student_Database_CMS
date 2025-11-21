#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "models/database_context.h"
#include "utils.h"
#include "constants.h"



// Update helper functions




static bool validate_update_params(const UpdateStudentParams *params){

    if (params->update_mark_flag && (params->mark < 0.0 || params->mark > 100.0)){

        printf("CMS: Mark must be between 0 and 100.\n");
        return false;

    }

    if (params->update_name_flag && strlen(params->name) == 0){
        printf("CMS: Name cannot be empty.\n");
        return false;
    }

    return true;


}


static void apply_student_updates(Student *student, UpdateStudentParams *update_params){

    if (update_params->update_name_flag) {

        strncpy(student->name, update_params->name, MAX_NAME_LENGTH);
        student->name[MAX_NAME_LENGTH - 1] = '\0';
    }

    if (update_params->update_programme_flag) {
            
        strncpy(student->programme, update_params->programme, MAX_PROGRAMME_LENGTH);
        student->programme[MAX_PROGRAMME_LENGTH - 1] = '\0';
    }

    if (update_params->update_mark_flag) {
            
        student->mark = update_params->mark;
    }

}




StatusCode execute_update_student_command(CLI_Context *cli_context, UpdateStudentParams *update_params){


    if(!validate_update_params(update_params)){
        return ERROR_INVALID_FORMAT;
    }

    int student_being_updated_index = query_student_from_hashmap(update_params->ID, cli_context->hash_table);

    if (student_being_updated_index == -1){
        return ERROR_STUDENT_NOT_FOUND;
    }

    Student *student = &cli_context->student_table->students[student_being_updated_index]; // To not confuse myself this basically means an pointer address of the student so that i can modify it directly without creating a copy

    // Create a copy of old student for undo
    Student old_student = *student;

    apply_student_updates(student,update_params);
    cli_context->sort_cache->is_valid = 0;

    // Save new value for Undo. New student goes to entry.new_value
    Student new_student = *student;

    // UNDO here also
    if (cli_context->is_undoing_command == 0){
        UndoEntry entry;
        entry.command_type = CMD_UPDATE;
        entry.old_value = old_student;
        entry.new_value = new_student;

        push_undo(&cli_context->undo_stack, &entry);
    }


    return STATUS_OK;
}