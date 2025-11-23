/**
 * @file file_io.h
 * @brief Low-level file input/output operations.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Handles direct interaction with the physical `P5_1-CMS.txt` and login files.
 * Includes reading metadata, parsing tab-separated values, and saving data.
 */

#ifndef FILE_IO_H
#define FILE_IO_H
#include "login.h"
#include "errors.h"

typedef struct DatabaseMetaData DatabaseMetaData;
typedef struct Student Student;
typedef struct StudentTable StudentTable;
typedef struct Login Login;

FILE* open_database_file();
FILE* open_login_file();

void file_io_read_CMS_metadata(DatabaseMetaData *db_metadata, FILE *db_file);

int file_io_read_CMS_data(Student *student, FILE *db_file);

StatusCode save_file(StudentTable *table);

int file_io_read_login_data(Login *login, FILE *login_file);

#endif