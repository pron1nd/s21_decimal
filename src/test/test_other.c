#include <check.h>

#include "s21_decimal.h"

START_TEST(test_negate_null_result) {
  s21_decimal value = {{123, 0, 0, 0}};

  ck_assert_int_eq(s21_negate(value, NULL), 1);
}
END_TEST

START_TEST(test_negate_positive) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_int_eq(s21_get_sign(result), 1);
}
END_TEST

START_TEST(test_negate_negative) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_set_sign(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_int_eq(s21_get_sign(result), 0);
}
END_TEST

START_TEST(test_truncate_null_result) {
  s21_decimal value = {{123, 0, 0, 0}};

  ck_assert_int_eq(s21_truncate(value, NULL), 1);
}
END_TEST

START_TEST(test_truncate_scale_zero) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 123);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_truncate_scale_one) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_set_scale(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_truncate_scale_multiple) {
  s21_decimal value = {{12345, 0, 0, 0}};
  s21_set_scale(&value, 3);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_round_null_result) {
  s21_decimal value = {{123, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, NULL), 1);
}
END_TEST

START_TEST(test_round_scale_zero) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 123);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_round_down) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_set_scale(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_round_up) {
  s21_decimal value = {{125, 0, 0, 0}};
  s21_set_scale(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 13);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_round_negative_down) {
  s21_decimal value = {{125, 0, 0, 0}};
  s21_set_scale(&value, 1);
  s21_set_sign(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 13);
  ck_assert_int_eq(s21_get_sign(result), 1);
}
END_TEST

START_TEST(test_round_multiple_scale) {
  s21_decimal value = {{12345, 0, 0, 0}};
  s21_set_scale(&value, 3);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(s21_get_scale(result), 0);
}
END_TEST

START_TEST(test_round_exact_five_after_multiple_scale) {
  s21_decimal value = {{12500, 0, 0, 0}};
  s21_set_scale(&value, 3);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 13);
}
END_TEST

START_TEST(test_floor_null_result) {
  s21_decimal value = {{123, 0, 0, 0}};

  ck_assert_int_eq(s21_floor(value, NULL), 1);
}
END_TEST

START_TEST(test_floor_positive_fraction) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_set_scale(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(s21_get_sign(result), 0);
}
END_TEST

START_TEST(test_floor_negative_fraction) {
  s21_decimal value = {{123, 0, 0, 0}};
  s21_set_scale(&value, 1);
  s21_set_sign(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 13);
  ck_assert_int_eq(s21_get_sign(result), 1);
}
END_TEST

START_TEST(test_floor_negative_integer) {
  s21_decimal value = {{12, 0, 0, 0}};
  s21_set_sign(&value, 1);

  s21_decimal result = {{0, 0, 0, 0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_int_eq(result.bits[0], 12);
  ck_assert_int_eq(s21_get_sign(result), 1);
}
END_TEST

Suite *s21_other_suite(void) {
  Suite *s = suite_create("Other");

  TCase *tc_negate = tcase_create("negate");
  tcase_add_test(tc_negate, test_negate_null_result);
  tcase_add_test(tc_negate, test_negate_positive);
  tcase_add_test(tc_negate, test_negate_negative);

  TCase *tc_truncate = tcase_create("truncate");
  tcase_add_test(tc_truncate, test_truncate_null_result);
  tcase_add_test(tc_truncate, test_truncate_scale_zero);
  tcase_add_test(tc_truncate, test_truncate_scale_one);
  tcase_add_test(tc_truncate, test_truncate_scale_multiple);

  TCase *tc_round = tcase_create("round");
  tcase_add_test(tc_round, test_round_null_result);
  tcase_add_test(tc_round, test_round_scale_zero);
  tcase_add_test(tc_round, test_round_down);
  tcase_add_test(tc_round, test_round_up);
  tcase_add_test(tc_round, test_round_negative_down);
  tcase_add_test(tc_round, test_round_multiple_scale);
  tcase_add_test(tc_round, test_round_exact_five_after_multiple_scale);

  TCase *tc_floor = tcase_create("floor");
  tcase_add_test(tc_floor, test_floor_null_result);
  tcase_add_test(tc_floor, test_floor_positive_fraction);
  tcase_add_test(tc_floor, test_floor_negative_fraction);
  tcase_add_test(tc_floor, test_floor_negative_integer);

  suite_add_tcase(s, tc_negate);
  suite_add_tcase(s, tc_truncate);
  suite_add_tcase(s, tc_round);
  suite_add_tcase(s, tc_floor);

  return s;
}