#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include <math.h>

// Declare constants for hashmap use
static const int PRIME_SIZES[] = {11, 23, 47, 97, 197, 397, 797, 1597};
static const int PRIME_SIZES_COUNT = 8;


static float calculate_average_marks_of_students(StudentTable *student_table){

    // Error validate this please
    float avg_student_mark = 0.0;

    for (int i = 0; i < student_table->row_count; i++){

        avg_student_mark += student_table->students[i].mark;

    }

    return avg_student_mark / student_table->row_count;

}


static void calculate_highest_and_lowest_mark_of_students(StudentTable *student_table, int *high_idx, int *low_idx, StudentSummary *student_summary){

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
}

// helper function to compare 2 float values
static int compare_floats(const void *a, const void *b){
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}

StudentStatistics calculate_advanced_statistics(StudentTable *student_table){
    StudentStatistics stats = {0};
    int n = student_table->row_count;
    if (n < 2 ){
        stats.has_statistics = 0; // Not enough data as lesser than 2 students hence will return false and not calculate
        return stats;
    }
    stats.has_statistics = 1; // Data is valid hence statistics can be calculated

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
    stats.variance = sum_diff_squared / n;
    stats.standard_deviation = sqrt(stats.variance);

    // calculate median
    float *marks_array = malloc(n * sizeof(float));

    if (marks_array == NULL){
        perror("malloc failed for marks array in advanced statistics");
        stats.has_statistics = 0; // same as above, unable to calculate
        return stats;
    }

    for (int i = 0; i < n; i++){
        marks_array[i] = student_table->students[i].mark;
    }
    qsort(marks_array, n, sizeof(float), compare_floats); // quicksort in ascending order so we can find median

    if (n % 2 == 0){
        stats.median_mark = (marks_array[n / 2 - 1] + marks_array[n / 2]) / 2.0;
    }
    else{
        stats.median_mark = marks_array[n / 2];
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

    stats.mode_range_count = max_count;
    stats.mode_range_start = mode_index * 10.0;
    stats.mode_range_end = (mode_index == 9) ? 100.0 : (mode_index * 10 + 9); // last range ends at 100

    free(marks_array);

    return stats;
}


// contains the data structures for the database

// Initialization of data structures
int init_student_table(StudentTable *student_table){


    student_table->row_count = 0;
    student_table->capacity = 10;
    student_table->students = malloc(student_table->capacity * sizeof(Student));

    if (!student_table->students){
        perror("malloc failed for students array in student table");
        return 1;
    }

   return 0;

}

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


// Free memory
void free_student_table(StudentTable *student_table){

    if (!student_table) return;
    free(student_table->students);

}





StudentSummary show_database_summary(StudentTable *student_table){

    

    StudentSummary student_summary = {0};
    

    // Database layer
    student_summary.average_student_mark = calculate_average_marks_of_students(student_table);
    int high_idx;
    int low_idx;
    calculate_highest_and_lowest_mark_of_students(student_table, &high_idx, &low_idx, &student_summary);
    student_summary.highest_student = student_table->students[high_idx];
    student_summary.lowest_student = student_table->students[low_idx];
    
    // if (calculate_average_marks_of_students(student_table, &average_mark)){
    //     printf("Error in calculate average mark of students");
    // }


    //printf("Average mark of students is %.2f.\n", &average_mark);

    return student_summary;

}


uint32_t hash_function_fnv1a(char *student_id){
    uint32_t hash_value = FNV_OFFSET;
    while(*student_id){
        hash_value ^= (unsigned char)(*student_id++); // XOR operation
        hash_value *= FNV_PRIME;
    }

    return hash_value;

}

// HashTable* init_hash_table(int size){

//     HashTable* student_hash_table = malloc(sizeof(HashTable));
//     student_hash_table->size = size;
//     student_hash_table->count = 0;
//     student_hash_table->hash_entries_buckets = calloc(size, sizeof(HashEntry*));
//     student_hash_table->prime_index = 0;

//     return student_hash_table;

// }

int init_hash_table(HashTable *student_hash_table){


    student_hash_table->count = 0;
    student_hash_table->prime_index = 0;
    student_hash_table->size = PRIME_SIZES[0];
    student_hash_table->hash_entries_buckets = calloc(student_hash_table->size, sizeof(HashEntry*));
    if (!student_hash_table->hash_entries_buckets){
        perror("Failed to allocate buckets for hash table ( init hash table func )");
        return 1;
    }

    return 0;

}

void free_hash_table(HashTable *hash_table){

    if (!hash_table || !hash_table->hash_entries_buckets) return;

    // Loop through the linkedlist and free each node then free hash_table array
    for (int i = 0; i < hash_table->size; i++){
        HashEntry *entry = hash_table->hash_entries_buckets[i];
        
        while (entry){
            HashEntry *next = entry->next;
            free(entry);
            entry = next;
        }
    }

    free(hash_table->hash_entries_buckets);
}
// Comments to explain what this function does so that i dont get lost anymore
// This function resizes the hash table to a larger prime number when needed.
// 1. Check if the hash_table has reached the maximum prime index in PRIME_SIZES.
//    If yes, we cannot resize further and return.
// 2. Increment the hash_table's prime_index to point to the next prime number.
// 3. Set new_size to the prime number at the updated prime_index.
// 4. Allocate a new array of hash entry pointers (buckets) of size new_size using calloc.
//    - calloc initializes all elements to NULL, which represents empty buckets.
//    - If allocation fails, print an error and return.
// 5. Loop through all existing buckets in the old hash table (from index 0 to old size - 1):
//    a. For each bucket, get the head of the linked list (entry pointer).
//    b. Traverse the linked list using a while loop, because each bucket may contain multiple entries (chained due to collisions).
//       i. Save the next node in a temporary pointer 'next' so we don't lose the rest of the list when re-linking.
//       ii. entry->next = new_buckets[index] links the current node to the existing list in the new bucket so that when you set 
//       new_buckets[index] = entry, the current node becomes the new head of that linked list.   
//       iii. Compute the new hash index for the current entry based on the new table size.
//       iv. Insert the current entry at the head of the corresponding bucket in the new bucket array.
//       V. Move to the next node using the saved 'next' pointer.
// 6. After all entries are rehashed and linked into the new bucket array:
//    - Free the old bucket array (but NOT the entries themselves, since they are reused).
//    - Update hash_table->hash_entries_buckets to point to the new array.
//    - Update hash_table->size to the new_size.


void resize_hashtable(HashTable *hash_table){
    
    if(hash_table->prime_index + 1 >= PRIME_SIZES_COUNT){
        // Reached max limit for hash table size
        return;
    }

    int new_prime_index = hash_table->prime_index + 1;
    int new_size = PRIME_SIZES[new_prime_index];

    HashEntry **new_buckets = calloc(new_size, sizeof(HashEntry *));
    if (!new_buckets){
        perror("Failed to allocate new buckets for hash table resize");
        return;
    }
    
    int hash_table_old_size = hash_table->size;

    // Rehash all existing entries into the new bucket array
    for (int i = 0; i < hash_table_old_size; i++){
        HashEntry *entry = hash_table->hash_entries_buckets[i];
        while(entry){
            HashEntry *next = entry->next; 

            // Compute new bucket index
            uint32_t hash_value = hash_function_fnv1a(entry->ID);
            int new_index = hash_value % new_size;

            // Insert at the head of new bucket
            entry->next = new_buckets[new_index];
            new_buckets[new_index] = entry;


            entry = next;
        }
    }

    free(hash_table->hash_entries_buckets);

    // update the hash table after resizing
    hash_table->prime_index = new_prime_index;
    hash_table->hash_entries_buckets = new_buckets;
    hash_table->size = new_size;
    
}


int insert_student_into_hashentry(char *student_ID, int student_index, HashTable *student_hash_table){


    uint32_t raw_hash = hash_function_fnv1a(student_ID);
    int bucket_index = raw_hash % student_hash_table->size;

    // Check hash entries to see if there is existing key in the linkedlist ( avoid duplicates! )
    HashEntry *entry = student_hash_table->hash_entries_buckets[bucket_index];
    while (entry){
        if (strcmp(entry->ID, student_ID) == 0){
            // Key already exists
            return 1;
        }

        entry = entry->next;
    }

    // Check load factor to see if resize is needed
    
    if ((double)(student_hash_table->count + 1) / student_hash_table->size > 0.75){
        resize_hashtable(student_hash_table);
        printf("Resized happened");
        raw_hash = hash_function_fnv1a(student_ID);
        bucket_index = raw_hash % student_hash_table->size;
    }

    // New hash entry
    HashEntry *new_hash_entry = calloc(1, sizeof(HashEntry));
    if (!new_hash_entry){
        perror("Error with malloc , allocating memory to new hash entry");
        return 2; // Memory allocation failure. Time to assign constants for errors
    }
    strncpy(new_hash_entry->ID, student_ID, sizeof(new_hash_entry->ID) - 1);
    new_hash_entry->ID[sizeof(new_hash_entry->ID) - 1] = '\0';

    new_hash_entry->value = student_index;


    // insert to the hash table
    new_hash_entry->next = student_hash_table->hash_entries_buckets[bucket_index];
    student_hash_table->hash_entries_buckets[bucket_index] = new_hash_entry;

    student_hash_table->count++;
    printf("\n\nThe ID inserted and index in hashmap is %s and %d\n",student_ID,bucket_index);
    printf("Successfully inserted\n");

    return 0;
}


int delete_student_from_hashtable(char *student_ID, HashTable *student_hash_table){

    int bucket_index = hash_function_fnv1a(student_ID) % student_hash_table->size;

    HashEntry *current_hash_entry = student_hash_table->hash_entries_buckets[bucket_index];
    HashEntry *prev = NULL;
    // Uses two pointers. One for current hashentry and the other for the previous NODE if any of current hash entry
    while (current_hash_entry != NULL){
        if (strcmp(current_hash_entry->ID, student_ID) == 0){

            // delete
            if (prev == NULL){
                // This executes when the entry is at the head of the node. There is no previous node
                student_hash_table->hash_entries_buckets[bucket_index] = current_hash_entry->next;

            }
            else{
                prev->next = current_hash_entry->next;
            }
            
            free(current_hash_entry);
            student_hash_table->count--;
            return 0;
        }

        prev = current_hash_entry;
        current_hash_entry = current_hash_entry->next;
            
    }

    return 1; // not found
}



int query_student_from_hashmap(char *student_ID, HashTable *student_hash_table){

    uint32_t raw_hash = hash_function_fnv1a(student_ID);
    int bucket_index = raw_hash % student_hash_table->size;
    HashEntry *entry = student_hash_table->hash_entries_buckets[bucket_index];
    printf("\n\nBucket INDEX: %d\n", bucket_index);

    while (entry){
        if (strcmp(entry->ID, student_ID) == 0){
            
            printf("This prints out the value of the array index in student array: %d\n",entry->value);
            return 1;
        }
        entry = entry->next;
    }
    return -1; // Not found;

}

void display_all_students(StudentTable *student_table)
{
    printf("\n%-4s %-10s %-20s %-25s %-5s\n",
            "No.",
            "ID",
            "Student Name", 
            "Programme", 
            "Mark");

    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < student_table->row_count; i++) 
    {
        printf("%-4d %-10s %-20s %-25s %-5.1f\n",
            i+1,
            student_table->students[i].ID,
            student_table->students[i].name,
            student_table->students[i].programme,
            student_table->students[i].mark);
    }
}

