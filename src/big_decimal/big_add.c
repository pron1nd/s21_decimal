#include "s21_decimal.h"

void s21_big_add(s21_big_decimal a, s21_big_decimal b,
                 s21_big_decimal *result) {
  uint64_t carry = 0;

  for (int i = 0; i < 7; i++) {
    uint64_t word_a = (uint64_t)a.bits[i];
    uint64_t word_b = (uint64_t)b.bits[i];
    uint64_t sum = word_a + word_b + carry;
    result->bits[i] = (uint32_t)sum;
    carry = sum >> 32;
  }
}