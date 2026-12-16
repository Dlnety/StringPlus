#include <stdlib.h>

#include "sp_string.h"

// Глобальный флаг для искусственной симуляции ошибки выделения памяти
int sp_fail_malloc = 0;

#undef malloc
#define malloc(size) (sp_fail_malloc ? sp_NULL : malloc(size))

void *sp_to_upper(const char *str) {
  if (str == sp_NULL) {
    return sp_NULL;
  }
  sp_size len = sp_strlen(str);
  char *result = (char *)malloc((len + 1) * sizeof(char));
  if (result == sp_NULL) {
    return sp_NULL;
  }
  for (sp_size i = 0; i < len; i++) {
    if (str[i] >= 'a' && str[i] <= 'z') {
      result[i] = str[i] - 32;
    } else {
      result[i] = str[i];
    }
  }
  result[len] = '\0';
  return (void *)result;
}

void *sp_to_lower(const char *str) {
  if (str == sp_NULL) {
    return sp_NULL;
  }
  sp_size len = sp_strlen(str);
  char *result = (char *)malloc((len + 1) * sizeof(char));
  if (result == sp_NULL) {
    return sp_NULL;
  }
  for (sp_size i = 0; i < len; i++) {
    if (str[i] >= 'A' && str[i] <= 'Z') {
      result[i] = str[i] + 32;
    } else {
      result[i] = str[i];
    }
  }
  result[len] = '\0';
  return (void *)result;
}

void *sp_insert(const char *src, const char *str, sp_size start_index) {
  if (src == sp_NULL || str == sp_NULL) {
    return sp_NULL;
  }
  sp_size src_len = sp_strlen(src);
  if (start_index > src_len) {
    return sp_NULL;
  }
  sp_size str_len = sp_strlen(str);
  char *result = (char *)malloc((src_len + str_len + 1) * sizeof(char));
  if (result == sp_NULL) {
    return sp_NULL;
  }
  sp_strncpy(result, src, start_index);
  sp_strncpy(result + start_index, str, str_len);
  sp_strncpy(result + start_index + str_len, src + start_index,
              src_len - start_index);
  result[src_len + str_len] = '\0';
  return (void *)result;
}

static int sp_is_trim_char(char c, const char *trim_chars) {
  if (trim_chars == sp_NULL || sp_strlen(trim_chars) == 0) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' ||
            c == '\r');
  }
  return (sp_strchr(trim_chars, c) != sp_NULL);
}

void *sp_trim(const char *src, const char *trim_chars) {
  if (src == sp_NULL) {
    return sp_NULL;
  }
  sp_size start = 0;
  sp_size end = sp_strlen(src);

  while (start < end && sp_is_trim_char(src[start], trim_chars)) {
    start++;
  }
  while (end > start && sp_is_trim_char(src[end - 1], trim_chars)) {
    end--;
  }

  sp_size trimmed_len = end - start;
  char *result = (char *)malloc((trimmed_len + 1) * sizeof(char));
  if (result == sp_NULL) {
    return sp_NULL;
  }

  sp_strncpy(result, src + start, trimmed_len);
  result[trimmed_len] = '\0';
  return (void *)result;
}