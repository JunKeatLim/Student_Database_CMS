#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "student_table.h"
#include "hash_table.h"
#include "commands/show/show_all_command.h"
#include "commands.h"
#include "utils.h"
#include "constants.h"



static StatusCode display_all_students(StudentTable *student_table)
{

    if (student_table == NULL){
        return ERROR_NULL_POINTER;
    }

    if(is_student_table_empty(student_table)){
        printf("CMS: "COLOR_YELLOW"Student Table is currently empty."COLOR_RESET"\n");
        return STATUS_OK;
    }
    printf("\n%-4s %-10s %-20s %-25s %-5s %-5s\n",
            "No.",
            "ID",
            "Student Name", 
            "Programme", 
            "Mark",
            "Hours Spent Studying");

    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < student_table->row_count; i++) 
    {
        printf("%-4d %-10s %-20s %-25s %-5.1f %-5.1f\n",
            i+1,
            student_table->students[i].ID,
            student_table->students[i].name,
            student_table->students[i].programme,
            student_table->students[i].mark,
            student_table->students[i].study_hours);
    }
    printf("-------------------------------------------------------------------\n");

    return STATUS_OK;
}


StatusCode execute_show_all_students(StudentTable *student_table){
    

    StatusCode status = display_all_students(student_table);
    return status;

}