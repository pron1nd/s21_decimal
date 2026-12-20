#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return 1;

  for (int i = 0; i < 4; i++) result->bits[i] = 0;

  int s1 = s21_get_sign(value_1);
  int s2 = s21_get_sign(value_2);

  s21_normalize(&value_1, &value_2);
  int scale = s21_get_scale(value_1);

  s21_big_decimal v1 = s21_big_from_decimal(value_1);
  s21_big_decimal v2 = s21_big_from_decimal(value_2);
  s21_big_decimal res = {0};

  if (s1 == s2) {
    s21_big_add(v1, v2, &res);
    s21_big_set_sign(&res, s1);
  } else {
    int c = s21_big_compare(v1, v2);
    if (c == 1) {
      s21_big_sub(v1, v2, &res);
      s21_big_set_sign(&res, s1);
    } else if (c == -1) {
      s21_big_sub(v2, v1, &res);
      s21_big_set_sign(&res, s2);
    }
  }

  return s21_big_fit(&res, &scale, result);
}
