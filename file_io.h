#ifndef FILE_IO_H
#define FILE_IO_H

#include "database.h"

void file_io_read_CMS_metadata(DatabaseMetaData *db_metadata, FILE *db_file);
int file_io_read_CMS_data(Student *student, FILE *db_file);




#endif