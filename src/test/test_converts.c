#include <check.h>
#include <limits.h>

#include "s21_decimal.h"

START_TEST(from_int_positive) {
  s21_decimal dec;
  int result = s21_from_int_to_decimal(12345, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dec.bits[0], 12345);
  ck_assert_int_eq(dec.bits[1], 0);
  ck_assert_int_eq(dec.bits[2], 0);
  ck_assert_int_eq(dec.bits[3], 0);
}
END_TEST

START_TEST(from_int_negative) {
  s21_decimal dec;
  int result = s21_from_int_to_decimal(-12345, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dec.bits[0], 12345);
  ck_assert_int_eq(s21_get_sign(dec), 1);
  ck_assert_int_eq(s21_get_scale(dec), 0);
}
END_TEST

START_TEST(from_int_zero) {
  s21_decimal dec;
  int result = s21_from_int_to_decimal(0, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dec.bits[0], 0);
  ck_assert_int_eq(dec.bits[1], 0);
  ck_assert_int_eq(dec.bits[2], 0);
  ck_assert_int_eq(dec.bits[3], 0);
}
END_TEST

START_TEST(from_int_max) {
  s21_decimal dec;
  int result = s21_from_int_to_decimal(INT_MAX, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq((unsigned int)dec.bits[0], (unsigned int)INT_MAX);
  ck_assert_int_eq(s21_get_sign(dec), 0);
}
END_TEST

START_TEST(from_int_min) {
  s21_decimal dec;
  int result = s21_from_int_to_decimal(INT_MIN, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq((unsigned int)dec.bits[0], 2147483648U);
  ck_assert_int_eq(s21_get_sign(dec), 1);
}
END_TEST

START_TEST(from_int_null) {
  int result = s21_from_int_to_decimal(123, NULL);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_decimal_to_int_positive) {
  s21_decimal dec;
  int result_value = 0;
  s21_from_int_to_decimal(12345, &dec);
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(result_value, 12345);
}
END_TEST

START_TEST(from_decimal_to_int_negative) {
  s21_decimal dec;
  int result_value = 0;
  s21_from_int_to_decimal(-12345, &dec);
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(result_value, -12345);
}
END_TEST

START_TEST(from_decimal_to_int_zero) {
  s21_decimal dec = {{0}};
  int result_value = -1;
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(result_value, 0);
}
END_TEST

START_TEST(from_decimal_to_int_fraction) {
  s21_decimal dec = {{12345, 0, 0, 0}};
  int result_value = 0;

  s21_set_scale(&dec, 2);
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(result_value, 123);
}
END_TEST

START_TEST(from_decimal_to_int_max) {
  s21_decimal dec;
  int result_value = 0;
  s21_from_int_to_decimal(INT_MAX, &dec);
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(result_value, INT_MAX);
}
END_TEST

START_TEST(from_decimal_to_int_min) {
  s21_decimal dec;
  int result_value = 0;
  s21_from_int_to_decimal(INT_MIN, &dec);
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(result_value, INT_MIN);
}
END_TEST

START_TEST(from_decimal_to_int_positive_overflow) {
  s21_decimal dec = {{0}};
  int result_value = 0;
  dec.bits[0] = (int)2147483648U;
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_decimal_to_int_negative_overflow) {
  s21_decimal dec = {{0}};
  int result_value = 0;
  dec.bits[0] = (int)2147483649U;
  s21_set_sign(&dec, 1);
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_decimal_to_int_high_bits_overflow) {
  s21_decimal dec = {{0}};
  int result_value = 0;
  dec.bits[1] = 1;
  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_decimal_to_int_high_bits_2_overflow) {
  s21_decimal dec = {{0}};
  int result_value = 0;

  dec.bits[2] = 1;

  int result = s21_from_decimal_to_int(dec, &result_value);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_decimal_to_int_null) {
  s21_decimal dec = {{123, 0, 0, 0}};

  int result = s21_from_decimal_to_int(dec, NULL);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_decimal_to_float_positive) {
  s21_decimal dec;
  float result_value = 0.0f;
  s21_from_int_to_decimal(12345, &dec);

  int result = s21_from_decimal_to_float(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(result_value, 12345.0f, 1e-5f);
}
END_TEST

START_TEST(from_decimal_to_float_negative) {
  s21_decimal dec;
  float result_value = 0.0f;
  s21_from_int_to_decimal(-12345, &dec);

  int result = s21_from_decimal_to_float(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(result_value, -12345.0f, 1e-5f);
}
END_TEST

START_TEST(from_decimal_to_float_scale) {
  s21_decimal dec = {{12345, 0, 0, 0}};
  float result_value = 0.0f;
  s21_set_scale(&dec, 2);

  int result = s21_from_decimal_to_float(dec, &result_value);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(result_value, 123.45f, 1e-5f);
}
END_TEST

START_TEST(from_decimal_to_float_all_bits) {
  s21_decimal dec = {{0}};
  float result_value = 0.0f;

  dec.bits[0] = 1;
  dec.bits[1] = 1;
  dec.bits[2] = 1;

  int result = s21_from_decimal_to_float(dec, &result_value);

  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(result_value,
                         1.0f + 4294967296.0f + 18446744073709551616.0f, 1e10f);
}
END_TEST

START_TEST(from_decimal_to_float_null) {
  s21_decimal dec = {{1, 0, 0, 0}};

  int result = s21_from_decimal_to_float(dec, NULL);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_positive) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(123.456f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_float_negative) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(-123.456f, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(s21_get_sign(dec), 1);
}
END_TEST

START_TEST(from_float_zero) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(0.0f, &dec);

  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dec.bits[0], 0);
  ck_assert_int_eq(dec.bits[1], 0);
  ck_assert_int_eq(dec.bits[2], 0);
}
END_TEST

START_TEST(from_float_negative_zero) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(-0.0f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_float_nan) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(NAN, &dec);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_inf) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(INFINITY, &dec);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_negative_inf) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(-INFINITY, &dec);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_too_small) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(1e-30f, &dec);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_too_large) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(1e30f, &dec);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_near_max) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(7.922816e28f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_float_above_max) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(8.0e28f, &dec);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_null) {
  int result = s21_from_float_to_decimal(123.45f, NULL);

  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(from_float_positive_exponent) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(1.234567e20f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_float_negative_exponent) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(1.234567e-10f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_float_large_positive_exponent) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(1.234567e20f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_float_large_scale) {
  s21_decimal dec;

  int result = s21_from_float_to_decimal(0.1234567f, &dec);

  ck_assert_int_eq(result, 0);
}
END_TEST

Suite *s21_conversion_suite(void) {
  Suite *s = suite_create("Conversions");

  TCase *tc_int = tcase_create("Int conversions");
  TCase *tc_decimal_int = tcase_create("Decimal to int");
  TCase *tc_decimal_float = tcase_create("Decimal to float");
  TCase *tc_float_decimal = tcase_create("Float to decimal");

  tcase_add_test(tc_int, from_int_positive);
  tcase_add_test(tc_int, from_int_negative);
  tcase_add_test(tc_int, from_int_zero);
  tcase_add_test(tc_int, from_int_max);
  tcase_add_test(tc_int, from_int_min);
  tcase_add_test(tc_int, from_int_null);

  tcase_add_test(tc_decimal_int, from_decimal_to_int_positive);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_negative);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_zero);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_fraction);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_max);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_min);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_positive_overflow);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_negative_overflow);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_high_bits_overflow);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_high_bits_2_overflow);
  tcase_add_test(tc_decimal_int, from_decimal_to_int_null);

  tcase_add_test(tc_decimal_float, from_decimal_to_float_positive);
  tcase_add_test(tc_decimal_float, from_decimal_to_float_negative);
  tcase_add_test(tc_decimal_float, from_decimal_to_float_scale);
  tcase_add_test(tc_decimal_float, from_decimal_to_float_all_bits);
  tcase_add_test(tc_decimal_float, from_decimal_to_float_null);

  tcase_add_test(tc_float_decimal, from_float_positive);
  tcase_add_test(tc_float_decimal, from_float_negative);
  tcase_add_test(tc_float_decimal, from_float_zero);
  tcase_add_test(tc_float_decimal, from_float_negative_zero);
  tcase_add_test(tc_float_decimal, from_float_nan);
  tcase_add_test(tc_float_decimal, from_float_inf);
  tcase_add_test(tc_float_decimal, from_float_negative_inf);
  tcase_add_test(tc_float_decimal, from_float_too_small);
  tcase_add_test(tc_float_decimal, from_float_too_large);
  tcase_add_test(tc_float_decimal, from_float_near_max);
  tcase_add_test(tc_float_decimal, from_float_above_max);
  tcase_add_test(tc_float_decimal, from_float_null);
  tcase_add_test(tc_float_decimal, from_float_positive_exponent);
  tcase_add_test(tc_float_decimal, from_float_negative_exponent);
  tcase_add_test(tc_float_decimal, from_float_large_positive_exponent);
  tcase_add_test(tc_float_decimal, from_float_large_scale);

  suite_add_tcase(s, tc_int);
  suite_add_tcase(s, tc_decimal_int);
  suite_add_tcase(s, tc_decimal_float);
  suite_add_tcase(s, tc_float_decimal);

  return s;
}
