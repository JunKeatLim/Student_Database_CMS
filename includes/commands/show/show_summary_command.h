#ifndef SHOW_SUMMARY_COMMAND_H
#define SHOW_SUMMARY_COMMAND_H
#include "errors.h"

typedef struct StudentTable StudentTable;

StatusCode execute_show_student_summary(StudentTable *student_table);

#endif