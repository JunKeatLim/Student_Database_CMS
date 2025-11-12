#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>
#include <stddef.h>
#include "database.h"
#include "errors.h"

void print_declaration_of_non_plagiarism();

void print_mark_info(const char* label, const Student *student, int count);

void print_status_message(StatusCode status, const char *context);

// Inline functions will be declared in header files. 
// Below are helper functions
static inline bool is_student_table_null(const StudentTable *student_table){
    
    if (student_table == NULL){
        return true;
    }
    return false;

}

static inline bool is_hash_table_null(const HashTable *hash_table){
    
    if (hash_table == NULL){
        return true;
    }
    return false;
}

static inline bool is_student_table_empty(const StudentTable *student_table){
    if(student_table->row_count == 0){
        return true;
    }
    return false;
}

static inline int compare_floats(const void *a, const void *b){
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}


#endif