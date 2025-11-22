/**
 * @file save_command.c
 * @brief Implementation of the SAVE command logic.
 * @author P5-1 Team
 * @date 2025-11-23
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>
#include "errors.h"
#include "models/student_table.h"
#include "models/hash_table.h"
#include "file_io.h"
#include "utils.h"


StatusCode execute_save_command(StudentTable *student_table){

    StatusCode status = save_file(student_table);
    return status;
}