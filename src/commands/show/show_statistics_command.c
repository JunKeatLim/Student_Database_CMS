/**
 * @file show_statistics_command.c
 * @brief Implementation of statistical calculations and visualization.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "models/student_table.h"
#include "models/hash_table.h"
#include "commands/show/show_statistics_command.h"
#include "utils.h"
#include "constants.h"

/**
 * @brief Internal Helper: Performs the mathematical calculations for statistics.
 * * 1. Iterates once to calculate Sum and build Histogram buckets.
 * * 2. Calculates Mean and Variance.
 * * 3. Copies marks to a temporary array and sorts it to find Median.
 * * @param student_table The source data.
 * @param stats Pointer to the stats struct to populate.
 * @return STATUS_OK on success, or memory/data errors.
 */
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
    
    // reset histogram bins
    for (int i = 0; i < 10; i++){
        stats->histogram_bins[i] = 0;
    }
    
    // calculate mean and build histogram
    for (int i = 0; i < n; i++){
        float mark = student_table->students[i].mark;
        sum += mark;
        int range_index = (int)(mark / 10.0);
        if (range_index >= 10) range_index = 9; // Cap 100.0 to the last bin
        if (range_index < 0) range_index = 0;   // Safety cap
        
        stats->histogram_bins[range_index]++;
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
    
    // find mode range and build histogram
    int max_count = 0;
    int mode_index = 0;
    for (int i = 0; i < 10; i++){
        if (stats->histogram_bins[i] > max_count){
            max_count = stats->histogram_bins[i];
            mode_index = i;
        }
    }

    stats->mode_range_count = max_count;
    stats->mode_range_start = mode_index * 10.0;
    stats->mode_range_end = (mode_index == 9) ? 100.0 : (mode_index * 10 + 9); // last range ends at 100

    free(marks_array);

    return STATUS_OK;
}


StatusCode execute_advanced_statistics(StudentTable *student_table){
    StudentStatistics stats = {0};
    StatusCode status = calculate_advanced_statistics(student_table, &stats);
    if (status != STATUS_OK){
        return status;
    }
    
    printf("\n");
    printf("\nCMS: "COLOR_GREEN "ADVANCED STATISTICS" COLOR_RESET "\n");
    printf("Total number of students: %d\n", student_table->row_count);
    printf("Median mark: %.2f\n", stats.median_mark);
    printf("Variance: %.2f\n", stats.variance);
    printf("Standard deviation: %.2f\n", stats.standard_deviation);
    printf("Mode: %.2f - %.2f (Amount of students: %d)\n", stats.mode_range_start, stats.mode_range_end, stats.mode_range_count);
    // --- ASCII HISTOGRAM LOGIC ---
    printf("\n" COLOR_YELLOW "=== Mark Distribution ===" COLOR_RESET "\n");
    printf("Range    | Graph                                | Count  (%%)\n");
    printf("---------|--------------------------------------|--------------\n");

    // Find max bin to scale the graph properly
    int max_bin_count = 0;
    for(int i=0; i<10; i++) {
        if(stats.histogram_bins[i] > max_bin_count) max_bin_count = stats.histogram_bins[i];
    }

    for (int i = 0; i < 10; i++) {
        int range_start = i * 10;
        int range_end = (i == 9) ? 100 : (i * 10 + 9);
        int count = stats.histogram_bins[i];
        float percentage = 0.0f;
        if (student_table->row_count > 0) {
             percentage = (float)count / student_table->row_count * 100.0f;
        }
        
        // Color Grading: Red < 50, Yellow < 70, Green >= 70
        const char* bar_color = COLOR_RED;
        if (range_start >= 70) bar_color = COLOR_GREEN;
        else if (range_start >= 50) bar_color = COLOR_YELLOW;

        // Print Range Label
        printf("%2d - %-3d |", range_start, range_end);
        
        // Switch to color
        printf("%s", bar_color);

        // total students for histogram scaling
        int total_student = student_table->row_count;
        const int GRAPH_WIDTH = 38;
        // Draw Bar (Scaled to max 30 characters wide)
        int bar_length = 0;
        if (max_bin_count > 0 && total_student > 0) {
            // CHANGE 1: Use 38 (GRAPH_WIDTH) instead of 30 for the math
            bar_length = (count * GRAPH_WIDTH) / total_student;
        }
        // If there is a count but bar is too small to see, show at least 1 char
        if (count > 0 && bar_length == 0) bar_length = 1;

        for (int b = 0; b < bar_length; b++) {
            printf("#"); // Bar character
        }
        
        // Fill remaining space with empty spaces for alignment
        for (int s = bar_length; s <GRAPH_WIDTH; s++) {
            printf(" ");
        }

        // Reset color and print numbers
        printf(COLOR_RESET);
        printf("| %-4d  (%5.1f%%)\n", count, percentage);
    }
    printf("\n");
    return STATUS_OK;
}
