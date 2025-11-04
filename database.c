#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"


// contains the data structures for the database

// Initialization of data structures
int init_student_table(StudentTable *student_table){


    student_table->row_count = 0;
    student_table->capacity = 10;
    student_table->students = malloc(student_table->capacity * sizeof(Student));

    if (!student_table->students){
        perror("malloc failed for students array in student table");
        return 1;
    }

   return 0;

}

int add_student_to_student_table(StudentTable *student_table, Student new_student){

    if (!student_table) return 1;

    // Check for resize first
    if (student_table->row_count >= student_table->capacity){

        // Double the the capacity
        int new_capacity = student_table->capacity * 2;
        Student *new_array = realloc(student_table->students, new_capacity * sizeof(Student));

        if (!new_array){
            perror("realloc failed for student array");
            return 1; // Error
        }

        student_table->students = new_array;
        student_table->capacity = new_capacity;
    }

    // Add student to student array in studenttable
    student_table->students[student_table->row_count] = new_student;
    student_table->row_count++;

    return 0; // Success

}


// Free memory
void free_student_table(StudentTable *student_table){
    if (student_table){
        free(student_table->students);
        free(student_table);
    }
}



float calculate_average_marks_of_students(StudentTable *student_table){


    // Error validate this please
    float avg_student_mark = 0.0;

    for (int i = 0; i < student_table->row_count; i++){

        avg_student_mark += student_table->students[i].mark;
        printf("\n%s %.2f\n",student_table->students[i].name, student_table->students[i].mark);

    }

    return avg_student_mark / student_table->row_count;

}


void calculate_highest_and_lowest_mark_of_students(StudentTable *student_table, int *high_idx, int *low_idx){

    *high_idx = 0;
    *low_idx = 0;

    for (int i = 0; i < student_table->row_count; i++){

        if (student_table->students[i].mark > student_table->students[*high_idx].mark){
            *high_idx = i;
        }

        if (student_table->students[i].mark < student_table->students[*low_idx].mark){
            *low_idx = i;
        }

    }



}
