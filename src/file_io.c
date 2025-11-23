/**
 * @file file_io.c
 * @brief Implementation of file I/O operations.
 * @author P5-1 Team
 * @date 2025-11-23
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_io.h"
#include "models/student_table.h"
#include "models/database_meta.h"
#include <inttypes.h>
#include "errors.h"
#include "login.h"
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

/**
 * @brief Reads the header metadata from the database file.
 * Extracts "Database Name" and "Authors" information.
 */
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

/**
 * @brief Reads a single student record from the open file stream.
 * * Expects a tab-separated format: ID\tName\tProgramme\tMark.
 * performs basic validation on the read data (e.g., mark range 0-100).
 * * @param student Pointer to the student struct to populate.
 * @param db_file The open file pointer.
 * @return 0 on success, 1 on EOF or parsing error.
 */
int file_io_read_CMS_data(Student *student, FILE *db_file) {
    if (!student || !db_file) {
        printf("CMS: Invalid parameters passed to file_io_read_CMS_data.\n");
        return 1;
    }

    char student_buffer[255];
    if (!fgets(student_buffer, sizeof(student_buffer), db_file)) {
        return 1;
    }

    if (sscanf(student_buffer, "%19[^\t]\t%49[^\t]\t%49[^\t]\t%f",
        student->ID, 
        student->name, 
        student->programme, 
        &student->mark) != 4) {

        printf("CMS: Skipping invalid record (malformed line): %s", student_buffer);
        return 1;
    }

    //Validation 1: Empty or missing fields
    if (strlen(student->ID) == 0 || strlen(student->name) == 0 || strlen(student->programme) == 0) {
        printf("CMS: Skipping record with missing field(s): %s", student_buffer);
        return 1;
    }

    //Validation 2: Out-of-range values
    if (student->mark < 0.0f || student->mark > 100.0f) {
        printf("CMS: Invalid mark %.2f for ID=%s. Skipping.\n", student->mark, student->ID);
        return 1;
    }

    //Validation 3: Sanitize trailing spaces
    student->ID[strcspn(student->ID, "\r\n")] = '\0';
    student->name[strcspn(student->name, "\r\n")] = '\0';
    student->programme[strcspn(student->programme, "\r\n")] = '\0';

    return 0;
}

/**
 * @brief Overwrites the database file with the current in-memory data.
 * Writes the header followed by all student records in tab-separated format.
 */
StatusCode save_file (StudentTable *table)
{
    FILE *fp = fopen(TXT_FILE_DATABASE, "w");
    if (!fp) {
        // printf("CMS: " COLOR_RED "Error opening file!\n" COLOR_RESET);
        return ERROR_FILE_CANNOT_WRITE;
    }

    if (fprintf(fp, "Database Name: " TXT_FILE_DATABASE "\n") < 0) {
        fclose(fp);
        return ERROR_FILE_WRITE_ERROR;
    }
    if (fprintf(fp, "Authors: %s\n", AUTHORS) < 0) {
        fclose(fp);
        return ERROR_FILE_WRITE_ERROR;
    }
    if (fprintf(fp, "\nTable Name: "TABLE_NAME "\n") < 0) {
        fclose(fp);
        return ERROR_FILE_WRITE_ERROR;
    }
    if (fprintf(fp, "%s\t%s\t%s\t%s\n", 
        "ID",
        "Name",
        "Programme",
        "Mark") < 0) {
        fclose(fp);
        return ERROR_FILE_WRITE_ERROR;
    }

    for (int i = 0; i < table->row_count; ++i) {
        if (fprintf(fp, "%s\t%s\t%s\t%.1f\n",
            table->students[i].ID,
            table->students[i].name,
            table->students[i].programme,
            table->students[i].mark) < 0) {
            fclose(fp);
            return ERROR_FILE_WRITE_ERROR;
        }
    }

    fclose(fp);
    // printf(COLOR_GREEN"Database saved successfully.\n"COLOR_RESET);
    return STATUS_OK;
}


/**
 * @brief Opens the login database file and returns the file pointer.
 * * @return FILE pointer to the opened login file, or NULL on failure.
 */
FILE* open_login_file(){
    // FYI , make this dynamic in the future
    // Basically put in a parameter for what file to open to prevent hardcoding
    FILE *fp = fopen(TXT_FILE_LOGIN, "r");

    if (fp == NULL){
        return NULL;
    }

    return fp;
}

/**
 * @brief Reads a single login record from the open file stream.
 * * Expects a tab-separated format: Name\tEmail\tPassword\tUserType.
 * * @param login Pointer to the login struct to populate.
 * @param login_file The open file pointer.
 * @return 0 on success, 1 on EOF or parsing error.
 */
int file_io_read_login_data(Login *login, FILE *login_file){
    //FILE *fp;
    
    char login_buffer[255];
    //fp = fopen("P5_1-CMS.txt", "r");

    if(!fgets(login_buffer, sizeof(login_buffer), login_file)){
        return 1;
    }

    if (sscanf(login_buffer, "%49[^\t]\t%49[^\t]\t%19[^\t]\t%9[^\t]",
        login->name, 
        login->email, 
        login->password, 
        login->userType) != 4){
        return 1;
    }
    return 0; // success
}