#include "minifloat.h"
#include <stdio.h> 

/*
The code contained within this poor file is best described
as the unwanted child of a dumpster fire and a plate of spaghetti.

I realize that this is poorly written, borderline undreadble code.
If I had more time, I would clean it up (haircut, bow, the works),
but I do not.

I'm deeply sorry to whoever has to grade this mess.
*/
uint8_t int_pow(uint8_t n, uint8_t k);
int get_whole_n(uint8_t n);
int get_decimal(uint8_t n);
uint8_t mini_sub(uint8_t mini_1, uint8_t mini2);

// Constants to avoid magic numbers
#define EXP_SIZE (uint8_t)3
#define SIG_SIZE (uint8_t)4
#define SHIFT_VAL (uint8_t)7

typedef struct mfloat_t { // define a type for our minifloat w/ just 1 bitwidth  
    uint8_t sign : 1;
    uint8_t exp : EXP_SIZE;
    uint8_t sig : SIG_SIZE;
} mfloat_t;

// Header for locally defined functions 
mfloat_t uint_to_mfloat(uint8_t int_rep);
uint8_t int_pow(uint8_t n, uint8_t k);

// PART ONE
void print_mini(uint8_t mini) {
    char sign_sym = '+';
    int whole_number = 0;
    int decimal = 0;
    // sign 
    if (mini >> 7 == 1) sign_sym = '-';

    decimal = get_decimal(mini);
    whole_number = get_whole_n(mini);
    // Prints the decimal of the minifloat, with exactly 6 decimal places
    printf("%c%d.%06d", sign_sym, whole_number, decimal);
}

// PART TWO

int mini_eq(uint8_t mini1, uint8_t mini2) {
    if (mini1 == mini2) return 1;

    int m1d = get_decimal(mini1);
    int m2d = get_decimal(mini2);
    int m1n = get_whole_n(mini1);
    int m2n = get_whole_n(mini2);

    if (m1d == m2d && m1n == m2n && m1d == m2n && m1d == 0) return 1;

    if (mini1 >> 7 != mini2 >> 7) return 0; // check sign bit 
    if (get_decimal(mini1) != get_decimal(mini2)) return 0;
    if (get_whole_n(mini1) != get_whole_n(mini2)) return 0;
    return 1;
}


