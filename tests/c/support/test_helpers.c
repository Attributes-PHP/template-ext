#include "unity.h"
#include "test_helpers.h"
#include <stdlib.h>

// Pascal's triangle calculation function
// Computes binomial coefficient C(n, k) = n! / (k! * (n-k)!)
long pascal_triangle_calc(long n, long k) {
    // Handle invalid cases
    if (n < 0 || k < 0 || k > n) {
        return 0;
    }
    
    // C(n, k) = C(n, n-k), so use the smaller k for efficiency
    if (k > n - k) {
        k = n - k;
    }
    
    // Compute using iterative approach to avoid overflow
    long result = 1;
    for (long i = 1; i <= k; i++) {
        result = result * (n - k + i) / i;
    }
    
    return result;
}
