#include <check.h>

#include "s21_decimal.h"

START_TEST(test_get_bit) {
  s21_decimal dec = {0};

  for (int i = 0; i < 3; i++) dec.bits[i] = 0x80000001;
  dec.bits[3] = 0;

  for (int i = 0; i < 96; i++) {
    if (i == 0 || i == 31 || i == 32 || i == 63 || i == 64 || i == 95)
      ck_assert_int_eq(s21_get_bit(dec, i), 1);
    else
      ck_assert_int_eq(s21_get_bit(dec, i), 0);
  }
}
END_TEST

START_TEST(test_set_bit) {
  s21_decimal dec = {0};

  for (int i = 0; i < 2; i++) {
    s21_set_bit(&dec, 0, 1);
    ck_assert_int_eq(s21_get_bit(dec, 0), 1);
    s21_set_bit(&dec, 31, 1);
    ck_assert_int_eq(s21_get_bit(dec, 31), 1);
    s21_set_bit(&dec, 32, 1);
    ck_assert_int_eq(s21_get_bit(dec, 32), 1);
    s21_set_bit(&dec, 63, 1);
    ck_assert_int_eq(s21_get_bit(dec, 63), 1);
    s21_set_bit(&dec, 64, 1);
    ck_assert_int_eq(s21_get_bit(dec, 64), 1);
    s21_set_bit(&dec, 95, 1);
    ck_assert_int_eq(s21_get_bit(dec, 95), 1);
  }

  for (int i = 0; i < 2; i++) {
    s21_set_bit(&dec, 0, 0);
    ck_assert_int_eq(s21_get_bit(dec, 0), 0);
    s21_set_bit(&dec, 31, 0);
    ck_assert_int_eq(s21_get_bit(dec, 31), 0);
    s21_set_bit(&dec, 32, 0);
    ck_assert_int_eq(s21_get_bit(dec, 32), 0);
    s21_set_bit(&dec, 63, 0);
    ck_assert_int_eq(s21_get_bit(dec, 63), 0);
    s21_set_bit(&dec, 64, 0);
    ck_assert_int_eq(s21_get_bit(dec, 64), 0);
    s21_set_bit(&dec, 95, 0);
    ck_assert_int_eq(s21_get_bit(dec, 95), 0);
  }
}
END_TEST

START_TEST(test_clear_bit) {
  s21_decimal dec = {0};

  dec.bits[0] = 0x80000001;
  dec.bits[1] = 0x80000001;
  dec.bits[2] = 0x80000001;
  dec.bits[3] = 0;

  s21_clear_bit(&dec, 0);
  ck_assert_int_eq(s21_get_bit(dec, 0), 0);
  ck_assert_int_eq(s21_get_bit(dec, 31), 1);
  ck_assert_int_eq(s21_get_bit(dec, 32), 1);
  ck_assert_int_eq(s21_get_bit(dec, 63), 1);
  ck_assert_int_eq(s21_get_bit(dec, 64), 1);
  ck_assert_int_eq(s21_get_bit(dec, 95), 1);

  s21_clear_bit(&dec, 31);
  ck_assert_int_eq(s21_get_bit(dec, 31), 0);
  ck_assert_int_eq(s21_get_bit(dec, 32), 1);
  ck_assert_int_eq(s21_get_bit(dec, 63), 1);
  ck_assert_int_eq(s21_get_bit(dec, 64), 1);
  ck_assert_int_eq(s21_get_bit(dec, 95), 1);

  s21_clear_bit(&dec, 32);
  ck_assert_int_eq(s21_get_bit(dec, 32), 0);
  ck_assert_int_eq(s21_get_bit(dec, 63), 1);
  ck_assert_int_eq(s21_get_bit(dec, 64), 1);
  ck_assert_int_eq(s21_get_bit(dec, 95), 1);

  s21_clear_bit(&dec, 63);
  ck_assert_int_eq(s21_get_bit(dec, 63), 0);
  ck_assert_int_eq(s21_get_bit(dec, 64), 1);
  ck_assert_int_eq(s21_get_bit(dec, 95), 1);

  s21_clear_bit(&dec, 64);
  ck_assert_int_eq(s21_get_bit(dec, 64), 0);
  ck_assert_int_eq(s21_get_bit(dec, 95), 1);

  s21_clear_bit(&dec, 95);
  ck_assert_int_eq(s21_get_bit(dec, 95), 0);
}
END_TEST

