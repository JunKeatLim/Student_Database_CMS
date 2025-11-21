#include "constants.h"
#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <stdint.h>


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


int init_hash_table(HashTable *hash_table);

void free_hash_table(HashTable *hash_table);

#define FNV_PRIME 2166136261U
#define FNV_OFFSET 16777619U


uint32_t hash_function_fnv1a(const char *student_id);

int insert_student_into_hashentry(const char *student_ID, int student_index, HashTable *student_hash_table);

int delete_student_from_hashtable(const char *student_ID, HashTable *student_hash_table);

void resize_hashtable(HashTable *hash_table);

int query_student_from_hashmap(const char *student_ID, HashTable *student_hash_table);

int update_hashtable(HashTable *hash_table, const char *student_ID, int new_index);






#endif