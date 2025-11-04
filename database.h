#ifndef DATABASE_H
#define DATABASE_H

typedef struct DatabaseMetaData {
    char name_of_database[20]; // data should be P5_1-CMS.txt // For the CLI name
    char name_of_team[20]; // data should be P5_1 // The User name.
} DatabaseMetaData;
// name of team will be p5_1.
// name of database will be used as a constant for file IO and for the CLI.

typedef struct Student{
    char ID[20];
    char name[50];
    char programme[50];
    float mark;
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
} StudentSummary;
// FYI we probably need to consider what if there are multiple students with the same highest mark.

// Initialization of data structures
int init_student_table(StudentTable *student_table);


//Free allocated memory.
void free_student_table(StudentTable *student_table);

// Add
int add_student_to_student_table(StudentTable *student_table, Student new_student);





// Functions for SHOW SUMMARY
//int calculate_total_number_of_students(StudentTable *student_table);

float calculate_average_marks_of_students(StudentTable *student_table);

void calculate_highest_and_lowest_mark_of_students(StudentTable *student_table, int *high_idx, int *low_idx);





// Advanced data structures to implement if i have the time

// Hashmap for look ups
// Binary search tree for sorting and ranges

#endif