START_TEST(test_big_from_decimal) {
  s21_decimal dec = {0};

  dec.bits[0] = 0x12345678;
  dec.bits[1] = 0xABCDEF01;
  dec.bits[2] = 0x80000001;
  dec.bits[3] = 0x40080000;

  s21_big_decimal big = s21_big_from_decimal(dec);

  ck_assert_int_eq(big.bits[0], dec.bits[0]);
  ck_assert_int_eq(big.bits[1], dec.bits[1]);
  ck_assert_int_eq(big.bits[2], dec.bits[2]);
  ck_assert_int_eq(big.bits[3], 0);
  ck_assert_int_eq(big.bits[4], 0);
  ck_assert_int_eq(big.bits[5], 0);
  ck_assert_int_eq(big.bits[6], 0);
  ck_assert_int_eq(big.bits[7], dec.bits[3]);
}
END_TEST

START_TEST(test_big_to_decimal) {
  s21_big_decimal big = {0};
  s21_decimal dec = {0};

  big.bits[0] = 123;
  big.bits[1] = 456;
  big.bits[2] = 789;
  big.bits[7] = 4;

  ck_assert_int_eq(s21_big_to_decimal(big, &dec), 0);
  ck_assert_int_eq(big.bits[0], dec.bits[0]);
  ck_assert_int_eq(big.bits[1], dec.bits[1]);
  ck_assert_int_eq(big.bits[2], dec.bits[2]);
  ck_assert_int_eq(big.bits[3], 0);
  ck_assert_int_eq(big.bits[4], 0);
  ck_assert_int_eq(big.bits[5], 0);
  ck_assert_int_eq(big.bits[6], 0);
  ck_assert_int_eq(big.bits[7], dec.bits[3]);

  for (int i = 3; i < 7; i++) {
    big.bits[i] = 1;
    ck_assert_int_eq(s21_big_to_decimal(big, &dec), 1);
    big.bits[i] = 0;
  }

  ck_assert_int_eq(s21_big_to_decimal(big, NULL), 1);
}
END_TEST

START_TEST(test_big_get_bit) {
  s21_big_decimal big = {0};

  for (int i = 0; i < 7; i++) big.bits[i] = 0x80000001;
  big.bits[7] = 0;

  for (int i = 0; i < 224; i++) {
    if (i == 0 || i == 31 || i == 32 || i == 63 || i == 64 || i == 95 ||
        i == 96 || i == 127 || i == 128 || i == 159 || i == 160 || i == 191 ||
        i == 192 || i == 223)
      ck_assert_int_eq(s21_big_get_bit(big, i), 1);
    else
      ck_assert_int_eq(s21_big_get_bit(big, i), 0);
  }

  ck_assert_int_eq(s21_big_get_bit(big, -1), 0);
  ck_assert_int_eq(s21_big_get_bit(big, 224), 0);
}
END_TEST

