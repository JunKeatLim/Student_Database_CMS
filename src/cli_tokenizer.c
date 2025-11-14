#include <ctype.h>
#include <string.h>


// The tokenizer will split the user input by spaces
// Stores it into tokenizer array and returns it for it to be parsed.

int tokenize_cli_command(char *input, char *tokens[], int max_tokens){

    int count = 0;
    char *command_to_be_tokenized = input;

    while (*command_to_be_tokenized && count < max_tokens){

        while (isspace((unsigned char) *command_to_be_tokenized)) {
            command_to_be_tokenized++;
        }

        if (*command_to_be_tokenized == '\0'){
            break;
        }

        tokens[count++] = command_to_be_tokenized;

        while (*command_to_be_tokenized && !isspace((unsigned char) *command_to_be_tokenized)){
            command_to_be_tokenized++;
        }

        if (*command_to_be_tokenized){
            *command_to_be_tokenized = '\0';
            command_to_be_tokenized++;
        }
    }

    return count;
}