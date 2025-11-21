#ifndef SHOW_STATISTICS_COMMAND_H
#define SHOW_STATISTICS_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct StudentTable StudentTable;

StatusCode execute_advanced_statistics(StudentTable *student_table);

#endif