#include "minifloat.h"

#include <stdint.h>
#include <stdio.h>

// Utility functions

/*
 * Helper method to return 0 if cylinder_area returned within the threshold
 *   of double_cylinder_area using the converted doubles of the same minifloats
 * Otherwise prints an error message and returns 1
 */
int area_check(uint8_t mini1, uint8_t mini2, double threshold) {
    uint8_t mini_result = cylinder_area(mini1, mini2);
    double mini_double = mini_to_double(mini_result);

    double double_result = double_cylinder_area(
        mini_to_double(mini1),
        mini_to_double(mini2));

    double diff = mini_double - double_result;
    // make the difference positive
    if (diff < 0) {
        diff *= -1;
    }
    if (diff <= threshold) {
        return 0;
    }
    else {
        printf("Area with base %02x and height %02x:\n", mini1, mini2);
        printf("  expected a result within threshold %lf of %lf, got %lf\n",
            threshold, double_result, mini_double);
        return 1;
    }
    return 0;
}

/*
 * Helper method to return 0 if cylinder_volume returned within the threshold
 *   of double_cylinder_volume using the converted doubles of the same minifloats
 * Otherwise prints an error message and returns 1
 */
int volume_check(uint8_t mini1, uint8_t mini2, double threshold) {
    uint8_t mini_result = cylinder_volume(mini1, mini2);
    double mini_double = mini_to_double(mini_result);

    double double_result = double_cylinder_volume(
        mini_to_double(mini1),
        mini_to_double(mini2));

    double diff = mini_double - double_result;
    // make the difference positive
    if (diff < 0) {
        diff *= -1;
    }
    if (diff <= threshold) {
        return 0;
    }
    else {
        printf("Area with base %02x and height %02x:\n", mini1, mini2);
        printf("  expected a result within threshold %lf of %lf, got %lf\n",
            threshold, double_result, mini_double);
        return 1;
    }
}

// Tests

/*
 * Tests cylinder_area by comparing with the double version
 * Note that we only need to be accurate to within _some_ threshold
 * This threshold depends on the size of the number being calculated
 */
int test_cylinder_area(void) {
    int errors = 0;

    errors += area_check(0x38, 0x38, 0.5);

    // Add at least 4 more tests here
    // Try to keep the threshold low
    errors += area_check(0x00, 0xFF, 0.0);
    errors += area_check(0x7f, 0x00, 0.0);
    errors += area_check(0xa8, 0x39, 0.1);
    errors += area_check(0x93, 0x3a, 0.2);

    return errors;
}

/*
 * Tests cylinder_volume by comparing with the double version
 * Note that we only need to be accurate to within _some_ threshold
 * This threshold depends on the size of the number being calculated
 */
int test_cylinder_volume(void) {
    int errors = 0;

    errors += volume_check(0x38, 0x38, 0.5);

    // Add at least 4 more tests here
    // Try to keep the threshold low
    errors += area_check(0x00, 0xFF, 0.0);
    errors += area_check(0x7f, 0x00, 0.0);
    errors += area_check(0x93, 0x3a, 0.2);
    errors += area_check(0xa8, 0x39, 0.1);
    errors += area_check(0xa1, 0xF1, 0.4);

    return errors;
}

int main(void) {
    int errors;
    errors = test_cylinder_area();
    printf("\n");
    printf("test_area %s with %d errors\n", errors == 0 ? "passed" : "failed", errors);
    printf("\n");
    errors = test_cylinder_volume();
    printf("\n");
    printf("test_volume %s with %d errors\n", errors == 0 ? "passed" : "failed", errors);
    printf("\n");
}
