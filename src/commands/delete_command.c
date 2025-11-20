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


// Put this somewhere else plz // COmplete this tomorrow first thing // This is a delete helper function
static bool get_user_confirmation(char *response){

    if (fgets(response,sizeof(response),stdin) == NULL){
        printf("CMS: Error reading input.\n");
        return false;
    }

    response[strcspn(response, "\n")] = '\0';


    if (strcmp(response, "Y") == 0 || strcmp(response, "y") == 0){
        return true;
    }
    else if (strcmp(response, "N") == 0 || strcmp(response, "n") == 0){
        return false;
    }

    printf("CMS: Invalid input. Please type Y or N.\n");
    return false;

}

static void shift_student_and_update_index(StudentTable *student_table, HashTable *student_hash_table, int student_index){

    int last_index = student_table->row_count-1;
    Student *shifted_student = &student_table->students[last_index];

    student_table->students[student_index] = *shifted_student;

    update_hashtable(student_hash_table, shifted_student->ID, student_index);

}


static StatusCode delete_student_record(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID, int student_index){



    if (student_index != student_table->row_count - 1){
        shift_student_and_update_index(student_table, student_hash_table, student_index);
    }

    student_table->row_count--;
    delete_student_from_hashtable(student_ID,student_hash_table);

    return STATUS_OK;

}




StatusCode execute_delete_command(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID, StudentSortCache *sorted_student_cache){

    
    if (is_hash_table_null(student_hash_table) || is_student_table_null(student_table) || !student_ID || strlen(student_ID) == 0 ){
        return ERROR_NULL_POINTER;
    }

    int student_index = query_student_from_hashmap(student_ID, student_hash_table);
    if (student_index < 0) {
        printf("CMS: The record with ID=%s does not exist\n",student_ID);
        return ERROR_STUDENT_NOT_FOUND;
    }

    printf("CMS: Are you sure you want to delete record with ID=%s? Type \"Y\" to Confirm or type \"N\" to cancel.\n", student_ID);
    char response[10];
    if (!get_user_confirmation(response)){
        printf("CMS: "COLOR_YELLOW "Delete operation cancelled.\n" COLOR_RESET);
        return STATUS_OK; // Success because user cancelled the delete operation.
    }

    delete_student_record(student_table, student_hash_table, student_ID, student_index);
    sorted_student_cache->is_valid = 0; 
    sorted_student_cache->num_students--;
    printf("CMS: "COLOR_GREEN "Student %s deleted successfully.\n" COLOR_RESET, student_ID);
    return STATUS_OK;
};
