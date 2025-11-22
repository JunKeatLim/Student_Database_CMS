/**
 * @file query_command.c
 * @brief Implementation of the QUERY command logic.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "utils.h"
#include "constants.h"

StatusCode execute_query_command(StudentTable *student_table, HashTable *hash_table, const char *student_ID){


    if (is_student_table_null(student_table) || is_hash_table_null(hash_table)){
        return ERROR_NULL_POINTER;
    }

    if (student_ID == NULL || strlen(student_ID) == 0 ){
        printf("CMS: Missing student ID for QUERY command.\n");
        return ERROR_MISSING_ARGUMENTS;
    }

    // Use hash map to get student
    int index_of_student = query_student_from_hashmap(student_ID, hash_table);
    if (index_of_student == -1){
        printf("CMS: The record with ID=%s does not exist\n", student_ID);
        return ERROR_STUDENT_NOT_FOUND;
    }
    Student *queried_student = &student_table->students[index_of_student];

    printf("CMS: The record with ID=%s is found in the data table\n", student_ID);
    printf("%-10s %-20s %-25s %-8s \n", "ID", "Name", "Programme", "Mark");
    printf("%-10s %-20s %-25s %-8.2f \n", 
       queried_student->ID, 
       queried_student->name, 
       queried_student->programme, 
       queried_student->mark);

    return STATUS_OK;
}