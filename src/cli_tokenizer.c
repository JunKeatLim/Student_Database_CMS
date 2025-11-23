/**
 * @file cli_tokenizer.c
 * @brief Implementation of the string tokenizer.
 * @author P5-1 Team
 * @date 2025-11-23
 */

#include <ctype.h>
#include <string.h>


/**
 * @brief Splits an input string into an array of tokens.
 * * Modifies the input string in-place by inserting null terminators.
 * * @param input The mutable string to tokenize.
 * @param tokens Array of pointers to store the start of each token.
 * @param max_tokens The maximum capacity of the tokens array.
 * @return The number of tokens found.
 */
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