void update_student_record(Student *updateStudent, HashTable *student_hash_table)
{
    _Bool change_run = 1;
    while (change_run)
    {
        char temp_id[256];
        printf("\nChange ID to (press Enter to keep current): ");
        fgets(temp_id, sizeof(temp_id), stdin);
        temp_id[strcspn(temp_id, "\n")] = '\0';
        if (strlen(temp_id) == 0)
        {
            printf("test1\n");
            break;
        }
        else
        {   
            printf("test2\n");
            strcpy(updateStudent->ID, temp_id);
            change_run = 0;
        }
    }
    change_run = 1;
    while (change_run)
    {
        char temp_name[256];
        printf("\nChange Name to (press Enter to keep current): ");
        fgets(temp_name, sizeof(temp_name), stdin);
        temp_name[strcspn(temp_name, "\n")] = '\0';
        if (strlen(temp_name) == 0)
        {
            printf("test3\n");
            break;
        }
        else
        {   
            printf("test4\n");
            strcpy(updateStudent->name, temp_name);
            change_run = 0;
        }
    }
    change_run = 1;
    while (change_run)
    {
        char temp_programme[256];
        printf("\nChange Programme to (press Enter to keep current): ");
        fgets(temp_programme, sizeof(temp_programme), stdin);
        temp_programme[strcspn(temp_programme, "\n")] = '\0';
        if (strlen(temp_programme) == 0)
        {
            printf("test5\n");
            break;
        }
        else
        {   
            printf("test6\n");
            strcpy(updateStudent->programme, temp_programme);
            change_run = 0;
        }
    }
    change_run = 1;
    while (change_run)
    {
        char temp_marks[256];
        printf("\nChange Marks to (press Enter to keep current): ");
        fgets(temp_marks, sizeof(temp_marks), stdin);
        temp_marks[strcspn(temp_marks, "\n")] = '\0';
        if (strlen(temp_marks) == 0)
        {
            printf("test7\n");
            break;
        }
        else
        {   
            printf("test8\n");
            updateStudent->mark = strtof(temp_marks, NULL);
            change_run = 0;
        }
    }
    printf("\n%s's details\n", updateStudent->name);
                    printf("%-10s %-20s %-25s %-5.1f\n",
                        updateStudent->ID,
                        updateStudent->name,
                        updateStudent->programme,
                        updateStudent->mark);
}

void delete_student_record(StudentTable *student_table, int* option)
{
    for (int i = *option-1; i < student_table->row_count - 1; i++) {
        student_table->students[i] = student_table->students[i + 1];
    }
    student_table->row_count--;
    printf("Delete successful\n");
}

