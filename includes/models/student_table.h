/**
 * @file student_table.h
 * @brief Definitions of Student data structures and management functions.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file contains the primary data models for the application, including the
 * Student struct, the dynamic StudentTable container, and structures for 
 * statistics, caching, and update parameters.
 */

#ifndef STUDENT_TABLE_H
#define STUDENT_TABLE_H
#include "constants.h"

/**
 * @brief Represents a single student record in the database.
 */
typedef struct Student {
    char ID[MAX_ID_LENGTH];               /**< Unique primary key. Cannot be empty. */
    char name[MAX_NAME_LENGTH];           /**< Full name of the student. */
    char programme[MAX_PROGRAMME_LENGTH]; /**< Enrolled degree programme. */
    float mark;                           /**< Grade value. Must be between 0.0 and 100.0. */
} Student;


/**
 * @brief A dynamic array container for Student records.
 * * Manages memory allocation manually to allow the table to grow as needed.
 */
typedef struct StudentTable{
    int row_count;      /**< The current number of students stored in the array. */
    int capacity;       /**< The total allocated size (number of slots) of the array. */
    Student* students;  /**< Pointer to the heap-allocated array of Student structs. */
} StudentTable;

/**
 * @brief Summary statistics about the students in the table.
 * * Used by the SHOW SUMMARY command.
 */
typedef struct StudentSummary{
    float average_student_mark;  /**< The arithmetic mean of all student marks. */
    Student highest_student;     /**< A copy of the student record with the highest mark. */
    Student lowest_student;      /**< A copy of the student record with the lowest mark. */
    int highest_count;           /**< Number of students tied for the highest mark. */
    int lowest_count;            /**< Number of students tied for the lowest mark. */
} StudentSummary;

/**
 * @brief Detailed statistics about student marks.
 * * Used by the SHOW STATISTICS command.
 */
typedef struct StudentStatistics{
    float median_mark;          /**< The middle value separating the higher half from the lower half. */
    double variance;            /**< A measure of how far a set of numbers is spread out from their average. */
    double standard_deviation;  /**< Square root of the variance. */
    
    // Mode Logic (Range-based)
    int mode_range_count;       /**< The number of students in the most populated mark range (bin). */
    float mode_range_start;     /**< The start value of the mode range (e.g., 70.0). */
    float mode_range_end;       /**< The end value of the mode range (e.g., 79.9). */
    
    int has_statistics;         /**< Flag: 1 if statistics were successfully calculated, 0 otherwise. */
    int histogram_bins[10];     /**< Array storing frequency counts for each 10-mark interval (0-9, 10-19, etc). */
} StudentStatistics;

/**
 * @brief Parameters for updating a student's information.
 * * Each field has an associated flag to indicate if it should be updated.
 * * This allows partial updates (e.g., updating Name without changing the Mark).
 */
typedef struct UpdateStudentParams {
    char ID[MAX_ID_LENGTH];         /**< ID of the student to identify the record (Required). */

    char name[MAX_NAME_LENGTH];           /**< New name value. */
    int update_name_flag;                 /**< Flag: 1 if name should be updated. */

    char programme[MAX_PROGRAMME_LENGTH]; /**< New programme value. */
    int update_programme_flag;            /**< Flag: 1 if programme should be updated. */

    float mark;                           /**< New mark value. */
    int update_mark_flag;                 /**< Flag: 1 if mark should be updated. */

} UpdateStudentParams;

/**
 * @brief Cache structure for storing sorted student lists.
 * * Used to optimize repeated sort queries on the same field/order.
 * * Must be invalidated (is_valid = 0) whenever the main StudentTable changes.
 */
typedef struct StudentSortCache {

    char last_field[32];          /**< The field used for the last sort (e.g., "ID", "Mark"). */
    char last_order[5];           /**< The order used for the last sort ("ASC" or "DESC"). */
    Student **sorted_students;    /**< Array of pointers to Students, sorted according to criteria. */
    int num_students;             /**< Number of elements in the sorted cache. */
    int is_valid;                 /**< Validity Flag: 1 if cache is fresh, 0 if data has changed. */

} StudentSortCache;

// Function Prototypes

/**
 * @brief Initializes the StudentTable with default capacity.
 * * Allocates memory for the internal student array and sets row_count to 0.
 * * @param student_table Pointer to the StudentTable to initialize.
 * @return 0 on success, 1 on malloc failure.
 */
int init_student_table(StudentTable *student_table);


/**
 * @brief Adds a new student to the StudentTable.
 * * Checks if the current array is full. If so, it doubles the capacity (GROWTH_FACTOR)
 * * before adding the new student.
 * * @param student_table Pointer to the StudentTable.
 * * @param new_student The Student record to add.
 * @return 0 on success, 1 on failure (e.g., realloc failure).
 */
int add_student_to_student_table(StudentTable *student_table, Student new_student);


/**
 * @brief Frees all memory associated with the StudentTable.
 * * Releases the dynamic array allocated for students.
 * * @param student_table Pointer to the StudentTable to free.
 */
void free_student_table(StudentTable *student_table);




#endif