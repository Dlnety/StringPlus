#include <check.h>
#include <stdio.h>
#include <string.h>

#include "sp_string.h"

static int SUCCESS = 0;
static int FAIL = 0;
static int COUNTER = 0;

void run_test(Suite *s, const char *test_name) {
  COUNTER++;
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  if (srunner_ntests_failed(sr) == 0) {
    SUCCESS++;
    printf("%d - \033[1;32mSuccess %s\033[0m\n", COUNTER, test_name);
  } else {
    FAIL++;
    printf("%d - \033[1;31mFail %s\033[0m\n", COUNTER, test_name);
  }
  srunner_free(sr);
}

// ============================================================================
// БЛОК: ТИПЫ И МАКРОСЫ
// ============================================================================

START_TEST(test_null) {
  void *ptr = sp_NULL;
  ck_assert_ptr_null(ptr);
}
END_TEST

START_TEST(test_size) { ck_assert_int_eq(sizeof(sp_size), sizeof(size_t)); }
END_TEST

Suite *get_null_suite() {
  Suite *s = suite_create("null_check");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_null);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_size_suite() {
  Suite *s = suite_create("size_check");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_size);
  suite_add_tcase(s, tc);
  return s;
}

// ============================================================================
// БЛОК: 1 PARAMETER (Функции с одним аргументом)
// ============================================================================

START_TEST(test_strlen_basic) {
  char str[] = "Sample 21";
  ck_assert_int_eq(sp_strlen(str), strlen(str));
}
END_TEST

START_TEST(test_strlen_empty) {
  char str[] = "";
  ck_assert_int_eq(sp_strlen(str), strlen(str));
}
END_TEST

Suite *get_strlen_basic_suite() {
  Suite *s = suite_create("strlen_basic");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strlen_basic);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strlen_empty_suite() {
  Suite *s = suite_create("strlen_empty");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strlen_empty);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strerror_basic) {
  ck_assert_str_eq(sp_strerror(0), strerror(0));
  ck_assert_str_eq(sp_strerror(1), strerror(1));
  ck_assert_str_eq(sp_strerror(-1), strerror(-1));
  ck_assert_str_eq(sp_strerror(150), strerror(150));
}
END_TEST

Suite *get_strerror_suite() {
  Suite *s = suite_create("strerror_check");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strerror_basic);
  suite_add_tcase(s, tc);
  return s;
}

// ============================================================================
// БЛОК: 2 PARAMETERS (Функции с двумя аргументами)
// ============================================================================

START_TEST(test_strchr_found) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_strchr(str, '2'), strchr(str, '2'));
}
END_TEST

START_TEST(test_strchr_not_found) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_strchr(str, 'z'), strchr(str, 'z'));
}
END_TEST

START_TEST(test_strchr_terminator) {
  char str[] = "Sample 21";
  ck_assert_ptr_eq(sp_strchr(str, '\0'), strchr(str, '\0'));
}
END_TEST

START_TEST(test_strchr_empty_string) {
  char str[] = "";
  ck_assert_ptr_eq(sp_strchr(str, 'A'), strchr(str, 'A'));
}
END_TEST

Suite *get_strchr_found_suite() {
  Suite *s = suite_create("strchr_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strchr_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strchr_not_found_suite() {
  Suite *s = suite_create("strchr_not_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strchr_not_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strchr_terminator_suite() {
  Suite *s = suite_create("strchr_terminator");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strchr_terminator);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strchr_empty_string_suite() {
  Suite *s = suite_create("strchr_empty_string");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strchr_empty_string);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strcspn_found) {
  ck_assert_int_eq(sp_strcspn("Sample 21", "123"),
                   strcspn("Sample 21", "123"));
}
END_TEST

START_TEST(test_strcspn_not_found) {
  ck_assert_int_eq(sp_strcspn("Sample 21", "xyz"),
                   strcspn("Sample 21", "xyz"));
}
END_TEST

Suite *get_strcspn_found_suite() {
  Suite *s = suite_create("strcspn_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strcspn_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strcspn_not_found_suite() {
  Suite *s = suite_create("strcspn_not_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strcspn_not_found);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strpbrk_found) {
  char str[] = "Sample 21";
  ck_assert_ptr_eq(sp_strpbrk(str, "123"), strpbrk(str, "123"));
}
END_TEST

START_TEST(test_strpbrk_not_found) {
  char str[] = "Sample 21";
  ck_assert_ptr_eq(sp_strpbrk(str, "xyz"), strpbrk(str, "xyz"));
}
END_TEST

Suite *get_strpbrk_found_suite() {
  Suite *s = suite_create("strpbrk_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strpbrk_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strpbrk_not_found_suite() {
  Suite *s = suite_create("strpbrk_not_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strpbrk_not_found);
  suite_add_tcase(s, tc);
  return s;
}

/* --- Секция тестов для sp_strrchr --- */
START_TEST(test_strrchr_found) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_strrchr(str, 'l'), strrchr(str, 'l'));
}
END_TEST

START_TEST(test_strrchr_terminator) {
  char str[] = "Sample 21";
  ck_assert_ptr_eq(sp_strrchr(str, '\0'), strrchr(str, '\0'));
}
END_TEST

START_TEST(test_strrchr_basic) {
  char str[] = "Hello, world!";
  ck_assert_ptr_eq(sp_strrchr(str, 'o'), strrchr(str, 'o'));
  ck_assert_ptr_eq(sp_strrchr(str, 'l'), strrchr(str, 'l'));
}
END_TEST

START_TEST(test_strrchr_not_found) {
  char str[] = "Hello, world!";
  ck_assert_ptr_eq(sp_strrchr(str, 'z'), strrchr(str, 'z'));
}
END_TEST

START_TEST(test_strrchr_empty) {
  char str[] = "";
  ck_assert_ptr_eq(sp_strrchr(str, 'A'), strrchr(str, 'A'));
}
END_TEST

START_TEST(test_strrchr_null_char) {
  char str[] = "Hello, world!";
  ck_assert_ptr_eq(sp_strrchr(str, '\0'), strrchr(str, '\0'));
}
END_TEST

Suite *get_strrchr_found_suite() {
  Suite *s = suite_create("strrchr_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strrchr_found);
  tcase_add_test(tc, test_strrchr_basic);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strrchr_not_found_suite() {
  Suite *s = suite_create("strrchr_not_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strrchr_not_found);
  tcase_add_test(tc, test_strrchr_empty);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strrchr_terminator_suite() {
  Suite *s = suite_create("strrchr_terminator");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strrchr_terminator);
  tcase_add_test(tc, test_strrchr_null_char);
  suite_add_tcase(s, tc);
  return s;
}

/* --- Секция тестов для sp_strstr --- */
START_TEST(test_strstr_found) {
  char haystack[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_strstr(haystack, "21"), strstr(haystack, "21"));
}
END_TEST

START_TEST(test_strstr_not_found) {
  char haystack[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_strstr(haystack, "Apple"), strstr(haystack, "Apple"));
}
END_TEST

START_TEST(test_strstr_empty_needle) {
  char haystack[] = "Hello, world!";
  char needle[] = "";
  ck_assert_ptr_eq(sp_strstr(haystack, needle), strstr(haystack, needle));
}
END_TEST

Suite *get_strstr_found_suite() {
  Suite *s = suite_create("strstr_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strstr_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strstr_not_found_suite() {
  Suite *s = suite_create("strstr_not_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strstr_not_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strstr_empty_suite() {
  Suite *s = suite_create("strstr_empty");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strstr_empty_needle);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strtok_basic) {
  char str1[] = "Sample-21-Hello";
  char str2[] = "Sample-21-Hello";
  ck_assert_str_eq(sp_strtok(str1, "-"), strtok(str2, "-"));
  ck_assert_str_eq(sp_strtok(NULL, "-"), strtok(NULL, "-"));
  ck_assert_str_eq(sp_strtok(NULL, "-"), strtok(NULL, "-"));
  ck_assert_ptr_null(sp_strtok(NULL, "-"));
}
END_TEST

START_TEST(test_strtok_leading_delims) {
  char str1[] = "---Sample---21";
  char str2[] = "---Sample---21";
  ck_assert_str_eq(sp_strtok(str1, "-"), strtok(str2, "-"));
  ck_assert_str_eq(sp_strtok(NULL, "-"), strtok(NULL, "-"));
}
END_TEST

START_TEST(test_strtok_only_delims) {
  char str1[] = "----";
  char str2[] = "----";
  ck_assert_ptr_null(sp_strtok(str1, "-"));
  ck_assert_ptr_null(strtok(str2, "-"));
}
END_TEST

Suite *get_strtok_basic_suite() {
  Suite *s = suite_create("strtok_basic");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strtok_basic);
  tcase_add_test(tc, test_strtok_leading_delims);
  tcase_add_test(tc, test_strtok_only_delims);
  suite_add_tcase(s, tc);
  return s;
}

// ============================================================================
// БЛОК: 3 PARAMETERS (Функции с тремя аргументами)
// ============================================================================

START_TEST(test_memchr_found) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_memchr(str, '2', 15), memchr(str, '2', 15));
}
END_TEST

START_TEST(test_memchr_not_found) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_memchr(str, 'z', 15), memchr(str, 'z', 15));
}
END_TEST

START_TEST(test_memchr_out_of_bounds) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_memchr(str, 'H', 5), memchr(str, 'H', 5));
}
END_TEST

