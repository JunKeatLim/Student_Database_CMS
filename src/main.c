#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "file_io.h"
#include "utils.h"
#include "commands.h"
#include "constants.h"


int main(){

    // TODO: Literally every function is not error handled. Please fix
    // Text file is split by tabs for each row.
    // For structs use PascalCase or TitleCase.
    // struct fields use snake_case
    // variables use snake_case
    // global variables will be prefixed with g , g_total_students
    // snake_case for normal functions
    // Constants and Macros all uppercase
    // enums also uppercase
    // typedefs and enums should be PascalCase
    // 
    // Initialize stuff here before the main while loop
    // Don't initialize metadata db , initialize when you do command OPEN
    DatabaseMetaData db_metadata;
    StudentTable student_table;
    HashTable student_hash_table;
    //file_io_read_CMS_metadata(&db_metadata);
    //printf("%s\n", db_metadata.name_of_database);
    //printf("%s\n",db_metadata.name_of_team);


    print_declaration_of_non_plagiarism();


    while (1){

        char cmd[50];
        printf("\n\n\n\n\n");
        printf("CMS: Please enter a 0 to stop the program\n");
        printf("P5_1:");
        fgets(cmd, sizeof(cmd), stdin);
        cmd[strcspn(cmd, "\n")] = 0;


        if (strcmp(cmd, "0") == 0){
            printf("Program has ended\n");
            free_student_table(&student_table);
            
    
            break;
        }

        // Refactor the entire CLI logic into function pointer table 

        // OPEN
        // maintain a file open state/
        if (strcmp(cmd,"OPEN") == 0){
            printf("Open the file!\n");


            execute_open_command(&student_table, &student_hash_table, &db_metadata);

            // Just put the printfs here until i can fully test that the hashmap is working.
            // testing the hash map to see if i can access it
            printf("\n\n\n\n\n%d %d %d\n", student_hash_table.count, student_hash_table.prime_index, student_hash_table.size);
            // int index = hash_function_fnv1a("2304567") % student_hash_table.size;
            // printf("%d\n",index);
            printf("The ID accessed from the hashtable using the hash function value. %s\n",student_hash_table.hash_entries_buckets[6]->ID);
            printf("Testing for Joshua Chen ID: %d\n", query_student_from_hashmap("2301234",&student_hash_table));
            printf("Testing for John Levoy ID: %d\n", query_student_from_hashmap("2201234",&student_hash_table)); // shld print 1;
            printf("Testing for Issac Teo ID: %d\n", query_student_from_hashmap("2304567",&student_hash_table)); 
            


            printf("It should be ID 2304567\n");
            // End of hashmap test printfs

            
        }

        // SHOW ALL -> Also include SHOW ALL SORT BY ID ( aka sorting features )
        
        if (strstr(cmd, "SHOW")){

            if (strstr(cmd, "SUMMARY")){
                printf("show the summary\n");
                execute_show_student_summary(&student_table);
                // Highest and lowest mark ( with student names)
            }

            // Unique Feature 1 - Advanced Summary Statistics (Median, Mode, Standard Deviation, Variance, Correlation Analysis-WIP, Histograms-WIP)
            if (strstr(cmd, "STATISTICS")){
                execute_advanced_statistics(&student_table);

            }

            else if (strstr(cmd, "ALL")){
                // SHOW ALL logic goes here.
                // Just print out everything
                printf("SHOW all logic works here \n");
                


            }


        }


        // Also include // SHOW SUMMARY

        // INSERT

        // QUERY

        // UPDATE

        // DELETE

        // SAVE


    }


    // CLI logic
    // Use ANSI
    // Use certain uni code characters to display nice stuff on the CLI
    // Have a temp text file to store data in case of crash. After execute command Save , the temp text file goes into main text file.
    //printf("\033[1;32mSUCCESS:\033[0m Record added successfully.\n");

    return 0;
}