#ifndef FILE_IO_H
#define FILE_IO_H
#include "login.h"

#include "database.h"


FILE* open_database_file();
FILE* open_login_file();

void file_io_read_CMS_metadata(DatabaseMetaData *db_metadata, FILE *db_file);

int file_io_read_CMS_data(Student *student, FILE *db_file);

StatusCode save_file(StudentTable *table);

int file_io_read_login_data(Login *login, FILE *login_file);

#endif