START_TEST(test_memchr_terminator) {
  char str[] = "Sample 21 Hello";
  ck_assert_ptr_eq(sp_memchr(str, '\0', 16), memchr(str, '\0', 16));
}
END_TEST

Suite *get_memchr_found_suite() {
  Suite *s = suite_create("memchr_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memchr_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memchr_not_found_suite() {
  Suite *s = suite_create("memchr_not_found");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memchr_not_found);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memchr_out_of_bounds_suite() {
  Suite *s = suite_create("memchr_out_of_bounds");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memchr_out_of_bounds);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memchr_terminator_suite() {
  Suite *s = suite_create("memchr_terminator");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memchr_terminator);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_memcmp_equal) {
  char str1[] = "Sample 21";
  char str2[] = "Sample 21";
  int res_sp = sp_memcmp(str1, str2, 9);
  int res_orig = memcmp(str1, str2, 9);
  ck_assert_int_eq(res_sp, res_orig);
}
END_TEST

START_TEST(test_memcmp_less) {
  char str1[] = "Sample 21";
  char str2[] = "Sample 22";
  int res_sp = sp_memcmp(str1, str2, 9);
  int res_orig = memcmp(str1, str2, 9);
  ck_assert((res_sp < 0 && res_orig < 0) || (res_sp > 0 && res_orig > 0) ||
            (res_sp == 0 && res_orig == 0));
}
END_TEST

START_TEST(test_memcmp_greater) {
  char str1[] = "Sample 22";
  char str2[] = "Sample 21";
  int res_sp = sp_memcmp(str1, str2, 9);
  int res_orig = memcmp(str1, str2, 9);
  ck_assert((res_sp < 0 && res_orig < 0) || (res_sp > 0 && res_orig > 0) ||
            (res_sp == 0 && res_orig == 0));
}
END_TEST

START_TEST(test_memcmp_zero_bytes) {
  char str1[] = "Sample 21";
  char str2[] = "Apple Mac";
  int res_sp = sp_memcmp(str1, str2, 0);
  int res_orig = memcmp(str1, str2, 0);
  ck_assert_int_eq(res_sp, res_orig);
}
END_TEST

Suite *get_memcmp_equal_suite() {
  Suite *s = suite_create("memcmp_equal");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcmp_equal);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memcmp_less_suite() {
  Suite *s = suite_create("memcmp_less");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcmp_less);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memcmp_greater_suite() {
  Suite *s = suite_create("memcmp_greater");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcmp_greater);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memcmp_zero_bytes_suite() {
  Suite *s = suite_create("memcmp_zero_bytes");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcmp_zero_bytes);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_memcpy_basic) {
  char src[] = "Sample 21";
  char dest_sp[20] = "----------------";
  char dest_orig[20] = "----------------";
  void *res_sp = sp_memcpy(dest_sp, src, 10);
  memcpy(dest_orig, src, 10);
  ck_assert_ptr_eq(res_sp, dest_sp);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_memcpy_part) {
  char src[] = "Hello World";
  char dest_sp[20] = "GoodBye";
  char dest_orig[20] = "GoodBye";
  sp_memcpy(dest_sp, src, 5);
  memcpy(dest_orig, src, 5);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_memcpy_empty_string) {
  char src[] = "";
  char dest_sp[10] = "#####";
  char dest_orig[10] = "#####";
  sp_memcpy(dest_sp, src, 1);
  memcpy(dest_orig, src, 1);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_memcpy_zero_bytes) {
  char src[] = "Copy Me";
  char dest_sp[20] = "Do Not Touch";
  char dest_orig[20] = "Do Not Touch";
  sp_memcpy(dest_sp, src, 0);
  memcpy(dest_orig, src, 0);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

Suite *get_memcpy_basic_suite() {
  Suite *s = suite_create("memcpy_basic");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcpy_basic);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memcpy_part_suite() {
  Suite *s = suite_create("memcpy_part");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcpy_part);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memcpy_empty_string_suite() {
  Suite *s = suite_create("memcpy_empty_string");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcpy_empty_string);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memcpy_zero_bytes_suite() {
  Suite *s = suite_create("memcpy_zero_bytes");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memcpy_zero_bytes);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_memset_basic) {
  char str_sp[] = "Sample 21 Hello";
  char str_orig[] = "Sample 21 Hello";
  void *res_sp = sp_memset(str_sp, 'X', 6);
  memset(str_orig, 'X', 6);
  ck_assert_ptr_eq(res_sp, str_sp);
  ck_assert_str_eq(str_sp, str_orig);
}
END_TEST

