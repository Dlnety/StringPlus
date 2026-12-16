#include "sp_string.h"

#include <stdio.h>

void *sp_memchr(const void *str, int c, sp_size n) {
  const unsigned char *ptr = (const unsigned char *)str;
  unsigned char ch = (unsigned char)c;

  for (sp_size i = 0; i < n; i++) {
    if (ch == ptr[i]) {
      return (void *)(ptr + i);
    }
  }

  return sp_NULL;
}

int sp_memcmp(const void *str1, const void *str2, sp_size n) {
  const unsigned char *ptr1 = (const unsigned char *)str1;
  const unsigned char *ptr2 = (const unsigned char *)str2;

  for (sp_size i = 0; i < n; i++) {
    if (ptr1[i] != ptr2[i]) {
      return ptr1[i] - ptr2[i];
    }
  }

  return 0;
}

void *sp_memcpy(void *dest, const void *src, sp_size n) {
  const unsigned char *ptr1 = (const unsigned char *)src;
  unsigned char *ptr2 = (unsigned char *)dest;

  for (sp_size i = 0; i < n; i++) {
    ptr2[i] = ptr1[i];
  }

  return (void *)dest;
}

void *sp_memset(void *str, int c, sp_size n) {
  unsigned char *ptr = (unsigned char *)str;
  unsigned char ch = (unsigned char)c;

  for (sp_size i = 0; i < n; i++) {
    ptr[i] = ch;
  }

  return (void *)str;
}

char *sp_strncat(char *dest, const char *src, sp_size n) {
  char *ptr1 = dest;
  const char *ptr2 = (const char *)src;

  while (*ptr1 != '\0') {
    ptr1++;
  }

  for (sp_size i = 0; i < n; i++) {
    if (*ptr2 == '\0') {
      break;
    }

    *ptr1 = *ptr2;
    ptr1++;
    ptr2++;
  }
  *ptr1 = '\0';

  return dest;
}

char *sp_strchr(const char *str, int c) {
  const char *ptr = str;
  char ch = (char)c;

  while (1) {
    if (*ptr == ch) {
      return (char *)ptr;
    }
    if (*ptr == '\0') {
      break;
    }
    ptr++;
  }

  return sp_NULL;
}

int sp_strncmp(const char *str1, const char *str2, sp_size n) {
  const unsigned char *ptr1 = (const unsigned char *)str1;
  const unsigned char *ptr2 = (const unsigned char *)str2;

  for (sp_size i = 0; i < n; i++) {
    if (ptr1[i] != ptr2[i]) {
      return ptr1[i] - ptr2[i];
    }

    if (ptr1[i] == '\0') {
      return 0;
    }
  }

  return 0;
}

char *sp_strncpy(char *dest, const char *src, sp_size n) {
  sp_size i = 0;

  while (i < n && src[i] != '\0') {
    dest[i] = src[i];
    i++;
  }

  while (i < n) {
    dest[i] = '\0';
    i++;
  }

  return dest;
}

sp_size sp_strcspn(const char *str1, const char *str2) {
  const unsigned char *ptr1 = (const unsigned char *)str1;
  sp_size count = 0;

  while (*ptr1 != '\0') {
    const unsigned char *ptr2 = (const unsigned char *)str2;
    while (*ptr2 != '\0') {
      if (*ptr1 == *ptr2) {
        return count;
      }
      ptr2++;
    }
    count++;
    ptr1++;
  }

  return count;
}

char *sp_strerror(int errnum) {
  int errnumMin;
  int errnumMax;
  char *errMsgUnknown;

#ifdef __APPLE__
  errnumMin = 1;
  errnumMax = ERR_MSGS_COUNT;
  errMsgUnknown = "Unknown error: ";
#else
  errnumMin = 0;
  errnumMax = ERR_MSGS_COUNT - 1;
  errMsgUnknown = "Unknown error ";
#endif

  if (errnum < errnumMin || errnum > errnumMax) {
    static char unknownStr[50];
#ifdef __APPLE__
    if (errnum == 0) {
      errMsgUnknown = "Undefined error: ";
    }
#endif
    snprintf(unknownStr, sizeof(unknownStr), "%s%d", errMsgUnknown, errnum);
#ifdef __MUSL__
    snprintf(unknownStr, sizeof(unknownStr), "No error information");
#endif
    return unknownStr;
  }

#ifdef __APPLE__
  errnum -= 1;
#endif

  static const char *strerr[] = ERR_MSGS;
  return (char *)(strerr[errnum]);
}

sp_size sp_strlen(const char *str) {
  const char *ptr = str;
  sp_size count = 0;

  while (*ptr != '\0') {
    count++;
    ptr++;
  }

  return count;
}

char *sp_strpbrk(const char *str1, const char *str2) {
  const unsigned char *ptr1 = (const unsigned char *)str1;

  while (*ptr1 != '\0') {
    const unsigned char *ptr2 = (const unsigned char *)str2;
    while (*ptr2 != '\0') {
      if (*ptr1 == *ptr2) {
        return (char *)ptr1;
      }
      ptr2++;
    }
    ptr1++;
  }

  return sp_NULL;
}

char *sp_strrchr(const char *str, int c) {
  const unsigned char *ptr = (const unsigned char *)str;
  unsigned char ch = (unsigned char)c;
  const unsigned char *result = sp_NULL;

  while (*ptr != '\0') {
    if (*ptr == ch) {
      result = ptr;
    }
    ptr++;
  }

  if (*ptr == ch) {
    result = ptr;
  }

  return (char *)result;
}

char *sp_strstr(const char *haystack, const char *needle) {
  if (*needle == '\0') {
    return (char *)haystack;
  }

  const unsigned char *ptr1 = (const unsigned char *)haystack;

  while (*ptr1 != '\0') {
    const unsigned char *h = ptr1;
    const unsigned char *n = (const unsigned char *)needle;

    while (*h != '\0' && *n != '\0' && *h == *n) {
      h++;
      n++;
    }

    if (*n == '\0') {
      return (char *)ptr1;
    }

    ptr1++;
  }

  return sp_NULL;
}

char *sp_strtok(char *str, const char *delim) {
  static char *lastToken = sp_NULL;

  if (str != sp_NULL) {
    lastToken = str;
  }

  if (lastToken == sp_NULL) {
    return sp_NULL;
  }

  while (*lastToken != '\0' && sp_strchr(delim, *lastToken) != sp_NULL) {
    lastToken++;
  }

  if (*lastToken == '\0') {
    lastToken = sp_NULL;
    return sp_NULL;
  }

  char *tokenStart = lastToken;

  while (*lastToken != '\0') {
    if (sp_strchr(delim, *lastToken) != sp_NULL) {
      *lastToken = '\0';
      lastToken++;
      return tokenStart;
    }
    lastToken++;
  }

  lastToken = sp_NULL;

  return tokenStart;
}