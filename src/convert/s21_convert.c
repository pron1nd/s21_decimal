#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "s21_decimal.h"
#define MAX_DECIMAL_FLOAT 7.922816e28f

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int result = 0;

  if (dst == NULL) {
    result = 1;
    return result;
  }

  *dst = (s21_decimal){0};

  long long value = src;

  if (value < 0) {
    s21_set_sign(dst, 1);
    value = -value;
  }

  dst->bits[0] = (unsigned int)value;

  s21_set_scale(dst, 0);

  return result;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int result = 0;

  if (dst == NULL) {
    result = 1;
    return result;
  }

  s21_decimal tmp;
  if (s21_truncate(src, &tmp)) {
    result = 1;
    return result;
  }

  if (tmp.bits[2] != 0 || tmp.bits[1] != 0) {
    result = 1;
    return result;
  }

  uint32_t mantissa = (uint32_t)tmp.bits[0];
  int sign = s21_get_sign(tmp);

  if (!sign && mantissa > (uint32_t)INT_MAX) {
    result = 1;
    return result;
  }

  if (sign && mantissa > 2147483648U) {
    result = 1;
    return result;
  }

  if (sign) {
    if (mantissa == 2147483648U)
      *dst = INT_MIN;
    else
      *dst = -(int)mantissa;
  } else {
    *dst = (int)mantissa;
  }

  return result;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int result = 0;

  if (dst == NULL) {
    result = 1;
    return result;
  }

  double value = 0.0;
  value += (uint32_t)src.bits[0];
  value += ldexp((double)(uint32_t)src.bits[1], 32);
  value += ldexp((double)(uint32_t)src.bits[2], 64);

  int scale = s21_get_scale(src);

  while (scale--) {
    value /= 10.0;
  }

  if (s21_get_sign(src)) {
    value = -value;
  }

  *dst = (float)value;
  return result;
}

static int parse_float_to_string(const char *str, s21_big_decimal *big,
                                 int *scale);

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int result = 0;
  if (dst == NULL) {
    result = 1;
    return result;
  }

  *dst = (s21_decimal){0};

  if ((isnan(src)) || (isinf(src))) {
    result = 1;
    return result;
  }

  int sign = signbit(src);
  src = fabsf(src);

  if (src != 0.0f && src < 1e-28f) {
    result = 1;
    return result;
  }

  if (src > MAX_DECIMAL_FLOAT) {
    result = 1;
    return result;
  }
  if (src == 0.0f) {
    result = 0;
    return result;
  }
  char buff[64];
  if (snprintf(buff, sizeof(buff), "%.7g", src) < 0) {
    result = 1;
    return result;
  }

  s21_big_decimal big;
  s21_init_big_decimal(&big);

  int scale = 0;
  result = parse_float_to_string(buff, &big, &scale);

  if (result) {
    result = 1;
    return result;
  }

  s21_big_set_scale(&big, scale);
  s21_big_set_sign(&big, sign);
  result = s21_big_to_decimal(big, dst);

  return result;
}

static int parse_float_to_string(const char *str, s21_big_decimal *big,
                                 int *scale) {
  int exponent = 0;
  int point_found = 0;
  int exp_sign = 1;

  while (*str && *str != 'e' && *str != 'E') {
    if (*str >= '0' && *str <= '9') {
      s21_big_mul_10(big);
      s21_big_decimal digit;
      s21_init_big_decimal(&digit);

      digit.bits[0] = *str - '0';

      s21_big_decimal tmp;
      s21_big_add(*big, digit, &tmp);
      *big = tmp;
      if (point_found) {
        (*scale)++;
      }
      str++;
    } else if (*str == '.') {
      point_found = 1;
      str++;
    }
  }
  if (*str == 'e' || *str == 'E') {
    str++;
  }
  if (*str == '+') {
    exp_sign = 1;
    str++;
  } else if (*str == '-') {
    exp_sign = -1;
    str++;
  }

  while (*str >= '0' && *str <= '9') {
    exponent = exponent * 10 + (*str - '0');
    str++;
  }

  exponent *= exp_sign;
  (*scale) -= exponent;
  while ((*scale) < 0) {
    s21_big_mul_10(big);
    (*scale)++;
  }

  if ((*scale) > 28) {
    int drop = (*scale) - 28;
    s21_big_round(big, drop);
    (*scale) = 28;
  }

  return 0;
}
