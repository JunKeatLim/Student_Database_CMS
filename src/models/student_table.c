/**
 * @file student_table.c
 * @brief Implementation of dynamic array management for Student records.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "models/student_table.h"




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
        int new_capacity = student_table->capacity * GROWTH_FACTOR;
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

    if (!student_table) return;
    free(student_table->students);

}