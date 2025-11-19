#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "student_table.h"
#include "hash_table.h"
#include "commands.h" // Seriously move the Struct sorted cache to another file please.
#include "commands/show/show_sort_command.h"
#include "utils.h"
#include "constants.h"


int cmp_id_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return strcmp(s1->ID, s2->ID);
}

int cmp_id_desc(const void *a, const void *b) {
    return -cmp_id_asc(a, b);
}

int cmp_name_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return strcmp(s1->name, s2->name);
}

int cmp_name_desc(const void *a, const void *b) {
    return -cmp_name_asc(a, b);
}

int cmp_programme_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return strcmp(s1->programme, s2->programme);
}

int cmp_programme_desc(const void *a, const void *b) {
    return -cmp_programme_asc(a, b);
}

int cmp_mark_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return (s1->mark > s2->mark) - (s1->mark < s2->mark);
}

int cmp_mark_desc(const void *a, const void *b) {
    return -cmp_mark_asc(a, b);
}

int cmp_hours_asc(const void *a, const void *b) {
    Student *s1 = *(Student **)a;
    Student *s2 = *(Student **)b;
    return (s1->study_hours > s2->study_hours) - (s1->study_hours < s2->study_hours);
}

int cmp_hours_desc(const void *a, const void *b) {
    return -cmp_hours_asc(a, b);
}

static int is_valid_field(const char *field){
    const char *valid_fields[] = {
        "ID",
        "NAME",
        "PROGRAMME",
        "MARK",
        "HOURS",
        NULL
    };

    for (int i = 0; valid_fields[i] != NULL; i++){
        if (strcmp(field, valid_fields[i])){
            return 1;
        }
    }
    return 0;
}


StatusCode execute_show_all_sorted(StudentTable *student_table,StudentSortCache *student_sort_cache , const char *field, const char *order){
    
    // First is to check if the field exists in the student_table.
    // ID	Name	Programme	Mark	Hours Spent Studying
    if (is_student_table_null(student_table) || !field || !order ){
        return ERROR_NULL_POINTER;
    }

    if (!is_valid_field(field)){
        return ERROR_INVALID_FORMAT; // maybe add a invalid_field error too?
    }
    // Use cache sorted array if cache sorted array is same as sorted command.
    if(student_sort_cache->is_valid &&
       strcmp(field, student_sort_cache->last_field) == 0 &&
       strcmp(student_sort_cache->last_order, order) == 0 &&
       student_sort_cache->num_students == student_table->row_count ){

        // Using cache sorted array!
        // Make for insert , delete and update i must update the sort cache isvalid flag      
        printf("is this happening rn?\n"); 
        for (int i = 0; i < student_sort_cache->num_students; i++){
            Student *student = student_sort_cache->sorted_students[i];
            printf("%s %s %s %.2f %.2f\n", student->ID, student->name, student->programme, student->mark, student->study_hours);
        }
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
    strcpy(student_sort_cache->last_field, field);
    strcpy(student_sort_cache->last_order, order);

    for (int i = 0; i < student_table->row_count; i++){
        student_sort_cache->sorted_students[i] = &student_table->students[i];
    }

    int (*cmp_func)(const void*, const void*);
    // its sorting time
    if (strcmp(field, "ID") == 0){
        cmp_func = (strcmp(order,"ASC") == 0) ? cmp_id_asc : cmp_id_desc;
    }
    else if (strcmp(field, "Name") == 0) {
    cmp_func = (strcmp(order, "ASC") == 0) ? cmp_name_asc : cmp_name_desc;
    } else if (strcmp(field, "Programme") == 0) {
        cmp_func = (strcmp(order, "ASC") == 0) ? cmp_programme_asc : cmp_programme_desc;
    } else if (strcmp(field, "Mark") == 0) {
        cmp_func = (strcmp(order, "ASC") == 0) ? cmp_mark_asc : cmp_mark_desc;
    } else if (strcmp(field, "Hours Spent Studying") == 0) {
        cmp_func = (strcmp(order, "ASC") == 0) ? cmp_hours_asc : cmp_hours_desc;
    } else {
        // Fallback: unknown field
        return ERROR_UNKNOWN;
    }

    qsort(student_sort_cache->sorted_students, student_sort_cache->num_students, sizeof(Student *), cmp_func);
    student_sort_cache->is_valid = 1;
    for(int i = 0; i < student_table->row_count; i++){
        Student *student = student_sort_cache->sorted_students[i];
        printf("%s %s %s %.2f %.2f\n" ,student->ID, student->name, student->programme, student->mark, student->study_hours);
    }
    return STATUS_OK;

}