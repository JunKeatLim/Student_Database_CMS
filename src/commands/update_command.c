#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "student_table.h"
#include "hash_table.h"
#include "utils.h"
#include "constants.h"



// Update helper functions




static bool validate_update_params(const UpdateStudentParams *params){

    if (params->update_mark_flag && (params->mark < 0.0 || params->mark > 100.0)){

        printf("CMS: Mark must be between 0 and 100.\n");
        return false;

    }

    if (params->update_study_hours_flag && params->study_hours < 0){
        printf("CMS: Study hours cannot be negative.\n");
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

    if (update_params->update_study_hours_flag) {
            
        student->study_hours = update_params->study_hours;
    }

}




StatusCode execute_update_student_command(StudentTable *student_table, HashTable *student_hash_table, UpdateStudentParams *update_params, StudentSortCache *sorted_student_cache){

    // UPDATE ID=2301234 Name="Joe mama" Programme="Drop out" Mark=69.6 Study_hours=12.5
    // Need to update the update parser to do stuff like the  above

    if(!validate_update_params(update_params)){
        return ERROR_INVALID_FORMAT;
    }

    int student_being_updated_index = query_student_from_hashmap(update_params->ID, student_hash_table);

    if (student_being_updated_index == -1){
        return ERROR_STUDENT_NOT_FOUND;
    }

    Student *student = &student_table->students[student_being_updated_index]; // To not confuse myself this basically means an pointer address of the student so that i can modify it directly without creating a copy
    apply_student_updates(student,update_params);
    sorted_student_cache->is_valid = 0;

    // UNDO here also
    
    return STATUS_OK;
}