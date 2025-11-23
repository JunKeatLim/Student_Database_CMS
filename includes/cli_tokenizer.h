/**
 * @file cli_tokenizer.h
 * @brief Simple whitespace tokenizer.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Helper utility to split command strings into individual tokens based on spaces.
 */

#ifndef CLI_TOKENIZER_H
#define CLI_TOKENIZER_H


int tokenize_cli_command(char *input, char *tokens[], int max_tokens);


#endif