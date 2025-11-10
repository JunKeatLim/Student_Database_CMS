#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "commands.h"
#include "utils.h"
#include "file_io.h"





void command_parser(const char *cmd, CLI_Context *cli_context){

    if (!cmd || strlen(cmd) == 0) return;

    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0'; // currently a single char cant be entered into our cli program because of this line.
    copy[strcspn(copy, "\n")] = '\0';

    char *token = strtok(copy, " ");
    if (!token) return;

    // Iterate though the command table to find the command.
    for (int i = 0; commands[i].name != NULL; i++){
        
        if (strcmp(token, commands[i].name) == 0){
            commands[i].func(cmd, cli_context);
            return;
        }

    }

    printf("CMS: Unknown command: %s\n",cmd);
}








void execute_open_command(StudentTable *student_table, HashTable *student_hash_table, DatabaseMetaData *db_metadata){

 
    FILE* database_file_ptr = open_database_file(); // Will make it dynamic in the future

    if (!database_file_ptr){
        printf("CMS: "COLOR_RED "Failed" COLOR_RESET "to open database file\n");
    }

    file_io_read_CMS_metadata(db_metadata,database_file_ptr);
            
            // At this piece of code , we will initialize all the datastructures since we opened the file
    if (init_student_table(student_table)){
        perror("Error: failed to initialize student table\n");
    }
    if (init_hash_table(student_hash_table)){
        perror("Error: Failed to initialize student hashtable.\n");
    }

    Student temp_student;
            // need to modify file_io_read_cms_data
    while (!(file_io_read_CMS_data(&temp_student, database_file_ptr))){
        if (add_student_to_student_table(student_table, temp_student) != 0){
            printf("CMS: Failed to add student - error.\n");
            }

        int student_index = student_table->row_count - 1;
                
        if (insert_student_into_hashentry(temp_student.ID, student_index, student_hash_table) != 0){
            printf("CMS: Failed to add student to hash table.\n");
            }   
        }

    fclose(database_file_ptr);
    printf("CMS: "COLOR_GREEN"The database file is successfully opened."COLOR_RESET);

}


void execute_show_student_summary(StudentTable *student_table){
    if (student_table->row_count == 0) {
        printf("CMS: No student records found. Cannot show summary.\n");
        return;
    }

    StudentSummary student_summary = show_database_summary(student_table);

    printf("CMS: "COLOR_GREEN "SHOW SUMMARY SUCCESS" COLOR_RESET "\n");
    printf("Total number of students currently: %d\n", student_table->row_count);
    printf("Average mark of students: %.2f\n", student_summary.average_student_mark);
    print_mark_info("Highest mark",&student_summary.highest_student,student_summary.highest_count);
    print_mark_info("Lowest mark",&student_summary.lowest_student,student_summary.lowest_count);
    // printf("Student with highest mark: %s scored (%.2f) and %d others. %d scored the same\n",
    //     student_summary.highest_student.name,
    //     student_summary.highest_student.mark,
    //     (student_summary.highest_count) - 1);
    // printf("Student with lowest mark: %s scored %.2f. %d scored the same\n",
    //     student_summary.lowest_student.name,
    //     student_summary.lowest_student.mark,
    //     (student_summary.lowest_count) - 1);
    
}


void execute_advanced_statistics(StudentTable *student_table){
    StudentStatistics stats = calculate_advanced_statistics(student_table);
    printf("Total number of students: %d\n", student_table->row_count);
    if (stats.has_statistics == 0){
        printf("CMS: "COLOR_RED "Not enough data (requires at least 2 students) to calculate advanced statistics." COLOR_RESET "\n");
        return;
    }

    printf("CMS: "COLOR_GREEN "ADVANCED STATISTICS" COLOR_RESET "\n");
    printf("Median mark: %.2f\n", stats.median_mark);
    printf("Variance: %.2f\n", stats.variance);
    printf("Standard deviation: %.2f\n", stats.standard_deviation);
    printf("Mode: %.2f - %.2f (Amount of students: %.2f)\n", stats.mode_range_start, stats.mode_range_end, stats.mode_range_count);
}

void execute_show_all_students(StudentTable *student_table){
    if (student_table->row_count == 0) {
        printf("CMS: No student records found.\n");
        return;
    }

    printf("CMS: " COLOR_GREEN "SHOW ALL SUCCESS" COLOR_RESET "\n");

    printf("%-10s %-20s %-20s %-10s %-12s\n", "ID", "Name", "Programme", "Mark", "Study Hours");
    printf("--------------------------------------------------------------------------\n");


    for (int i = 0; i < student_table->row_count; i++) {
        Student* s = &student_table->students[i];
        
        printf("%-10s %-20s %-20s %-10.2f %-12.2f\n", s->ID, s->name, s->programme, s->mark, s->study_hours); 
    }
    printf("--------------------------------------------------------------------------\n");
}


