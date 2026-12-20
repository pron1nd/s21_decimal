#include <check.h>
#include <stdio.h>
#include <stdlib.h>

Suite *s21_arithmetic_suite(void);
Suite *s21_big_decimal_suite(void);
Suite *s21_compare_suite(void);
Suite *s21_conversion_suite(void);
Suite *s21_core_suite(void);
Suite *s21_other_suite(void);

int main(void) {
  int number_failed = 0;

  Suite *suite_list[] = {s21_arithmetic_suite(),
                         s21_big_decimal_suite(),
                         s21_compare_suite(),
                         s21_conversion_suite(),
                         s21_core_suite(),
                         s21_other_suite(),
                         NULL};

  for (int i = 0; suite_list[i] != NULL; i++) {
    SRunner *sr = srunner_create(suite_list[i]);

    srunner_set_fork_status(sr, CK_FORK);

    srunner_run_all(sr, CK_NORMAL);
    number_failed += srunner_ntests_failed(sr);
    srunner_free(sr);

    printf("\n-----------------------------------------\n");
  }

  printf("TOTAL FAILED TESTS: %d\n", number_failed);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
