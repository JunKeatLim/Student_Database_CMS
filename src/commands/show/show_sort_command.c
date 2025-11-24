/**
 * @file show_sort_command.c
 * @brief Implementation of sorting logic and comparator functions.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "commands/show/show_sort_command.h"
#include "utils.h"
#include "constants.h"

// -- Comparator Functions for qsort --
/** @brief Compare two Student pointers by ID (Ascending). */
int cmp_id_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return strcasecmp(s1->ID, s2->ID);
}

/** @brief Compare two Student pointers by ID (Descending). */
int cmp_id_desc(const void *a, const void *b) {
    return -cmp_id_asc(a, b);
}

/** @brief Compare two Student pointers by Name (Ascending). */
int cmp_name_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return strcasecmp(s1->name, s2->name);
}

/** @brief Compare two Student pointers by Name (Descending). */
int cmp_name_desc(const void *a, const void *b) {
    return -cmp_name_asc(a, b);
}

/** @brief Compare two Student pointers by Programme (Ascending). */
int cmp_programme_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return strcasecmp(s1->programme, s2->programme);
}

/** @brief Compare two Student pointers by Programme (Descending). */
int cmp_programme_desc(const void *a, const void *b) {
    return -cmp_programme_asc(a, b);
}

/** @brief Compare two Student pointers by Mark (Ascending). */
int cmp_mark_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    
    if (s1->mark < s2->mark){
        return -1; // s1 comes before s2
    }
    else if (s1->mark > s2->mark){
        return 1;
    }
    else {
        return 0;
    }

}
/** @brief Compare two Student pointers by Mark (Descending). */
int cmp_mark_desc(const void *a, const void *b) {
    return -cmp_mark_asc(a, b);
}


/**
 * @brief Internal Helper: Checks if the provided field name is valid.
 * * Case-insensitive check against allowed fields: ID, NAME, PROGRAMME, MARK.
 * * @param field The string to check.
 * @return 1 if invalid (not found), 0 if valid.
 */
static int is_valid_field(const char *field){
    const char *valid_fields[] = {
        "ID",
        "NAME",
        "PROGRAMME",
        "MARK",
        NULL
    };

    for (int i = 0; valid_fields[i] != NULL; i++){
        if (strcasecmp(field, valid_fields[i])){
            return 1;
        }
    }
    return 0;
}


StatusCode execute_show_all_sorted(StudentTable *student_table,StudentSortCache *student_sort_cache , const char *field, const char *order){
    
    // First is to check if the field exists in the student_table.
    // ID	Name	Programme	Mark	
    if (is_student_table_null(student_table) || !field || !order ){
        return ERROR_NULL_POINTER;
    }

    if (!is_valid_field(field)){
        return ERROR_INVALID_FORMAT; // maybe add a invalid_field error too?
    }
    // Use cache sorted array if cache sorted array is same as sorted command.
    if(student_sort_cache->is_valid &&
       strcasecmp(field, student_sort_cache->last_field) == 0 &&
       strcasecmp(student_sort_cache->last_order, order) == 0 &&
       student_sort_cache->num_students == student_table->row_count ){

        // Using cache sorted array!
        // Make for insert , delete and update i must update the sort cache isvalid flag
        printf("\n");
        printf("CMS: "COLOR_GREEN "SHOW ALL SORTED SUCCESS" COLOR_RESET "\n");
        printf("Sorted by %s in %s order:\n", field, order);
        printf("\n");
        printf("\n%-4s %-10s %-20s %-25s %-5s\n",
                "No.",
                "ID",
                "Student Name", 
                "Programme", 
                "Mark");
        printf("-----------------------------------------------------------\n");      
        for (int i = 0; i < student_sort_cache->num_students; i++){
            Student *student = student_sort_cache->sorted_students[i];
            printf("%-4d %-10s %-20s %-25s %-5.1f\n",
            i+1,
            student->ID,
            student->name,
            student->programme,
            student->mark);
        }
        printf("\n");
        return STATUS_OK;

    }

    if (student_sort_cache->sorted_students) {
        free(student_sort_cache->sorted_students);
    }
    student_sort_cache->sorted_students = malloc(sizeof(Student *) * student_table->row_count);
    if (!student_sort_cache->sorted_students) {
        return ERROR_NULL_POINTER;
    }

    student_sort_cache->num_students = student_table->row_count;

    strncpy(student_sort_cache->last_field, field, MAX_SORT_FIELD_LENGTH);
    student_sort_cache->last_field[MAX_SORT_FIELD_LENGTH - 1] = '\0';
    strncpy(student_sort_cache->last_order, order, MAX_SORT_ORDER_LENGTH);
    student_sort_cache->last_order[MAX_SORT_ORDER_LENGTH - 1] = '\0';

    for (int i = 0; i < student_table->row_count; i++){
        student_sort_cache->sorted_students[i] = &student_table->students[i];
    }

    int (*cmp_func)(const void*, const void*);
    // its sorting time
    if (strcasecmp(field, "ID") == 0){
        cmp_func = (strcasecmp(order,"ASC") == 0) ? cmp_id_asc : cmp_id_desc;
    }
    else if (strcasecmp(field, "Name") == 0) {
    cmp_func = (strcasecmp(order, "ASC") == 0) ? cmp_name_asc : cmp_name_desc;
    } else if (strcasecmp(field, "Programme") == 0) {
        cmp_func = (strcasecmp(order, "ASC") == 0) ? cmp_programme_asc : cmp_programme_desc;
    } else if (strcasecmp(field, "Mark") == 0) {
        cmp_func = (strcasecmp(order, "ASC") == 0) ? cmp_mark_asc : cmp_mark_desc;
    } else {
        // Fallback: unknown field
        return ERROR_UNKNOWN;
    }

    qsort(student_sort_cache->sorted_students, student_sort_cache->num_students, sizeof(Student *), cmp_func);
    student_sort_cache->is_valid = 1;
    printf("\n");
    printf("CMS: "COLOR_GREEN "SHOW ALL SORTED SUCCESS" COLOR_RESET "\n");
    printf("Sorted by %s in %s order:\n", field, order);
    printf("\n");
    printf("\n%-4s %-10s %-20s %-25s %-5s\n",
            "No.",
            "ID",
            "Student Name", 
            "Programme", 
            "Mark");
    printf("-----------------------------------------------------------\n");
    for(int i = 0; i < student_table->row_count; i++){
        Student *student = student_sort_cache->sorted_students[i];
        printf("%-4d %-10s %-20s %-25s %-5.1f\n",
            i+1,
            student->ID,
            student->name,
            student->programme,
            student->mark);
    }
    printf("\n");
    return STATUS_OK;

}