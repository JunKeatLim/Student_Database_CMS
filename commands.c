#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "commands.h"


FILE* open_database_file(){
    // FYI , make this dynamic in the future
    // Basically put in a parameter for what file to open to prevent hardcoding
    FILE *fp = fopen("P5_1-CMS.txt", "r");

    if (fp == NULL){
        return NULL;
    }

    return fp;
}

StudentSummary show_database_summary(StudentTable *student_table){

    

    StudentSummary student_summary;
    

    // Database layer
    student_summary.average_student_mark = calculate_average_marks_of_students(student_table);
    int high_idx;
    int low_idx;
    calculate_highest_and_lowest_mark_of_students(student_table, &high_idx, &low_idx);
    student_summary.highest_student = student_table->students[high_idx];
    student_summary.lowest_student = student_table->students[low_idx];
    
    // if (calculate_average_marks_of_students(student_table, &average_mark)){
    //     printf("Error in calculate average mark of students");
    // }


    //printf("Average mark of students is %.2f.\n", &average_mark);

    return student_summary;

}

// test -cl