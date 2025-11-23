/**
 * @file show_all_command.c
 * @brief Implementation of the SHOW ALL command logic.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "commands/show/show_all_command.h"
#include "commands/commands.h"
#include "utils.h"
#include "constants.h"


/**
 * @brief Internal Helper: Formats and prints the entire student table.
 * * Handles empty table cases and formatting alignment for columns.
 * * @param student_table Pointer to the student data.
 * @return STATUS_OK on success.
 */
static StatusCode display_all_students(StudentTable *student_table)
{

    if (student_table == NULL){
        return ERROR_NULL_POINTER;
    }

    if(is_student_table_empty(student_table)){
        printf("CMS: "COLOR_YELLOW"Student Table is currently empty."COLOR_RESET"\n");
        return STATUS_OK;
    }
    printf("\n%-4s %-10s %-20s %-25s %-5s\n",
            "No.",
            "ID",
            "Student Name", 
            "Programme", 
            "Mark");

    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < student_table->row_count; i++) 
    {
        printf("%-4d %-10s %-20s %-25s %-5.1f\n",
            i+1,
            student_table->students[i].ID,
            student_table->students[i].name,
            student_table->students[i].programme,
            student_table->students[i].mark);
    }
    printf("-------------------------------------------------------------------\n\n");
    printf("CMS: "COLOR_GREEN "SHOW ALL SUCCESS" COLOR_RESET "\n\n");

    return STATUS_OK;
}


StatusCode execute_show_all_students(StudentTable *student_table){
    

    StatusCode status = display_all_students(student_table);
    return status;

}