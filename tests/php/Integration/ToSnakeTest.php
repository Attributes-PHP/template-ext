<?php

namespace TemplateExt\Tests\Integration;

use TemplateExt\to_snake;

it('converts camelCase to snake_case', function () {
    expect(to_snake('camelCase'))->toBe('camel_case');
    expect(to_snake('PascalCase'))->toBe('pascal_case');
    expect(to_snake('longVariableName'))->toBe('long_variable_name');
});

it('converts PascalCase to snake_case', function () {
    expect(to_snake('FirstName'))->toBe('first_name');
    expect(to_snake('HTTPResponse'))->toBe('http_response');
    expect(to_snake('XMLParser'))->toBe('xml_parser');
});

it('converts kebab-case to snake_case', function () {
    expect(to_snake('first-name'))->toBe('first_name');
    expect(to_snake('long-variable-name'))->toBe('long_variable_name');
});

it('converts space separated to snake_case', function () {
    expect(to_snake('first name'))->toBe('first_name');
    expect(to_snake('long variable name'))->toBe('long_variable_name');
});

it('handles already snake_case strings', function () {
    expect(to_snake('first_name'))->toBe('first_name');
    expect(to_snake('long_variable_name'))->toBe('long_variable_name');
});

it('handles empty string', function () {
    expect(to_snake(''))->toBe('');
});

it('handles single character', function () {
    expect(to_snake('a'))->toBe('a');
    expect(to_snake('A'))->toBe('a');
});

it('handles all uppercase', function () {
    expect(to_snake('HELLO'))->toBe('hello');
    expect(to_snake('WORLD'))->toBe('world');
});

it('handles all lowercase', function () {
    expect(to_snake('hello'))->toBe('hello');
    expect(to_snake('world'))->toBe('world');
});

it('handles numbers', function () {
    expect(to_snake('user2Name'))->toBe('user2_name');
    expect(to_snake('123ABC'))->toBe('123abc');
});

it('handles multiple separators', function () {
    expect(to_snake('first  name'))->toBe('first_name');
    expect(to_snake('first--name'))->toBe('first_name');
});

it('handles leading and trailing separators', function () {
    expect(to_snake(' first_name '))->toBe('first_name');
    expect(to_snake('-first_name-'))->toBe('first_name');
});

it('handles consecutive uppercase letters', function () {
    expect(to_snake('HTTPResponse'))->toBe('http_response');
    expect(to_snake('XMLParser'))->toBe('xml_parser');
    expect(to_snake('IOError'))->toBe('io_error');
});
