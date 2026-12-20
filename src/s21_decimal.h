#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <stddef.h>
#include <stdint.h>

#define LOW 0
#define MID 1
#define HIGH 2
#define SCALE 3
#define OK 0
#define ERR_OVERFLOW 1
#define ERR_UNDERFLOW 2
#define ERR_DIV_BY_ZERO 3

typedef struct {
  unsigned int bits[4];
} s21_decimal;

typedef struct {
  unsigned int bits[8];
} s21_big_decimal;

int s21_get_word(int index);
int s21_get_offset(int index);

int s21_get_bit(s21_decimal dec, int index);
void s21_set_bit(s21_decimal *dec, int index, int value);
int s21_big_get_bit(s21_big_decimal value, int index);
void s21_big_set_bit(s21_big_decimal *value, int index, int bit);
void s21_clear_bit(s21_decimal *dec, int index);
s21_big_decimal s21_big_from_decimal(s21_decimal src);
int s21_big_to_decimal(s21_big_decimal src, s21_decimal *dst);

int s21_get_sign(s21_decimal dec);
void s21_set_sign(s21_decimal *dec, int sign);
int s21_big_get_sign(s21_big_decimal dec);
void s21_big_set_sign(s21_big_decimal *dec, int sign);

int s21_get_scale(s21_decimal dec);
void s21_set_scale(s21_decimal *dec, int scale);
int s21_big_get_scale(s21_big_decimal dec);
void s21_big_set_scale(s21_big_decimal *dec, int scale);

int s21_shift_left(s21_decimal *value);
int s21_shift_right(s21_decimal *value);
int s21_big_shift_left(s21_big_decimal *value, int shift);
int s21_big_shift_right(s21_big_decimal *value, int shift);

void s21_normalize(s21_decimal *a, s21_decimal *b);
int s21_is_zero(s21_decimal dec);
int s21_compare(s21_decimal value_1, s21_decimal value_2);
void s21_init_big_decimal(s21_big_decimal *dst);
void s21_big_mul_10(s21_big_decimal *value);

int s21_big_is_zero(s21_big_decimal value);
int s21_big_compare(s21_big_decimal a, s21_big_decimal b);
void s21_big_add(s21_big_decimal a, s21_big_decimal b, s21_big_decimal *result);
void s21_big_sub(s21_big_decimal a, s21_big_decimal b, s21_big_decimal *result);
void s21_big_mul(s21_big_decimal a, s21_big_decimal b, s21_big_decimal *result);

int s21_div10_get_rem(s21_decimal *dec);
void s21_div10(s21_decimal *dec);
void s21_big_div_int(s21_big_decimal *value_1, s21_big_decimal *value_2,
                     s21_big_decimal *quotient, s21_big_decimal *remainder);
int s21_big_div10(s21_big_decimal *value);
void s21_big_round(s21_big_decimal *value, int count);
int s21_big_fit(s21_big_decimal *value, int *scale, s21_decimal *result);
int s21_big_div(s21_big_decimal value_1, s21_big_decimal value_2,
                s21_big_decimal *result, int *scale);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_negate(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);

int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);

#endif
