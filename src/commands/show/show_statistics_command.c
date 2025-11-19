#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "student_table.h"
#include "hash_table.h"
#include "commands/show/show_statistics_command.h"
#include "commands.h"
#include "utils.h"
#include "constants.h"


static StatusCode calculate_advanced_statistics(StudentTable *student_table, StudentStatistics *stats){

    int n = student_table->row_count;
    if (n < 2 ){
        stats->has_statistics = 0; // Not enough data as lesser than 2 students hence will return false and not calculate
        return ERROR_NOT_ENOUGH_DATA;
    }
    stats->has_statistics = 1; // Data is valid hence statistics can be calculated

    // initialize fields to zero 
    double sum = 0.0;
    double sum_diff_squared = 0.0;
    double mean = 0.0;
    
    // calculate mean
    for (int i = 0; i < n; i++){
        sum += student_table->students[i].mark;
    }
    mean = sum / n;

    // calculate variance and standard deviation
    for (int i = 0; i < n; i++){
        double diff = student_table->students[i].mark - mean;
        sum_diff_squared += diff * diff;
    }
    stats->variance = sum_diff_squared / n;
    stats->standard_deviation = sqrt(stats->variance);

    // calculate median
    float *marks_array = malloc(n * sizeof(float));

    if (marks_array == NULL){
        stats->has_statistics = 0; // same as above, unable to calculate
        return ERROR_MALLOC_FAILED;
    }

    for (int i = 0; i < n; i++){
        marks_array[i] = student_table->students[i].mark;
    }
    qsort(marks_array, n, sizeof(float), compare_floats); // quicksort in ascending order so we can find median

    if (n % 2 == 0){
        stats->median_mark = (marks_array[n / 2 - 1] + marks_array[n / 2]) / 2.0;
    }
    else{
        stats->median_mark = marks_array[n / 2];
    }
    
    // calculate mode using range method
    int range[10] = {0}; // 10 bins for score ranges incremented by 10 0-9, 10-19, ..., 90-100
    for (int i = 0; i < n; i++){
        int range_index = (int)(marks_array[i] / 10);
        if (range_index > 9) range_index = 9; // cap to last range for marks of 100
        if (range_index < 0) range_index = 0; // cap to first range for marks below 0
        range[range_index]++;
        }
    
    // find mode range
    int max_count = 0;
    int mode_index = 0;
    for (int i = 0; i < 10; i++){
        if (range[i] > max_count){
            max_count = range[i];
            mode_index = i;
        }
    }

    stats->mode_range_count = max_count;
    stats->mode_range_start = mode_index * 10.0;
    stats->mode_range_end = (mode_index == 9) ? 100.0 : (mode_index * 10 + 9); // last range ends at 100

    // correlation coefficient calculation
    double sumX = 0.0; // sum of study hours
    double sumY = 0.0; // sum of marks
    double sumXY = 0.0; // sum of product of study hours and marks
    double sumX2 = 0.0; // sum of squares of study hours
    double sumY2 = 0.0; // sum of squares of marks
    for (int i = 0; i < n; i++){
        double x = student_table->students[i].study_hours;
        double y = student_table->students[i].mark;
        sumX += x;
        sumY += y;
        sumXY += x * y;
        sumX2 += x * x;
        sumY2 += y * y;
    }

    double numerator = n * sumXY - sumX * sumY;
    double denominator1 = (n * sumX2 - sumX * sumX);
    double denominator2 = (n * sumY2 - sumY * sumY);
    if (denominator1 <= 0 || denominator2 <= 0){
        stats->has_correlation = 0; // invalid correlation due to zero variance
        stats->correlation_coefficient = 0.0;
    }
    else{
        double denominator = sqrt(denominator1 * denominator2);
        stats->correlation_coefficient = numerator / denominator;
        stats->has_correlation = 1; // valid correlation calculated
    }


    free(marks_array);

    return STATUS_OK;
}


StatusCode execute_advanced_statistics(StudentTable *student_table){
    StudentStatistics stats = {0};
    StatusCode status = calculate_advanced_statistics(student_table, &stats);
    printf("Total number of students: %d\n", student_table->row_count);
    if (status != STATUS_OK){
        return status;
    }

    printf("\nCMS: "COLOR_GREEN "ADVANCED STATISTICS" COLOR_RESET "\n");
    printf("Median mark: %.2f\n", stats.median_mark);
    printf("Variance: %.2f\n", stats.variance);
    printf("Standard deviation: %.2f\n", stats.standard_deviation);
    printf("Mode: %.2f - %.2f (Amount of students: %d)\n", stats.mode_range_start, stats.mode_range_end, stats.mode_range_count);
    printf("\n--- Correlation Analysis (Mark vs. Study Hours) ---\n");
    if (stats.has_correlation == 1) {
        double r = stats.correlation_coefficient;
        printf("Pearson Correlation (r): \t%.4f\n", r);
        if (r > 0.7) {
            printf("Strong positive correlation.\n");
        } else if (r > 0.3) {
            printf("Moderate positive correlation.\n");
        } else if (r > -0.3) {
            printf("Weak or no correlation.\n");
        } else if (r > -0.7) {
            printf("Moderate negative correlation.\n");
        } else {
            printf("Strong negative correlation.\n");
        }
    } 
    else {
        printf("Correlation could not be calculated (data may be constant).\n");
    }
    return STATUS_OK;
}