uint8_t mini_add(uint8_t mini1, uint8_t mini2) {
    // printf("\nInput: mini1 = 0b%08b, mini}2 = 0b%08b\n", mini1, mini2);

    uint16_t bias = int_pow(2, EXP_SIZE - 1) - 1;

    // Extract sign, exponent, and significand 
    int sign_1 = (mini1 >> 7) & 1;
    int exp_1 = ((mini1 >> 4) & 0x7) - bias;
    int sig_1 = mini1 & 0xF;

    int sign_2 = (mini2 >> 7) & 1;
    int exp_2 = ((mini2 >> 4) & 0x7) - bias;
    int sig_2 = mini2 & 0xF;

    int exp_initial_1 = ((mini1 >> 4) & 0x7) - bias;
    int exp_initial_2 = ((mini2 >> 4) & 0x7) - bias;
    // Handle zero and subnormal cases
    if (sig_1 == 0) return mini2;  // mini1 is zero
    if (sig_2 == 0) return mini1;  // mini2 is zero

    // printf("After zero/subnormal handling: exp1=%d, sig1=0b%0b\n", exp_1, sig_1);
    // printf("After zero/subnormal handling: exp2=%d, sig2=0b%0b\n", exp_2, sig_2);

    // Align mantissas
    while (exp_1 > exp_2) {
        sig_1 <<= 1;
        exp_1--;
    }
    while (exp_2 > exp_1) {
        sig_2 <<= 1;
        exp_2--;
    }
    // printf("After alignment: exp1=%d, exp2, %d, sig1=0b%0b, sig2=0b%0b\n", exp_1, exp_2, sig_1, sig_2);

    // Add or subtract mantissas based on signs
    int sig_result;
    int sign_result;
    if (sign_1 == sign_2) {
        sig_result = sig_1 + sig_2;
        sign_result = sign_1;
    }
    else {
        if (sig_1 >= sig_2) {
            sig_result = sig_1 - sig_2;
            sign_result = sign_1;
        }
        else {
            sig_result = sig_2 - sig_1;
            sign_result = sign_2;
        }
        if ((exp_initial_1 > 1 || exp_initial_2 > 1) && sig_result != 0) sig_result += 0x02; // just to make sure that sig_result is being rounded up
    }
    // printf("After add/subtract: sign_result=%d, sig_result=0b%0b\n", sign_result, sig_result);

    // Normalize result
    int exp_result = (exp_1);

    // printf("exp (pre norm): %d, exp1: %d\n", exp_result, exp_1);

    if (sig_result == 0) return 0x00;

    while (sig_result <= 0xF) {
        sig_result <<= 1;
        exp_result--;
    }

    while (sig_result > 0xF || exp_result < -3) {
        sig_result >>= 1;
        exp_result++;
        // printf("Normalizing: exp_result=%d, sig_result=0b%0b\n", exp_result, sig_result);
    }

    // Handle overflow
    if (exp_result > 4) { // 7 - bias = 4
        return (uint8_t)(sign_result << 7) | 0x7F; // Max value with correct sign
    }
    // printf("After overflow check: exp_result=%d, sig_result=0b%0b\n", exp_result, sig_result);

    // printf("After underflow check: exp_result=%d, sig_result=0b%0b\n", exp_result, sig_result);
    // handle 0 case 
    if (sig_result == 0) return 0x00;

    // Combine result
    if (exp_result < -bias) {
        return (uint8_t)(sign_result << 7) | (sig_result & 0xF);
    }
    else {
        return (uint8_t)(sign_result << 7) | (uint8_t)((exp_result + bias) << 4) | (uint8_t)(sig_result & 0xF);
    }
}

uint8_t mini_mul(uint8_t mini1, uint8_t mini2) {
    // printf("\nInput: mini1 = 0b%08b, mini2 = 0b%08b\n", mini1, mini2);
    uint16_t bias = 3;  // For 3-bit exponent

    // Extract sign, exponent, and significand  
    int sign_1 = (mini1 >> 7) & 1;
    int exp_1 = ((mini1 >> 4) & 0x7) - bias;
    int sig_1 = mini1 & 0xF;
    int sign_2 = (mini2 >> 7) & 1;
    int exp_2 = ((mini2 >> 4) & 0x7) - bias;
    int sig_2 = mini2 & 0xF;

    // Handle zero cases
    if (sig_1 == 0 || sig_2 == 0) return 0;

    uint8_t sign_result = (uint8_t)(sign_1 ^ sign_2);
    int exp_result = (exp_1 + exp_2);
    int sig_result = sig_1 * sig_2;

    // printf("sig_result: %0b\n", sig_result);

    sig_result >>= bias;

    // Normalize significand
    while (sig_result > 0xF) {
        sig_result >>= 1;
        exp_result++;
    }

    // Handle underflow
    if (exp_result < -bias) {
        return 0x00;
    }

    // Handle overflow
    if (exp_result > (7 - bias)) {
        return (uint8_t)(sign_result << 7) | 0x7F; // Max value with correct sign
    }

    // Combine result
    return (uint8_t)(sign_result << 7) | (uint8_t)((exp_result + bias) << 4) | (uint8_t)(sig_result & 0xF);
}

// PART 3

// Closest minifloat to PI
#define PI (uint8_t)0x4d

// Closest double to PI
#define PI_DOUBLE 3.141592653589793

uint8_t cylinder_area(uint8_t radius, uint8_t height) {
    if ((height & 0x0F) == 0) return 0x00;

    uint8_t two_pi = mini_mul(0x48, PI);
    uint8_t r_sum_h = mini_add(radius, height);
    return mini_mul(mini_mul(radius, two_pi), r_sum_h);
}

