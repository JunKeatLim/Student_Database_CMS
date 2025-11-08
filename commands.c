#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "commands.h"
#include "utils.h"
#include "file_io.h"

void execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata){

    FILE* database_file_ptr = open_database_file(); // Will make it dynamic in the future

    if (!database_file_ptr){
        printf("CMS: "COLOR_RED "Failed" COLOR_RESET "to open database file\n");
    }

    file_io_read_CMS_metadata(db_metadata,database_file_ptr);
            
            // At this piece of code , we will initialize all the datastructures since we opened the file
    if (init_student_table(student_table)){
        perror("Error: failed to initialize student table\n");
    }
    if (init_hash_table(student_hash_table)){
        perror("Error: Failed to initialize student hashtable.\n");
    }

    Student temp_student;
            // need to modify file_io_read_cms_data
    while (!(file_io_read_CMS_data(&temp_student, database_file_ptr))){
        if (add_student_to_student_table(student_table, temp_student) != 0){
            printf("CMS: Failed to add student - error.\n");
            }

        int student_index = student_table->row_count - 1;
                
        if (insert_student_into_hashentry(temp_student.ID, student_index, student_hash_table) != 0){
            printf("CMS: Failed to add student to hash table.\n");
            }   
        }

    fclose(database_file_ptr);
    printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET);

}


void execute_show_student_summary(StudentTable *student_table){

    StudentSummary student_summary = show_database_summary(student_table);


    printf("CMS: "COLOR_GREEN "SHOW SUMMARY SUCCESS" COLOR_RESET "\n");
    printf("Total number of students currently: %d\n", student_table->row_count);
    printf("Average mark of students: %f.2f\n", student_summary.average_student_mark);
    print_mark_info("Highest mark",&student_summary.highest_student,student_summary.highest_count);
    print_mark_info("Lowest mark",&student_summary.lowest_student,student_summary.lowest_count);
    // printf("Student with highest mark: %s scored (%.2f) and %d others. %d scored the same\n",
    //     student_summary.highest_student.name,
    //     student_summary.highest_student.mark,
    //     (student_summary.highest_count) - 1);
    // printf("Student with lowest mark: %s scored %.2f. %d scored the same\n",
    //     student_summary.lowest_student.name,
    //     student_summary.lowest_student.mark,
    //     (student_summary.lowest_count) - 1);
    
}


// void execute_show_all_students(StudentTable *student_table){


// }

// test -cl