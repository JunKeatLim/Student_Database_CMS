/**
 * @file hash_table.c
 * @brief Implementation of the Hash Table logic.
 * @author P5-1 Team
 * @date 2025-11-23
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "models/hash_table.h"


// Pre-defined prime numbers for hash table sizes to reduce collisions.
static const int PRIME_SIZES[] = {11, 23, 47, 97, 197, 397, 797, 1597, 3203, 6421, 12853, 25717, 51437, 102877, 205759, 411527, 823117, 1646237};
static const int PRIME_SIZES_COUNT = 8;


uint32_t hash_function_fnv1a(const char *student_id){
    uint32_t hash_value = FNV_OFFSET;
    while(*student_id){
        hash_value ^= (unsigned char)(*student_id++); // XOR operation
        hash_value *= FNV_PRIME;
    }

    return hash_value;

}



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


/**
 * @brief Resizes the hash table to the next larger prime number.
 * * 1. Checks if a larger prime is available.
 * 2. Allocates a new bucket array.
 * 3. Rehashes every existing entry into the new array.
 * 4. Frees the old bucket array (but keeps the entry nodes).
 * * @param hash_table The table to resize.
 */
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


int insert_student_into_hashentry(const char *student_ID, int student_index, HashTable *student_hash_table){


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
        //printf("Resized happened");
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
    //printf("The ID inserted and index in hashmap is ID=%s and HashmapIndex=%d\n",student_ID,bucket_index);
    //printf("Successfully inserted\n\n");

    return 0;
}


int delete_student_from_hashtable(const char *student_ID, HashTable *student_hash_table){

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


int query_student_from_hashmap(const char *student_ID, HashTable *student_hash_table){

    uint32_t raw_hash = hash_function_fnv1a(student_ID);
    int bucket_index = raw_hash % student_hash_table->size;
    
    HashEntry *entry = student_hash_table->hash_entries_buckets[bucket_index];
    

    while (entry){
        if (strcmp(entry->ID, student_ID) == 0){
            
            return entry->value;
        }
        entry = entry->next;
    }
    return -1; // Not found;

}

int update_hashtable(HashTable *hash_table, const char *student_ID, int new_index){

    if (!hash_table || !student_ID) {
        return 0;
    } 

    // Compute bucket
    uint32_t hash = hash_function_fnv1a(student_ID);
    int new_bucket_index = hash % hash_table->size;
    HashEntry *entry = hash_table->hash_entries_buckets[new_index];

    while(entry){

        if(strcmp(entry->ID, student_ID) == 0){
            entry->value = new_bucket_index; // Update index with the new index  in student array after swap-delete
            return 1;
        }
        entry = entry->next;
    }

    return 0;
}