START_TEST(test_big_set_bit) {
  s21_big_decimal big = {0};

  for (int i = 0; i < 224; i++) {
    if (i == 0 || i == 31 || i == 32 || i == 63 || i == 64 || i == 95 ||
        i == 96 || i == 127 || i == 128 || i == 159 || i == 160 || i == 191 ||
        i == 192 || i == 223) {
      ck_assert_int_eq(s21_big_get_bit(big, i), 0);
      s21_big_set_bit(&big, i, 1);
      ck_assert_int_eq(s21_big_get_bit(big, i), 1);
    } else
      ck_assert_int_eq(s21_big_get_bit(big, i), 0);
  }

  for (int i = 0; i < 224; i++) {
    if (i == 0 || i == 31 || i == 32 || i == 63 || i == 64 || i == 95 ||
        i == 96 || i == 127 || i == 128 || i == 159 || i == 160 || i == 191 ||
        i == 192 || i == 223) {
      ck_assert_int_eq(s21_big_get_bit(big, i), 1);
      s21_big_set_bit(&big, i, 0);
      ck_assert_int_eq(s21_big_get_bit(big, i), 0);
    } else
      ck_assert_int_eq(s21_big_get_bit(big, i), 0);
  }
  s21_big_set_bit(NULL, 0, 1);
  s21_big_set_bit(NULL, 223, 1);
  s21_big_set_bit(NULL, 224, 1);
  s21_big_set_bit(NULL, -1, 1);

  s21_big_decimal big_1 = {0};
  s21_big_set_bit(&big_1, 224, 1);
  for (int i = 0; i < 7; i++) ck_assert_int_eq(big_1.bits[i], 0);
  s21_big_set_bit(&big_1, -1, 1);
  for (int i = 0; i < 7; i++) ck_assert_int_eq(big_1.bits[i], 0);
}
END_TEST

START_TEST(test_shift_left_basic) {
  s21_decimal val = {{1, 0, 0, 0}};
  int res = s21_shift_left(&val);
  ck_assert_int_eq(res, 0);
  ck_assert_uint_eq(val.bits[0], 2);
  ck_assert_uint_eq(val.bits[1], 0);
  ck_assert_uint_eq(val.bits[2], 0);
}
END_TEST

START_TEST(test_shift_left_transfer) {
  s21_decimal val = {{(int)0x80000000, 0, 0, 0}};
  int res = s21_shift_left(&val);
  ck_assert_int_eq(res, 0);
  ck_assert_uint_eq(val.bits[0], 0);
  ck_assert_uint_eq(val.bits[1], 1);
  ck_assert_uint_eq(val.bits[2], 0);
}
END_TEST

START_TEST(test_shift_left_overflow) {
  s21_decimal val = {{0, 0, (int)0x80000000, 0}};
  int res = s21_shift_left(&val);
  ck_assert_int_eq(res, 1);
  ck_assert_uint_eq(val.bits[2], 0);
}
END_TEST

START_TEST(test_shift_right_basic) {
  s21_decimal val = {{2, 0, 0, 0}};
  int res = s21_shift_right(&val);
  ck_assert_int_eq(res, 0);
  ck_assert_uint_eq(val.bits[0], 1);
  ck_assert_uint_eq(val.bits[1], 0);
  ck_assert_uint_eq(val.bits[2], 0);
}
END_TEST

START_TEST(test_shift_right_transfer) {
  s21_decimal val = {{0, 1, 0, 0}};
  int res = s21_shift_right(&val);
  ck_assert_int_eq(res, 0);
  ck_assert_uint_eq(val.bits[0], 0x80000000);
  ck_assert_uint_eq(val.bits[1], 0);
}
END_TEST

START_TEST(test_shift_right_overflow) {
  s21_decimal val = {{1, 0, 0, 0}};
  int res = s21_shift_right(&val);
  ck_assert_int_eq(res, 1);
  ck_assert_uint_eq(val.bits[0], 0);
}
END_TEST

START_TEST(test_big_shift_left_multi) {
  s21_big_decimal val = {{0x10, 0, 0, 0, 0, 0, 0}};
  int res = s21_big_shift_left(&val, 3);
  ck_assert_int_eq(res, 0);
  ck_assert_uint_eq(val.bits[0], 0x80);
}
END_TEST

START_TEST(test_big_shift_left_overflow) {
  s21_big_decimal val = {{0, 0, 0, 0, 0, 0, 0x80000000}};
  int res = s21_big_shift_left(&val, 1);
  ck_assert_int_eq(res, 1);
  ck_assert_uint_eq(val.bits[6], 0);
}
END_TEST

START_TEST(test_big_shift_right_multi) {
  s21_big_decimal val = {{0, 0x8, 0, 0, 0, 0, 0}};
  int res = s21_big_shift_right(&val, 4);
  ck_assert_int_eq(res, 0);
  ck_assert_uint_eq(val.bits[0], 0x80000000);
  ck_assert_uint_eq(val.bits[1], 0);
}
END_TEST

