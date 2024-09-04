#include "minifloat.h"

// Constants to avoid magic numbers
#define EXP_SIZE (uint8_t)3
#define SIG_SIZE (uint8_t)4

// PART ONE

void print_mini(uint8_t mini)
{
    char sign_sym = '+';
    int whole_number = 0;
    int decimal = 0;

    // TODO

    // Prints the decimal of the minifloat, with exactly 6 decimal places
    printf("%c%d.%06d", sign_sym, whole_number, decimal);
}

// PART TWO

int mini_eq(uint8_t mini1, uint8_t mini2)
{
    // TODO
    return 0;
}

uint8_t mini_add(uint8_t mini1, uint8_t mini2)
{
    // TODO
    return 0;
}

uint8_t mini_mul(uint8_t mini1, uint8_t mini2)
{
    // TODO
    return 0;
}

// PART 3

// Closest minifloat to PI
#define PI (uint8_t)0x4d

// Closest double to PI
#define PI_DOUBLE 3.141592653589793

uint8_t cylinder_area(uint8_t radius, uint8_t height)
{
    // TODO
    return 0;
}

uint8_t cylinder_volume(uint8_t radius, uint8_t height)
{
    // TODO
    return 0;
}

// Utility Functions

double double_cylinder_area(double radius, double height)
{
    return 2 * PI_DOUBLE * radius * (radius + height);
}

double double_cylinder_volume(double radius, double height)
{
    return PI_DOUBLE * radius * radius * height;
}

double mini_to_double(uint8_t mini)
{
    uint8_t exponent_mask = 0x70;
    uint8_t significand_mask = 0x0f;

    uint8_t sign = (mini & 0x80) >> (EXP_SIZE + SIG_SIZE);
    uint8_t exponent = (mini & exponent_mask) >> SIG_SIZE;
    uint8_t significand = mini & significand_mask;

    // In the zero case, just return 0.0
    if (significand == 0)
    {
        return 0.0;
    }

    // Divide out both the bias and the significand offset
    double result = significand / 64.0;

    // Simple power of 2
    while (exponent > 0)
    {
        result *= 2.0;
        exponent -= 1;
    }

    // Apply the sign
    if (sign)
    {
        result = -result;
    }

    return result;
}
