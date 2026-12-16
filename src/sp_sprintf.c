#include <math.h>
#include <stdarg.h>
#include <stdint.h>

#include "sp_string.h"

typedef struct {
  int minus;
  int plus;
  int space;
  int octothorpe;
  int zero;
  int width;
  int precision;
  char length;
  char specificator;
} flags;

static const char *sp_parse_format(const char *format, flags *f,
                                    va_list *args);
static const char *sp_parse_width(const char *format, flags *f, va_list *args);
static const char *sp_parse_precision(const char *format, flags *f,
                                       va_list *args);
static int sp_is_digit(char format);
static char *sp_handle_specifier(char *str, flags *f, va_list *args);
static long long sp_int_length(va_list *args, flags *f);
static unsigned long long sp_unsigned_length(va_list *args, flags *f);
static long double sp_double_length(va_list *args, flags *f);
static char *sp_format_int(va_list *args, char *str, flags *f);
static char *sp_format_string(va_list *args, char *str, flags *f);
static char *sp_format_char(va_list *args, char *str, flags *f);
static char *sp_format_percent(va_list *args, char *str, flags *f);
static char *sp_format_unsigned(va_list *args, char *str, flags *f);
static int sp_add_float_sign(long double *number, char *temp, flags *f);
static int sp_add_special_float(long double number, char *temp, int position,
                                 int upper);
static int sp_add_float_number(long double number, int precision, char *temp,
                                int position, flags *f);
static char *sp_format_float(va_list *args, char *str, flags *f);
static int sp_add_exponential_number(long double number, int precision,
                                      char *temp, int position, flags *f,
                                      int upper);
static char *sp_format_exponential(va_list *args, char *str, flags *f,
                                    int upper);
static void sp_find_shorter_exponent(long double number, int precision,
                                      int *exponent, int *raw_exponent);
static void sp_remove_trailing_zeros(char *temp);
static char *sp_format_shorter(va_list *args, char *str, flags *f, int upper);
static int sp_convert_base(unsigned long long value, int base, int upper,
                            char *reverse);
static char *sp_format_base(va_list *args, char *str, flags *f);
static void sp_split_float(long double number, int prec, long long *integral,
                            unsigned long long *frac_to_int);
static char *sp_apply_width(char *str, char *temp, flags *f);
static void sp_apply_precision(char *temp, char *result, flags *f);

/* Парсинг нескольких инструкций формата данных */
static const char *sp_parse_format(const char *format, flags *f,
                                    va_list *args) {
  int parsing = 1;
  while (*format != '\0' && parsing == 1) {
    if (*format == '-') {
      f->minus = 1;
      format++;
    } else if (*format == '+') {
      f->plus = 1;
      format++;
    } else if (*format == ' ') {
      f->space = 1;
      format++;
    } else if (*format == '#') {
      f->octothorpe = 1;
      format++;
    } else if (*format == '0') {
      f->zero = 1;
      format++;
    } else if (sp_is_digit(*format) || *format == '*') {
      format = sp_parse_width(format, f, args);
    } else if (*format == '.') {
      format = sp_parse_precision(format, f, args);
    } else if (*format == 'l' || *format == 'h' || *format == 'L') {
      f->length = *format;
      format++;
    } else if (*format == 'd' || *format == 's' || *format == 'u' ||
               *format == 'f' || *format == 'c' || *format == '%' ||
               *format == 'e' || *format == 'E' || *format == 'g' ||
               *format == 'G' || *format == 'x' || *format == 'X' ||
               *format == 'o' || *format == 'p') {
      f->specificator = *format;
      format++;
      parsing = 0;
    } else {
      parsing = 0;
    }
  }
  return format;
}

/* Парсинг ширины */
static const char *sp_parse_width(const char *format, flags *f,
                                   va_list *args) {
  int wid = 0;
  if (*format == '*') {
    wid = va_arg(*args, int);
    if (wid < 0) {
      f->minus = 1;
      wid *= -1;
    }
    format++;
  } else {
    while (sp_is_digit(*format)) {
      wid *= 10;
      wid = *format - '0' + wid;
      format++;
    }
  }
  f->width = wid;
  return format;
}

/* Парсинг точности */
static const char *sp_parse_precision(const char *format, flags *f,
                                       va_list *args) {
  int prec = 0;
  format++;
  if (*format == '*') {
    prec = va_arg(*args, int);
    format++;
    if (prec < 0) {
      prec = -1;
    }
  } else {
    while (sp_is_digit(*format)) {
      prec *= 10;
      prec = *format - '0' + prec;
      format++;
    }
  }
  f->precision = prec;
  return format;
}

