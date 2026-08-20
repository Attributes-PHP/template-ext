<?php

namespace TemplateExt\Tests\Integration;

use TemplateExt\hello_world;
use TemplateExt\pascal_triangle;

it('hello_world returns true', function () {
    expect(hello_world())->toBeTrue();
});

it('pascal_triangle computes binomial coefficients', function () {
    expect(pascal_triangle(0, 0))->toBe(1);
    expect(pascal_triangle(1, 0))->toBe(1);
    expect(pascal_triangle(1, 1))->toBe(1);
    expect(pascal_triangle(2, 1))->toBe(2);
    expect(pascal_triangle(3, 1))->toBe(3);
    expect(pascal_triangle(4, 2))->toBe(6);
    expect(pascal_triangle(5, 2))->toBe(10);
    expect(pascal_triangle(5, 3))->toBe(10);
});

it('pascal_triangle returns 0 for invalid inputs', function () {
    expect(pascal_triangle(-1, 0))->toBe(0);
    expect(pascal_triangle(5, -1))->toBe(0);
    expect(pascal_triangle(5, 6))->toBe(0);
});

it('pascal_triangle demonstrates symmetry', function () {
    // C(n, k) = C(n, n-k)
    expect(pascal_triangle(10, 3))->toBe(pascal_triangle(10, 7));
    expect(pascal_triangle(8, 2))->toBe(pascal_triangle(8, 6));
    expect(pascal_triangle(15, 5))->toBe(pascal_triangle(15, 10));
});
