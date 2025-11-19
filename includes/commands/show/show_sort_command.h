#ifndef SHOW_SORT_COMMAND_H
#define SHOW_SORT_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"

typedef struct StudentSortCache StudentSortCache;

StatusCode execute_show_all_sorted(StudentTable *student_table,StudentSortCache *student_sort_cache , const char *field, const char *order);


#endif