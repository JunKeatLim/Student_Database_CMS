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




// Insert helper functions
static void get_user_input(char *buffer, int length) {
    
    fgets(buffer, length, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

static bool validate_insert_input(const StudentTable *student_table, const HashTable *student_hash_table){

    if (!student_table || !student_hash_table){
        printf("CMS: Invalid parameters for insert operation.\n");
        return false;
    }

    return true;
}

static void shift_student_and_update_index(StudentTable *student_table, HashTable *student_hash_table, int student_index){

    int last_index = student_table->row_count-1;
    Student *shifted_student = &student_table->students[last_index];

    student_table->students[student_index] = *shifted_student;

    update_hashtable(student_hash_table, shifted_student->ID, student_index);

}

static StatusCode delete_student_record(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID, int student_index){



    if (student_index != student_table->row_count - 1){
        shift_student_and_update_index(student_table, student_hash_table, student_index);
    }

    student_table->row_count--;
    delete_student_from_hashtable(student_ID,student_hash_table);

    return STATUS_OK;

}



// SHOW command Helper functions
static StatusCode calculate_average_marks_of_students(StudentTable *student_table, float *average){

    for (int i = 0; i < student_table->row_count; i++){

        *average += student_table->students[i].mark;

    }

    return *average / student_table->row_count;

}


static StatusCode calculate_highest_and_lowest_mark_of_students(StudentTable *student_table, int *high_idx, int *low_idx, StudentSummary *student_summary){


    float max_mark = student_table->students[0].mark;
    float min_mark = student_table->students[0].mark;

    int min_count = 1;
    int max_count = 1;

    *high_idx = 0;
    *low_idx = 0;

    for (int i = 0; i < student_table->row_count; i++){

        float current_mark = student_table->students[i].mark;


        if (current_mark > max_mark){
            max_mark = current_mark;
            max_count = 1;
            *high_idx = i;

        }
        else if (max_mark == current_mark){
            max_count++;
        }

        if (current_mark < min_mark){
            min_mark = current_mark;
            min_count = 1;
            *low_idx = i;
        }
        else if (min_mark == current_mark){
            min_count++;
        }
    }

    student_summary->highest_count = max_count;
    student_summary->lowest_count = min_count;

    return STATUS_OK;
}

static StatusCode show_student_summary(StudentTable *student_table, StudentSummary *student_summary){

    if (student_table == NULL || student_summary == NULL){
        return ERROR_NULL_POINTER;
    }

    // Database layer
    float calculated_average_marks = 0.0;
    StatusCode status = calculate_average_marks_of_students(student_table, &calculated_average_marks);

    student_summary->average_student_mark = calculated_average_marks;

    int high_idx;
    int low_idx;
    status = calculate_highest_and_lowest_mark_of_students(student_table, &high_idx, &low_idx, student_summary);
    if (status != STATUS_OK){
        return status;
    }

    student_summary->highest_student = student_table->students[high_idx];
    student_summary->lowest_student = student_table->students[low_idx];
    
    return STATUS_OK;

}

static StatusCode display_all_students(StudentTable *student_table)
{

    if (student_table == NULL){
        return ERROR_NULL_POINTER;
    }

    if(is_student_table_empty(student_table)){
        printf("CMS: "COLOR_YELLOW"Student Table is currently empty."COLOR_RESET"\n");
        return STATUS_OK;
    }
    printf("\n%-4s %-10s %-20s %-25s %-5s %-5s\n",
            "No.",
            "ID",
            "Student Name", 
            "Programme", 
            "Mark",
            "Hours Spent Studying");

    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < student_table->row_count; i++) 
    {
        printf("%-4d %-10s %-20s %-25s %-5.1f %-5.1f\n",
            i+1,
            student_table->students[i].ID,
            student_table->students[i].name,
            student_table->students[i].programme,
            student_table->students[i].mark,
            student_table->students[i].study_hours);
    }
    printf("-------------------------------------------------------------------\n");

    return STATUS_OK;
}

// helper function to compare 2 float values


StatusCode calculate_advanced_statistics(StudentTable *student_table, StudentStatistics *stats){

    int n = student_table->row_count;
    if (n < 2 ){
        stats->has_statistics = 0; // Not enough data as lesser than 2 students hence will return false and not calculate
        return ERROR_NOT_ENOUGH_DATA;
    }
    stats->has_statistics = 1; // Data is valid hence statistics can be calculated

    // initialize fields to zero 
    double sum = 0.0;
    double sum_diff_squared = 0.0;
    double mean = 0.0;
    
    // calculate mean
    for (int i = 0; i < n; i++){
        sum += student_table->students[i].mark;
    }
    mean = sum / n;

    // calculate variance and standard deviation
    for (int i = 0; i < n; i++){
        double diff = student_table->students[i].mark - mean;
        sum_diff_squared += diff * diff;
    }
    stats->variance = sum_diff_squared / n;
    stats->standard_deviation = sqrt(stats->variance);

    // calculate median
    float *marks_array = malloc(n * sizeof(float));

    if (marks_array == NULL){
        stats->has_statistics = 0; // same as above, unable to calculate
        return ERROR_MALLOC_FAILED;
    }

    for (int i = 0; i < n; i++){
        marks_array[i] = student_table->students[i].mark;
    }
    qsort(marks_array, n, sizeof(float), compare_floats); // quicksort in ascending order so we can find median

    if (n % 2 == 0){
        stats->median_mark = (marks_array[n / 2 - 1] + marks_array[n / 2]) / 2.0;
    }
    else{
        stats->median_mark = marks_array[n / 2];
    }
    
    // calculate mode using range method
    int range[10] = {0}; // 10 bins for score ranges incremented by 10 0-9, 10-19, ..., 90-100
    for (int i = 0; i < n; i++){
        int range_index = (int)(marks_array[i] / 10);
        if (range_index > 9) range_index = 9; // cap to last range for marks of 100
        if (range_index < 0) range_index = 0; // cap to first range for marks below 0
        range[range_index]++;
        }
    
    // find mode range
    int max_count = 0;
    int mode_index = 0;
    for (int i = 0; i < 10; i++){
        if (range[i] > max_count){
            max_count = range[i];
            mode_index = i;
        }
    }

    stats->mode_range_count = max_count;
    stats->mode_range_start = mode_index * 10.0;
    stats->mode_range_end = (mode_index == 9) ? 100.0 : (mode_index * 10 + 9); // last range ends at 100

    // correlation coefficient calculation
    double sumX = 0.0; // sum of study hours
    double sumY = 0.0; // sum of marks
    double sumXY = 0.0; // sum of product of study hours and marks
    double sumX2 = 0.0; // sum of squares of study hours
    double sumY2 = 0.0; // sum of squares of marks
    for (int i = 0; i < n; i++){
        double x = student_table->students[i].study_hours;
        double y = student_table->students[i].mark;
        sumX += x;
        sumY += y;
        sumXY += x * y;
        sumX2 += x * x;
        sumY2 += y * y;
    }

    double numerator = n * sumXY - sumX * sumY;
    double denominator1 = (n * sumX2 - sumX * sumX);
    double denominator2 = (n * sumY2 - sumY * sumY);
    if (denominator1 <= 0 || denominator2 <= 0){
        stats->has_correlation = 0; // invalid correlation due to zero variance
        stats->correlation_coefficient = 0.0;
    }
    else{
        double denominator = sqrt(denominator1 * denominator2);
        stats->correlation_coefficient = numerator / denominator;
        stats->has_correlation = 1; // valid correlation calculated
    }


    free(marks_array);

    return STATUS_OK;
}


// contains the data structures for the database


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





// Update helper functions

static bool validate_update_params(const UpdateStudentParams *params){

    if (params->update_mark_flag && (params->mark < 0.0 || params->mark > 100.0)){

        printf("CMS: Mark must be between 0 and 100.\n");
        return false;

    }

    if (params->update_study_hours_flag && params->study_hours < 0){
        printf("CMS: Study hours cannot be negative.\n");
        return false;
    }

    if (params->update_name_flag && strlen(params->name) == 0){
        printf("CMS: Name cannot be empty.\n");
        return false;
    }

    return true;


}


static void apply_student_updates(Student *student, UpdateStudentParams *update_params){

    if (update_params->update_name_flag) {

        strncpy(student->name, update_params->name, MAX_NAME_LENGTH);
        student->name[MAX_NAME_LENGTH - 1] = '\0';
    }

    if (update_params->update_programme_flag) {
            
        strncpy(student->programme, update_params->programme, MAX_PROGRAMME_LENGTH);
        student->programme[MAX_PROGRAMME_LENGTH - 1] = '\0';
    }

    if (update_params->update_mark_flag) {
            
        student->mark = update_params->mark;
    }

    if (update_params->update_study_hours_flag) {
            
        student->study_hours = update_params->study_hours;
    }

}

// Put this somewhere else plz // COmplete this tomorrow first thing // This is a delete helper function
static bool get_user_confirmation(char *response){

    if (fgets(response,sizeof(response),stdin) == NULL){
        printf("CMS: Error reading input.\n");
        return false;
    }

    response[strcspn(response, "\n")] = '\0';


    if (strcmp(response, "Y") == 0 || strcmp(response, "y") == 0){
        return true;
    }
    else if (strcmp(response, "N") == 0 || strcmp(response, "n") == 0){
        return false;
    }

    printf("CMS: Invalid input. Please type Y or N.\n");
    return false;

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
// THERE IS A BUG WITH SORTING WITH HOURS.
// Write comparator functions here first before shifting it somewhere else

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

// All DB Function wrappers are below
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

StatusCode execute_show_student_summary(StudentTable *student_table){

    if(is_student_table_null(student_table)){
        return ERROR_NULL_POINTER;
    }

    if(is_student_table_empty(student_table)){
        printf("CMS: "COLOR_YELLOW"Student Table is currently empty."COLOR_RESET"\n");
        return STATUS_OK;
    }

    StudentSummary student_summary = {0};

    StatusCode status = show_student_summary(student_table, &student_summary);
    if (status != STATUS_OK){
        return status;
    }

    printf("CMS: "COLOR_GREEN "SHOW SUMMARY SUCCESS" COLOR_RESET "\n");
    printf("Total number of students currently: %d\n", student_table->row_count);
    printf("Average mark of students: %.2f\n", student_summary.average_student_mark);
    print_mark_info("Highest mark",&student_summary.highest_student,student_summary.highest_count);
    print_mark_info("Lowest mark",&student_summary.lowest_student,student_summary.lowest_count);

    return STATUS_OK;
}

StatusCode execute_advanced_statistics(StudentTable *student_table){
    StudentStatistics stats = {0};
    StatusCode status = calculate_advanced_statistics(student_table, &stats);
    printf("Total number of students: %d\n", student_table->row_count);
    if (status != STATUS_OK){
        return status;
    }

    printf("\nCMS: "COLOR_GREEN "ADVANCED STATISTICS" COLOR_RESET "\n");
    printf("Median mark: %.2f\n", stats.median_mark);
    printf("Variance: %.2f\n", stats.variance);
    printf("Standard deviation: %.2f\n", stats.standard_deviation);
    printf("Mode: %.2f - %.2f (Amount of students: %d)\n", stats.mode_range_start, stats.mode_range_end, stats.mode_range_count);
    printf("\n--- Correlation Analysis (Mark vs. Study Hours) ---\n");
    if (stats.has_correlation == 1) {
        double r = stats.correlation_coefficient;
        printf("Pearson Correlation (r): \t%.4f\n", r);
        if (r > 0.7) {
            printf("Strong positive correlation.\n");
        } else if (r > 0.3) {
            printf("Moderate positive correlation.\n");
        } else if (r > -0.3) {
            printf("Weak or no correlation.\n");
        } else if (r > -0.7) {
            printf("Moderate negative correlation.\n");
        } else {
            printf("Strong negative correlation.\n");
        }
    } 
    else {
        printf("Correlation could not be calculated (data may be constant).\n");
    }
    return STATUS_OK;
}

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

StatusCode execute_show_all_students(StudentTable *student_table){
    

    StatusCode status = display_all_students(student_table);
    return status;

}

StatusCode execute_query_command(StudentTable *student_table, HashTable *hash_table, const char *student_ID){


    if (is_student_table_null(student_table) || is_hash_table_null(hash_table)){
        return ERROR_NULL_POINTER;
    }

    if (student_ID == NULL || strlen(student_ID) == 0 ){
        printf("CMS: Missing student ID for QUERY command.\n");
        return ERROR_MISSING_ARGUMENTS;
    }

    // Use hash map to get student
    int index_of_student = query_student_from_hashmap(student_ID, hash_table);
    if (index_of_student == -1){
        printf("CMS: The record with ID=%s does not exist\n", student_ID);
        return ERROR_STUDENT_NOT_FOUND;
    }
    Student *queried_student = &student_table->students[index_of_student];

    printf("CMS: The record with ID=%s is found in the data table\n", student_ID);
    printf("%-10s %-20s %-25s %-8s %-12s\n", "ID", "Name", "Programme", "Mark", "Study Hours");
    printf("%-10s %-20s %-25s %-8.2f %-12.2f\n", 
       queried_student->ID, 
       queried_student->name, 
       queried_student->programme, 
       queried_student->mark, 
       queried_student->study_hours);

    return STATUS_OK;
}

StatusCode execute_update_student_command(StudentTable *student_table, HashTable *student_hash_table, UpdateStudentParams *update_params){

    // UPDATE ID=2301234 Name="Joe mama" Programme="Drop out" Mark=69.6 Study_hours=12.5
    // Need to update the update parser to do stuff like the  above

    if(!validate_update_params(update_params)){
        return ERROR_INVALID_FORMAT;
    }

    int student_being_updated_index = query_student_from_hashmap(update_params->ID, student_hash_table);

    if (student_being_updated_index == -1){
        return ERROR_STUDENT_NOT_FOUND;
    }

    Student *student = &student_table->students[student_being_updated_index]; // To not confuse myself this basically means an pointer address of the student so that i can modify it directly without creating a copy
    apply_student_updates(student,update_params);
    
    return STATUS_OK;
}

StatusCode execute_delete_command(StudentTable *student_table, HashTable *student_hash_table, const char *student_ID){

    
    if (is_hash_table_null(student_hash_table) || is_student_table_null(student_table) || !student_ID || strlen(student_ID) == 0 ){
        return ERROR_NULL_POINTER;
    }

    int student_index = query_student_from_hashmap(student_ID, student_hash_table);
    if (student_index < 0) {
        printf("CMS: The record with ID=%s does not exist\n",student_ID);
        return ERROR_STUDENT_NOT_FOUND;
    }

    printf("CMS: Are you sure you want to delete record with ID=%s? Type \"Y\" to Confirm or type \"N\" to cancel.\n", student_ID);
    char response[10];
    if (!get_user_confirmation(response)){
        printf("CMS: "COLOR_YELLOW "Delete operation cancelled.\n" COLOR_RESET);
        return STATUS_OK; // Success because user cancelled the delete operation.
    }

    delete_student_record(student_table, student_hash_table, student_ID, student_index);
    printf("CMS: "COLOR_GREEN "Student %s deleted successfully.\n" COLOR_RESET, student_ID);
    return STATUS_OK;
};

StatusCode execute_insert_command(StudentTable *student_table, HashTable *student_hash_table, const Student *new_student){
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

    return STATUS_OK;
}
