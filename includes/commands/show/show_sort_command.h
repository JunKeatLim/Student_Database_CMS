#ifndef SHOW_SORT_COMMAND_H
#define SHOW_SORT_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct StudentSortCache StudentSortCache;
typedef struct StudentTable StudentTable;

StatusCode execute_show_all_sorted(StudentTable *student_table,StudentSortCache *student_sort_cache , const char *field, const char *order);


#endif