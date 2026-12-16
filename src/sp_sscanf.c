#include "sp_string.h"

typedef struct {
  int star;
  int width;
  char length;
  char specifier;
} SscanfSpec;

// Проверка на пробельные символы
static int is_space(char c) {
  return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' ||
          c == '\r');
}

// Пропуск пробелов во входной строке
static const char *skip_spaces(const char *str) {
  while (*str && is_space(*str)) {
    str++;
  }
  return str;
}

static const char *parse_scanset(const char *fmt, char allowed[256],
                                 int *negate) {
  *negate = 0;
  for (int i = 0; i < 256; i++) {
    allowed[i] = 0;
  }

  if (*fmt == '^') {
    *negate = 1;
    fmt++;
  }

  const char *set_start = fmt;

  if (*fmt == ']') {
    allowed[(unsigned char)']'] = 1;
    fmt++;
  }

  while (*fmt && *fmt != ']') {
    if (*fmt == '-' && fmt > set_start && fmt[1] != ']') {
      unsigned char start = fmt[-1];
      unsigned char end = fmt[1];
      if (start <= end) {
        for (int c = start; c <= end; c++) {
          allowed[c] = 1;
        }
      } else {
        allowed['-'] = 1;
        allowed[end] = 1;
      }
      fmt += 2;
    } else {
      allowed[(unsigned char)*fmt] = 1;
      fmt++;
    }
  }

  if (*fmt == ']') {
    fmt++;
  }
  return fmt;
}

static const char *parse_specifier(const char *format, SscanfSpec *spec,
                                   char allowed[256], int *negate) {
  spec->star = 0;
  spec->width = -1;
  spec->length = '\0';
  spec->specifier = '\0';

  if (*format == '*') {
    spec->star = 1;
    format++;
  }

  if (*format >= '0' && *format <= '9') {
    spec->width = 0;
    while (*format >= '0' && *format <= '9') {
      spec->width = spec->width * 10 + (*format - '0');
      format++;
    }
  }

  if (*format == 'h' || *format == 'l' || *format == 'L') {
    spec->length = *format;
    format++;
  }

  spec->specifier = *format;
  if (*format == '[') {
    format++;
    format = parse_scanset(format, allowed, negate);
  } else if (*format != '\0') {
    format++;
  }

  return format;
}

// Парсинг целых чисел
static int parse_int_value(const char *src, int width, int base,
                           int is_unsigned, unsigned long long *out_val) {
  int limit = (width < 0) ? INT_MAX : width;
  int bytes_read = 0;

  if (limit <= 0 || *src == '\0') return -1;

  int sign = 1;
  if (*src == '-' && limit > 0) {
    sign = -1;
    src++;
    limit--;
    bytes_read++;
  } else if (*src == '+' && limit > 0) {
    src++;
    limit--;
    bytes_read++;
  }

  if (limit == 0 || *src == '\0') return -1;

  if (base == 0) {
    if (*src == '0') {
      if ((src[1] == 'x' || src[1] == 'X') && limit > 2) {
        base = 16;
        src += 2;
        limit -= 2;
        bytes_read += 2;
      } else {
        base = 8;
      }
    } else {
      base = 10;
    }
  } else if (base == 16) {
    if (*src == '0' && (src[1] == 'x' || src[1] == 'X') && limit > 2) {
      src += 2;
      limit -= 2;
      bytes_read += 2;
    }
  }

  unsigned long long val = 0;
  int digits_found = 0;

  while (limit > 0 && *src) {
    int digit = -1;
    char c = *src;
    if (c >= '0' && c <= '9') {
      digit = c - '0';
    } else if (c >= 'a' && c <= 'f') {
      digit = 10 + (c - 'a');
    } else if (c >= 'A' && c <= 'F') {
      digit = 10 + (c - 'A');
    }

    if (digit < 0 || digit >= base) {
      break;
    }

    val = val * base + digit;
    src++;
    limit--;
    bytes_read++;
    digits_found++;
  }

  if (digits_found == 0) {
    return -1;
  }

  if (is_unsigned) {
    *out_val = val * sign;
  } else {
    long long sval = (long long)val * sign;
    *out_val = (unsigned long long)sval;
  }

  return bytes_read;
}

// Парсинг float через буфер
static int parse_float_value(const char *src, int width, long double *out_val) {
  int limit = (width > 0) ? width : 512;
  if (limit > 512) limit = 512;

  char buf[513];
  int i = 0;
  while (i < limit && src[i] != '\0') {
    buf[i] = src[i];
    i++;
  }
  buf[i] = '\0';

  char *endptr = sp_NULL;
  long double val = strtold(buf, &endptr);

  int consumed = (int)(endptr - buf);
  if (consumed == 0) {
    return -1;
  }

  *out_val = val;
  return consumed;
}

