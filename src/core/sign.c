#include "s21_decimal.h"

int s21_get_sign(s21_decimal dec) { return (dec.bits[3] >> 31) & 1; }

void s21_set_sign(s21_decimal *dec, int sign) {
  if (dec) {
    unsigned int mask = 1u << 31;
    if (sign)
      dec->bits[3] |= mask;
    else
      dec->bits[3] &= ~mask;
  }
}

int s21_big_get_sign(s21_big_decimal dec) { return (dec.bits[7] >> 31) & 1; }

void s21_big_set_sign(s21_big_decimal *dec, int sign) {
  if (dec) {
    unsigned int mask = 1u << 31;
    if (sign)
      dec->bits[7] |= mask;
    else
      dec->bits[7] &= ~mask;
  }
}
