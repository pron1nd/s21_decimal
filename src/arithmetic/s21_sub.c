#include "s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return 1;
  s21_decimal temp = value_2;
  int sign2 = s21_get_sign(temp);
  s21_set_sign(&temp, !sign2);
  return s21_add(value_1, temp, result);
}