uint8_t cylinder_volume(uint8_t radius, uint8_t height) {
    uint8_t pi_prod_r = mini_mul(PI, radius);
    uint8_t r_prod_h = mini_mul(radius, height);
    return mini_mul(pi_prod_r, r_prod_h);
}

// Utility Functions

double double_cylinder_area(double radius, double height) {
    if (height == 0) return 0;
    return 2 * PI_DOUBLE * radius * (radius + height);
}

double double_cylinder_volume(double radius, double height) {
    return PI_DOUBLE * radius * radius * height;
}

double mini_to_double(uint8_t mini) {
    uint8_t exponent_mask = 0x70;
    uint8_t significand_mask = 0x0f;

    uint8_t sign = (mini & 0x80) >> (EXP_SIZE + SIG_SIZE);
    uint8_t exponent = (mini & exponent_mask) >> SIG_SIZE;
    uint8_t significand = mini & significand_mask;

    // In the zero case, just return 0.0
    if (significand == 0) {
        return 0.0;
    }

    // Divide out both the bias and the significand offset
    double result = significand / 64.0;

    // Simple power of 2
    while (exponent > 0) {
        result *= 2.0;
        exponent -= 1;
    }

    // Apply the sign
    if (sign) {
        result = -result;
    }

    return result;
}

/**
 *Converts the uint8_t representation of a minifloat to the type I've defined in a struct above.
 * This just makes minifloats much easier to deal with, as I'm not constantly having to worry about bit manipulation.
 */
mfloat_t uint_to_mfloat(uint8_t int_rep) {
    mfloat_t new_mfloat;

    // extract sign bit (7th bit)
    new_mfloat.sign = ((int_rep >> 7) & 1U);

    // extract exponent (4th, 5th, 6th bits)
    new_mfloat.exp = (uint8_t)((int_rep >> 4) & 0x7U);

    // extract significand (0th, 1st, 2nd, 3rd bits)
    new_mfloat.sig = (uint8_t)(int_rep & 0xFU);

    return new_mfloat;
}
/*
Returns the whole number component of a minifloat
*/
int get_whole_n(uint8_t n) {
    mfloat_t mini = uint_to_mfloat(n);
    uint16_t val;
    uint8_t bias = int_pow(2, EXP_SIZE - 1) - 1;

    val = (uint16_t)(mini.sig << SHIFT_VAL);

    uint16_t true_exp = mini.exp - bias;
    uint16_t dp = (uint16_t)(SHIFT_VAL + (-true_exp) + (SIG_SIZE - 1)); //location of decimal place

    // read off whole number component 
    int whole_number = (val >> dp);
    return whole_number;
}

/*
Returns the decimal component of a minifloat
*/
int get_decimal(uint8_t n) {
    mfloat_t mini = uint_to_mfloat(n);
    uint16_t val;
    uint8_t bias = int_pow(2, EXP_SIZE - 1) - 1;

    val = (uint16_t)(mini.sig << SHIFT_VAL);

    uint16_t true_exp = mini.exp - bias;
    uint16_t dp = (uint16_t)(SHIFT_VAL + (-true_exp) + (SIG_SIZE - 1)); //location of decimal place   
    uint16_t decimal_shift = 16 - dp;
    uint16_t decimal_raw = (val << decimal_shift);

    int decimal = 0;
    for (uint8_t i = 1; i < 7; ++i) {
        uint8_t digit = (decimal_raw >> (16 - i)) & 1U;
        if (digit) {
            decimal += (1000000) / (int_pow(2, i));
        }
    }
    return decimal;
}

/*
Returns n^k, only for k >=1
*/
uint8_t int_pow(uint8_t n, uint8_t k) {
    uint8_t ret = 1;
    for (int i = 0; i < k; i++) {
        ret *= n;
    }
    return ret;
}

// int main() {
//     mini_mul(0xff, 0x28);
//     print_mini(0x6f);
//     printf("f7, ef: %d", mini_eq(0xf7, 0xef));
//     return 0;
// }