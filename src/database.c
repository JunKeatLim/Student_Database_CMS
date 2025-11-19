#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "database.h"
#include "file_io.h"
#include "commands.h"
#include "utils.h"
#include "constants.h"



// Open helper functions JR UPDATED MORE BETTER I HOPE
static void load_students_from_file(FILE *database_file_ptr, StudentTable *student_table, HashTable *student_hash_table) {
    Student temp_student;
    int invalid_count = 0;
    int valid_count = 0;

    while (!(file_io_read_CMS_data(&temp_student, database_file_ptr))) {

        // Check if student data is valid before inserting
        if (strlen(temp_student.ID) == 0 || strlen(temp_student.name) == 0 ||
            strlen(temp_student.programme) == 0 || temp_student.mark < 0.0f ||
            temp_student.mark > 100.0f || temp_student.study_hours < 0.0f ||
            temp_student.study_hours > 200.0f) {
            invalid_count++;
            continue;
        }

        if (add_student_to_student_table(student_table, temp_student) != 0) {
            printf("CMS: Failed to add student (memory or data error).\n");
            invalid_count++;
            continue;
        }

        int student_index = student_table->row_count - 1;
        if (insert_student_into_hashentry(temp_student.ID, student_index, student_hash_table) != 0) {
            printf("CMS: Failed to add student to hash table.\n");
            invalid_count++;
            continue;
        }

        valid_count++;
    }

    printf("CMS: " COLOR_GREEN "%d valid records loaded" COLOR_RESET ", %d invalid record(s) skipped.\n",
           valid_count, invalid_count);
}



// Keep it here till the end.
static void get_user_input(char *buffer, int length) {
    
    fgets(buffer, length, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}



// contains the data structures for the database
// This will be shifted someone where else. Probably to student_table.c 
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



// All DB Function wrappers are below


StatusCode execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata){

    FILE* database_file_ptr = open_database_file(); // Will make it dynamic in the future

    if (!database_file_ptr){
        // printf("CMS: "COLOR_RED "Failed" COLOR_RESET "to open database file\n");
        return ERROR_FILE_NOT_FOUND;
    }

    file_io_read_CMS_metadata(db_metadata,database_file_ptr);
            
    // At this piece of code , we will initialize all the datastructures since we opened the file
    if (init_student_table(student_table)){
        perror("Error: failed to initialize student table\n");
        fclose(database_file_ptr);
        return ERROR_MALLOC_FAILED;
    }
    if (init_hash_table(student_hash_table)){
        perror("Error: Failed to initialize student hashtable.\n");
        fclose(database_file_ptr);
        return ERROR_MALLOC_FAILED;
    }

    // ERROR validate this function as well
    load_students_from_file(database_file_ptr, student_table, student_hash_table);
    fclose(database_file_ptr);

    // printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET"\n");
    return STATUS_OK;
}

StatusCode execute_save_command(StudentTable *student_table){

    StatusCode status = save_file(student_table);
    return status;
}


