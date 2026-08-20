# Template Extension

**Template Extension** is a PHP extension template with string to_snake_case conversion functionality.

## Features

- `to_snake(string $input)` - Converts strings to snake_case format

## Supported Conversions

- camelCase → snake_case
- PascalCase → snake_case
- kebab-case → snake_case
- Space separated → snake_case
- Already snake_case → snake_case (unchanged)

## Installation

```bash
# Build and install the extension
phpize && ./configure --enable-template-ext
make
make install
```

## Usage

```php
<?php

use TemplateExt\to_snake;

// camelCase to snake_case
to_snake('camelCase');           // Returns: "camel_case"
to_snake('longVariableName');    // Returns: "long_variable_name"

// PascalCase to snake_case
to_snake('FirstName');           // Returns: "first_name"
to_snake('HTTPResponse');        // Returns: "http_response"

// kebab-case to snake_case
to_snake('first-name');          // Returns: "first_name"

// Space separated to snake_case
to_snake('first name');          // Returns: "first_name"

// Already snake_case
to_snake('first_name');          // Returns: "first_name"
```

## Development

### Prerequisites

- PHP 8.1 or later
- Ceedling for C unit tests
- Composer for PHP tests

### Building

```bash
task build
```

### Testing

```bash
# Run all tests (C unit tests + PHP integration tests)
task test

# Run C unit tests only
task test:unit

# Run PHP integration tests only
task test:integration

# Run linter
task lint
```

## Testing Structure

- **C Unit Tests**: Located in `tests/c/` using Ceedling with Unity test framework
  - Uses `TEST_CASE` and `TEST_MATRIX` macros for parameterized testing
  - Tests string to snake_case conversion logic
  
- **PHP Integration Tests**: Located in `tests/php/` using PestPHP
  - Tests the PHP extension functions

## License

Template Extension is open-sourced software licensed under the **[MIT license](https://opensource.org/licenses/MIT)**.