START_TEST(test_memset_full) {
  char str_sp[] = "12345";
  char str_orig[] = "12345";
  sp_memset(str_sp, 'A', 5);
  memset(str_orig, 'A', 5);
  ck_assert_str_eq(str_sp, str_orig);
}
END_TEST

START_TEST(test_memset_zero) {
  char str_sp[] = "Hello";
  char str_orig[] = "Hello";
  sp_memset(str_sp, '\0', 3);
  memset(str_orig, '\0', 3);
  ck_assert_int_eq(memcmp(str_sp, str_orig, 5), 0);
}
END_TEST

START_TEST(test_memset_zero_bytes) {
  char str_sp[] = "Do Not Change";
  char str_orig[] = "Do Not Change";
  size_t n = 0;
  sp_memset(str_sp, 'Z', n);
  memset(str_orig, 'Z', n);
  ck_assert_str_eq(str_sp, str_orig);
}
END_TEST

Suite *get_memset_basic_suite() {
  Suite *s = suite_create("memset_basic");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memset_basic);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memset_full_suite() {
  Suite *s = suite_create("memset_full");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memset_full);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memset_zero_suite() {
  Suite *s = suite_create("memset_zero");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memset_zero);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_memset_zero_bytes_suite() {
  Suite *s = suite_create("memset_zero_bytes");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_memset_zero_bytes);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strncat_basic) {
  char src[] = "World";
  char dest_sp[30] = "Hello ";
  char dest_orig[30] = "Hello ";
  void *res_sp = sp_strncat(dest_sp, src, 10);
  strncat(dest_orig, src, 10);
  ck_assert_ptr_eq(res_sp, dest_sp);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_strncat_partial) {
  char src[] = "Sample 21";
  char dest_sp[30] = "Hello ";
  char dest_orig[30] = "Hello ";
  sp_strncat(dest_sp, src, 6);
  strncat(dest_orig, src, 6);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_strncat_empty_src) {
  char src[] = "";
  char dest_sp[30] = "Hello";
  char dest_orig[30] = "Hello";
  sp_strncat(dest_sp, src, 5);
  strncat(dest_orig, src, 5);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_strncat_zero_bytes) {
  char src[] = "Add Me";
  char dest_sp[30] = "Hello";
  char dest_orig[30] = "Hello";
  sp_strncat(dest_sp, src, 0);
  strncat(dest_orig, src, 0);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

Suite *get_strncat_basic_suite() {
  Suite *s = suite_create("strncat_basic");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncat_basic);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strncat_partial_suite() {
  Suite *s = suite_create("strncat_partial");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncat_partial);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strncat_empty_src_suite() {
  Suite *s = suite_create("strncat_empty_src");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncat_empty_src);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strncat_zero_bytes_suite() {
  Suite *s = suite_create("strncat_zero_bytes");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncat_zero_bytes);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strncmp_equal) {
  ck_assert_int_eq(sp_strncmp("Sample 21", "Sample 21", 9),
                   strncmp("Sample 21", "Sample 21", 9));
}
END_TEST

START_TEST(test_strncmp_less) {
  int res_sp = sp_strncmp("Sample 21", "Sample 22", 9);
  int res_orig = strncmp("Sample 21", "Sample 22", 9);
  ck_assert((res_sp < 0 && res_orig < 0) || (res_sp > 0 && res_orig > 0) ||
            (res_sp == 0 && res_orig == 0));
}
END_TEST

START_TEST(test_strncmp_stop_at_null) {
  ck_assert_int_eq(sp_strncmp("Hi\0A", "Hi\0B", 20),
                   strncmp("Hi\0A", "Hi\0B", 20));
}
END_TEST

Suite *get_strncmp_equal_suite() {
  Suite *s = suite_create("strncmp_equal");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncmp_equal);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strncmp_less_suite() {
  Suite *s = suite_create("strncmp_less");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncmp_less);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strncmp_stop_suite() {
  Suite *s = suite_create("strncmp_stop");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncmp_stop_at_null);
  suite_add_tcase(s, tc);
  return s;
}

START_TEST(test_strncpy_basic) {
  char src[] = "Copy";
  char dest_sp[20] = "----------";
  char dest_orig[20] = "----------";
  sp_memset(dest_sp, '-', 10);
  dest_sp[10] = '\0';
  memset(dest_orig, '-', 10);
  dest_orig[10] = '\0';
  sp_strncpy(dest_sp, src, 4);
  strncpy(dest_orig, src, 4);
  ck_assert_str_eq(dest_sp, dest_orig);
}
END_TEST

START_TEST(test_strncpy_padding) {
  char src[] = "Hi";
  char dest_sp[10] = "----------";
  char dest_orig[10] = "----------";
  sp_strncpy(dest_sp, src, 5);
  strncpy(dest_orig, src, 5);
  ck_assert_int_eq(memcmp(dest_sp, dest_orig, 10), 0);
}
END_TEST

Suite *get_strncpy_basic_suite() {
  Suite *s = suite_create("strncpy_basic");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncpy_basic);
  suite_add_tcase(s, tc);
  return s;
}

Suite *get_strncpy_padding_suite() {
  Suite *s = suite_create("strncpy_padding");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_strncpy_padding);
  suite_add_tcase(s, tc);
  return s;
}

// ============================================================================
// БЛОК: ТЕСТЫ SP_SPRINTF
// ============================================================================

START_TEST(test_sprintf_c) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%c %5c %-5c", 'a', 'b', 'c');
  int r2 = sprintf(orig_buf, "%c %5c %-5c", 'a', 'b', 'c');
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_d) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%d %+d % d %5d", 123, 456, 789, 12);
  int r2 = sprintf(orig_buf, "%d %+d % d %5d", 123, 456, 789, 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_f) {
  char sp_buf[150];
  char orig_buf[150];
  int r1 =
      sp_sprintf(sp_buf, "%f %.2f %+.4f % f", 3.14159, 123.456, -0.99, 42.0);
  int r2 =
      sprintf(orig_buf, "%f %.2f %+.4f % f", 3.14159, 123.456, -0.99, 42.0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_s) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%s %.3s %10s %-10s", "Hello", "Sample21",
                       "World", "!");
  int r2 = sprintf(orig_buf, "%s %.3s %10s %-10s", "Hello", "Sample21", "World",
                   "!");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_u) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%u %lu %hu", 3000000000U, 4000000000UL,
                       (unsigned short)65000);
  int r2 = sprintf(orig_buf, "%u %lu %hu", 3000000000U, 4000000000UL,
                   (unsigned short)65000);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_percent) {
  char sp_buf[20];
  char orig_buf[20];
  int r1 = sp_sprintf(sp_buf, "%% %%");
  int r2 = sprintf(orig_buf, "%% %%");
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_invalid_spec) {
  char sp_buf[100];
  sp_sprintf(sp_buf, "test %z");
  ck_assert_str_eq(sp_buf, "test z");
}
END_TEST