static int sp_is_digit(char format) {
  return ('0' <= format && format <= '9');
}

/* Обработка спецификатора */
static char *sp_handle_specifier(char *str, flags *f, va_list *args) {
  switch (f->specificator) {
    case 'd':
      str = sp_format_int(args, str, f);
      break;
    case 's':
      str = sp_format_string(args, str, f);
      break;
    case 'u':
      str = sp_format_unsigned(args, str, f);
      break;
    case 'f':
      str = sp_format_float(args, str, f);
      break;
    case 'c':
      str = sp_format_char(args, str, f);
      break;
    case '%':
      str = sp_format_percent(args, str, f);
      break;
    case 'e':
    case 'E':
      str = sp_format_exponential(args, str, f, f->specificator == 'E');
      break;
    case 'g':
    case 'G':
      str = sp_format_shorter(args, str, f, f->specificator == 'G');
      break;
    case 'x':
    case 'X':
    case 'o':
    case 'p':
      str = sp_format_base(args, str, f);
      break;
  }
  return str;
}

/* Обработка длины (h & l) */
static long long sp_int_length(va_list *args, flags *f) {
  long long number;
  if (f->length == 'l') {
    number = va_arg(*args, long int);
  } else if (f->length == 'h') {
    number = (short int)va_arg(*args, int);
  } else {
    number = va_arg(*args, int);
  }
  return number;
}

/* Обработка длины (h & l при спецификаторе u) */
static unsigned long long sp_unsigned_length(va_list *args, flags *f) {
  unsigned long long number;
  if (f->length == 'l') {
    number = va_arg(*args, unsigned long int);
  } else if (f->length == 'h') {
    number = (unsigned short)va_arg(*args, int);
  } else {
    number = va_arg(*args, unsigned int);
  }
  return number;
}

/* Обработка длины (L) */
static long double sp_double_length(va_list *args, flags *f) {
  long double number;
  if (f->length == 'L') {
    number = va_arg(*args, long double);
  } else {
    number = va_arg(*args, double);
  }
  return number;
}

/* Форматирование для спецификатора d */
static char *sp_format_int(va_list *args, char *str, flags *f) {
  char reverse[64];
  char number_str[64];
  char result[128];
  int index = 0;
  int position = 0;
  long long number = sp_int_length(args, f);
  int negative = number < 0;
  unsigned long long value = (unsigned long long)number;

  if (negative) {
    value = (unsigned long long)(-(number + 1)) + 1;
  }
  if (value == 0 && f->precision != 0) {
    reverse[index++] = '0';
  }
  while (value > 0) {
    reverse[index++] = (value % 10) + '0';
    value /= 10;
  }
  if (negative) {
    number_str[position++] = '-';
  } else if (f->plus) {
    number_str[position++] = '+';
  } else if (f->space) {
    number_str[position++] = ' ';
  }
  for (int i = index - 1; i >= 0; i--) {
    number_str[position++] = reverse[i];
  }
  number_str[position] = '\0';
  sp_apply_precision(number_str, result, f);
  str = sp_apply_width(str, result, f);
  return str;
}

/* Форматирование для спецификатора s */
static char *sp_format_string(va_list *args, char *str, flags *f) {
  char *text = va_arg(*args, char *);
  char null_text[] = "(null)";
  char temp[1024] = {0};
  int index = 0;
  int max_length = 1023;

  if (text == sp_NULL) {
    text = null_text;
  }
  if (f->precision >= 0 && f->precision < max_length) {
    max_length = f->precision;
  }
  while (*text != '\0' && index < max_length) {
    temp[index++] = *text;
    text++;
  }
  temp[index] = '\0';
  str = sp_apply_width(str, temp, f);
  return str;
}

/* Форматирование для спецификатора c */
static char *sp_format_char(va_list *args, char *str, flags *f) {
  int letter = va_arg(*args, int);
  int spaces = 0;
  if (f->width > 1) {
    spaces = f->width - 1;
  }
  if (!f->minus) {
    while (spaces > 0) {
      *str++ = ' ';
      spaces--;
    }
  }
  *str++ = (char)letter;
  if (f->minus) {
    while (spaces > 0) {
      *str++ = ' ';
      spaces--;
    }
  }
  return str;
}

/* Форматирование спецификатора % */
static char *sp_format_percent(va_list *args, char *str, flags *f) {
  (void)args;
  (void)f;
  *str++ = '%';
  return str;
}

