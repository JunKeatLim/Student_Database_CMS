/**
 * @file cli_parser.h
 * @brief Key-Value pair parser for complex commands.
 * @author P5-1 Team
 * @date 2025-11-23
 * * Provides functionality to parse argument strings in the format 
 * "ID=123 Name=John Mark=90.0". It handles field validation and extraction.
 */

#ifndef CLI_PARSER_H
#define CLI_PARSER_H

#include "constants.h"
#include "errors.h" 
#include <stdbool.h>

#define FIELD_ID          (1 << 0)
#define FIELD_NAME        (1 << 1)
#define FIELD_PROGRAMME   (1 << 2)
#define FIELD_MARK        (1 << 3)

typedef struct ParsedArgs {
    char ID[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    char programme[MAX_PROGRAMME_LENGTH];
    float mark;
    
    int fields_present_flags;
} ParsedArgs;

StatusCode parse_kv_args(const char *raw_args, ParsedArgs *out_args, char *error_msg);

#endif