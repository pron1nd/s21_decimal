#include "s21_decimal.h"

int s21_shift_right(s21_decimal *value) {
  uint32_t transfer = 0;

  for (int i = 2; i >= 0; i--) {
    uint32_t layer = (uint32_t)value->bits[i];
    uint32_t young_bit = layer & 1;

    layer = (layer >> 1) | (transfer << 31);
    value->bits[i] = (int)layer;

    transfer = young_bit;
  }

  return (int)transfer;
}

int s21_shift_left(s21_decimal *value) {
  uint32_t transfer = 0;

  for (int i = 0; i < 3; i++) {
    uint32_t layer = (uint32_t)value->bits[i];
    uint32_t old_bit = layer >> 31;

    layer = (layer << 1) | transfer;

    value->bits[i] = (int)layer;
    transfer = old_bit;
  }

  return (int)transfer;
}

int s21_big_shift_left(s21_big_decimal *value, int shift) {
  uint32_t overflow = 0;

  for (int j = 0; j < shift; j++) {
    uint32_t transfer = 0;

    for (int i = 0; i < 7; i++) {
      uint32_t word = (uint32_t)value->bits[i];
      uint32_t new_transfer = word >> 31;

      word <<= 1;
      word |= transfer;

      value->bits[i] = word;
      transfer = new_transfer;
    }
    overflow = transfer;
  }
  return (int)overflow;
}

int s21_big_shift_right(s21_big_decimal *value, int shift) {
  uint32_t overflow = 0;

  for (int j = 0; j < shift; j++) {
    uint32_t transfer = 0;
    for (int i = 6; i >= 0; i--) {
      uint32_t word = (uint32_t)value->bits[i];
      uint32_t young_bit = word & 1;

      word >>= 1;
      word |= transfer << 31;

      value->bits[i] = word;
      transfer = young_bit;
    }
    overflow = transfer;
  }
  return (int)overflow;
}