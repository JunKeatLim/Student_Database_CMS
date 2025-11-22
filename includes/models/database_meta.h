/**
 * @file database_meta.h
 * @brief Definition of metadata structures for the database file.
 * @author P5-1 Team
 * @date 2025-11-23
 * * This file contains the structure used to store metadata read from the
 * database header, such as the database name and the team identifier.
 */
#ifndef DATABASE_METADATA_MODEL_H
#define DATABASE_METADATA_MODEL_H


/**
 * @brief Metadata information extracted from the database file header.
 */
typedef struct DatabaseMetaData {
    char name_of_database[20]; /**< The name of the database file (e.g., "P5_1-CMS.txt"). */
    char name_of_team[20];     /**< The team or user identifier associated with the file (e.g., "P5_1"). */
} DatabaseMetaData;

#endif