/* Форматирование спецификатора u */
static char *sp_format_unsigned(va_list *args, char *str, flags *f) {
  char reverse[64];
  char number_str[64];
  char result[128];
  int index = 0;
  unsigned long long number = sp_unsigned_length(args, f);

  if (number == 0 && f->precision != 0) {
    reverse[index++] = '0';
  }
  while (number > 0) {
    reverse[index++] = (number % 10) + '0';
    number /= 10;
  }
  for (int i = 0; i < index; i++) {
    number_str[i] = reverse[index - i - 1];
  }
  number_str[index] = '\0';
  sp_apply_precision(number_str, result, f);
  str = sp_apply_width(str, result, f);
  return str;
}

/* Добавление знака дробного числа */
static int sp_add_float_sign(long double *number, char *temp, flags *f) {
  int position = 0;
  if (signbit(*number)) {
    temp[position++] = '-';
    *number = -*number;
  } else if (f->plus) {
    temp[position++] = '+';
  } else if (f->space) {
    temp[position++] = ' ';
  }
  return position;
}

/* Добавление inf или nan */
static int sp_add_special_float(long double number, char *temp, int position,
                                 int upper) {
  char *word;
  if (isnan(number)) {
    word = upper ? "NAN" : "nan";
  } else {
    word = upper ? "INF" : "inf";
  }
  while (*word != '\0') {
    temp[position++] = *word++;
  }
  return position;
}

/* Добавление целой и дробной частей числа */
static int sp_add_float_number(long double number, int precision, char *temp,
                                int position, flags *f) {
  long double power = 1.0L;
  long double integral = floorl(number);
  long double fraction = 0.0L;
  char reverse[1024] = {0};
  int digits = 0;
  for (int i = 0; i < precision; i++) {
    power *= 10.0L;
  }
  if (precision == 0) {
    integral = rintl(number);
  } else {
    fraction = rintl((number - integral) * power);
    if (fraction >= power) {
      integral += 1.0L;
      fraction -= power;
    }
  }
  if (integral == 0.0L) {
    reverse[digits++] = '0';
  }
  while (integral >= 1.0L && digits < 1023) {
    int digit = (int)fmodl(integral, 10.0L);
    reverse[digits++] = digit + '0';
    integral = floorl(integral / 10.0L);
  }
  for (int i = digits - 1; i >= 0; i--) {
    temp[position++] = reverse[i];
  }
  if (precision > 0 || f->octothorpe) {
    temp[position++] = '.';
  }
  long double divisor = power / 10.0L;
  for (int i = 0; i < precision; i++) {
    int digit = (int)floorl(fraction / divisor + 1e-12L);
    if (digit > 9) {
      digit = 9;
    }
    temp[position++] = digit + '0';
    fraction -= digit * divisor;
    divisor /= 10.0L;
  }
  return position;
}

/* Форматирование спецификатора f */
static char *sp_format_float(va_list *args, char *str, flags *f) {
  long double number = sp_double_length(args, f);
  int precision = f->precision < 0 ? 6 : f->precision;
  char temp[2048] = {0};
  int position = sp_add_float_sign(&number, temp, f);
  if (isnan(number) || isinf(number)) {
    position = sp_add_special_float(number, temp, position, 0);
  } else {
    position = sp_add_float_number(number, precision, temp, position, f);
  }
  temp[position] = '\0';
  str = sp_apply_width(str, temp, f);
  return str;
}

/* Добавление числа в экспоненциальной форме */
static int sp_add_exponential_number(long double number, int precision,
                                      char *temp, int position, flags *f,
                                      int upper) {
  int exponent = 0;
  char reverse[16];
  int count = 0;
  number = fabsl(number);
  while (number >= 10.0L) {
    number /= 10.0L;
    exponent++;
  }
  while (number > 0.0L && number < 1.0L) {
    number *= 10.0L;
    exponent--;
  }
  long long integral = 0;
  unsigned long long fraction = 0;
  sp_split_float(number, precision, &integral, &fraction);
  if (integral == 10) {
    integral = 1;
    fraction = 0;
    exponent++;
  }
  temp[position++] = integral + '0';
  if (precision > 0 || f->octothorpe) {
    temp[position++] = '.';
  }
  for (int i = position + precision - 1; i >= position; i--) {
    temp[i] = (fraction % 10) + '0';
    fraction /= 10;
  }
  position += precision;
  temp[position++] = upper ? 'E' : 'e';
  temp[position++] = exponent < 0 ? '-' : '+';
  if (exponent < 0) {
    exponent = -exponent;
  }
  do {
    reverse[count++] = (exponent % 10) + '0';
    exponent /= 10;
  } while (exponent > 0);
  while (count < 2) {
    reverse[count++] = '0';
  }
  for (int i = count - 1; i >= 0; i--) {
    temp[position++] = reverse[i];
  }
  return position;
}

