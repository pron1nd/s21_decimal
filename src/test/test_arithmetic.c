#include <check.h>

#include "s21_decimal.h"

void init_decimal(s21_decimal *dst, uint32_t low, uint32_t mid, uint32_t high,
                  int scale, int sign) {
  dst->bits[LOW] = low;
  dst->bits[MID] = mid;
  dst->bits[HIGH] = high;
  dst->bits[SCALE] = 0;
  s21_set_scale(dst, scale);
  s21_set_sign(dst, sign);
}

START_TEST(test_add_basic_positive) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 15, 0, 0, 0, 0);
  init_decimal(&val2, 25, 0, 0, 0, 0);
  init_decimal(&expected, 40, 0, 0, 0, 0);

  int status = s21_add(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_add_different_signs) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 50, 0, 0, 0, 0);
  init_decimal(&val2, 20, 0, 0, 0, 1);
  init_decimal(&expected, 30, 0, 0, 0, 0);

  int status = s21_add(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_add_overflow) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  init_decimal(&val2, 1, 0, 0, 0, 0);

  int status = s21_add(val1, val2, &res);

  ck_assert_int_eq(status, ERR_OVERFLOW);
}
END_TEST

START_TEST(test_add_underflow) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  init_decimal(&val2, 1, 0, 0, 0, 1);

  int status = s21_add(val1, val2, &res);

  ck_assert_int_eq(status, ERR_UNDERFLOW);
}
END_TEST

START_TEST(test_sub_basic) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 100, 0, 0, 0, 0);
  init_decimal(&val2, 30, 0, 0, 0, 0);
  init_decimal(&expected, 70, 0, 0, 0, 0);

  int status = s21_sub(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_sub_negative_result) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 10, 0, 0, 0, 0);
  init_decimal(&val2, 40, 0, 0, 0, 0);
  init_decimal(&expected, 30, 0, 0, 0, 1);

  int status = s21_sub(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
  ck_assert_int_eq(s21_get_sign(res), 1);
}
END_TEST

START_TEST(test_mul_basic) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 6, 0, 0, 0, 0);
  init_decimal(&val2, 7, 0, 0, 0, 1);
  init_decimal(&expected, 42, 0, 0, 0, 1);

  int status = s21_mul(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
  ck_assert_int_eq(s21_get_sign(res), 1);
}
END_TEST

START_TEST(test_mul_with_scale) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 25, 0, 0, 1, 0);
  init_decimal(&val2, 20, 0, 0, 1, 0);
  init_decimal(&expected, 500, 0, 0, 2, 0);

  int status = s21_mul(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
  ck_assert_int_eq(s21_get_scale(res), expected.bits[SCALE] >> 16 & 0xFF);
}
END_TEST

START_TEST(test_mul_overflow) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  init_decimal(&val2, 2, 0, 0, 0, 0);

  int status = s21_mul(val1, val2, &res);

  ck_assert_int_eq(status, ERR_OVERFLOW);
}
END_TEST

START_TEST(test_mul_underflow) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  init_decimal(&val2, 2, 0, 0, 0, 0);

  int status = s21_mul(val1, val2, &res);

  ck_assert_int_eq(status, ERR_UNDERFLOW);
}
END_TEST

START_TEST(test_div_basic) {
  s21_decimal val1, val2, res, expected;
  init_decimal(&val1, 100, 0, 0, 0, 0);
  init_decimal(&val2, 4, 0, 0, 0, 0);
  init_decimal(&expected, 25, 0, 0, 0, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(res.bits[LOW], expected.bits[LOW]);
}
END_TEST

START_TEST(test_div_by_zero) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 10, 0, 0, 0, 0);
  init_decimal(&val2, 0, 0, 0, 0, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, ERR_DIV_BY_ZERO);
}
END_TEST

START_TEST(test_div_one_third) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 1, 0, 0, 0, 0);
  init_decimal(&val2, 3, 0, 0, 0, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(s21_get_scale(res), 28);
}
END_TEST

