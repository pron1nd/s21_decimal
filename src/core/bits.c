#include "s21_decimal.h"

int s21_get_word(int index) { return index / 32; }

int s21_get_offset(int index) { return index % 32; }

int s21_get_bit(s21_decimal dec, int index) {
  int res = 0;
  if (index >= 0 && index < 96) {
    res = (dec.bits[s21_get_word(index)] >> s21_get_offset(index)) & 1;
  }
  return res;
}

void s21_set_bit(s21_decimal *dec, int index, int value) {
  if (dec && index >= 0 && index < 96) {
    unsigned int mask = 1u << s21_get_offset(index);
    if (value)
      dec->bits[s21_get_word(index)] |= mask;
    else
      dec->bits[s21_get_word(index)] &= ~mask;
  }
}

void s21_clear_bit(s21_decimal *dec, int index) { s21_set_bit(dec, index, 0); }

s21_big_decimal s21_big_from_decimal(s21_decimal src) {
  s21_big_decimal res = {0};
  for (int i = 0; i < 3; i++) res.bits[i] = (unsigned int)src.bits[i];
  res.bits[7] = (unsigned int)src.bits[3];
  return res;
}

int s21_big_to_decimal(s21_big_decimal src, s21_decimal *dst) {
  if (!dst) return 1;
  int flag = 0;
  if (src.bits[3] || src.bits[4] || src.bits[5] || src.bits[6])
    flag = 1;
  else {
    for (int i = 0; i < 3; i++) dst->bits[i] = (int)src.bits[i];
    dst->bits[3] = (int)src.bits[7];
  }
  return flag;
}

int s21_big_get_bit(s21_big_decimal value, int index) {
  int res = 0;
  if (index >= 0 && index < 224)
    res = (value.bits[s21_get_word(index)] >> s21_get_offset(index)) & 1;
  return res;
}

void s21_big_set_bit(s21_big_decimal *value, int index, int bit) {
  if (value && index >= 0 && index < 224) {
    unsigned int mask = 1u << s21_get_offset(index);
    if (bit)
      value->bits[s21_get_word(index)] |= mask;
    else
      value->bits[s21_get_word(index)] &= ~mask;
  }
}
