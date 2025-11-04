#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdio.h>
#include "database.h"
FILE* open_database_file();

StudentSummary show_database_summary(StudentTable *student_table);




#endif