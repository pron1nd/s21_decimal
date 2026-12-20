#include "s21_decimal.h"

int s21_big_compare(s21_big_decimal a, s21_big_decimal b) {
  int result = 0;

  for (int i = 6; i >= 0 && result == 0; i--) {
    uint32_t word_a = (uint32_t)a.bits[i];
    uint32_t word_b = (uint32_t)b.bits[i];

    if (word_a > word_b) {
      result = 1;
    } else if (word_a < word_b) {
      result = -1;
    }
  }

  return result;
}