#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "template_ext.h"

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

/* Pascal's triangle function - computes binomial coefficient C(n, k) */
PHP_FUNCTION(pascal_triangle)
{
    zend_long n, k;
    
    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_LONG(n)
        Z_PARAM_LONG(k)
    ZEND_PARSE_PARAMETERS_END();
    
    if (n < 0 || k < 0 || k > n) {
        php_error_docref(NULL, E_WARNING, "Invalid parameters: n and k must be non-negative, and k must be <= n");
        RETURN_FALSE;
    }
    
    /* Compute binomial coefficient C(n, k) = n! / (k! * (n-k)!) */
    /* Using iterative approach to avoid overflow for reasonable values */
    zend_long result = 1;
    zend_long i;
    
    /* C(n, k) = C(n, n-k), so use the smaller k for efficiency */
    if (k > n - k) {
        k = n - k;
    }
    
    for (i = 1; i <= k; i++) {
        result = result * (n - k + i) / i;
    }
    
    RETURN_LONG(result);
}

/* Hello world function */
PHP_FUNCTION(hello_world)
{
    php_printf("Hello, World!\n");
    RETURN_TRUE;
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
