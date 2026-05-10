
 // My Implementatin strategy is becuse 
 // Because the maximum possible factors for n <= 10^15 is around 40,000 i will use a dynamic array to store the factors.
 // I will loop from 1 to sqrt(n) 
 // For every i that divides n, we discover up to TWO factors:
 // the small factor  : i which will add to the factors array
 // the large factor  : n / i  I will add to the factors array if it's different from i (to avoid duplicates when n is a perfect square).
 // After collecting all factors, I will sort the factors array in ascending order using qsort.
 // Finally, I will check if p is a valid index (1-based) and return the p-th factor or 0 if p is out of bounds.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Comparison function for qsort (to sort ascending)
int compare(const void *a, const void *b) {
    long la = *(long*)a;
    long lb = *(long*)b;
    if (la < lb) return -1;
    if (la > lb) return 1;
    return 0;
}

long pthFactor(long n, long p) {
    // So allocate a dynamic array
    long *factors = malloc(50000 * sizeof(long));
    if (factors == NULL) {
        return 0; // Memory allocation failed
    }
    
    int count = 0;
    
    // Loop from 1 to sqrt(n)
    for (long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            // Add the smaller factor
            factors[count++] = i;
            
            // Add the larger only if it's different from the smaller factor
            if (i != n / i) {
                factors[count++] = n / i;
            }
        }
    }
    
    // Sort the factors array
    qsort(factors, count, sizeof(long), compare);
    
    // Check if p is valid (1-based indexing)
    long result;
    if (p > count) {
        result = 0;
    } else {
        result = factors[p - 1]; //array indices start at 0
    }
    
    // Free allocated memory
    free(factors);
    
    return result;
}

// Test the function
int main() {
    long n, p;
    
    // I have made dynamic to prompting the user for input values of n and p to allow for testing with different inputs.
    printf("=== Find the p-th Factor ===\n\n");
    printf("Enter the value of n: ");
    scanf("%ld", &n);
    
    printf("Enter the value of p: ");
    scanf("%ld", &p);
    
    // Validate inputs because of my implementation strategy and constraints
    if (n < 1 || n > 1000000000000000) { // 10^15
        printf("Error: n must be between 1 and 10^15\n");
        return 1;
    }
    
    if (p < 1) {
        printf("Error: p must be at least 1\n");
        return 1;
    }
    
    // This call the function to find the p-th factor of n and stores the result in a variable for display.
    long result = pthFactor(n, p);
    
    //This shows the result
    printf("\nResult: %ld\n", result);
    
    return 0;
}