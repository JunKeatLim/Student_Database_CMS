#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_io.h"
#include "database.h"
#include <inttypes.h>

    
// contains the logic for file input and output


FILE* open_database_file(){
    // FYI , make this dynamic in the future
    // Basically put in a parameter for what file to open to prevent hardcoding
    FILE *fp = fopen(TXT_FILE_DATABASE, "r");

    if (fp == NULL){
        return NULL;
    }

    return fp;
}

void file_io_read_CMS_metadata(DatabaseMetaData *db_metadata, FILE *db_file){

    //FILE *fp;
    char metadata_buffer[255];
    //char database_name[20];
    //char team_name[20];
    // Probably define a constant throughout the program with the file name.
    //fp = fopen("P5_1-CMS.txt", "r");

    while (fgets(metadata_buffer, sizeof(metadata_buffer), db_file)){

        if (strstr(metadata_buffer, "Database Name:")){

            sscanf(metadata_buffer, "Database Name: %19[^-]-%*[^.]", db_metadata->name_of_database);
            sscanf(metadata_buffer, "Database Name: %19[^.]", db_metadata->name_of_team);
            
        }
        
        if (strstr(metadata_buffer, "Table Name:")){
            // Found the end of metadata in CMS file.
            break;
        }
    }

    // Move file pointer to just before data
    fgets(metadata_buffer, sizeof(metadata_buffer), db_file);
    
}

int file_io_read_CMS_data(Student *student, FILE *db_file){
    //FILE *fp;
    
    char student_buffer[255];
    //fp = fopen("P5_1-CMS.txt", "r");

    if(!fgets(student_buffer, sizeof(student_buffer), db_file)){
        return 1;
    }

    // while (fgets(student_buffer, sizeof(student_buffer), db_file)){

    //     line_number++;
    //     int fields_read = sscanf(student_buffer, "%19[^\t]\t%49[^\t]\t%49[^\t]\t%f", student->ID, student->name, student->programme, &student->mark);

    //     if (fields_read != 4){
    //         perror("Warning: line %d malformed, skipping %s\n", line_number);
    //     }
        
    // }

    if (sscanf(student_buffer, "%19[^\t]\t%49[^\t]\t%49[^\t]\t%f\t%f",
        student->ID, 
        student->name, 
        student->programme, 
        &student->mark,
        &student->study_hours) != 5){
        printf("Error 2\n");
        return 1;
    }

    // check if ID is sanitized
    size_t len = strlen(student->ID);
    for(size_t i = 0; i < len; i++){
        printf("%c\n",student->ID[i]);
    }

    printf("%s %s %s %f\n", student->ID, student->name, student->programme, student->mark);
    printf("ID value: %s\nHash function value: %"PRIu32"\n",student->ID, hash_function_fnv1a(student->ID));
    return 0; // success
}

void save_file (StudentTable *table)
{
    FILE *fp = fopen(TXT_FILE_DATABASE, "w");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "Database Name: P5_1-CMS.txt\n");
    fprintf(fp, "Authors: Erfan, Chee Long, Joel, Jia Rong, Jun Keat\n");
    fprintf(fp, "\nTable Name: StudentRecords\n");
    fprintf(fp, "%s\t%s\t%s\t%s\n", 
        "ID",
        "Name",
        "Programme",
        "Mark");

    for (int i = 0; i < table->row_count; ++i) {
        fprintf(fp, "%s\t%s\t%s\t%.1f\n",
            table->students[i].ID,
            table->students[i].name,
            table->students[i].programme,
            table->students[i].mark);
    }

    fclose(fp);
    printf("Database saved successfully.\n");
}