START_TEST(test_big_shift_right_overflow) {
  s21_big_decimal val = {{0x3, 0, 0, 0, 0, 0, 0}};
  int res = s21_big_shift_right(&val, 2);
  ck_assert_int_eq(res, 1);
  ck_assert_uint_eq(val.bits[0], 0);
}
END_TEST

START_TEST(test_scale_decimal_basic) {
  s21_decimal dec = {{0, 0, 0, 0}};

  s21_set_scale(&dec, 5);
  ck_assert_int_eq(s21_get_scale(dec), 5);

  s21_set_scale(&dec, 28);
  ck_assert_int_eq(s21_get_scale(dec), 28);
}
END_TEST

START_TEST(test_scale_decimal_boundaries) {
  s21_decimal dec = {{0, 0, 0, 0}};
  s21_set_scale(&dec, -1);
  ck_assert_int_eq(s21_get_scale(dec), 0);

  s21_set_scale(&dec, 29);
  ck_assert_int_eq(s21_get_scale(dec), 0);
}
END_TEST

START_TEST(test_scale_decimal_preserve_sign) {
  s21_decimal dec = {{0, 0, 0, 0}};
  dec.bits[3] = (int)0x80000000;

  s21_set_scale(&dec, 15);
  ck_assert_int_eq(s21_get_scale(dec), 15);
  ck_assert_int_eq(s21_get_sign(dec), 1);
}
END_TEST

START_TEST(test_scale_decimal_null) {
  s21_set_scale(NULL, 10);
  ck_assert(1);
}
END_TEST

START_TEST(test_scale_big_decimal_basic) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};

  s21_big_set_scale(&dec, 12);
  ck_assert_int_eq(s21_big_get_scale(dec), 12);

  s21_big_set_scale(&dec, 0);
  ck_assert_int_eq(s21_big_get_scale(dec), 0);
}
END_TEST

START_TEST(test_scale_big_decimal_boundaries) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};

  s21_big_set_scale(&dec, 20);
  s21_big_set_scale(&dec, -5);
  s21_big_set_scale(&dec, 100);

  ck_assert_int_eq(s21_big_get_scale(dec), 20);
}
END_TEST

START_TEST(test_scale_big_decimal_preserve_sign) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};

  dec.bits[7] = 0x80000000;

  s21_big_set_scale(&dec, 7);
  ck_assert_int_eq(s21_big_get_scale(dec), 7);

  ck_assert_int_eq(s21_big_get_sign(dec), 1);
}
END_TEST

START_TEST(test_sign_decimal_positive) {
  s21_decimal dec = {{0, 0, 0, 0}};

  s21_set_sign(&dec, 0);
  ck_assert_int_eq(s21_get_sign(dec), 0);
  ck_assert_int_eq(s21_get_sign(dec), 0);
}
END_TEST

START_TEST(test_sign_decimal_negative) {
  s21_decimal dec = {{0, 0, 0, 0}};

  s21_set_sign(&dec, 1);
  ck_assert_int_eq(s21_get_sign(dec), 1);
  ck_assert_int_eq(s21_get_sign(dec), 1);
}
END_TEST

START_TEST(test_sign_decimal_preserve_scale) {
  s21_decimal dec = {{0, 0, 0, 0}};

  dec.bits[3] = (15 << 16);

  s21_set_sign(&dec, 1);
  ck_assert_int_eq(s21_get_sign(dec), 1);

  int scale = ((unsigned int)dec.bits[3] >> 16) & 0xFF;
  ck_assert_int_eq(scale, 15);
  s21_set_sign(&dec, 0);
  ck_assert_int_eq(s21_get_sign(dec), 0);

  scale = ((unsigned int)dec.bits[3] >> 16) & 0xFF;
  ck_assert_int_eq(scale, 15);
}
END_TEST

START_TEST(test_sign_decimal_null) {
  s21_set_sign(NULL, 1);
  ck_assert(1);
}
END_TEST

