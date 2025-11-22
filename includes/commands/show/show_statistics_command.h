/**
 * @file show_statistics_command.h
 * @brief Interface for calculating and displaying advanced statistics.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Defines the logic for calculating Variance, Standard Deviation, Median,
 * * Mode, and generating an ASCII histogram of mark distribution.
 */
#ifndef SHOW_STATISTICS_COMMAND_H
#define SHOW_STATISTICS_COMMAND_H
#include <stdint.h>
#include "errors.h"

typedef struct StudentTable StudentTable;

/**
 * @brief Calculates statistics and prints a detailed report.
 * * Computes Mean, Median, Variance, SD, and Mode.
 * * Renders an ASCII bar chart to visualize the grade distribution.
 * * @param student_table Pointer to the student data.
 * @return STATUS_OK on success, ERROR_NOT_ENOUGH_DATA if < 2 students.
 */
StatusCode execute_advanced_statistics(StudentTable *student_table);

#endif