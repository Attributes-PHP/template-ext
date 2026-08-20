# Template Extension

**Template Extension** is a hello world PHP extension template with Pascal's triangle functionality.

## Features

- `hello_world()` - A simple hello world function
- `pascal_triangle(int $n, int $k)` - Computes binomial coefficient C(n, k) from Pascal's triangle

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

use TemplateExt\hello_world;
use TemplateExt\pascal_triangle;

// Hello world
hello_world(); // Outputs: Hello, World!

// Pascal's triangle - binomial coefficients
// C(5, 2) = 10 (5 choose 2)
pascal_triangle(5, 2); // Returns: 10

// C(10, 5) = 252
pascal_triangle(10, 5); // Returns: 252
```

## Development

### Prerequisites

- PHP 8.2 or later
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
  - Tests Pascal's triangle calculation logic
  
- **PHP Integration Tests**: Located in `tests/php/` using PestPHP
  - Tests the PHP extension functions

## License

Template Extension is open-sourced software licensed under the **[MIT license](https://opensource.org/licenses/MIT)**.
