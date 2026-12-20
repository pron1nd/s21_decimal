#include "s21_decimal.h"

void s21_big_sub(s21_big_decimal a, s21_big_decimal b,
                 s21_big_decimal *result) {
  if (result != NULL) {
    for (int i = 0; i < 7; i++) {
      result->bits[i] = 0;
    }

    int borrow = 0;

    for (int i = 0; i < 192; i++) {
      int bit_a = s21_big_get_bit(a, i);
      int bit_b = s21_big_get_bit(b, i);

      int diff = bit_a - bit_b - borrow;

      if (diff < 0) {
        diff += 2;
        borrow = 1;
      } else {
        borrow = 0;
      }

      s21_big_set_bit(result, i, diff);
    }
  }
}