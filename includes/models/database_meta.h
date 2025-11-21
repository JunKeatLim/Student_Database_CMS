#ifndef DATABASE_METADATA_MODEL_H
#define DATABASE_METADATA_MODEL_H



typedef struct DatabaseMetaData {
    char name_of_database[20]; // data should be P5_1-CMS.txt // For the CLI name
    char name_of_team[20]; // data should be P5_1 // The User name.
} DatabaseMetaData;


#endif