void execute_update_student_command(StudentTable *student_table, HashTable *student_hash_table){

    UpdateStudentParams update_params = {0};
    // char *raw_update_command[256]; // Replace it with max command length constant
    // printf("P5_1:\n");
    // fgets(raw_update_command, sizeof(raw_update_command), stdin);
    // Parse commands here and get the fields that the user wants to update
    //update_command_parser(*raw_update_command, &update_params);


    // database function to update student record



}

int update_command_parser(const char *raw_cmd, UpdateStudentParams *update_params){

    char command[256];
    strncpy(command, raw_cmd, 255);
    command[255] = '\0';

    char *token = strtok(command, " ");

    if (token == NULL || strcmp(token, "UPDATE") != 0){
        return 1; // Fail
    }

    char key[64];
    char value[128];

    while ((token = strtok(NULL, " ")) != NULL){
        printf("%s token\n",token);

        sscanf(token, "%63[^=]=%127s", key, value); // Error validate this + check the size of char and vALUE . basically change the char and value
        //printf("Key: %s Value (while): %s\n", key, value);
        
        // Now that the update parser works , go and fix the update logic.
        // Fix it to lookup hashtable and etc
        //


        if (strcmp(key, "ID") == 0){
            strncpy(update_params->ID, value, MAX_ID_LENGTH-1);
            update_params->ID[MAX_ID_LENGTH-1] = '\0';
            printf("Key: %s Value: %s\n", key, value);
        }

        else if (strcmp(key, "Name") == 0){
            strncpy(update_params->name, value, MAX_NAME_LENGTH-1);
            update_params->name[MAX_NAME_LENGTH-1] = '\0';
            update_params->update_name_flag = 1;
            printf("Key: %s Value: %s\n", key, value);
        }
        else if (strcmp(key, "Programme") == 0) {
            strncpy(update_params->programme, value, MAX_PROGRAMME_LENGTH-1);
            update_params->programme[MAX_PROGRAMME_LENGTH-1] = '\0';
            update_params->update_programme_flag = 1;
            printf("Key: %s Value: %s\n", key, value);
        } 
        else if (strcmp(key, "Mark") == 0) {
            update_params->mark = atof(value);
            update_params->update_mark_flag = 1;
            printf("Key: %s Value: %s\n", key, value);
        } 
        else if (strcmp(key, "Study_hours") == 0) {
            update_params->study_hours = atof(value);
            update_params->update_study_hours_flag = 1;
            printf("Key: %s Value: %s\n", key, value);
        }


    }
    return 0; // Update sucess proceed with update database func

}


void handle_show_command(const char *user_cmd,CLI_Context *cli_context){

    char copy[MAX_COMMAND_LENGTH];
    strncpy(copy, user_cmd, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';

    char *token = strtok(copy, " ");
    token = strtok(NULL, " ");

    if (!token){
        printf("CMS: Please provide a subcommand (ALL, SUMMARY, STATISTICS)\n");
        return;
    }

    if (strcmp(token, "ALL") == 0){
        execute_show_all_students(cli_context->student_table);
    }
    else if (strcmp(token, "SUMMARY") == 0){
        execute_show_student_summary(cli_context->student_table);
    }
    else if (strcmp(token, "STATISTICS") == 0){
        execute_advanced_statistics(cli_context->student_table);
    }
    else {
        printf("CMS: Unknown SHOW subcommand: %s\n",token);
    }



};

void handle_open_command(const char *user_cmd,CLI_Context *cli_context){

    execute_open_command(cli_context->student_table, cli_context->hash_table, cli_context->db_metadata);
    
};

void handle_query_command(const char *user_cmd,CLI_Context *cli_context){};

void handle_delete_command(const char *user_cmd,CLI_Context *cli_context){};

void handle_insert_command(const char *user_cmd,CLI_Context *cli_context){};

void handle_update_command(const char *user_cmd,CLI_Context *cli_context){

    UpdateStudentParams update_params = {0};
    if(!update_command_parser(user_cmd, &update_params)){
        // Success

        printf("%s %f %s %s \n", update_params.ID, update_params.mark, update_params.name, update_params.programme);
    }


};

void handle_save_command(const char *user_cmd,CLI_Context *cli_context){};


CommandEntry commands[] = {

    {.name="SHOW", .func=handle_show_command},
    {.name="OPEN", .func=handle_open_command},
    {.name="SAVE", .func=handle_save_command},
    {.name="UPDATE", .func=handle_update_command},
    {.name="INSERT", .func=handle_insert_command},
    {.name="DELETE", .func=handle_delete_command},
    {.name=NULL,.func=NULL}
    
};