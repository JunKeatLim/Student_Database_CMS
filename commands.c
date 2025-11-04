#include "commands.h"

FILE* open_database_file(){
    // FYI , make this dynamic in the future
    // Basically put in a parameter for what file to open to prevent hardcoding
    FILE *fp = fopen("P5_1-CMS.txt", "r");

    if (fp == NULL){
        return NULL;
    }

    return fp;
}

int show_database_summary(StudentTable *student_table){

    // Total
    printf("Total number of students %d\n", student_table->row_count);
    
    return 0;

}