int sp_sscanf(const char *str, const char *format, ...) {
  if (!str || !format) return -1;

  va_list args;
  va_start(args, format);

  const char *src = str;
  const char *fmt = format;
  int success_count = 0;

  if (*skip_spaces(src) == '\0') {
    va_end(args);
    return -1;
  }

  while (*fmt) {
    if (is_space(*fmt)) {
      src = skip_spaces(src);
      fmt = skip_spaces(fmt);
      continue;
    }

    if (*fmt != '%') {
      if (*src == *fmt) {
        src++;
        fmt++;
      } else {
        break;
      }
      continue;
    }

    fmt++;
    if (*fmt == '%') {
      if (*src == '%') {
        src++;
        fmt++;
        continue;
      } else {
        break;
      }
    }

    SscanfSpec spec;
    char allowed[256] = {0};
    int negate = 0;
    fmt = parse_specifier(fmt, &spec, allowed, &negate);

    if (spec.specifier != 'c' && spec.specifier != '[') {
      src = skip_spaces(src);
    }

    if (*src == '\0' && spec.specifier != 'n') {
      break;
    }

    int match = 0;

    if (spec.specifier == 'n') {
      if (!spec.star) {
        int *dest = va_arg(args, int *);
        *dest = (int)(src - str);
      }
      continue;
    }

    if (spec.specifier == 'c') {
      int limit = (spec.width > 0) ? spec.width : 1;
      char *dest = sp_NULL;
      wchar_t *wdest = sp_NULL;

      if (!spec.star) {
        if (spec.length == 'l') {
          wdest = va_arg(args, wchar_t *);
        } else {
          dest = va_arg(args, char *);
        }
      }

      int chars_read = 0;
      while (chars_read < limit && *src != '\0') {
        if (!spec.star) {
          if (spec.length == 'l') {
            wdest[chars_read] = (wchar_t)*src;
          } else {
            dest[chars_read] = *src;
          }
        }
        src++;
        chars_read++;
      }

      match = 1;
      if (!spec.star) {
        success_count++;
      }
    } else if (spec.specifier == 's') {
      char *dest = sp_NULL;
      wchar_t *wdest = sp_NULL;

      if (!spec.star) {
        if (spec.length == 'l') {
          wdest = va_arg(args, wchar_t *);
        } else {
          dest = va_arg(args, char *);
        }
      }

      int limit = (spec.width > 0) ? spec.width : INT_MAX;
      int bytes_written = 0;

      while (*src && !is_space(*src) && bytes_written < limit) {
        if (!spec.star) {
          if (spec.length == 'l') {
            wdest[bytes_written] = (wchar_t)*src;
          } else {
            dest[bytes_written] = *src;
          }
        }
        bytes_written++;
        src++;
      }

      if (!spec.star) {
        if (spec.length == 'l') {
          wdest[bytes_written] = L'\0';
        } else {
          dest[bytes_written] = '\0';
        }
        success_count++;
      }
      match = 1;
    } else if (spec.specifier == '[') {
      char *dest = sp_NULL;
      wchar_t *wdest = sp_NULL;

      if (!spec.star) {
        if (spec.length == 'l') {
          wdest = va_arg(args, wchar_t *);
        } else {
          dest = va_arg(args, char *);
        }
      }

      int limit = (spec.width > 0) ? spec.width : INT_MAX;
      int bytes_written = 0;

      while (*src && bytes_written < limit) {
        unsigned char uval = (unsigned char)*src;
        int is_allowed = allowed[uval];
        if (negate) {
          is_allowed = !is_allowed;
        }

        if (!is_allowed) {
          break;
        }

        if (!spec.star) {
          if (spec.length == 'l') {
            wdest[bytes_written] = (wchar_t)*src;
          } else {
            dest[bytes_written] = *src;
          }
        }
        bytes_written++;
        src++;
      }

      if (bytes_written > 0) {
        if (!spec.star) {
          if (spec.length == 'l') {
            wdest[bytes_written] = L'\0';
          } else {
            dest[bytes_written] = '\0';
          }
          success_count++;
        }
        match = 1;
      } else {
        break;
      }
    } else if (spec.specifier == 'd' || spec.specifier == 'i' ||
               spec.specifier == 'o' || spec.specifier == 'u' ||
               spec.specifier == 'x' || spec.specifier == 'X' ||
               spec.specifier == 'p') {
      int base = 10;
      int is_unsigned = 0;

      if (spec.specifier == 'o') {
        base = 8;
        is_unsigned = 1;
      } else if (spec.specifier == 'x' || spec.specifier == 'X' ||
                 spec.specifier == 'p') {
        base = 16;
        is_unsigned = 1;
      } else if (spec.specifier == 'i') {
        base = 0;
        is_unsigned = 0;
      } else if (spec.specifier == 'u') {
        base = 10;
        is_unsigned = 1;
      }

      unsigned long long val = 0;
      int consumed = parse_int_value(src, spec.width, base, is_unsigned, &val);

      if (consumed > 0) {
        src += consumed;
        match = 1;

        if (!spec.star) {
          if (spec.specifier == 'p') {
            *va_arg(args, void **) = (void *)(uintptr_t)val;
          } else if (is_unsigned) {
            if (spec.length == 'h') {
              *va_arg(args, unsigned short *) = (unsigned short)val;
            } else if (spec.length == 'l') {
              *va_arg(args, unsigned long *) = (unsigned long)val;
            } else {
              *va_arg(args, unsigned int *) = (unsigned int)val;
            }
          } else {
            if (spec.length == 'h') {
              *va_arg(args, short *) = (short)val;
            } else if (spec.length == 'l') {
              *va_arg(args, long *) = (long)val;
            } else {
              *va_arg(args, int *) = (int)val;
            }
          }
          success_count++;
        }
      } else {
        break;
      }
    } else if (spec.specifier == 'f' || spec.specifier == 'e' ||
               spec.specifier == 'E' || spec.specifier == 'g' ||
               spec.specifier == 'G') {
      long double val = 0.0;
      int consumed = parse_float_value(src, spec.width, &val);

      if (consumed > 0) {
        src += consumed;
        match = 1;

        if (!spec.star) {
          if (spec.length == 'L') {
            *va_arg(args, long double *) = val;
          } else if (spec.length == 'l') {
            *va_arg(args, double *) = (double)val;
          } else {
            *va_arg(args, float *) = (float)val;
          }
          success_count++;
        }
      } else {
        break;
      }
    }

    if (!match) {
      break;
    }
  }

  va_end(args);
  return success_count;
}