#include <check.h>
#include <limits.h>

#include "s21_decimal.h"

START_TEST(big_add_positive) {
  s21_big_decimal a = {{2, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{3, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_add(a, b, &result);

  ck_assert_int_eq(result.bits[0], 5);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
}

END_TEST

START_TEST(big_add_carry) {
  s21_big_decimal a = {{UINT_MAX, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{1, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_add(a, b, &result);

  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 1);
}

END_TEST

START_TEST(big_add_many_carry) {
  s21_big_decimal a = {{UINT_MAX, UINT_MAX, UINT_MAX, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{1, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_add(a, b, &result);

  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(result.bits[3], 1);
}

END_TEST

START_TEST(big_compare_equal) {
  s21_big_decimal a = {{10, 20, 30, 40, 50, 60, 70, 0}};
  s21_big_decimal b = {{10, 20, 30, 40, 50, 60, 70, 0}};

  int result = s21_big_compare(a, b);

  ck_assert_int_eq(result, 0);
}

END_TEST

START_TEST(big_compare_less) {
  s21_big_decimal a = {{10, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{11, 0, 0, 0, 0, 0, 0, 0}};

  int result = s21_big_compare(a, b);

  ck_assert_int_eq(result, -1);
}

END_TEST

START_TEST(big_compare_greater) {
  s21_big_decimal a = {{11, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{10, 0, 0, 0, 0, 0, 0, 0}};

  int result = s21_big_compare(a, b);

  ck_assert_int_eq(result, 1);
}

END_TEST

START_TEST(big_compare_high_bit) {
  s21_big_decimal a = {{UINT_MAX, 0, 0, 0, 0, 0, 1, 0}};
  s21_big_decimal b = {{0, 0, 0, 0, 0, 0, 2, 0}};

  int result = s21_big_compare(a, b);

  ck_assert_int_eq(result, -1);
}

END_TEST

START_TEST(big_zero_true) {
  s21_big_decimal value = {{0}};

  int result = s21_big_is_zero(value);

  ck_assert_int_eq(result, 1);
}

END_TEST

START_TEST(big_zero_false) {
  s21_big_decimal value = {{1, 0, 0, 0, 0, 0, 0, 0}};

  int result = s21_big_is_zero(value);

  ck_assert_int_eq(result, 0);
}

END_TEST

START_TEST(big_zero_high_word) {
  s21_big_decimal value = {{0, 0, 0, 0, 0, 0, 1, 0}};

  int result = s21_big_is_zero(value);

  ck_assert_int_eq(result, 0);
}

END_TEST

START_TEST(big_sub_positive) {
  s21_big_decimal a = {{9, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{4, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_sub(a, b, &result);

  ck_assert_int_eq(result.bits[0], 5);
}

END_TEST

START_TEST(big_sub_borrow) {
  s21_big_decimal a = {{0, 1, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{1, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_sub(a, b, &result);

  ck_assert_uint_eq(result.bits[0], UINT_MAX);
  ck_assert_int_eq(result.bits[1], 0);
}

END_TEST

START_TEST(big_sub_equal) {
  s21_big_decimal a = {{10, 20, 30, 40, 50, 60, 70, 0}};
  s21_big_decimal result = {{0}};

  s21_big_sub(a, a, &result);

  ck_assert_int_eq(s21_big_is_zero(result), 1);
}

END_TEST

START_TEST(big_mul_positive) {
  s21_big_decimal a = {{3, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{4, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_mul(a, b, &result);

  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(result.bits[1], 0);
}

END_TEST

START_TEST(big_mul_zero) {
  s21_big_decimal a = {{12345, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{0}};
  s21_big_decimal result = {{1, 1, 1, 1, 1, 1, 1, 1}};

  s21_big_mul(a, b, &result);

  ck_assert_int_eq(s21_big_is_zero(result), 1);
}

END_TEST

START_TEST(big_mul_bit_shift) {
  s21_big_decimal a = {{1, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{0, 1, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_mul(a, b, &result);

  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 1);
}

END_TEST

START_TEST(big_mul_carry) {
  s21_big_decimal a = {{65536, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal b = {{65536, 0, 0, 0, 0, 0, 0, 0}};
  s21_big_decimal result = {{0}};

  s21_big_mul(a, b, &result);

  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 1);
}

END_TEST

Suite *s21_big_decimal_suite(void) {
  Suite *s = suite_create("Big decimal");
  TCase *tc_add = tcase_create("Big add");
  TCase *tc_compare = tcase_create("Big compare");
  TCase *tc_zero = tcase_create("Big zero");
  TCase *tc_sub = tcase_create("Big sub");
  TCase *tc_mul = tcase_create("Big mul");

  tcase_add_test(tc_add, big_add_positive);
  tcase_add_test(tc_add, big_add_carry);
  tcase_add_test(tc_add, big_add_many_carry);

  tcase_add_test(tc_compare, big_compare_equal);
  tcase_add_test(tc_compare, big_compare_less);
  tcase_add_test(tc_compare, big_compare_greater);
  tcase_add_test(tc_compare, big_compare_high_bit);

  tcase_add_test(tc_zero, big_zero_true);
  tcase_add_test(tc_zero, big_zero_false);
  tcase_add_test(tc_zero, big_zero_high_word);

  tcase_add_test(tc_sub, big_sub_positive);
  tcase_add_test(tc_sub, big_sub_borrow);
  tcase_add_test(tc_sub, big_sub_equal);

  tcase_add_test(tc_mul, big_mul_positive);
  tcase_add_test(tc_mul, big_mul_zero);
  tcase_add_test(tc_mul, big_mul_bit_shift);
  tcase_add_test(tc_mul, big_mul_carry);

  suite_add_tcase(s, tc_add);
  suite_add_tcase(s, tc_compare);
  suite_add_tcase(s, tc_zero);
  suite_add_tcase(s, tc_sub);
  suite_add_tcase(s, tc_mul);

  return s;
}
