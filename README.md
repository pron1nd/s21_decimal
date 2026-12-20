# s21_decimal

Командный проект: библиотека на C с 128-битным десятичным типом с фиксированной точкой, по аналогии с `System.Decimal` из C#. Такой тип нужен там, где ошибки округления `float`/`double` недопустимы, например в финансовых расчётах.

![Language](https://img.shields.io/badge/C-C11-00599C) ![Tests](https://img.shields.io/badge/unit--tests-155-green) ![Coverage](https://img.shields.io/badge/coverage-XX%25-brightgreen)

## Как устроено число

```c
typedef struct {
  unsigned int bits[4];
} s21_decimal;

typedef struct {
  unsigned int bits[8];   // 256 бит для промежуточных вычислений
} s21_big_decimal;
```

- `bits[0..2]` хранят 96-битную целую мантиссу.
- `bits[3]` — служебное слово: биты 16–23 хранят масштаб (степень 10 от 0 до 28), бит 31 хранит знак.

Значение = `(-1)^sign * мантисса / 10^scale`, диапазон примерно ±7.9·10²⁸.

## Что реализовано

| Группа | Функции |
|---|---|
| Арифметика | `s21_add`, `s21_sub`, `s21_mul`, `s21_div` |
| Сравнение | `s21_is_less`, `s21_is_less_or_equal`, `s21_is_greater`, `s21_is_greater_or_equal`, `s21_is_equal`, `s21_is_not_equal` |
| Конвертация | `s21_from_int_to_decimal`, `s21_from_float_to_decimal`, `s21_from_decimal_to_int`, `s21_from_decimal_to_float` |
| Прочее | `s21_floor`, `s21_round`, `s21_truncate`, `s21_negate` |

Арифметика возвращает код: `0` — OK, `1` — переполнение (слишком большое число), `2` — слишком малое число, `3` — деление на 0.

## Как это сделано

- **Промежуточный тип `s21_big_decimal` на 256 бит.** Все операции сначала идут в расширенном типе, чтобы не терять переполнение. Затем результат «упаковывается» обратно в 96 бит (`s21_big_fit`).
- **Своя длинная арифметика на битах:** сложение и вычитание с переносом, умножение сдвигами и сложением, целочисленное деление с остатком (`s21_big_div_int`), деление на 10.
- **Банковское округление** (round half to even) с guard/sticky-разрядами. Оно срабатывает, когда масштаб больше 28 или мантисса не помещается в 96 бит.
- **Нормализация масштабов** перед сложением и сравнением.
- **Конвертация из `float`** с сохранением 7 значащих цифр, с проверкой диапазона (|x| < 1e-28 и > 7.92·10²⁸).

## Сборка и запуск

Требуется: `gcc`, `make`, [Check](https://libcheck.github.io/check/), `lcov`.

```bash
cd src
make              # статическая библиотека s21_decimal.a
make test         # 155 unit-тестов на Check
make gcov_report  # HTML-отчёт о покрытии: src/report/index.html
make clean
```

Флаги: `-Wall -Wextra -Werror -std=c11`.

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
├── arithmetic/    # add, sub, mul, div + округление и упаковка результата
├── big_decimal/   # 256-битная арифметика: add, sub, mul, compare
├── compare/
├── convert/       # int/float <-> decimal
├── core/          # биты, знак, масштаб, сдвиги, нормализация
├── other/         # floor, round, truncate, negate
├── test/          # unit-тесты по модулям
└── Makefile
```

## Моя роль в команде
[Опишите, что делали вы: например, «модуль big_decimal и деление» или «конвертация и тесты».]

---
Проект выполнен в рамках обучения в «Школе 21».