/* Форматирование спецификаторов e & E */
static char *sp_format_exponential(va_list *args, char *str, flags *f,
                                    int upper) {
  long double number = sp_double_length(args, f);
  int precision = f->precision < 0 ? 6 : f->precision;
  char temp[2048] = {0};
  int position = sp_add_float_sign(&number, temp, f);
  if (isnan(number) || isinf(number)) {
    position = sp_add_special_float(number, temp, position, upper);
  } else {
    position =
        sp_add_exponential_number(number, precision, temp, position, f, upper);
  }
  temp[position] = '\0';
  str = sp_apply_width(str, temp, f);
  return str;
}

/* Вычисление экспоненты */
static void sp_find_shorter_exponent(long double number, int precision,
                                      int *exponent, int *raw_exponent) {
  if (!isnan(number) && !isinf(number) && number != 0.0L) {
    long double normalized = number;
    while (normalized >= 10.0L) {
      normalized /= 10.0L;
      (*exponent)++;
    }
    while (normalized < 1.0L) {
      normalized *= 10.0L;
      (*exponent)--;
    }
    long double rounding = 0.5L;
    for (int i = 1; i < precision; i++) {
      rounding /= 10.0L;
    }
    *raw_exponent = *exponent;
    if (normalized + rounding >= 10.0L) {
      (*exponent)++;
    }
  }
}

/* Удаление незначащих нулей */
static void sp_remove_trailing_zeros(char *temp) {
  int exp_position = 0;
  int dot_position = -1;
  while (temp[exp_position] != '\0' && temp[exp_position] != 'e' &&
         temp[exp_position] != 'E') {
    if (temp[exp_position] == '.') {
      dot_position = exp_position;
    }
    exp_position++;
  }
  if (dot_position >= 0) {
    int last = exp_position - 1;
    while (last > dot_position && temp[last] == '0') {
      last--;
    }
    if (last == dot_position) {
      last--;
    }
    int destination = last + 1;
    while (temp[exp_position] != '\0') {
      temp[destination++] = temp[exp_position++];
    }
    temp[destination] = '\0';
  }
}

/* Форматирование спецификаторов g & G */
static char *sp_format_shorter(va_list *args, char *str, flags *f, int upper) {
  va_list copy;
  va_copy(copy, *args);
  long double number = sp_double_length(&copy, f);
  va_end(copy);
  long double absolute = signbit(number) ? -number : number;
  int precision = f->precision < 0 ? 6 : f->precision;
  int exponent = 0;
  int raw_exponent = 0;
  char temp[2048] = {0};
  flags local = *f;
  if (precision == 0) {
    precision = 1;
  }
  sp_find_shorter_exponent(absolute, precision, &exponent, &raw_exponent);
  local.width = 0;
  local.minus = 0;
  local.zero = 0;
  char *end = temp;
  if (isnan(absolute) || isinf(absolute) || exponent < -4 ||
      exponent >= precision) {
    local.precision = precision - 1;
    if (raw_exponent < precision && raw_exponent >= -4 &&
        exponent >= precision) {
      local.precision = precision - raw_exponent - 1;
    }
    end = sp_format_exponential(args, temp, &local, upper);
  } else {
    local.precision = precision - exponent - 1;
    end = sp_format_float(args, temp, &local);
  }
  *end = '\0';
  if (!f->octothorpe) {
    sp_remove_trailing_zeros(temp);
  }
  str = sp_apply_width(str, temp, f);
  return str;
}

/* Перевод числа в указанную систему счисления */
static int sp_convert_base(unsigned long long value, int base, int upper,
                            char *reverse) {
  int digits = 0;
  while (value > 0) {
    int digit = value % base;
    if (digit < 10) {
      reverse[digits++] = digit + '0';
    } else {
      reverse[digits++] = digit - 10 + (upper ? 'A' : 'a');
    }
    value /= base;
  }
  return digits;
}

