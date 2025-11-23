/** 
 * @file open_command.c
 * @brief Implements the OPEN command to load student records from a database file.
 *
 * This module provides functionality to open a database file, read its metadata,
 * and load student records into the in-memory data structures: StudentTable and HashTable.
 * It handles file I/O errors and validates student data before insertion.
 *
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "errors.h"
#include "models/student_table.h"
#include "models/hash_table.h"
#include "file_io.h"
#include "utils.h"

// Open helper functions
static void load_students_from_file(FILE *database_file_ptr, StudentTable *student_table, HashTable *student_hash_table) {
    Student temp_student;
    int invalid_count = 0;
    int valid_count = 0;

    while (!(file_io_read_CMS_data(&temp_student, database_file_ptr))) {

        // Check if student data is valid before inserting
        if (strlen(temp_student.ID) == 0 || strlen(temp_student.name) == 0 ||
            strlen(temp_student.programme) == 0 || temp_student.mark < 0.0f ||
            temp_student.mark > 100.0f ){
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

    printf("\nCMS: " COLOR_GREEN "%d valid records loaded" COLOR_RESET ", %d invalid record(s) skipped.\n",valid_count, invalid_count);
}


StatusCode execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata){

    FILE* database_file_ptr = open_database_file(); // Will make it dynamic in the future

    if (!database_file_ptr){
        print_status_message(ERROR_FILE_NOT_FOUND, "database file");
        return ERROR_FILE_NOT_FOUND;
    }

    file_io_read_CMS_metadata(db_metadata,database_file_ptr);
            
    // At this piece of code , we will initialize all the datastructures since we opened the file
    if (init_student_table(student_table)){
        print_status_message(ERROR_MALLOC_FAILED, "Failed to initialize student table");
        fclose(database_file_ptr);
        return ERROR_MALLOC_FAILED;
    }
    if (init_hash_table(student_hash_table)){
        print_status_message(ERROR_MALLOC_FAILED, "Failed to initialize student hash table");
        fclose(database_file_ptr);
        return ERROR_MALLOC_FAILED;
    }

    // ERROR validate this function as well
    load_students_from_file(database_file_ptr, student_table, student_hash_table);
    fclose(database_file_ptr);

    // printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET"\n");
    return STATUS_OK;
}