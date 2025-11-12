#ifndef UTILS_H
#define UTILS_H
#include "database.h"
#include "errors.h"
void print_declaration_of_non_plagiarism();

void print_mark_info(const char* label, const Student *student, int count);

void print_status_message(StatusCode status, const char *context);


#endif