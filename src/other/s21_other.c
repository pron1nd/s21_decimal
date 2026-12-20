#include "s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
  if (!result) return 1;
  *result = value;
  int sign = s21_get_sign(value);
  s21_set_sign(result, !sign);
  return 0;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  if (!result) return 1;
  *result = value;
  int scale = s21_get_scale(value);
  while (scale > 0) {
    s21_div10(result);
    scale--;
    s21_set_scale(result, scale);
  }
  return 0;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  if (!result) return 1;

  int sign = s21_get_sign(value);

  s21_decimal abs_value = value;
  s21_set_sign(&abs_value, 0);
  *result = abs_value;

  int scale = s21_get_scale(abs_value);
  while (scale > 1) {
    s21_div10(result);
    scale--;
    s21_set_scale(result, scale);
  }

  if (scale == 1) {
    int rem = s21_div10_get_rem(result);
    scale--;
    s21_set_scale(result, scale);
    if (rem >= 5) {
      s21_decimal one = {{1, 0, 0, 0}};
      s21_add(*result, one, result);
    }
  }

  s21_set_sign(result, sign);
  return 0;
}

int s21_floor(s21_decimal value, s21_decimal *result) {
  if (!result) return 1;

  int sign = s21_get_sign(value);
  s21_truncate(value, result);

  s21_decimal truncated = *result;
  int has_fraction = s21_is_not_equal(value, truncated);

  if (sign == 1 && has_fraction) {
    s21_set_sign(result, 0);

    s21_decimal one = {{1, 0, 0, 0}};
    s21_add(*result, one, result);

    s21_set_sign(result, 1);
  }
  return 0;
}
