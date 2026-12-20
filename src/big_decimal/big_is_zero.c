#include "s21_decimal.h"

int s21_big_is_zero(s21_big_decimal value) {
  int is_zero = 1;

  for (int i = 0; i < 7; i++) {
    if (value.bits[i] != 0) {
      is_zero = 0;
      break;
    }
  }

  return is_zero;
}
