/**
 * @file hash_table.h
 * @brief Interface for the Hash Table used to index students for O(1) access.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file defines the HashTable structure and the interface for inserting,
 * deleting, and querying students by their ID. It uses separate chaining
 * to handle collisions and supports dynamic resizing.
 */


#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <stdint.h>
#include "constants.h"

/**
 * @brief Represents a single node in a hash bucket (Linked List).
 * * Used for separate chaining collision resolution. Each node holds the
 * Student ID and the index of that student in the main StudentTable array.
 */
typedef struct HashEntry {
    char ID[MAX_ID_LENGTH];   /**< The Key: Student ID string */
    int value;                /**< The Value: Index in StudentTable array */
    struct HashEntry* next;   /**< Pointer to the next entry in this bucket (if collision) */
}HashEntry;


/**
 * @brief The main Hash Table structure.
 * * Contains an array of bucket pointers (linked lists) and metadata
 * regarding the size and load of the table to manage resizing.
 */
typedef struct HashTable {
    HashEntry **hash_entries_buckets; /**< Dynamic array of pointers to HashEntries */
    int size;                         /**< Current total number of buckets */
    int count;                        /**< Total number of items stored */
    int prime_index;                  /**< Index in the PRIME_SIZES array (for resizing) */
} HashTable;





/**
 * @brief Constants for the FNV-1a hash algorithm.
 */
#define FNV_PRIME 2166136261U
#define FNV_OFFSET 16777619U

/**
 * @brief Initializes the Hash Table with the starting size.
 * * Allocates memory for the buckets and sets initial counters to zero.
 * * @param hash_table Pointer to the HashTable struct to initialize.
 * @return 0 on success, 1 on memory allocation failure.
 */
int init_hash_table(HashTable *hash_table);

/**
 * @brief Frees all memory associated with the Hash Table.
 * * Iterates through every bucket and frees the linked list nodes, 
 * then frees the bucket array itself.
 * * @param hash_table Pointer to the HashTable to free.
 */
void free_hash_table(HashTable *hash_table);


/**
 * @brief Generates a 32-bit hash for a given string using FNV-1a.
 * * @param student_id The string to hash (Student ID).
 * @return uint32_t The resulting hash value.
 */
uint32_t hash_function_fnv1a(const char *student_id);

/**
 * @brief Inserts a student ID and their array index into the Hash Table.
 * * Checks for duplicates before inserting. If the load factor > 0.75,
 * it triggers a table resize.
 * * @param student_ID The unique Student ID.
 * @param student_index The index of the student in the StudentTable.
 * @param student_hash_table Pointer to the HashTable.
 * @return 0 on success, 1 if duplicate exists, 2 if malloc failed.
 */
int insert_student_into_hashentry(const char *student_ID, int student_index, HashTable *student_hash_table);

/**
 * @brief Deletes a student entry from the Hash Table.
 * * Removes the node matching the student_ID from its bucket's linked list.
 * * @param student_ID The ID to remove.
 * @param student_hash_table Pointer to the HashTable.
 * @return 0 on success, 1 if the ID was not found.
 */
int delete_student_from_hashtable(const char *student_ID, HashTable *student_hash_table);


/**
 * @brief Resizes the hash table to the next prime number size.
 * * Called automatically when load factor exceeds threshold. Re-hashes all 
 * existing entries into new buckets.
 * * @param hash_table Pointer to the HashTable to resize.
 */
void resize_hashtable(HashTable *hash_table);


/**
 * @brief Queries the Hash Table to find a Student's array index.
 * * @param student_ID The ID to look up.
 * @param student_hash_table Pointer to the HashTable.
 * @return The index in StudentTable (>=0), or -1 if not found.
 */
int query_student_from_hashmap(const char *student_ID, HashTable *student_hash_table);


/**
 * @brief Updates the index value for a specific Student ID.
 * * Used when the StudentTable shifts elements (e.g., during Delete), requiring
 * the Hash Table to point to the new location of the student.
 * * @param hash_table Pointer to the HashTable.
 * @param student_ID The ID of the student whose index changed.
 * @param new_index The new index in the StudentTable.
 * @return 1 if found and updated, 0 if not found or invalid input.
 */
int update_hashtable(HashTable *hash_table, const char *student_ID, int new_index);






#endif