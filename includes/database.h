#include "constants.h"
#ifndef DATABASE_H
#define DATABASE_H
#include <stdint.h>

typedef struct DatabaseMetaData {
    char name_of_database[20]; // data should be P5_1-CMS.txt // For the CLI name
    char name_of_team[20]; // data should be P5_1 // The User name.
} DatabaseMetaData;
// name of team will be p5_1.
// name of database will be used as a constant for file IO and for the CLI.

typedef struct Student{
    char ID[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    char programme[MAX_PROGRAMME_LENGTH];
    float mark;
    float study_hours;
} Student;

typedef struct StudentTable{
    int row_count;
    int capacity; // Size of the allocated array
    Student* students;
} StudentTable;

typedef struct StudentSummary{
    float average_student_mark;
    Student highest_student;
    Student lowest_student;
    int highest_count;
    int lowest_count;
} StudentSummary;

typedef struct StudentStatistics{
    float median_mark;
    double variance;
    double standard_deviation;
    // Mode will be done with 3 fields
    float mode_range_count;
    float mode_range_start;
    float mode_range_end;
    int has_statistics; // To indicate if statistics are valid before printing
    // More fields can be added for correlation analysis, histograms, etc.
} StudentStatistics;


typedef struct UpdateStudentParams {
    char ID[MAX_ID_LENGTH];  // ID of the student to update (always needed)

    // Fields that may be updated
    // Change flags to 1 if its going to be updated
    char name[MAX_NAME_LENGTH];
    int update_name_flag;         

    char programme[MAX_PROGRAMME_LENGTH];
    int update_programme_flag;     

    float mark;
    int update_mark_flag;          

    float study_hours;
    int update_study_hours_flag;   
} UpdateStudentParams;

// Advanced data structures to implement if i have the time

// Hashmap for look ups
// Binary search tree for sorting and ranges

// Hash Table section

typedef struct HashEntry {
    char ID[MAX_ID_LENGTH];   // Student ID
    int value;  // Array Index in StudentTable
    struct HashEntry* next;   // For collision chaining
}HashEntry;

typedef struct HashTable{
    HashEntry **hash_entries_buckets;
    int size; // Size of the hashtable
    int count; // Number of elements(students) in the hashtable
    int prime_index; // Index into PRIME_SIZES for dynamic resizing
}HashTable;

typedef struct CLI_Context CLI_Context;


int init_hash_table(HashTable *hash_table);

void free_hash_table(HashTable *hash_table);

#define FNV_PRIME 2166136261U
#define FNV_OFFSET 16777619U


uint32_t hash_function_fnv1a(const char *student_id);

int insert_student_into_hashentry(char *student_ID, int student_index, HashTable *student_hash_table);

int delete_student_from_hashtable(const char *student_ID, HashTable *student_hash_table);

void resize_hashtable(HashTable *hash_table);

int query_student_from_hashmap(const char *student_ID, HashTable *student_hash_table);

int update_hashtable(HashTable *hash_table, const char *student_ID, int new_index);

// End of hashtable section
// FYI we probably need to consider what if there are multiple students with the same highest mark.

// Initialization of data structures
int init_student_table(StudentTable *student_table);


//Free allocated memory.
void free_student_table(StudentTable *student_table);

// Add
int add_student_to_student_table(StudentTable *student_table, Student new_student);

// advanced statistics functions
StudentStatistics calculate_advanced_statistics(StudentTable *student_table);





StudentSummary show_database_summary(StudentTable *student_table);

void display_all_students(StudentTable *student_table);

void update_student_record(Student *updateStudent, HashTable *student_hashtable);

void delete_student_record(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID);



#endif