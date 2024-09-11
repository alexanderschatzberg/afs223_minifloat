#include "minifloat.h"

#include <stdint.h>
#include <stdio.h>

// Utility functions

/*
 * Helper method to return 0 if mini_eq produced the expected result
 *   Otherwise prints an error message and returns 1
 */
int eq_check(uint8_t mini1, uint8_t mini2, int expected) {
    int result = mini_eq(mini1, mini2);
    if (result == expected) {
        return 0;
    }
    else {
        printf("Equality between %02x and %02x: expected %d, got %d\n",
            mini1, mini2, expected, result);
        return 1;
    }
}

/*
 * Helper method to return 0 if mini_add produced the expected result
 *   Otherwise prints an error message and returns 1
 */
int add_check(uint8_t mini1, uint8_t mini2, uint8_t expected) {
    uint8_t result = mini_add(mini1, mini2);
    if (result == expected) {
        return 0;
    }
    else {
        printf("Adding %02x and %02x: expected %02x, got %02x\n",
            mini1, mini2, expected, result);
        return 1;
    }
}

/*
 * Helper method to return 0 if mini_mul produced the expected result
 *   Otherwise prints an error message and returns 1
 */
int mul_check(uint8_t mini1, uint8_t mini2, uint8_t expected) {
    uint8_t result = mini_mul(mini1, mini2);
    if (result == expected) {
        return 0;
    }
    else {
        printf("Multiplying %02x and %02x: expected %02x, got %02x\n",
            mini1, mini2, expected, result);
        return 1;
    }
}

// Tests

/*
 * Tests mini_eq
 */
int test_eq(void) {
    int errors = 0;

    errors += eq_check(0x00, 0x00, 1);
    errors += eq_check(0x01, 0x00, 0);
    errors += eq_check(0xf0, 0x00, 1);
    errors += eq_check(0x80, 0x70, 1);

    // Add at least 4 more tests here
    errors += eq_check(0x1c, 0x26, 1); // Random example of overlap 
    errors += eq_check(0xFF, 0xEF, 0); // Highest/lowest numbers 
    errors += eq_check(0x80, 0x00, 1); // positive and negative 0s 
    errors += eq_check(0xFF, 0xFF, 1); // -30 and -30 

    return errors;
}

/*
 * Tests mini_add
 */
int test_add(void) {
    int errors = 0;

    errors += add_check(0x01, 0x01, 0x02);
    errors += add_check(0x11, 0x01, 0x03);
    errors += add_check(0x98, 0x82, 0x99);
    errors += add_check(0x2a, 0xc1, 0x1c);

    // Add at least 4 more tests here
    errors += add_check(0xFF, 0xFF, 0xFF); // most negative number
    errors += add_check(0x7F, 0x7F, 0x7F); // most positive number 
    errors += add_check(0xFF, 0x01, 0xFF); // Adding a small positive number doesn't change large negative number 
    errors += add_check(0xFF, 0x81, 0xFF); // small negative to large negative 
    errors += add_check(0x7F, 0x01, 0x7F); // Adding a small positive number doesn't change large positive number 
    errors += add_check(0x00, 0x00, 0x00); // 0 + 0 = 0
    errors += add_check(0x00, 0x00, 0x00); // 0 + 0 = 0 
    errors += add_check(0xFF, 0x7F, 0x00); // -30 + 15 = -15

    return errors;
}

/*
 * Tests mini_mul
 */
int test_mul(void) {
    int errors = 0;

    errors += mul_check(0x38, 0x4c, 0x4c);
    errors += mul_check(0x7f, 0x00, 0x00);
    errors += mul_check(0xa8, 0x39, 0xa9);
    errors += mul_check(0x3c, 0x3c, 0x49);

    // Add at least 4 more tests here
    errors += mul_check(0x00, 0x00, 0x00);
    errors += mul_check(0xFF, 0x00, 0x00);
    errors += mul_check(0x00, 0x7F, 0x00);
    errors += mul_check(0x38, 0x7F, 0x7F);
    errors += mul_check(0x38, 0xFF, 0xFF);
    errors += mul_check(0x28, 0xFF, 0xEF);
    errors += mul_check(0x7F, 0x28, 0x6F);


    return errors;
}

int main(void) {
    int errors;
    errors = test_eq();
    printf("\n");
    printf("test_eq %s with %d errors\n", errors == 0 ? "passed" : "failed", errors);
    printf("\n");
    errors = test_add();
    printf("\n");
    printf("test_add %s with %d errors\n", errors == 0 ? "passed" : "failed", errors);
    printf("\n");
    errors = test_mul();
    printf("\n");
    printf("test_mul %s with %d errors\n", errors == 0 ? "passed" : "failed", errors);
    printf("\n");
}
