#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"


// util functions

void print_declaration_of_non_plagiarism(void){
    
    printf("                       DECLARATION                            \n");
    printf("%s"
        ,"SIT's policy on copying does not allow the students to copy source as\n"
        "well as assessment solutions from another person AI or other places.\n"
        "It is the student's responsibility to guarantee that their assessment\n"
        "solutions are their own work. Meanwhile, the students must also ensure\n"
        "that their work is not accessible by others. Where such plagiarism is\n"
        "detected, both of the assessments involved will received ZERO mark.\n"
        "\nWe hereby declare that:\n"
        "\u2022 We fully understand and agree to the abovementioned plagiarism policy.\n"
        "\u2022 We did not copy any code from others or from other places.\n"
        "\u2022 we did not share our codes with others or upload to any other places for public access and will not do that in the future \n"
        "\u2022 we agree that our project will receive Zero mark if there is any plagiarism detected.\n"
        "\u2022 We agree that we will not disclose any information or material of the group project to others or upload to any other places for public access.\n"
        "\u2022 We agree that we did not copy any code directly from AI generated sources\n"
        "\nDeclared by P5-1\n"
        "Team members:\n"
        "1. Erfan\n"
        "2. Chee Long\n"
        "3. Jun Keat\n"
        "4. Joel\n"
        "5. Jia Rong"
        "\nDate: (please insert the date when you submit your group project)\n"
    );
}



void print_mark_info(const char* label, const Student *student, int count){

    if (count == 1) {
        printf("%s: %s (%.1f)\n", label, student->name, student->mark);
    } else {
        printf("%s: %s (%.1f) and %d others\n", label, student->name, student->mark, count - 1);
    }

}