START_TEST(test_sign_big_decimal_positive) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};

  s21_big_set_sign(&dec, 0);
  ck_assert_int_eq(s21_big_get_sign(dec), 0);
  ck_assert_int_eq(s21_big_get_sign(dec), 0);
}
END_TEST

START_TEST(test_sign_big_decimal_negative) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};

  s21_big_set_sign(&dec, 1);
  ck_assert_int_eq(s21_big_get_sign(dec), 1);
  ck_assert_int_eq(s21_big_get_sign(dec), 1);
}
END_TEST

START_TEST(test_sign_big_decimal_preserve_scale) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};

  dec.bits[7] = (28 << 16);

  s21_big_set_sign(&dec, 1);
  ck_assert_int_eq(s21_big_get_sign(dec), 1);

  int scale = (dec.bits[7] >> 16) & 0xFF;
  ck_assert_int_eq(scale, 28);
}
END_TEST

START_TEST(test_is_zero_true) {
  s21_decimal dec = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_zero(dec), 1);

  s21_set_sign(&dec, 1);
  s21_set_scale(&dec, 10);
  ck_assert_int_eq(s21_is_zero(dec), 1);
}
END_TEST

START_TEST(test_is_zero_false) {
  s21_decimal dec1 = {{1, 0, 0, 0}};
  s21_decimal dec2 = {{0, 5, 0, 0}};
  s21_decimal dec3 = {{0, 0, 9, 0}};

  ck_assert_int_eq(s21_is_zero(dec1), 0);
  ck_assert_int_eq(s21_is_zero(dec2), 0);
  ck_assert_int_eq(s21_is_zero(dec3), 0);
}
END_TEST

START_TEST(test_init_big_decimal) {
  s21_big_decimal big;
  for (int i = 0; i < 8; i++) big.bits[i] = 0xFFFFFFFF;

  s21_init_big_decimal(&big);

  for (int i = 0; i < 7; i++) {
    ck_assert_uint_eq(big.bits[i], 0);
  }
  ck_assert_uint_eq(big.bits[7], 0xFFFFFFFF);
}
END_TEST

START_TEST(test_big_mul_10_basic) {
  s21_big_decimal big = {{5, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_mul_10(&big);
  ck_assert_uint_eq(big.bits[0], 50);
}
END_TEST

START_TEST(test_normalize_scales) {
  s21_decimal a = {{1, 0, 0, 0}};
  s21_decimal b = {{1, 0, 0, 0}};
  s21_set_scale(&a, 1);
  s21_set_scale(&b, 3);

  s21_normalize(&a, &b);

  ck_assert_int_eq(s21_get_scale(a), 3);
  ck_assert_int_eq(s21_get_scale(b), 3);
  ck_assert_int_eq(a.bits[0], 100);
  ck_assert_int_eq(b.bits[0], 1);
}
END_TEST

START_TEST(test_compare_zeros) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{0, 0, 0, 0}};
  s21_set_sign(&a, 1);
  s21_set_sign(&b, 0);

  ck_assert_int_eq(s21_compare(a, b), 0);
}
END_TEST

START_TEST(test_compare_different_signs) {
  s21_decimal a = {{10, 0, 0, 0}};
  s21_decimal b = {{10, 0, 0, 0}};
  s21_set_sign(&b, 1);

  ck_assert_int_eq(s21_compare(a, b), 1);
  ck_assert_int_eq(s21_compare(b, a), -1);
}
END_TEST

START_TEST(test_compare_same_sign_and_scale) {
  s21_decimal a = {{20, 0, 0, 0}};
  s21_decimal b = {{10, 0, 0, 0}};

  ck_assert_int_eq(s21_compare(a, b), 1);
  ck_assert_int_eq(s21_compare(b, a), -1);
  ck_assert_int_eq(s21_compare(a, a), 0);
}
END_TEST

