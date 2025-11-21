#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "cli_parser.h"

// Case-Insensitive String Compare (e.g., "mark" == "Mark")
static int strings_equal_ci(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == *b;
}

// Case-Insensitive Prefix Check
static int starts_with_ci(const char *str, const char *prefix) {
    while (*prefix) {
        if (tolower((unsigned char)*str) != tolower((unsigned char)*prefix)) return 0;
        str++; prefix++;
    }
    return 1;
}

// Helper to identify keys
static int is_next_token_a_key(const char *str) {
    if (!str) return 0;
    if (starts_with_ci(str, "ID=")) return 1;
    if (starts_with_ci(str, "Name=")) return 1;
    if (starts_with_ci(str, "Programme=")) return 1;
    if (starts_with_ci(str, "Mark=")) return 1;
    return 0;
}

StatusCode parse_kv_args(const char *raw_args, ParsedArgs *out_args, char *error_msg) {
    memset(out_args, 0, sizeof(ParsedArgs));
    if (error_msg) error_msg[0] = '\0'; 

    if (!raw_args) return STATUS_OK;

    char buffer[MAX_COMMAND_LENGTH];
    strncpy(buffer, raw_args, MAX_COMMAND_LENGTH - 1);
    buffer[MAX_COMMAND_LENGTH - 1] = '\0';

    char *cursor = buffer;
    int is_first_pair = 1;

    while (*cursor != '\0') {
        while (*cursor && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;

        char *eq_pos = strchr(cursor, '=');
        if (!eq_pos) {
            if (error_msg) snprintf(error_msg, 256, "Missing '=' after key");
            return ERROR_INVALID_FORMAT;
        }

        *eq_pos = '\0'; 
        char *key = cursor;
        char *value_start = eq_pos + 1;

        if(is_first_pair){
            if (!strings_equal_ci(key, "ID")) {
                if (error_msg) snprintf(error_msg, 256, "Strict format: 'ID' must be the first field.");
                return ERROR_INVALID_FORMAT;
            }
            is_first_pair = 0;
        }
        
        //Value Parsing Logic 
        char value[128] = {0};
        char *val_cursor = value_start;
        while (*val_cursor && isspace((unsigned char)*val_cursor)) val_cursor++;
        char *actual_val_start = val_cursor;

        char *end_of_val = actual_val_start;
        char *scan = actual_val_start;

        while (*scan != '\0') {
            if (isspace((unsigned char)*scan)) {
                char *next_word = scan;
                while (*next_word && isspace((unsigned char)*next_word)) next_word++;
                if (*next_word == '\0') { end_of_val = scan; break; }
                if (is_next_token_a_key(next_word)) { end_of_val = scan; break; }
            }
            scan++;
            if (*scan == '\0') end_of_val = scan; 
        }

        size_t len = end_of_val - actual_val_start;
        if (len >= 127) len = 127;
        strncpy(value, actual_val_start, len);
        value[len] = '\0';

        // Trim Trailing Spaces
        char *v_end = value + strlen(value) - 1;
        while (v_end > value && isspace((unsigned char)*v_end)) {
            *v_end = '\0';
            v_end--;
        }

        cursor = end_of_val;

        // Assign to out_args based on key
        if (strings_equal_ci(key, "ID")) {
            if (strlen(value) != 7) {
                if (error_msg) snprintf(error_msg, 256, "ID must be exactly 7 digits (Got %zu)", strlen(value));
                return ERROR_INVALID_FORMAT;
            }
            for (int i = 0; i < 7; i++) {
                if (!isdigit((unsigned char)value[i])) {
                    if (error_msg) snprintf(error_msg, 256, "ID must contain only numbers (0-9)");
                    return ERROR_INVALID_FORMAT;
                }
            }
            strncpy(out_args->ID, value, MAX_ID_LENGTH - 1);
            out_args->fields_present_flags |= FIELD_ID;
        } 
        else if (strings_equal_ci(key, "Name")) {
            strncpy(out_args->name, value, MAX_NAME_LENGTH - 1);
            out_args->fields_present_flags |= FIELD_NAME;
        } 
        else if (strings_equal_ci(key, "Programme")) {
            strncpy(out_args->programme, value, MAX_PROGRAMME_LENGTH - 1);
            out_args->fields_present_flags |= FIELD_PROGRAMME;
        } 
        else if (strings_equal_ci(key, "Mark")) {
            char *endptr;
            float val = strtof(value, &endptr);
            
            if (value == endptr || *endptr != '\0') {
                if (error_msg) snprintf(error_msg, 256, "Mark '%s' is not a valid number", value);
                return ERROR_INVALID_FORMAT;
            }
            if (val < 0.0f || val > 100.0f) {
                 if (error_msg) snprintf(error_msg, 256, "Mark must be between 0 and 100");
                 return ERROR_INVALID_FORMAT; 
            }
            out_args->mark = val;
            out_args->fields_present_flags |= FIELD_MARK;
        } 
    }
    return STATUS_OK;
}