#include "s21_decimal.h"

void s21_set_scale(s21_decimal *dec, int scale) {
  if (!dec || scale < 0 || scale > 28) return;
  dec->bits[3] &= 0xFF00FFFF;
  dec->bits[3] |= (scale << 16);
}

int s21_get_scale(s21_decimal dec) {
  return ((uint32_t)dec.bits[3] >> 16) & 0xFF;
}

void s21_big_set_scale(s21_big_decimal *dec, int scale) {
  if (!dec || scale < 0 || scale > 28) return;
  dec->bits[7] &= 0xFF00FFFF;
  dec->bits[7] |= (scale << 16);
}

int s21_big_get_scale(s21_big_decimal dec) {
  return ((uint32_t)dec.bits[7] >> 16) & 0xFF;
}
