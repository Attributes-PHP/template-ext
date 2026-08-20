#include "unity.h"
#include "test_helpers.h"

// ============= Basic Cases =============

TEST_CASE("FirstName", "first_name")
TEST_CASE("firstName", "first_name")
TEST_CASE("first_name", "first_name")
TEST_CASE("first-name", "first_name")
TEST_CASE("first name", "first_name")
TEST_CASE("Name", "name")
TEST_CASE("HTTPResponse", "http_response")
TEST_CASE("user2Name", "user2_name")
TEST_CASE("getHTTPResponseCode", "get_http_response_code")
TEST_CASE("IOError", "io_error")
void test_to_snake_case_basic(const char* input, const char* expected) {
    char* result = to_snake_calc(input);
    TEST_ASSERT_EQUAL_STRING(expected, result);
    efree(result);
}

// ============= Edge Cases =============

void test_to_snake_empty_string(void) {
    char* result = to_snake_calc("");
    TEST_ASSERT_EQUAL_STRING("", result);
    efree(result);
}

void test_to_snake_single_character(void) {
    char* result = to_snake_calc("a");
    TEST_ASSERT_EQUAL_STRING("a", result);
    efree(result);
    
    result = to_snake_calc("A");
    TEST_ASSERT_EQUAL_STRING("a", result);
    efree(result);
}

void test_to_snake_all_uppercase(void) {
    char* result = to_snake_calc("HELLO");
    TEST_ASSERT_EQUAL_STRING("hello", result);
    efree(result);
}

void test_to_snake_all_lowercase(void) {
    char* result = to_snake_calc("hello");
    TEST_ASSERT_EQUAL_STRING("hello", result);
    efree(result);
}

void test_to_snake_numbers(void) {
    char* result = to_snake_calc("user2Name");
    TEST_ASSERT_EQUAL_STRING("user2_name", result);
    efree(result);
    
    result = to_snake_calc("123ABC");
    TEST_ASSERT_EQUAL_STRING("123abc", result);
    efree(result);
}

void test_to_snake_multiple_separators(void) {
    char* result = to_snake_calc("first  name");
    TEST_ASSERT_EQUAL_STRING("first_name", result);
    efree(result);
    
    result = to_snake_calc("first--name");
    TEST_ASSERT_EQUAL_STRING("first_name", result);
    efree(result);
    
    result = to_snake_calc("first - name");
    TEST_ASSERT_EQUAL_STRING("first_name", result);
    efree(result);
}

void test_to_snake_leading_trailing_separators(void) {
    char* result = to_snake_calc(" first_name ");
    TEST_ASSERT_EQUAL_STRING("first_name", result);
    efree(result);
    
    result = to_snake_calc("-first_name-");
    TEST_ASSERT_EQUAL_STRING("first_name", result);
    efree(result);
}

// ============= Special Characters =============

void test_to_snake_special_chars(void) {
    // Special characters should be removed
    char* result = to_snake_calc("first@name");
    TEST_ASSERT_EQUAL_STRING("first_name", result);
    efree(result);
    
    result = to_snake_calc("first.name");
    TEST_ASSERT_EQUAL_STRING("firstname", result);
    efree(result);
}

// ============= Consecutive Uppercase =============

void test_to_snake_consecutive_uppercase(void) {
    char* result = to_snake_calc("HTTPResponse");
    TEST_ASSERT_EQUAL_STRING("http_response", result);
    efree(result);
    
    result = to_snake_calc("XMLParser");
    TEST_ASSERT_EQUAL_STRING("xml_parser", result);
    efree(result);
    
    result = to_snake_calc("HTMLElement");
    TEST_ASSERT_EQUAL_STRING("html_element", result);
    efree(result);
}

// ============= Test Matrix for Multiple Values =============

// Test that single words remain unchanged
TEST_MATRIX(["hello", "world", "test", "name"])
void test_to_snake_single_word(const char* input) {
    char* result = to_snake_calc(input);
    TEST_ASSERT_EQUAL_STRING(input, result);
    efree(result);
}

// Test camelCase to snake_case
TEST_MATRIX(["camelCase", "PascalCase", "longVariableName"])
void test_to_snake_camel_case(const char* input) {
    char* result = to_snake_calc(input);
    // camelCase -> camel_case, PascalCase -> pascal_case, longVariableName -> long_variable_name
    char* expected = emalloc(strlen(input) * 2 + 1);
    size_t j = 0;
    for (size_t i = 0; input[i]; i++) {
        if (isupper(input[i]) && i > 0 && islower(input[i-1])) {
            expected[j++] = '_';
        }
        expected[j++] = tolower(input[i]);
    }
    expected[j] = '\0';
    TEST_ASSERT_EQUAL_STRING(expected, result);
    efree(expected);
    efree(result);
}

// Test that all uppercase single words become lowercase
TEST_MATRIX(["HELLO", "WORLD", "TEST", "NAME"])
void test_to_snake_all_uppercase_single_word(const char* input) {
    char* result = to_snake_calc(input);
    char expected[100];
    for (size_t i = 0; input[i]; i++) {
        expected[i] = tolower(input[i]);
    }
    expected[strlen(input)] = '\0';
    TEST_ASSERT_EQUAL_STRING(expected, result);
    efree(result);
}
