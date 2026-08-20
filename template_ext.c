#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "template_ext.h"
#include <ctype.h>
#include <string.h>

/* Module startup */
PHP_MINIT_FUNCTION(template_ext)
{
    return SUCCESS;
}

/* Module shutdown */
PHP_MSHUTDOWN_FUNCTION(template_ext)
{
    return SUCCESS;
}

/* Request startup */
PHP_RINIT_FUNCTION(template_ext)
{
    return SUCCESS;
}

/* Request shutdown */
PHP_RSHUTDOWN_FUNCTION(template_ext)
{
    return SUCCESS;
}

/* Module info */
PHP_MINFO_FUNCTION(template_ext)
{
    php_info_print_table_start();
    php_info_print_table_header(2, "template_ext", "enabled");
    php_info_print_table_end();
    
    DISPLAY_INI_ENTRIES();
}

/* Helper function to check if a character is uppercase */
static inline int is_uppercase(char c)
{
    return c >= 'A' && c <= 'Z';
}

/* Helper function to check if a character is alphanumeric */
static inline int is_alphanumeric(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

/* Converts a string to snake_case */
PHP_FUNCTION(to_snake)
{
    char *input;
    size_t input_len;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STRING(input, input_len)
    ZEND_PARSE_PARAMETERS_END();
    
    if (input_len == 0) {
        RETURN_EMPTY_STRING();
    }
    
    // Allocate output buffer (worst case: every char becomes underscore + char)
    char *output = emalloc(input_len * 2 + 1);
    size_t output_len = 0;
    int prev_was_separator = 0;
    
    for (size_t i = 0; i < input_len; i++) {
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
        } else if (is_alphanumeric(c)) {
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
    
    RETVAL_STRINGL(output, output_len);
    efree(output);
}

/* Module entry */
zend_module_entry template_ext_module_entry = {
    STANDARD_MODULE_HEADER,
    EXTENSION_NAME,
    ext_functions,
    PHP_MINIT(template_ext),
    PHP_MSHUTDOWN(template_ext),
    PHP_RINIT(template_ext),
    PHP_RSHUTDOWN(template_ext),
    PHP_MINFO(template_ext),
    EXTENSION_VERSION,
    STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_TEMPLATE_EXT
ZEND_GET_MODULE(template_ext)
#endif