START_TEST(test_sprintf_lengths) {
  char sp_buf[100];
  char orig_buf[100];
  long int li = 1234567890L;
  short int si = -123;
  int r1 = sp_sprintf(sp_buf, "%ld %hd", li, si);
  int r2 = sprintf(orig_buf, "%ld %hd", li, si);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_int_edge_cases) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%d %d %d", -123, 0, -0);
  int r2 = sprintf(orig_buf, "%d %d %d", -123, 0, -0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_unsigned_zero) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%u", 0U);
  int r2 = sprintf(orig_buf, "%u", 0U);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_float_plus_sign) {
  char sp_buf[100];
  char orig_buf[100];
  int r1 = sp_sprintf(sp_buf, "%+f", 3.14);
  int r2 = sprintf(orig_buf, "%+f", 3.14);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_precision_branches) {
  char sp_buf[200];
  char orig_buf[200];

  int r1 = sp_sprintf(sp_buf, "%.5d", 12);
  int r2 = sprintf(orig_buf, "%.5d", 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  r1 = sp_sprintf(sp_buf, "%.5d", -12);
  r2 = sprintf(orig_buf, "%.5d", -12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  r1 = sp_sprintf(sp_buf, "%+.5d", 12);
  r2 = sprintf(orig_buf, "%+.5d", 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  r1 = sp_sprintf(sp_buf, "% .5d", 12);
  r2 = sprintf(orig_buf, "% .5d", 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  r1 = sp_sprintf(sp_buf, "%.2d", 1234);
  r2 = sprintf(orig_buf, "%.2d", 1234);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  r1 = sp_sprintf(sp_buf, "%.4u", 45U);
  r2 = sprintf(orig_buf, "%.4u", 45U);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_flags_hash_zero) {
  char sp_buf[150];
  char orig_buf[150];
  int r1 = sp_sprintf(sp_buf, "%#x | %#o | %05d", 15, 8, 12);
  int r2 = sprintf(orig_buf, "%#x | %#o | %05d", 15, 8, 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_star_width_precision) {
  char sp_buf[200];
  char orig_buf[200];
  int r1 = sp_sprintf(sp_buf, "%*d | %*d | %.*f | %.*f", 5, 123, -5, 123, 3,
                       1.23456, -3, 1.23456);
  int r2 = sprintf(orig_buf, "%*d | %*d | %.*f | %.*f", 5, 123, -5, 123, 3,
                   1.23456, -3, 1.23456);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_specifiers_extended) {
  char sp_buf[250];
  char orig_buf[250];
  int var = 42;
  int r1 =
      sp_sprintf(sp_buf, "%e | %E | %g | %G | %x | %X | %o | %p", 12345.67,
                  12345.67, 123.45, 0.0000123, 255, 255, 83, (void *)&var);
  int r2 = sprintf(orig_buf, "%e | %E | %g | %G | %x | %X | %o | %p", 12345.67,
                   12345.67, 123.45, 0.0000123, 255, 255, 83, (void *)&var);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(test_sprintf_long_double) {
  char sp_buf[200];
  char orig_buf[200];
  long double ld_val = 2.718281828459045L;
  int r1 = sp_sprintf(sp_buf, "%Lf | %Le", ld_val, ld_val);
  int r2 = sprintf(orig_buf, "%Lf | %Le", ld_val, ld_val);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_string_null) {
  char sp_buf[100] = {0};
  int r1 = sp_sprintf(sp_buf, "%s", (char *)NULL);
  ck_assert_str_eq(sp_buf, "(null)");
  ck_assert_int_eq(r1, 6);
}
END_TEST

START_TEST(sprintf_edge_float_special) {
  char sp_buf[200] = {0};
  char orig_buf[200] = {0};

  int r1 = sp_sprintf(sp_buf, "%f %e %g %E %G", INFINITY, -INFINITY, NAN,
                       INFINITY, NAN);
  int r2 = sprintf(orig_buf, "%f %e %g %E %G", INFINITY, -INFINITY, NAN,
                   INFINITY, NAN);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_float_round_carry) {
  char sp_buf[100] = {0};
  char orig_buf[100] = {0};

  int r1 = sp_sprintf(sp_buf, "%.0f", 3.14);
  int r2 = sprintf(orig_buf, "%.0f", 3.14);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 100);
  memset(orig_buf, 0, 100);
  r1 = sp_sprintf(sp_buf, "%.2f", 0.999);
  r2 = sprintf(orig_buf, "%.2f", 0.999);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_exponential_carry) {
  char sp_buf[100] = {0};
  char orig_buf[100] = {0};
  int r1 = sp_sprintf(sp_buf, "%.1e", 9.99);
  int r2 = sprintf(orig_buf, "%.1e", 9.99);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_g_cases) {
  char sp_buf[150] = {0};
  char orig_buf[150] = {0};

  int r1 = sp_sprintf(sp_buf, "%.1g", 9.9);
  int r2 = sprintf(orig_buf, "%.1g", 9.9);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%g", 1.0);
  r2 = sprintf(orig_buf, "%g", 1.0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%.0g", 123.45);
  r2 = sprintf(orig_buf, "%.0g", 123.45);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%.2g", 99.9);
  r2 = sprintf(orig_buf, "%.2g", 99.9);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_float_extreme) {
  char sp_buf[150] = {0};
  char orig_buf[150] = {0};
  double val = 4.9999999999999999;
  int r1 = sp_sprintf(sp_buf, "%.15f", val);
  int r2 = sprintf(orig_buf, "%.15f", val);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_float_digit_nine_limit) {
  char sp_buf[150] = {0};
  char orig_buf[150] = {0};
  long double val = 0.999999999999999999L;

  int r1 = sp_sprintf(sp_buf, "%.18Lf", val);
  int r2 = sprintf(orig_buf, "%.18Lf", val);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_base_coverage) {
  char sp_buf[150] = {0};
  char orig_buf[150] = {0};

  int r1 = sp_sprintf(sp_buf, "%p", NULL);
  ck_assert_str_eq(sp_buf, "(nil)");
  ck_assert_int_eq(r1, 5);

  memset(sp_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%.5x", 0);
  int r2 = sprintf(orig_buf, "%.5x", 0);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%.5x", 15);
  r2 = sprintf(orig_buf, "%.5x", 15);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

START_TEST(sprintf_edge_width_zero_flag) {
  char sp_buf[150] = {0};
  char orig_buf[150] = {0};

  int r1 = sp_sprintf(sp_buf, "%05d", -12);
  int r2 = sprintf(orig_buf, "%05d", -12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%0+5d", 12);
  r2 = sprintf(orig_buf, "%0+5d", 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%0 5d", 12);
  r2 = sprintf(orig_buf, "%0 5d", 12);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);

  memset(sp_buf, 0, 150);
  memset(orig_buf, 0, 150);
  r1 = sp_sprintf(sp_buf, "%#010x", 255);
  r2 = sprintf(orig_buf, "%#010x", 255);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(sp_buf, orig_buf);
}
END_TEST

Suite *get_sprintf_suite() {
  Suite *s = suite_create("sprintf_check");
  TCase *tc = tcase_create("core");
  tcase_add_test(tc, test_sprintf_c);
  tcase_add_test(tc, test_sprintf_d);
  tcase_add_test(tc, test_sprintf_f);
  tcase_add_test(tc, test_sprintf_s);
  tcase_add_test(tc, test_sprintf_u);
  tcase_add_test(tc, test_sprintf_percent);

  tcase_add_test(tc, test_sprintf_invalid_spec);
  tcase_add_test(tc, test_sprintf_lengths);
  tcase_add_test(tc, test_sprintf_int_edge_cases);
  tcase_add_test(tc, test_sprintf_unsigned_zero);
  tcase_add_test(tc, test_sprintf_float_plus_sign);
  tcase_add_test(tc, test_sprintf_precision_branches);

  tcase_add_test(tc, test_sprintf_flags_hash_zero);
  tcase_add_test(tc, test_sprintf_star_width_precision);
  tcase_add_test(tc, test_sprintf_specifiers_extended);
  tcase_add_test(tc, test_sprintf_long_double);

  TCase *tc_edge = tcase_create("sprintf_edge_cases");

  tcase_add_test(tc_edge, sprintf_edge_string_null);
  tcase_add_test(tc_edge, sprintf_edge_float_special);
  tcase_add_test(tc_edge, sprintf_edge_float_round_carry);
  tcase_add_test(tc_edge, sprintf_edge_exponential_carry);
  tcase_add_test(tc_edge, sprintf_edge_g_cases);
  tcase_add_test(tc_edge, sprintf_edge_float_extreme);

  tcase_add_test(tc_edge, sprintf_edge_float_digit_nine_limit);
  tcase_add_test(tc_edge, sprintf_edge_base_coverage);
  tcase_add_test(tc_edge, sprintf_edge_width_zero_flag);

  suite_add_tcase(s, tc_edge);
  suite_add_tcase(s, tc);

  return s;
}

// ============================================================================
// БЛОК: ТЕСТЫ SP_SSCANF
// ============================================================================

START_TEST(test_sscanf_basic_d) {
  int d1 = 0, d2 = 0;
  int r1 = sp_sscanf("42", "%d", &d1);
  int r2 = sscanf("42", "%d", &d2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_edge_cases) {
  int d1 = 0, d2 = 0;

  int r1 = sp_sscanf("", "%d", &d1);
  int r2 = sscanf("", "%d", &d2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("    ", "%d", &d1);
  r2 = sscanf("    ", "%d", &d2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("fail42", "pass%d", &d1);
  r2 = sscanf("fail42", "pass%d", &d2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("   42   ", "   %d   ", &d1);
  r2 = sscanf("   42   ", "   %d   ", &d2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(d1, d2);

  r1 = sp_sscanf("100%", "100%%");
  r2 = sscanf("100%", "100%%");
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_width_and_star) {
  int d1 = 0, d2 = 0;
  char s1[10] = {0}, s2[10] = {0};

  int r1 = sp_sscanf("123456 abc", "%*3d %d %3s", &d1, s1);
  int r2 = sscanf("123456 abc", "%*3d %d %3s", &d2, s2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(d1, d2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_sscanf_chars) {
  char c1[5] = {0}, c2[5] = {0};
  wchar_t wc1 = 0, wc2 = 0;

  int r1 = sp_sscanf("abc", "%2c", c1);
  int r2 = sscanf("abc", "%2c", c2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(c1[0], c2[0]);
  ck_assert_int_eq(c1[1], c2[1]);

  int r3 = sp_sscanf("W", "%lc", &wc1);
  int r4 = sscanf("W", "%lc", &wc2);
  ck_assert_int_eq(r3, r4);
  ck_assert_int_eq(wc1, wc2);
}
END_TEST

START_TEST(test_sscanf_strings) {
  char s1[20] = {0}, s2[20] = {0};
  wchar_t ws1[20] = {0}, ws2[20] = {0};

  int r1 = sp_sscanf("Hello World", "%s", s1);
  int r2 = sscanf("Hello World", "%s", s2);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(s1, s2);

  int r3 = sp_sscanf("WideString", "%4ls", ws1);
  int r4 = sscanf("WideString", "%4ls", ws2);
  ck_assert_int_eq(r3, r4);
  for (int i = 0; i < 4; i++) {
    ck_assert_int_eq(ws1[i], ws2[i]);
  }
}
END_TEST

START_TEST(test_sscanf_scansets) {
  char s1[50] = {0}, s2[50] = {0};

  int r1 = sp_sscanf("aabbcc123", "%[a-c]", s1);
  int r2 = sscanf("aabbcc123", "%[a-c]", s2);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(s1, s2);

  r1 = sp_sscanf("hello123world", "%[^0-9]", s1);
  r2 = sscanf("hello123world", "%[^0-9]", s2);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(s1, s2);

  r1 = sp_sscanf("]zyx123", "%[]z-a]", s1);
  r2 = sscanf("]zyx123", "%[]z-a]", s2);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(s1, s2);

  r1 = sp_sscanf("abc-123", "%[a-c-]", s1);
  r2 = sscanf("abc-123", "%[a-c-]", s2);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_sscanf_integers_advanced) {
  unsigned int u1 = 0, u2 = 0;
  int i1 = 0, i2 = 0;
  short h1 = 0, h2 = 0;
  long l1 = 0, l2 = 0;
  void *p1 = NULL, *p2 = NULL;

  int r1 = sp_sscanf("-123 +456", "%u %u", &u1, &u2);
  int r2 = sscanf("-123 +456", "%u %u", &u1, &u2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("12345 123456789", "%hd %ld", &h1, &l1);
  r2 = sscanf("12345 123456789", "%hd %ld", &h2, &l2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(h1, h2);
  ck_assert_int_eq(l1, l2);

  r1 = sp_sscanf("0x1A 012 99", "%i %i %hi", &i1, &i2, &h1);
  r2 = sscanf("0x1A 012 99", "%i %i %hi", &i1, &i2, &h1);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("0XAbCd", "%x", &u1);
  r2 = sscanf("0XAbCd", "%x", &u2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(u1, u2);

  r1 = sp_sscanf("0x7ffdf3", "%p", &p1);
  r2 = sscanf("0x7ffdf3", "%p", &p2);
  ck_assert_int_eq(r1, r2);
  ck_assert_ptr_eq(p1, p2);
}
END_TEST

START_TEST(test_sscanf_floats) {
  float f1 = 0.0, f2 = 0.0;
  double d1 = 0.0, d2 = 0.0;
  long double ld1 = 0.0, ld2 = 0.0;

  int r1 = sp_sscanf("3.14159 -0.5 1.23e-4", "%f %lf %Le", &f1, &d1, &ld1);
  int r2 = sscanf("3.14159 -0.5 1.23e-4", "%f %lf %Le", &f2, &d2, &ld2);
  ck_assert_int_eq(r1, r2);
  ck_assert_float_eq(f1, f2);
  ck_assert_double_eq(d1, d2);
  ck_assert_ldouble_eq(ld1, ld2);

  r1 = sp_sscanf("123.456", "%4f", &f1);
  r2 = sscanf("123.456", "%4f", &f2);
  ck_assert_int_eq(r1, r2);
  ck_assert_float_eq(f1, f2);
}
END_TEST

START_TEST(test_sscanf_n_specifier) {
  int d1 = 0, d2 = 0;
  int n1 = 0, n2 = 0;

  int r1 = sp_sscanf("42 77", "%d %n", &d1, &n1);
  int r2 = sscanf("42 77", "%d %n", &d2, &n2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(d1, d2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_sscanf_unsigned_negative_and_fail) {
  unsigned int u = 0;
  int r1 = sp_sscanf("-123", "%u", &u);
  int r2 = sscanf("-123", "%u", &u);
  ck_assert_int_eq(r1, r2);

  // Ошибка парсинга целого (нет цифр)
  int val = 0;
  int r3 = sp_sscanf("abc", "%d", &val);
  int r4 = sscanf("abc", "%d", &val);
  ck_assert_int_eq(r3, r4);
}
END_TEST

START_TEST(test_sscanf_matching_failures) {
  int d1 = 0, d2 = 0;
  int r1 = sp_sscanf("abc", "def%d", &d1);
  int r2 = sscanf("abc", "def%d", &d2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("   123", "%d", &d1);
  r2 = sscanf("   123", "%d", &d2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_eof_mid_format) {
  int d1 = 0, d2 = 0;
  int r1 = sp_sscanf("123", "%d %d", &d1, &d2);
  int r2 = sscanf("123", "%d %d", &d1, &d2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_string_fails) {
  char s1[20] = {0}, s2[20] = {0};
  int r1 = sp_sscanf("   ", "%s", s1);
  int r2 = sscanf("   ", "%s", s2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_unsigned_modifiers) {
  unsigned short us1 = 0, us2 = 0;
  unsigned long ul1 = 0, ul2 = 0;

  int r1 = sp_sscanf("65530 1234567890", "%hu %lu", &us1, &ul1);
  int r2 = sscanf("65530 1234567890", "%hu %lu", &us2, &ul2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(us1, us2);
  ck_assert_int_eq(ul1, ul2);
}
END_TEST

START_TEST(test_sscanf_signed_negative) {
  int d1 = 0, d2 = 0;
  int r1 = sp_sscanf("-789", "%d", &d1);
  int r2 = sscanf("-789", "%d", &d2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_percent_mismatch) {
  int r1 = sp_sscanf("100$", "100%%");
  int r2 = sscanf("100$", "100%%");
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_char_unexpected_eof) {
  char c1 = 0, c2 = 0;
  // Формат ждет два символа, а в строке только один
  int r1 = sp_sscanf("A", "%c%c", &c1, &c2);
  int r2 = sscanf("A", "%c%c", &c1, &c2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_string_unexpected_eof) {
  char s1[10] = {0}, s2[10] = {0};
  int r1 = sp_sscanf("hello", "%s%s", s1, s2);
  int r2 = sscanf("hello", "%s%s", s1, s2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_no_match_and_final_eof) {
  int d1 = 0, d2 = 0;
  int r1 = sp_sscanf("abc", "%d", &d1);
  int r2 = sscanf("abc", "%d", &d2);
  ck_assert_int_eq(r1, r2);

  int r3 = sp_sscanf("", "%d", &d1);
  int r4 = sscanf("", "%d", &d2);
  ck_assert_int_eq(r3, r4);
}
END_TEST

START_TEST(test_sscanf_float_fails_and_g) {
  float f1 = 0.0f, f2 = 0.0f;
  int r1 = sp_sscanf("abc", "%f", &f1);
  int r2 = sscanf("abc", "%f", &f2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("45.67", "%g", &f1);
  r2 = sscanf("45.67", "%g", &f2);
  ck_assert_int_eq(r1, r2);
  ck_assert_float_eq(f1, f2);

  double d1 = 0.0, d2 = 0.0;
  r1 = sp_sscanf("1.23e-2", "%lG", &d1);
  r2 = sscanf("1.23e-2", "%lG", &d2);
  ck_assert_int_eq(r1, r2);
  ck_assert_double_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_scanset_wide) {
  wchar_t ws1[50] = {0}, ws2[50] = {0};
  int r1 = sp_sscanf("abcde", "%l[a-c]", ws1);
  int r2 = sscanf("abcde", "%l[a-c]", ws2);
  ck_assert_int_eq(r1, r2);
  for (int i = 0; i < 3; i++) {
    ck_assert_int_eq(ws1[i], ws2[i]);
  }

  r1 = sp_sscanf("xyz", "%l[a-c]", ws1);
  r2 = sscanf("xyz", "%l[l[a-c]", ws2);
  r1 = sp_sscanf("xyz", "%l[a-c]", ws1);
  r2 = sscanf("xyz", "%l[a-c]", ws2);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sscanf_octal_and_modifiers) {
  unsigned int o1 = 0, o2 = 0;
  int r1 = sp_sscanf("0173", "%o", &o1);
  int r2 = sscanf("0173", "%o", &o2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(o1, o2);

  unsigned short us1 = 0, us2 = 0;
  unsigned long ul1 = 0, ul2 = 0;
  r1 = sp_sscanf("65530 1234567890", "%hu %lu", &us1, &ul1);
  r2 = sscanf("65530 1234567890", "%hu %lu", &us2, &ul2);
  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(us1, us2);
  ck_assert_int_eq(ul1, ul2);
}
END_TEST

START_TEST(test_sscanf_invalid_specifier_coverage) {
  int val = 0;
  char fmt[10] = {0};
  fmt[0] = '%';
  fmt[1] = 'd';
  fmt[2] = '%';
  fmt[3] = 'y';  // Невалидный спецификатор

  int r = sp_sscanf("123 abc", fmt, &val);
  ck_assert_int_eq(r, 1);
  ck_assert_int_eq(val, 123);
}
END_TEST

START_TEST(test_sscanf_coverage_helpers) {
  int val = 0;
  int r_null1 = sp_sscanf(NULL, "%d", &val);
  int r_null2 = sp_sscanf("123", NULL, &val);
  ck_assert_int_eq(r_null1, -1);
  ck_assert_int_eq(r_null2, -1);

  int d1 = 0;
  char zero_fmt[5];
  zero_fmt[0] = '%';
  zero_fmt[1] = '0';
  zero_fmt[2] = 'd';
  zero_fmt[3] = '\0';

  int r1 = sp_sscanf("123", zero_fmt, &d1);
  ck_assert_int_eq(r1, 0);

  int d2 = 0;
  r1 = sp_sscanf("-", "%d", &d1);
  int r2 = sscanf("-", "%d", &d2);
  ck_assert_int_eq(r1, r2);

  r1 = sp_sscanf("-5", "%1d", &d1);
  r2 = sscanf("-5", "%1d", &d2);
  ck_assert_int_eq(r1, r2);

  float f1 = 0.0f, f2 = 0.0f;
  r1 = sp_sscanf("3.1415", "%550f", &f1);
  r2 = sscanf("3.1415", "%550f", &f2);
  ck_assert_int_eq(r1, r2);
  ck_assert_float_eq(f1, f2);
}
END_TEST

Suite *get_sscanf_suite() {
  Suite *s = suite_create("sscanf_suite");
  TCase *tc = tcase_create("sscanf_case");

  tcase_add_test(tc, test_sscanf_basic_d);
  tcase_add_test(tc, test_sscanf_edge_cases);
  tcase_add_test(tc, test_sscanf_width_and_star);
  tcase_add_test(tc, test_sscanf_chars);
  tcase_add_test(tc, test_sscanf_strings);
  tcase_add_test(tc, test_sscanf_scansets);
  tcase_add_test(tc, test_sscanf_integers_advanced);
  tcase_add_test(tc, test_sscanf_floats);
  tcase_add_test(tc, test_sscanf_n_specifier);
  tcase_add_test(tc, test_sscanf_unsigned_negative_and_fail);
  tcase_add_test(tc, test_sscanf_matching_failures);
  tcase_add_test(tc, test_sscanf_eof_mid_format);
  tcase_add_test(tc, test_sscanf_string_fails);
  tcase_add_test(tc, test_sscanf_unsigned_modifiers);
  tcase_add_test(tc, test_sscanf_signed_negative);
  tcase_add_test(tc, test_sscanf_percent_mismatch);
  tcase_add_test(tc, test_sscanf_char_unexpected_eof);
  tcase_add_test(tc, test_sscanf_string_unexpected_eof);
  tcase_add_test(tc, test_sscanf_no_match_and_final_eof);
  tcase_add_test(tc, test_sscanf_float_fails_and_g);
  tcase_add_test(tc, test_sscanf_scanset_wide);
  tcase_add_test(tc, test_sscanf_octal_and_modifiers);
  tcase_add_test(tc, test_sscanf_invalid_specifier_coverage);
  tcase_add_test(tc, test_sscanf_coverage_helpers);

  suite_add_tcase(s, tc);
  return s;
}

// ============================================================================
// (Специальные функции C#)
// ============================================================================

START_TEST(test_to_upper_basic) {
  char str[] = "hello 123 WORLD!";
  char *res = (char *)sp_to_upper(str);
  ck_assert_str_eq(res, "HELLO 123 WORLD!");
  free(res);
}
END_TEST

START_TEST(test_to_upper_null) {
  char *res = (char *)sp_to_upper(NULL);
  ck_assert_ptr_null(res);
}
END_TEST

START_TEST(test_to_lower_basic) {
  char str[] = "HELLO 123 world!";
  char *res = (char *)sp_to_lower(str);
  ck_assert_str_eq(res, "hello 123 world!");
  free(res);
}
END_TEST

START_TEST(test_to_lower_null) {
  char *res = (char *)sp_to_lower(NULL);
  ck_assert_ptr_null(res);
}
END_TEST

START_TEST(test_insert_basic) {
  char src[] = "Hello !";
  char str[] = "World";
  char *res = (char *)sp_insert(src, str, 6);
  ck_assert_str_eq(res, "Hello World!");
  free(res);
}
END_TEST

START_TEST(test_insert_out_of_bounds) {
  char src[] = "Hello";
  char str[] = "World";
  char *res = (char *)sp_insert(src, str, 10);
  ck_assert_ptr_null(res);
}
END_TEST

START_TEST(test_insert_null) {
  char *res1 = (char *)sp_insert(NULL, "test", 0);
  char *res2 = (char *)sp_insert("test", NULL, 0);
  ck_assert_ptr_null(res1);
  ck_assert_ptr_null(res2);
}
END_TEST

START_TEST(test_trim_basic) {
  char src[] = "  ***Hello World!***  ";
  char trim_chars[] = " *";
  char *res = (char *)sp_trim(src, trim_chars);
  ck_assert_str_eq(res, "Hello World!");
  free(res);
}
END_TEST

START_TEST(test_trim_default) {
  char src[] = " \t\n Hello World! \r\n";
  char *res = (char *)sp_trim(src, NULL);
  ck_assert_str_eq(res, "Hello World!");
  free(res);
}
END_TEST

START_TEST(test_trim_null) {
  char *res = (char *)sp_trim(NULL, " *");
  ck_assert_ptr_null(res);
}
END_TEST

// Объявляем внешний флаг из sp_string_sharp.c
extern int sp_fail_malloc;

START_TEST(test_to_upper_malloc_fail) {
  sp_fail_malloc = 1;
  char str[] = "hello";
  char *res = (char *)sp_to_upper(str);
  ck_assert_ptr_null(res);
  sp_fail_malloc = 0;
}
END_TEST

START_TEST(test_to_lower_malloc_fail) {
  sp_fail_malloc = 1;
  char str[] = "HELLO";
  char *res = (char *)sp_to_lower(str);
  ck_assert_ptr_null(res);
  sp_fail_malloc = 0;
}
END_TEST

START_TEST(test_insert_malloc_fail) {
  sp_fail_malloc = 1;
  char src[] = "Hello";
  char str[] = "World";
  char *res = (char *)sp_insert(src, str, 2);
  ck_assert_ptr_null(res);
  sp_fail_malloc = 0;
}
END_TEST

START_TEST(test_trim_malloc_fail) {
  sp_fail_malloc = 1;
  char src[] = "  hello  ";
  char *res = (char *)sp_trim(src, " ");
  ck_assert_ptr_null(res);
  sp_fail_malloc = 0;
}
END_TEST

Suite *get_sharp_functions_suite() {
  Suite *s = suite_create("sharp_functions_check");
  TCase *tc = tcase_create("core");

  tcase_add_test(tc, test_to_upper_basic);
  tcase_add_test(tc, test_to_upper_null);
  tcase_add_test(tc, test_to_lower_basic);
  tcase_add_test(tc, test_to_lower_null);
  tcase_add_test(tc, test_insert_basic);
  tcase_add_test(tc, test_insert_out_of_bounds);
  tcase_add_test(tc, test_insert_null);
  tcase_add_test(tc, test_trim_basic);
  tcase_add_test(tc, test_trim_default);
  tcase_add_test(tc, test_trim_null);

  tcase_add_test(tc, test_to_upper_malloc_fail);
  tcase_add_test(tc, test_to_lower_malloc_fail);
  tcase_add_test(tc, test_insert_malloc_fail);
  tcase_add_test(tc, test_trim_malloc_fail);

  suite_add_tcase(s, tc);
  return s;
}

// ============================================================================
// ГЛАВНЫЙ ЗАПУСК
// ============================================================================

int main() {
  printf("^^^^^^^^^^^^^^^^^^^^^^^\n");
  printf("TESTS WITH FUNCTIONS\n");
  printf("^^^^^^^^^^^^^^^^^^^^^^^\n\n");

  printf("#######################\n");
  printf("AUTOTESTS\n");
  printf("#######################\n\n");

  printf("=======================\n");
  printf("1 PARAMETER\n");
  printf("=======================\n");

  run_test(get_null_suite(), "string.h macro NULL");
  run_test(get_size_suite(), "string.h data type size_t");

  run_test(get_strlen_basic_suite(),
           "string.h function strlen (basic calculation)");
  run_test(get_strlen_empty_suite(), "string.h function strlen (empty string)");

  run_test(get_strerror_suite(), "string.h function strerror");

  printf("\n=======================\n");
  printf("2 PARAMETERS\n");
  printf("=======================\n");

  run_test(get_strchr_found_suite(), "string.h function strchr (char found)");
  run_test(get_strchr_not_found_suite(),
           "string.h function strchr (char not found)");
  run_test(get_strchr_terminator_suite(),
           "string.h function strchr (search for \\0)");
  run_test(get_strchr_empty_string_suite(),
           "string.h function strchr (empty string search)");

  run_test(get_strcspn_found_suite(),
           "string.h function strcspn (match found)");
  run_test(get_strcspn_not_found_suite(),
           "string.h function strcspn (no match)");

  run_test(get_strpbrk_found_suite(),
           "string.h function strpbrk (match found)");
  run_test(get_strpbrk_not_found_suite(),
           "string.h function strpbrk (no match)");

  run_test(get_strrchr_found_suite(),
           "string.h function strrchr (match found)");
  run_test(get_strrchr_not_found_suite(),
           "string.h function strrchr (no match & empty string)");
  run_test(get_strrchr_terminator_suite(),
           "string.h function strrchr (search for \\0)");

  run_test(get_strstr_found_suite(),
           "string.h function strstr (substring found)");
  run_test(get_strstr_not_found_suite(),
           "string.h function strstr (substring not found)");
  run_test(get_strstr_empty_suite(),
           "string.h function strstr (empty needle check)");  // Дожали ветку!

  run_test(get_strtok_basic_suite(), "string.h function strtok (tokenization)");

  printf("\n=======================\n");
  printf("3 PARAMETERS\n");
  printf("=======================\n");

  run_test(get_memchr_found_suite(), "string.h function memchr (char found)");
  run_test(get_memchr_not_found_suite(),
           "string.h function memchr (char not found)");
  run_test(get_memchr_out_of_bounds_suite(),
           "string.h function memchr (out of bounds)");
  run_test(get_memchr_terminator_suite(),
           "string.h function memchr (search for \\0)");

  run_test(get_memcmp_equal_suite(),
           "string.h function memcmp (blocks are equal)");
  run_test(get_memcmp_less_suite(),
           "string.h function memcmp (first block is less)");
  run_test(get_memcmp_greater_suite(),
           "string.h function memcmp (first block is greater)");
  run_test(get_memcmp_zero_bytes_suite(),
           "string.h function memcmp (zero bytes compared)");

  run_test(get_memcpy_basic_suite(), "string.h function memcpy (basic copy)");
  run_test(get_memcpy_part_suite(), "string.h function memcpy (partial copy)");
  run_test(get_memcpy_empty_string_suite(),
           "string.h function memcpy (empty string copy)");
  run_test(get_memcpy_zero_bytes_suite(),
           "string.h function memcpy (zero bytes copied)");

  run_test(get_memset_basic_suite(), "string.h function memset (basic fill)");
  run_test(get_memset_full_suite(),
           "string.h function memset (full string fill)");
  run_test(get_memset_zero_suite(),
           "string.h function memset (fill with zeros)");
  run_test(get_memset_zero_bytes_suite(),
           "string.h function memset (zero bytes filled)");

  run_test(get_strncat_basic_suite(),
           "string.h function strncat (basic concatenation)");
  run_test(get_strncat_partial_suite(),
           "string.h function strncat (partial concatenation)");
  run_test(get_strncat_empty_src_suite(),
           "string.h function strncat (empty source concatenation)");
  run_test(get_strncat_zero_bytes_suite(),
           "string.h function strncat (zero bytes concatenated)");

  run_test(get_strncmp_equal_suite(),
           "string.h function strncmp (strings are equal)");
  run_test(get_strncmp_less_suite(),
           "string.h function strncmp (first string is less)");
  run_test(get_strncmp_stop_suite(),
           "string.h function strncmp (stops at \\0)");

  run_test(get_strncpy_basic_suite(), "string.h function strncpy (basic copy)");
  run_test(get_strncpy_padding_suite(),
           "string.h function strncpy (null padding validation)");

  printf("\n=======================\n");
  printf("SPRINTF TESTS\n");
  printf("=======================\n");

  run_test(get_sprintf_suite(), "string.h function sprintf");

  printf("\n=======================\n");
  printf("SSCANF TESTS\n");
  printf("=======================\n");

  run_test(get_sscanf_suite(), "Sscanf Suite");

  printf("\n=======================\n");
  printf("C# SPECIAL STRINGS TESTS\n");
  printf("=======================\n");

  run_test(get_sharp_functions_suite(), "C# Special Functions");

  printf("\n");
  printf("\033[1;31mFAILED: %d\033[0m\n", FAIL);
  printf("\033[1;32mSUCCESSFUL: %d\033[0m\n", SUCCESS);
  printf("ALL: %d\n\n", COUNTER);

  return (FAIL == 0) ? 0 : 1;
}