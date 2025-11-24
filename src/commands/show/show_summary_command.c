/**
 * @file show_summary_command.c
 * @brief Implementation of summary calculations.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "commands/show/show_summary_command.h"
#include "commands/commands.h"
#include "utils.h"
#include "constants.h"

/**
 * @brief Internal Helper: Calculates the arithmetic mean of all marks.
 * * @param student_table The source data.
 * @param average Pointer to float to store the result.
 * @return STATUS_OK.
 */
static StatusCode calculate_average_marks_of_students(StudentTable *student_table, float *average){
    
    float total_marks = 0.0f;

    for (int i = 0; i < student_table->row_count; i++){
        total_marks += student_table->students[i].mark;
    }

    if (student_table->row_count > 0) {
        *average = total_marks / student_table->row_count;
    } else {
        *average = 0.0f;
    }

    return STATUS_OK;
}

/**
 * @brief Internal Helper: Identifies Highest and Lowest scores.
 * * Also counts how many students share these top/bottom scores.
 * * @param student_table The source data.
 * @param high_idx Pointer to store the index of the highest student.
 * @param low_idx Pointer to store the index of the lowest student.
 * @param student_summary Pointer to the summary struct to update counts.
 * @return STATUS_OK.
 */
static StatusCode calculate_highest_and_lowest_mark_of_students(StudentTable *student_table, int *high_idx, int *low_idx, StudentSummary *student_summary){


    float max_mark = student_table->students[0].mark;
    float min_mark = student_table->students[0].mark;

    int min_count = 1;
    int max_count = 1;

    *high_idx = 0;
    *low_idx = 0;

    for (int i = 1; i < student_table->row_count; i++){

        float current_mark = student_table->students[i].mark;


        if (current_mark > max_mark){
            max_mark = current_mark;
            max_count = 1;
            *high_idx = i;

        }
        else if (max_mark == current_mark){
            max_count++;
        }

        if (current_mark < min_mark){
            min_mark = current_mark;
            min_count = 1;
            *low_idx = i;
        }
        else if (min_mark == current_mark){
            min_count++;
        }
    }

    student_summary->highest_count = max_count;
    student_summary->lowest_count = min_count;

    return STATUS_OK;
}


/**
 * @brief Internal Helper: Orchestrates the calculation of all summary data.
 * * Calls the average and min/max helpers and populates the StudentSummary struct.
 * * @param student_table The source data.
 * @param student_summary The struct to populate.
 * @return STATUS_OK on success.
 */
static StatusCode show_student_summary(StudentTable *student_table, StudentSummary *student_summary){

    if (student_table == NULL || student_summary == NULL){
        return ERROR_NULL_POINTER;
    }

    // Database layer
    float calculated_average_marks = 0.0;
    StatusCode status = calculate_average_marks_of_students(student_table, &calculated_average_marks);

    student_summary->average_student_mark = calculated_average_marks;

    int high_idx;
    int low_idx;
    status = calculate_highest_and_lowest_mark_of_students(student_table, &high_idx, &low_idx, student_summary);
    if (status != STATUS_OK){
        return status;
    }

    student_summary->highest_student = student_table->students[high_idx];
    student_summary->lowest_student = student_table->students[low_idx];
    
    return STATUS_OK;

}


StatusCode execute_show_student_summary(StudentTable *student_table){

    if(is_student_table_null(student_table)){
        return ERROR_NULL_POINTER;
    }

    if(is_student_table_empty(student_table)){
        printf("CMS: "COLOR_YELLOW"Student Table is currently empty."COLOR_RESET"\n");
        return STATUS_OK;
    }

    StudentSummary student_summary = {0};

    StatusCode status = show_student_summary(student_table, &student_summary);
    if (status != STATUS_OK){
        return status;
    }

    printf("\n");
    printf("------------------------------------------\n");
    printf("Total number of students currently: %d\n", student_table->row_count);
    printf("Average mark of students: %.2f\n", student_summary.average_student_mark);
    print_mark_info("Highest mark",&student_summary.highest_student,student_summary.highest_count);
    print_mark_info("Lowest mark",&student_summary.lowest_student,student_summary.lowest_count);
    printf("------------------------------------------\n");
    printf("\n");
    printf("CMS: "COLOR_GREEN "SHOW SUMMARY SUCCESS" COLOR_RESET "\n");

    return STATUS_OK;
}





