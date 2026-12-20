#include "s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return 1;

  for (int i = 0; i < 4; i++) result->bits[i] = 0;

  int s1 = s21_get_sign(value_1);
  int s2 = s21_get_sign(value_2);
  int res_scale = s21_get_scale(value_1) + s21_get_scale(value_2);

  s21_big_decimal v1 = s21_big_from_decimal(value_1);
  s21_big_decimal v2 = s21_big_from_decimal(value_2);
  s21_big_decimal res = {0};

  s21_big_mul(v1, v2, &res);
  s21_big_set_scale(&res, res_scale);

  if (s1 == s2)
    s21_big_set_sign(&res, 0);
  else
    s21_big_set_sign(&res, 1);

  return s21_big_fit(&res, &res_scale, result);
}
