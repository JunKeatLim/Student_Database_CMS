#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_io.h"
#include "database.h"


// Please write a struct to define the metadata of the database
    
// contains the logic for file input and output
//file_io_read_CMS_metadata(DatabaseMetaData* db_metadata);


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
    printf("Wait I am reading this right now\n");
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

    if (sscanf(student_buffer, "%19[^\t]\t%49[^\t]\t%49[^\t]\t%f",
        student->ID, 
        student->name, 
        student->programme, 
        &student->mark) != 4){
        printf("Error 2\n");
        return 1;
    }

    printf("%s %s %s %f", student->ID, student->name, student->programme, student->mark);

    return 0; // success
}