/**
 * @file show_summary_command.h
 * @brief Interface for the SHOW SUMMARY command.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for displaying high-level summary data, including
 * * the average mark and the highest/lowest scoring students.
 */
#ifndef SHOW_SUMMARY_COMMAND_H
#define SHOW_SUMMARY_COMMAND_H
#include "errors.h"

typedef struct StudentTable StudentTable;

/**
 * @brief Computes and prints the summary of student performance.
 * * Calculates Average, Highest, and Lowest marks.
 * * Handles ties (e.g., if multiple students have the highest mark).
 * * @param student_table Pointer to the student data.
 * @return STATUS_OK on success.
 */
StatusCode execute_show_student_summary(StudentTable *student_table);

#endif