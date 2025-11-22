/**
 * @file show_sort_command.h
 * @brief Interface for sorting and displaying student records.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for sorting students by specific fields (ID, Name, etc.)
 * * and caching the results for performance optimization.
 */
#ifndef SHOW_SORT_COMMAND_H
#define SHOW_SORT_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct StudentSortCache StudentSortCache;
typedef struct StudentTable StudentTable;

/**
 * @brief Displays students sorted by a specific field and order.
 * * Uses `qsort` to sort pointers to the students (avoiding deep copies).
 * * Caches the result in `student_sort_cache` so subsequent calls are O(N)
 * * instead of O(N log N).
 * * @param student_table Pointer to the main student data.
 * @param student_sort_cache Pointer to the cache structure.
 * @param field The field to sort by ("ID", "NAME", "PROGRAMME", "MARK").
 * @param order The sort direction ("ASC" or "DESC").
 * @return STATUS_OK on success, or validation errors.
 */
StatusCode execute_show_all_sorted(StudentTable *student_table,StudentSortCache *student_sort_cache , const char *field, const char *order);


#endif