START_TEST(test_div_ten_thirds) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 10, 0, 0, 0, 0);
  init_decimal(&val2, 3, 0, 0, 0, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(s21_get_scale(res), 28);
}
END_TEST

START_TEST(test_div_overflow_end_to_end) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  init_decimal(&val2, 1, 0, 0, 28, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, ERR_OVERFLOW);
}
END_TEST

START_TEST(test_div_underflow_end_to_end) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  init_decimal(&val2, 1, 0, 0, 28, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, ERR_UNDERFLOW);
}
END_TEST

START_TEST(test_div_tiny_divisor) {
  s21_decimal val1, val2, res;
  init_decimal(&val1, 1, 0, 0, 0, 0);
  init_decimal(&val2, 1, 0, 0, 28, 0);

  int status = s21_div(val1, val2, &res);

  ck_assert_int_eq(status, OK);
}
END_TEST

START_TEST(test_big_round_null) { s21_big_round(NULL, 1); }
END_TEST

START_TEST(test_big_round_zero_count_noop) {
  s21_big_decimal dec = {{14, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 0);
  ck_assert_int_eq(dec.bits[0], 14);
}
END_TEST

START_TEST(test_big_round_no_round_needed) {
  s21_big_decimal dec = {{14, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 1);
  ck_assert_int_eq(dec.bits[0], 1);
}
END_TEST

START_TEST(test_big_round_up_remainder_greater_5) {
  s21_big_decimal dec = {{16, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 1);
  ck_assert_int_eq(dec.bits[0], 2);
}
END_TEST

START_TEST(test_big_round_5_odd_rounds_up) {
  s21_big_decimal dec = {{15, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 1);
  ck_assert_int_eq(dec.bits[0], 2);
}
END_TEST

START_TEST(test_big_round_5_even_stays) {
  s21_big_decimal dec = {{25, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 1);
  ck_assert_int_eq(dec.bits[0], 2);
}
END_TEST

START_TEST(test_big_round_multi_digit_no_round) {
  s21_big_decimal dec = {{149, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 2);
  ck_assert_int_eq(dec.bits[0], 1);
}
END_TEST

START_TEST(test_big_round_multi_digit_rounds_up) {
  s21_big_decimal dec = {{150, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_round(&dec, 2);
  ck_assert_int_eq(dec.bits[0], 2);
}
END_TEST

START_TEST(test_big_fit_null) {
  s21_big_decimal dec = {{123, 0, 0, 0, 0, 0, 0, 0}};
  int scale = 0;
  s21_decimal result;
  ck_assert_int_eq(s21_big_fit(NULL, &scale, &result), 1);
  ck_assert_int_eq(s21_big_fit(&dec, NULL, &result), 1);
  ck_assert_int_eq(s21_big_fit(&dec, &scale, NULL), 1);
}
END_TEST

START_TEST(test_big_fit_no_high_bits_fits_directly) {
  s21_big_decimal dec = {{123, 456, 789, 0, 0, 0, 0, 0}};
  int scale = 0;
  s21_decimal result;
  int status = s21_big_fit(&dec, &scale, &result);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(result.bits[LOW], 123);
}
END_TEST

START_TEST(test_big_fit_overflow_positive_no_scale_left) {
  s21_big_decimal dec = {{0, 0, 0, 1, 0, 0, 0, 0}};
  int scale = 0;
  s21_decimal result;
  int status = s21_big_fit(&dec, &scale, &result);
  ck_assert_int_eq(status, ERR_OVERFLOW);
}
END_TEST

START_TEST(test_big_fit_overflow_negative_no_scale_left) {
  s21_big_decimal dec = {{0, 0, 0, 1, 0, 0, 0, 0}};
  s21_big_set_sign(&dec, 1);
  int scale = 0;
  s21_decimal result;
  int status = s21_big_fit(&dec, &scale, &result);
  ck_assert_int_eq(status, ERR_UNDERFLOW);
}
END_TEST

START_TEST(test_big_fit_shrinks_via_scale) {
  s21_big_decimal dec = {{0, 0, 0, 1, 0, 0, 0, 0}};
  int scale = 28;
  s21_decimal result;
  int status = s21_big_fit(&dec, &scale, &result);
  ck_assert_int_eq(status, OK);
}
END_TEST

START_TEST(test_big_fit_negative_scale_normalizes_up) {
  s21_big_decimal dec = {{5, 0, 0, 0, 0, 0, 0, 0}};
  int scale = -2;
  s21_decimal result;
  int status = s21_big_fit(&dec, &scale, &result);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(result.bits[LOW], 500);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_big_fit_scale_above_28_rounds_down) {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};
  dec.bits[0] = 12345;
  int scale = 30;
  s21_decimal result;
  int status = s21_big_fit(&dec, &scale, &result);
  ck_assert_int_eq(status, OK);
  ck_assert_int_eq(s21_get_scale(result), 28);
}
END_TEST

Suite *s21_arithmetic_suite(void) {
  Suite *s = suite_create("Arithmetic");
  TCase *tc_add = tcase_create("Addition");
  TCase *tc_sub = tcase_create("Subtraction");
  TCase *tc_mul = tcase_create("Multiplication");
  TCase *tc_div = tcase_create("Division");
  TCase *tc_helpers = tcase_create("Helpers");

  tcase_add_test(tc_add, test_add_basic_positive);
  tcase_add_test(tc_add, test_add_different_signs);
  tcase_add_test(tc_add, test_add_overflow);
  tcase_add_test(tc_add, test_add_underflow);
  suite_add_tcase(s, tc_add);

  tcase_add_test(tc_sub, test_sub_basic);
  tcase_add_test(tc_sub, test_sub_negative_result);
  suite_add_tcase(s, tc_sub);

  tcase_add_test(tc_mul, test_mul_basic);
  tcase_add_test(tc_mul, test_mul_with_scale);
  tcase_add_test(tc_mul, test_mul_overflow);
  tcase_add_test(tc_mul, test_mul_underflow);
  suite_add_tcase(s, tc_mul);

  tcase_add_test(tc_div, test_div_basic);
  tcase_add_test(tc_div, test_div_by_zero);
  tcase_add_test(tc_div, test_div_one_third);
  tcase_add_test(tc_div, test_div_ten_thirds);
  tcase_add_test(tc_div, test_div_overflow_end_to_end);
  tcase_add_test(tc_div, test_div_underflow_end_to_end);
  tcase_add_test(tc_div, test_div_tiny_divisor);
  suite_add_tcase(s, tc_div);

  tcase_add_test(tc_helpers, test_big_round_null);
  tcase_add_test(tc_helpers, test_big_round_zero_count_noop);
  tcase_add_test(tc_helpers, test_big_round_no_round_needed);
  tcase_add_test(tc_helpers, test_big_round_up_remainder_greater_5);
  tcase_add_test(tc_helpers, test_big_round_5_odd_rounds_up);
  tcase_add_test(tc_helpers, test_big_round_5_even_stays);
  tcase_add_test(tc_helpers, test_big_round_multi_digit_no_round);
  tcase_add_test(tc_helpers, test_big_round_multi_digit_rounds_up);
  tcase_add_test(tc_helpers, test_big_fit_null);
  tcase_add_test(tc_helpers, test_big_fit_no_high_bits_fits_directly);
  tcase_add_test(tc_helpers, test_big_fit_overflow_positive_no_scale_left);
  tcase_add_test(tc_helpers, test_big_fit_overflow_negative_no_scale_left);
  tcase_add_test(tc_helpers, test_big_fit_shrinks_via_scale);
  tcase_add_test(tc_helpers, test_big_fit_negative_scale_normalizes_up);
  tcase_add_test(tc_helpers, test_big_fit_scale_above_28_rounds_down);

  suite_add_tcase(s, tc_helpers);

  return s;
}
