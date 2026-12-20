# s21_decimal

Реализация 128-битного десятичного типа с фиксированной точкой на C, по аналогии с `System.Decimal` из C#. Тип нужен там, где ошибки округления `float`/`double` недопустимы, например в финансовых расчётах.

![Language](https://img.shields.io/badge/C-C11-00599C) ![Tests](https://img.shields.io/badge/tests-Check-green) ![Coverage](https://img.shields.io/badge/coverage-XX%25-brightgreen)

## Как устроено число

```c
typedef struct {
  int bits[4];
} s21_decimal;
```

- `bits[0..2]` — 96-битная целая мантисса;
- `bits[3]` — служебное слово: биты 16–23 хранят степень 10 (масштаб от 0 до 28), бит 31 хранит знак.

Значение числа = `(-1)^sign * мантисса / 10^scale`. Диапазон примерно от −7.9·10²⁸ до +7.9·10²⁸.

## Что реализовано

| Группа | Функции |
|---|---|
| Арифметика | `s21_add`, `s21_sub`, `s21_mul`, `s21_div` |
| Сравнение | `s21_is_less`, `s21_is_less_or_equal`, `s21_is_greater`, `s21_is_greater_or_equal`, `s21_is_equal`, `s21_is_not_equal` |
| Конвертация | `s21_from_int_to_decimal`, `s21_from_float_to_decimal`, `s21_from_decimal_to_int`, `s21_from_decimal_to_float` |
| Округление | `s21_floor`, `s21_round`, `s21_truncate`, `s21_negate` |

Арифметические функции возвращают код ошибки: `0` — OK, `1` — число слишком велико, `2` — число слишком мало, `3` — деление на 0.

## Сложности, которые пришлось решить

- **Арифметика без 128-битных типов:** сложение и умножение мантисс через перенос между 32-битными словами (промежуточный результат хранится в расширенном буфере, чтобы не потерять переполнение).
- **Выравнивание масштабов** перед сложением и сравнением чисел с разной степенью.
- **Банковское округление** (round half to even), когда результат не помещается в 96 бит и нужно уменьшать масштаб.
- **Конвертация из `float`** с сохранением не более 7 значащих цифр.

## Сборка и запуск

Требуется: `gcc`, `make`, библиотека [Check](https://libcheck.github.io/check/), `lcov` для отчёта о покрытии.

```bash
cd src
make            # собрать статическую библиотеку s21_decimal.a
make test       # запустить unit-тесты
make gcov_report  # HTML-отчёт о покрытии в report/index.html
make clean
```

Сборка идёт с флагами `-Wall -Werror -Wextra -std=c11`.

## Пример

```c
#include "s21_decimal.h"

s21_decimal a, b, result;
s21_from_int_to_decimal(10, &a);
s21_from_int_to_decimal(3, &b);
s21_div(a, b, &result);   // 3.3333333333333333333333333333
```

## Структура

```
src/
├── s21_decimal.h
├── arithmetic/      # add, sub, mul, div
├── comparison/
├── conversion/
├── rounding/
├── helpers/         # работа с битами и масштабом
├── tests/
└── Makefile
```

---
Проект выполнен в рамках обучения в «Школе 21».
