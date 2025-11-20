#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "student_table.h"
#include "hash_table.h"
#include "utils.h"
#include "constants.h"

// Bugs.
// Insert is still unable to take in the spacing. 
// Example: INSERT ID=500 Name=Cant Math Programme=Bachelors in Bullshit Mark=50
// Name will be Cant , Programme will be Bachelors.


static bool validate_insert_input(const StudentTable *student_table, const HashTable *student_hash_table){

    if (!student_table || !student_hash_table){
        printf("CMS: Invalid parameters for insert operation.\n");
        return false;
    }

    return true;
}

StatusCode execute_insert_command(StudentTable *student_table, HashTable *student_hash_table, const Student *new_student, StudentSortCache *sorted_student_cache){
    if (!validate_insert_input(student_table, student_hash_table)) {
        return ERROR_UNKNOWN; 
    }

    // 2. Check for duplicate using the ID from the struct
    if (query_student_from_hashmap(new_student->ID, student_hash_table) >= 0) {
        return ERROR_STUDENT_ALREADY_EXISTS;
    }

    // 3. Check for database full
    int new_index = student_table->row_count;
    if (new_index >= student_table->capacity) {
        return ERROR_DATABASE_FULL;
    }

    // 4. Add the student
    insert_student_into_hashentry(new_student->ID, new_index, student_hash_table);
    add_student_to_student_table(student_table, *new_student);
    sorted_student_cache->is_valid = false;
    sorted_student_cache->num_students++;

    // Add Undo

    return STATUS_OK;
}