#include "constants.h"
#ifndef STUDENT_TABLE_H
#define STUDENT_TABLE_H


typedef struct Student{
    char ID[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    char programme[MAX_PROGRAMME_LENGTH];
    float mark;
    float study_hours;
} Student;

typedef struct StudentTable{
    int row_count;
    int capacity; // Size of the allocated array
    Student* students;
} StudentTable;

typedef struct StudentSummary{
    float average_student_mark;
    Student highest_student;
    Student lowest_student;
    int highest_count;
    int lowest_count;
} StudentSummary;

typedef struct StudentStatistics{
    float median_mark;
    double variance;
    double standard_deviation;
    // Mode will be done with 3 fields
    int mode_range_count;
    float mode_range_start;
    float mode_range_end;
    int has_statistics; // To indicate if statistics are valid before printing
    double correlation_coefficient;
    int has_correlation; // To indicate if correlation is valid before printing
} StudentStatistics;


typedef struct UpdateStudentParams {
    char ID[MAX_ID_LENGTH];  // ID of the student to update (always needed)

    // Fields that may be updated
    // Change flags to 1 if its going to be updated
    char name[MAX_NAME_LENGTH];
    int update_name_flag;         

    char programme[MAX_PROGRAMME_LENGTH];
    int update_programme_flag;     

    float mark;
    int update_mark_flag;          

    float study_hours;
    int update_study_hours_flag;   
} UpdateStudentParams;

typedef struct StudentSortCache {

    char last_field[32];
    char last_order[5];
    Student **sorted_students;
    int num_students;
    int is_valid;

} StudentSortCache;

// Initialization of data structures
int init_student_table(StudentTable *student_table);


//Free allocated memory.
void free_student_table(StudentTable *student_table);









#endif