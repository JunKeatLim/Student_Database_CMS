#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "file_io.h"
#include "utils.h"
#include "commands.h"
#include "constants.h"


int main(){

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
            break;
        }

        // Refactor the entire CLI logic into function pointer table 

        // OPEN
        // maintain a file open state/
        if (strcmp(cmd,"OPEN") == 0){
            printf("Open the file!\n");

            FILE* database_file_ptr = open_database_file(); // Will make it dynamic in the future

            if (!database_file_ptr){
                printf("CMS: "COLOR_RED "Failed" COLOR_RESET "to open database file\n");
            }


            file_io_read_CMS_metadata(&db_metadata,database_file_ptr);
            
            // At this piece of code , we will initialize all the datastructures since we opened the file
            if (init_student_table(&student_table)){
                perror("Error: failed to initialize student table\n");
            }

            if (init_hash_table(&student_hash_table)){
                perror("Error: Failed to initialize student hashtable.\n");
            }

            
            Student temp_student;
            // need to modify file_io_read_cms_data
            while (!(file_io_read_CMS_data(&temp_student, database_file_ptr))){
                if (add_student_to_student_table(&student_table, temp_student) != 0){
                    printf("CMS: Failed to add student - error.\n");
                }

                int student_index = student_table.row_count - 1;
                
                if (insert_student_into_hashentry(temp_student.ID, student_index, &student_hash_table) != 0){
                    printf("CMS: Failed to add student to hash table.\n");
                }

                
            }

            // testing the hash map to see if i can access it
            printf("\n\n\n\n\n%d %d %d\n", student_hash_table.count, student_hash_table.prime_index, student_hash_table.size);
            // int index = hash_function_fnv1a("2304567") % student_hash_table.size;
            // printf("%d\n",index);
            printf("The ID accessed from the hashtable using the hash function value. %s\n",student_hash_table.hash_entries_buckets[6]->ID);
            printf("Testing for Joshua Chen ID: %d\n", query_student_from_hashmap("2301234",&student_hash_table));
            printf("Testing for John Levoy ID: %d\n", query_student_from_hashmap("2201234",&student_hash_table)); // shld print 1;
            printf("Testing for Issac Teo ID: %d\n", query_student_from_hashmap("2304567",&student_hash_table)); 
            


            printf("It should be ID 2304567\n");
            printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET);
        }

        // SHOW ALL -> Also include SHOW ALL SORT BY ID ( aka sorting features )
        
        if (strstr(cmd, "SHOW")){

            if (strstr(cmd, "SUMMARY")){
                printf("show the summary\n");
                // if(show_database_summary(&student_table)){
                //     printf("An error occured \n");
                // };

                StudentSummary student_summary = show_database_summary(&student_table);

                printf("CMS: "COLOR_GREEN "SHOW SUMMARY SUCCESS" COLOR_RESET "\n");
                printf("Total number of students currently: %d\n", student_table.row_count);
                printf("Average mark of students: %f\n", student_summary.average_student_mark);
                printf("Student with highest mark: %s scored %.2f\n", student_summary.highest_student.name, student_summary.highest_student.mark);
                printf("Student with lowest mark: %s scored %.2f\n", student_summary.lowest_student.name, student_summary.lowest_student.mark);
                // Highest and lowest mark ( with student names)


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