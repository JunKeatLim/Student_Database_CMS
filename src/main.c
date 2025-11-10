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
    CLI_Context cli_context = { .student_table=&student_table, .hash_table=&student_hash_table, .db_metadata=&db_metadata };
    //file_io_read_CMS_metadata(&db_metadata);
    //printf("%s\n", db_metadata.name_of_database);
    //printf("%s\n",db_metadata.name_of_team);


    print_declaration_of_non_plagiarism();


    while (1){

        char cmd[MAX_COMMAND_LENGTH];
        printf("\n\n\n\n\n");
        printf("CMS: Please enter a 0 to stop the program\n");
        printf("P5_1:");
        fgets(cmd, sizeof(cmd), stdin);
        cmd[strcspn(cmd, "\n")] = 0;


        if (strcmp(cmd, "0") == 0){
            printf("Program has ended\n");
            free_student_table(&student_table);
            free_hash_table(&student_hash_table);
            
            break;
        }
        
        command_parser(cmd, &cli_context);

        // OPEN
        // maintain a file open state/
        // if (strcmp(cmd,"OPEN") == 0){
        //     printf("Open the file!\n");


        //     execute_open_command(&student_table, &student_hash_table, &db_metadata);

        //     // Just put the printfs here until i can fully test that the hashmap is working.
        //     // testing the hash map to see if i can access it
        //     printf("\n\n\n\n\n%d %d %d\n", student_hash_table.count, student_hash_table.prime_index, student_hash_table.size);
        //     // int index = hash_function_fnv1a("2304567") % student_hash_table.size;
        //     // printf("%d\n",index);

        //     //printf("The ID accessed from the hashtable using the hash function value. %s\n",student_hash_table.hash_entries_buckets[6]->ID);
        //     //printf("Testing for Joshua Chen ID: %d\n", query_student_from_hashmap("2301234",&student_hash_table));
        //     //printf("Testing for John Levoy ID: %d\n", query_student_from_hashmap("2201234",&student_hash_table)); // shld print 1;
        //     //printf("Testing for Issac Teo ID: %d\n", query_student_from_hashmap("2304567",&student_hash_table)); 
            


        //     //printf("It should be ID 2304567\n");
        //     // End of hashmap test printfs

            
        // }

        // // SHOW ALL -> Also include SHOW ALL SORT BY ID ( aka sorting features )
        
        // if (strstr(cmd, "SHOW")){
        //     if (strstr(cmd, "STATISTICS")){
        //         execute_show_student_summary(&student_table); // Highest and lowest mark ( with student names)
        //         execute_advanced_statistics(&student_table); // Unique Feature 1 - Advanced Summary Statistics (Median, Mode, Standard Deviation, Variance, Correlation Analysis-WIP, Histograms-WIP)

        //     }

        //     else if (strstr(cmd, "ALL")){
        //         execute_show_all_students(&student_table);
        //     }


        // }




        // // INSERT

        // // QUERY

        // // UPDATE JK
        // if (strcmp(cmd,"UPDATE") == 0)
        // {
        //     // int option;
        //     // _Bool update_run = 1;
        //     // Student updateStudent; 
        //     // display_all_students(&student_table);
        //     // while (update_run)
        //     // {
        //     //     printf("\nSelect a record to update: ");
        //     //     if (scanf("%d", &option) != 1)
        //     //     {
        //     //         printf("Invalid input, enter a number.\n");
        //     //         while (getchar() != '\n');
        //     //         continue;
        //     //     }
        //     //     if (option < 0 || option > student_table.row_count)
        //     //     {
        //     //         printf("Number out of range, try again.\n");
        //     //     }
        //     //     else
        //     //     {
        //     //         while (getchar() != '\n');
        //     //         updateStudent = student_table.students[option-1];
        //     //         printf("\n%s's details\n", updateStudent.name);
        //     //         printf("%-10s %-20s %-25s %-5.1f\n",
        //     //             updateStudent.ID,
        //     //             updateStudent.name,
        //     //             updateStudent.programme,
        //     //             updateStudent.mark);
        //     //         update_student_record(&student_table.students[option-1]);
        //     //         update_run = 0;
        //     //     }
        //     // }
        //     printf("Update command executing!\n");
        //     execute_update_student_command(&student_table,&student_hash_table);


        // }

        // // DELETE JK
        // if (strcmp(cmd,"DELETE") == 0)
        // {
        //     int option;
        //     _Bool update_run = 1;
        //     display_all_students(&student_table);
        //     while (update_run)
        //     {
        //         printf("\nSelect a record to update: ");
        //         if (scanf("%d", &option) != 1)
        //         {
        //             printf("Invalid input, enter a number.\n");
        //             while (getchar() != '\n');
        //             continue;
        //         }
        //         if (option < 0 || option > student_table.row_count)
        //         {
        //             printf("Number out of range, try again.\n");
        //         }
        //         else
        //         {
        //             printf("Are you sure? Press Enter to confirm.\n");
        //             delete_student_record(&student_table, &option);
        //             update_run = 0;
        //         }
        //     }
        // }
        // // SAVE JK
        // if (strcmp(cmd,"SAVE") == 0)
        // {
        //     printf("Are you sure you want to save?\n");
        //     save_file(&student_table);
        // }


    }


    // CLI logic
    // Use ANSI
    // Use certain uni code characters to display nice stuff on the CLI
    // Have a temp text file to store data in case of crash. After execute command Save , the temp text file goes into main text file.
    //printf("\033[1;32mSUCCESS:\033[0m Record added successfully.\n");

    return 0;
}