/* Форматирование x & X & o & p */
static char *sp_format_base(va_list *args, char *str, flags *f) {
  int base = f->specificator == 'o' ? 8 : 16;
  int upper = f->specificator == 'X';
  int pointer = f->specificator == 'p';
  unsigned long long number;
  char reverse[128];
  char temp[256];
  int position = 0;
  if (pointer) {
    number = (uintptr_t)va_arg(*args, void *);
  } else {
    number = sp_unsigned_length(args, f);
  }
  if (pointer && number == 0) {
    char null_pointer[] = "(nil)";
    str = sp_apply_width(str, null_pointer, f);
  } else {
    int digits = sp_convert_base(number, base, upper, reverse);
    if (number == 0 && f->precision != 0) {
      reverse[digits++] = '0';
    }
    int zeros = f->precision > digits ? f->precision - digits : 0;
    if (pointer || (f->octothorpe && number != 0 && base == 16)) {
      temp[position++] = '0';
      temp[position++] = upper ? 'X' : 'x';
    }
    if (base == 8 && f->octothorpe &&
        ((number == 0 && digits == 0) || (number != 0 && zeros == 0))) {
      temp[position++] = '0';
    }
    while (zeros-- > 0) {
      temp[position++] = '0';
    }
    for (int i = digits - 1; i >= 0; i--) {
      temp[position++] = reverse[i];
    }
    temp[position] = '\0';
    str = sp_apply_width(str, temp, f);
  }
  return str;
}

/* Округление и разделение дробного числа */
static void sp_split_float(long double number, int prec, long long *integral,
                            unsigned long long *frac_to_int) {
  long double power = 1.0L;
  for (int i = 0; i < prec; i++) {
    power *= 10.0L;
  }
  long double rounded = rintl(number * power);
  *integral = (long long)(rounded / power);
  *frac_to_int = 0;
  if (prec > 0) {
    *frac_to_int = (unsigned long long)fmodl(rounded, power);
  }
}

/* Обработка ширины и флага 0 */
static char *sp_apply_width(char *str, char *temp, flags *f) {
  sp_size length = sp_strlen(temp);
  sp_size count = 0;
  int use_zero = f->zero && !f->minus;
  int integer = f->specificator == 'd' || f->specificator == 'u' ||
                f->specificator == 'x' || f->specificator == 'X' ||
                f->specificator == 'o';

  if (integer && f->precision >= 0) {
    use_zero = 0;
  }
  int body = temp[0] == '-' || temp[0] == '+' || temp[0] == ' ';
  if (temp[body] == '(' || (temp[body] >= 'A' && temp[body] <= 'Z') ||
      (temp[body] >= 'a' && temp[body] <= 'z')) {
    use_zero = 0;
  }
  if (f->width > 0 && (sp_size)f->width > length) {
    count = f->width - length;
  }
  if (!f->minus && !use_zero) {
    while (count > 0) {
      *str++ = ' ';
      count--;
    }
  } else if (use_zero) {
    if (*temp == '-' || *temp == '+' || *temp == ' ') {
      *str++ = *temp++;
    }
    if (temp[0] == '0' && (temp[1] == 'x' || temp[1] == 'X')) {
      *str++ = *temp++;
      *str++ = *temp++;
    }
    while (count > 0) {
      *str++ = '0';
      count--;
    }
  }
  while (*temp != '\0') {
    *str++ = *temp++;
  }
  if (f->minus) {
    while (count > 0) {
      *str++ = ' ';
      count--;
    }
  }
  return str;
}

/* Обработка точности целых чисел */
static void sp_apply_precision(char *temp, char *result, flags *f) {
  sp_size length = sp_strlen(temp);
  int sign = temp[0] == '-' || temp[0] == '+' || temp[0] == ' ';
  int digits = (int)length - sign;
  int zeros = 0;
  int position = 0;

  if (f->precision > digits) {
    zeros = f->precision - digits;
  }
  if (sign) {
    result[position++] = temp[0];
  }
  while (zeros > 0) {
    result[position++] = '0';
    zeros--;
  }
  for (int i = sign; temp[i] != '\0'; i++) {
    result[position++] = temp[i];
  }
  result[position] = '\0';
}

/* Публичная функция sp_sprintf */
int sp_sprintf(char *str, const char *format, ...) {
  flags f = {0};
  char *start = str;
  va_list args;
  va_start(args, format);
  while (*format != '\0') {
    if (*format != '%') {
      *str = *format;
      format++;
      str++;
    } else if (*format == '%') {
      format++;
      f = (flags){0};
      f.precision = -1;
      format = sp_parse_format(format, &f, &args);
      str = sp_handle_specifier(str, &f, &args);
    }
  }
  *str = '\0';
  va_end(args);
  return str - start;
}