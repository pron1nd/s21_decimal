#include "s21_decimal.h"

int s21_div10_get_rem(s21_decimal *dec) {
  if (!dec) return 0;

  int sign = s21_get_sign(*dec);
  int scale = s21_get_scale(*dec);

  s21_big_decimal big = s21_big_from_decimal(*dec);

  s21_big_decimal ten = {0};
  ten.bits[0] = 10;

  s21_big_decimal quotient = {0};
  s21_big_decimal remainder = {0};

  s21_big_div_int(&big, &ten, &quotient, &remainder);
  s21_big_to_decimal(quotient, dec);

  s21_set_sign(dec, sign);
  s21_set_scale(dec, scale);

  return (int)remainder.bits[0];
}

void s21_div10(s21_decimal *dec) {
  if (!dec) return;
  s21_div10_get_rem(dec);
}

void s21_big_div_int(s21_big_decimal *value_1, s21_big_decimal *value_2,
                     s21_big_decimal *quotient, s21_big_decimal *remainder) {
  if (!value_1 || !value_2 || !quotient || !remainder) return;

  s21_big_decimal rem = *value_1;
  s21_big_decimal div = *value_2;
  s21_big_decimal q = {0};

  int shift = 0;
  while (s21_big_compare(div, rem) <= 0) {
    s21_big_shift_left(&div, 1);
    shift++;
  }

  while (shift > 0) {
    s21_big_shift_right(&div, 1);
    shift--;

    if (s21_big_compare(div, rem) <= 0) {
      s21_big_sub(rem, div, &rem);
      s21_big_set_bit(&q, shift, 1);
    }
  }
  *quotient = q;
  *remainder = rem;
}

int s21_big_div10(s21_big_decimal *value) {
  int rem = 0;

  if (value) {
    s21_big_decimal ten = {0};
    ten.bits[0] = 10;

    s21_big_decimal quotient = {0};
    s21_big_decimal remainder = {0};

    s21_big_div_int(value, &ten, &quotient, &remainder);

    *value = quotient;
    rem = (int)remainder.bits[0];
  }

  return rem;
}

void s21_big_round(s21_big_decimal *value, int count) {
  if (value && count > 0) {
    int guard = 0;
    int sticky = 0;

    for (int i = 0; i < count; i++) {
      int rem = s21_big_div10(value);

      if (i == count - 1) {
        guard = rem;
      } else if (rem != 0) {
        sticky = 1;
      }
    }

    if (guard > 5 || (guard == 5 && (sticky || s21_big_get_bit(*value, 0)))) {
      s21_big_decimal one = {0};
      one.bits[0] = 1;
      s21_big_add(*value, one, value);
    }
  }
}

int s21_big_fit(s21_big_decimal *value, int *scale, s21_decimal *result) {
  int flag = 0;

  if (!value || !scale || !result)
    flag = 1;
  else {
    int sign = s21_big_get_sign(*value);

    while (*scale < 0) {
      s21_big_mul_10(value);
      (*scale)++;
    }

    if (*scale > 28) {
      int drop = *scale - 28;
      s21_big_round(value, drop);
      *scale = 28;
    }

    int drop = 0;
    s21_big_decimal tmp = *value;

    while ((tmp.bits[3] != 0 || tmp.bits[4] != 0 || tmp.bits[5] != 0 ||
            tmp.bits[6] != 0) &&
           *scale - drop > 0) {
      s21_big_div10(&tmp);
      drop++;
    }

    if (tmp.bits[3] != 0 || tmp.bits[4] != 0 || tmp.bits[5] != 0 ||
        tmp.bits[6] != 0) {
      flag = sign ? 2 : 1;
    } else {
      s21_big_round(value, drop);
      *scale -= drop;

      if (value->bits[3] != 0 || value->bits[4] != 0 || value->bits[5] != 0 ||
          value->bits[6] != 0) {
        flag = sign ? 2 : 1;
      } else {
        s21_big_to_decimal(*value, result);
        s21_set_scale(result, *scale);
        s21_set_sign(result, sign);
      }
    }
  }

  return flag;
}

int s21_big_div(s21_big_decimal value_1, s21_big_decimal value_2,
                s21_big_decimal *result, int *scale) {
  if (!result || !scale) return 1;

  int scale1 = s21_big_get_scale(value_1);
  int scale2 = s21_big_get_scale(value_2);

  s21_big_decimal q = {0};
  s21_big_decimal rem = {0};

  s21_big_div_int(&value_1, &value_2, &q, &rem);

  int scale_res_digits = 0;

  while (!s21_big_is_zero(rem) && scale_res_digits < 28) {
    s21_big_decimal digit = {0};
    s21_big_decimal new_rem = {0};
    s21_big_decimal next_rem = rem;
    s21_big_decimal next_q = q;

    s21_big_mul_10(&next_rem);
    s21_big_div_int(&next_rem, &value_2, &digit, &new_rem);

    s21_big_mul_10(&next_q);
    s21_big_add(next_q, digit, &next_q);

    q = next_q;
    rem = new_rem;
    scale_res_digits++;
  }

  *result = q;
  *scale = scale_res_digits + scale1 - scale2;

  return 0;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int flag = 0;

  if (!result)
    flag = 1;
  else if (s21_is_zero(value_2))
    flag = 3;
  else {
    for (int i = 0; i < 4; i++) {
      result->bits[i] = 0;
    }

    int s1 = s21_get_sign(value_1);
    int s2 = s21_get_sign(value_2);
    int scale = 0;

    s21_big_decimal v1 = s21_big_from_decimal(value_1);
    s21_big_decimal v2 = s21_big_from_decimal(value_2);
    s21_big_decimal res = {0};

    s21_big_div(v1, v2, &res, &scale);

    if (s1 == s2)
      s21_big_set_sign(&res, 0);
    else
      s21_big_set_sign(&res, 1);

    flag = s21_big_fit(&res, &scale, result);
  }

  return flag;
}
