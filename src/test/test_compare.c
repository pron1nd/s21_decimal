#include <check.h>

#include "s21_decimal.h"

static s21_decimal make_decimal(int value, int scale, int sign) {
  s21_decimal dec = {{0, 0, 0, 0}};
  dec.bits[0] = value;
  s21_set_scale(&dec, scale);
  s21_set_sign(&dec, sign);

  return dec;
}

START_TEST(test_equal) {
  s21_decimal a = make_decimal(5, 0, 0);
  s21_decimal b = make_decimal(5, 0, 0);

  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_less_positive) {
  s21_decimal a = make_decimal(3, 0, 0);
  s21_decimal b = make_decimal(5, 0, 0);

  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 0);
  ck_assert_int_eq(s21_is_less(a, b), 1);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_greater_positive) {
  s21_decimal a = make_decimal(5, 0, 0);
  s21_decimal b = make_decimal(3, 0, 0);

  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater(a, b), 1);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 0);
}
END_TEST

START_TEST(test_less_negative) {
  s21_decimal a = make_decimal(5, 0, 1);
  s21_decimal b = make_decimal(3, 0, 1);

  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 0);
  ck_assert_int_eq(s21_is_less(a, b), 1);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_greater_negative) {
  s21_decimal a = make_decimal(3, 0, 1);
  s21_decimal b = make_decimal(5, 0, 1);

  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater(a, b), 1);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 0);
}
END_TEST

START_TEST(test_different_signs) {
  s21_decimal a = make_decimal(3, 0, 0);
  s21_decimal b = make_decimal(3, 0, 1);

  ck_assert_int_eq(s21_is_greater(a, b), 1);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 0);
  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);

  ck_assert_int_eq(s21_is_less(b, a), 1);
  ck_assert_int_eq(s21_is_less_or_equal(b, a), 1);
  ck_assert_int_eq(s21_is_greater(b, a), 0);
  ck_assert_int_eq(s21_is_greater_or_equal(b, a), 0);
}
END_TEST

START_TEST(test_equal_different_scales) {
  s21_decimal a = make_decimal(5, 0, 0);
  s21_decimal b = make_decimal(50, 1, 0);

  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_different_scales_less) {
  s21_decimal a = make_decimal(5, 0, 0);
  s21_decimal b = make_decimal(51, 1, 0);

  ck_assert_int_eq(s21_is_less(a, b), 1);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater(a, b), 0);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 0);
  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_zeroes) {
  s21_decimal positive_zero = make_decimal(0, 0, 0);
  s21_decimal negative_zero = make_decimal(0, 0, 1);

  ck_assert_int_eq(s21_is_equal(positive_zero, positive_zero), 1);
  ck_assert_int_eq(s21_is_equal(positive_zero, negative_zero), 1);
  ck_assert_int_eq(s21_is_equal(negative_zero, positive_zero), 1);
  ck_assert_int_eq(s21_is_equal(negative_zero, negative_zero), 1);

  ck_assert_int_eq(s21_is_not_equal(positive_zero, negative_zero), 0);
}
END_TEST

Suite *s21_compare_suite(void) {
  Suite *s = suite_create("Compare");
  TCase *tc = tcase_create("comparison");

  tcase_add_test(tc, test_equal);
  tcase_add_test(tc, test_less_positive);
  tcase_add_test(tc, test_greater_positive);
  tcase_add_test(tc, test_less_negative);
  tcase_add_test(tc, test_greater_negative);
  tcase_add_test(tc, test_different_signs);
  tcase_add_test(tc, test_equal_different_scales);
  tcase_add_test(tc, test_different_scales_less);
  tcase_add_test(tc, test_zeroes);

  suite_add_tcase(s, tc);

  return s;
}
