#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "student_table.h"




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


// Free memory
void free_student_table(StudentTable *student_table){

    if (!student_table) return;
    free(student_table->students);

}