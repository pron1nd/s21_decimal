#include "s21_decimal.h"

int s21_is_zero(s21_decimal dec) {
  return dec.bits[0] == 0 && dec.bits[1] == 0 && dec.bits[2] == 0;
}

void s21_normalize(s21_decimal *a, s21_decimal *b) {
  int scaleA = s21_get_scale(*a);
  int scaleB = s21_get_scale(*b);

  int signA = s21_get_sign(*a);
  int signB = s21_get_sign(*b);

  s21_big_decimal bigA = s21_big_from_decimal(*a);
  s21_big_decimal bigB = s21_big_from_decimal(*b);

  while (scaleA < scaleB) {
    s21_big_mul_10(&bigA);
    scaleA++;
  }

  while (scaleB < scaleA) {
    s21_big_mul_10(&bigB);
    scaleB++;
  }

  s21_big_to_decimal(bigA, a);
  s21_big_to_decimal(bigB, b);

  s21_set_scale(a, scaleA);
  s21_set_scale(b, scaleB);

  s21_set_sign(a, signA);
  s21_set_sign(b, signB);
}

int s21_compare(s21_decimal value_1, s21_decimal value_2) {
  int sign_1 = s21_get_sign(value_1);
  int sign_2 = s21_get_sign(value_2);
  int result = 0;

  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 0;
  if (sign_1 == sign_2) {
    if (s21_get_scale(value_1) != s21_get_scale(value_2))
      s21_normalize(&value_1, &value_2);
    for (int i = 2; i >= 0; i--) {
      if (value_1.bits[i] < value_2.bits[i]) {
        result = -1;
        break;

      } else if (value_1.bits[i] > value_2.bits[i]) {
        result = 1;
        break;
      }
    }
    if (sign_1 == 1) result *= -1;

  } else {
    if (sign_1 > sign_2) result = -1;
    if (sign_1 < sign_2) result = 1;
  }
  return result;
}

void s21_init_big_decimal(s21_big_decimal *dst) {
  if (dst != NULL) {
    for (int i = 0; i < 7; i++) {
      dst->bits[i] = 0;
    }
  }
}

void s21_big_mul_10(s21_big_decimal *value) {
  s21_big_decimal temp = *value;

  s21_big_shift_left(&temp, 1);

  s21_big_decimal temp2 = *value;
  s21_big_shift_left(&temp2, 3);

  s21_big_add(temp, temp2, value);
}