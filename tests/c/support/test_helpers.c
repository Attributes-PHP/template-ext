#include "unity.h"
#include "test_helpers.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Helper function to check if a character is uppercase
static inline int is_uppercase(char c)
{
    return c >= 'A' && c <= 'Z';
}

// String to snake_case conversion function
char* to_snake_calc(const char* input)
{
    if (input == NULL || strlen(input) == 0) {
        char* result = emalloc(1);
        result[0] = '\0';
        return result;
    }
    
    // Allocate output buffer (worst case: every char becomes underscore + char)
    char* output = emalloc(strlen(input) * 2 + 1);
    size_t output_len = 0;
    int prev_was_separator = 0;
    
    for (size_t i = 0; input[i]; i++) {
        char c = input[i];
        
        // Handle separators: convert -, space to underscore
        if (c == '-' || c == ' ') {
            if (output_len > 0 && !prev_was_separator) {
                output[output_len++] = '_';
            }
            prev_was_separator = 1;
            continue;
        }
        
        // Handle uppercase letters
        if (is_uppercase(c)) {
            // Add underscore before uppercase letter (except at start)
            if (output_len > 0 && !prev_was_separator) {
                // Check if previous character was lowercase (camelCase)
                if (i > 0 && islower(input[i-1])) {
                    output[output_len++] = '_';
                }
            }
            output[output_len++] = tolower(c);
            prev_was_separator = 0;
        } else if (isalnum(c)) {
            // Just copy lowercase letters and numbers
            output[output_len++] = c;
            prev_was_separator = 0;
        } else {
            // Skip other special characters
            if (output_len > 0 && !prev_was_separator) {
                prev_was_separator = 1;
            }
        }
    }
    
    // Remove trailing underscore
    while (output_len > 0 && output[output_len - 1] == '_') {
        output_len--;
    }
    
    output[output_len] = '\0';
    
    return output;
}
