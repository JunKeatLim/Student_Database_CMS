#ifndef SHOW_STATISTICS_COMMAND_H
#define SHOW_STATISTICS_COMMAND_H
#include <stdint.h>
#include "constants.h"
#include "student_table.h"
#include "hash_table.h"
#include "errors.h"

StatusCode execute_advanced_statistics(StudentTable *student_table);

#endif