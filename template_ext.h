/*
 * Header for template-ext PHP extension
 */

#ifndef TEMPLATE_EXT_H
#define TEMPLATE_EXT_H

#define EXTENSION_NAME "template_ext"
#define EXTENSION_VERSION "1.0.0"

static const zend_function_entry ext_functions[] = {
    ZEND_FE(hello_world, NULL)
    ZEND_FE(pascal_triangle, NULL)
    ZEND_FE_END
};

#endif /* TEMPLATE_EXT_H */
