#include "s21_decimal.h"

void s21_big_mul(s21_big_decimal a, s21_big_decimal b,
                 s21_big_decimal *result) {
  if (result) {
    s21_init_big_decimal(result);

    if (!s21_big_is_zero(a) && !s21_big_is_zero(b)) {
      for (int i = 0; i < 192; i++) {
        if (s21_big_get_bit(b, i) == 1) {
          s21_big_decimal temp_a = a;
          s21_big_shift_left(&temp_a, i);
          s21_big_add(*result, temp_a, result);
        }
      }
    }
  }
}