START_TEST(test_compare_with_normalization) {
  s21_decimal a = {{2, 0, 0, 0}};
  s21_decimal b = {{15, 0, 0, 0}};
  s21_set_scale(&a, 1);
  s21_set_scale(&b, 2);

  ck_assert_int_eq(s21_compare(a, b), 1);
}
END_TEST

START_TEST(test_compare_negatives) {
  s21_decimal a = {{5, 0, 0, 0}};
  s21_decimal b = {{10, 0, 0, 0}};
  s21_set_sign(&a, 1);
  s21_set_sign(&b, 1);

  ck_assert_int_eq(s21_compare(a, b), 1);
}
END_TEST

Suite *s21_core_suite(void) {
  Suite *suite = suite_create("Core");

  TCase *tc_bits = tcase_create("Bits");

  tcase_add_test(tc_bits, test_get_bit);
  tcase_add_test(tc_bits, test_set_bit);
  tcase_add_test(tc_bits, test_clear_bit);
  tcase_add_test(tc_bits, test_big_from_decimal);
  tcase_add_test(tc_bits, test_big_to_decimal);
  tcase_add_test(tc_bits, test_big_get_bit);
  tcase_add_test(tc_bits, test_big_set_bit);

  suite_add_tcase(suite, tc_bits);

  TCase *tc_shift = tcase_create("Shift");

  tcase_add_test(tc_shift, test_shift_left_basic);
  tcase_add_test(tc_shift, test_shift_left_transfer);
  tcase_add_test(tc_shift, test_shift_left_overflow);
  tcase_add_test(tc_shift, test_shift_right_basic);
  tcase_add_test(tc_shift, test_shift_right_transfer);
  tcase_add_test(tc_shift, test_shift_right_overflow);

  tcase_add_test(tc_shift, test_big_shift_left_multi);
  tcase_add_test(tc_shift, test_big_shift_left_overflow);
  tcase_add_test(tc_shift, test_big_shift_right_multi);
  tcase_add_test(tc_shift, test_big_shift_right_overflow);

  suite_add_tcase(suite, tc_shift);

  TCase *tc_scale = tcase_create("Scale");
  tcase_add_test(tc_scale, test_scale_decimal_basic);
  tcase_add_test(tc_scale, test_scale_decimal_boundaries);
  tcase_add_test(tc_scale, test_scale_decimal_preserve_sign);
  tcase_add_test(tc_scale, test_scale_decimal_null);

  tcase_add_test(tc_scale, test_scale_big_decimal_basic);
  tcase_add_test(tc_scale, test_scale_big_decimal_boundaries);
  tcase_add_test(tc_scale, test_scale_big_decimal_preserve_sign);

  suite_add_tcase(suite, tc_scale);

  TCase *tc_sign = tcase_create("Sign");
  tcase_add_test(tc_sign, test_sign_decimal_positive);
  tcase_add_test(tc_sign, test_sign_decimal_negative);
  tcase_add_test(tc_sign, test_sign_decimal_preserve_scale);
  tcase_add_test(tc_sign, test_sign_decimal_null);

  tcase_add_test(tc_sign, test_sign_big_decimal_positive);
  tcase_add_test(tc_sign, test_sign_big_decimal_negative);
  tcase_add_test(tc_sign, test_sign_big_decimal_preserve_scale);

  suite_add_tcase(suite, tc_sign);

  TCase *tc_helpers = tcase_create("Helpers");
  tcase_add_test(tc_helpers, test_is_zero_true);
  tcase_add_test(tc_helpers, test_is_zero_false);
  tcase_add_test(tc_helpers, test_init_big_decimal);
  tcase_add_test(tc_helpers, test_big_mul_10_basic);
  tcase_add_test(tc_helpers, test_normalize_scales);
  tcase_add_test(tc_helpers, test_compare_zeros);
  tcase_add_test(tc_helpers, test_compare_different_signs);
  tcase_add_test(tc_helpers, test_compare_same_sign_and_scale);
  tcase_add_test(tc_helpers, test_compare_with_normalization);
  tcase_add_test(tc_helpers, test_compare_negatives);

  suite_add_tcase(suite, tc_helpers);

  return suite;
}
