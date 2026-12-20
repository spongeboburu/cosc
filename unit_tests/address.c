#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

static void test_address_valid(void **state)
{
    cosc_int32 invalid = 0;
    assert_true(cosc_address_validate("/hello/world", 1024, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_address_validate("/blahblah", 1024, &invalid));
    assert_int_equal(invalid, -1);
}

static void test_address_bytes(void **state)
{
    cosc_int32 invalid = 0;
    assert_true(cosc_address_validate("/\x7f\x80\xff", 4, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_address_validate("/\xc3\xa5", 3, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_address_validate("/a\0#", 4, &invalid));
    assert_int_equal(invalid, -1);
    assert_false(cosc_address_validate("/\x1f", 2, &invalid));
    assert_int_equal(invalid, 1);
    assert_false(cosc_address_validate("/\xff ", 3, &invalid));
    assert_int_equal(invalid, 2);
}

static void test_address_char_range(void **state)
{
    assert_false(cosc_address_char_validate(-1));
    assert_false(cosc_address_char_validate(0));
    assert_false(cosc_address_char_validate(32));
    assert_true(cosc_address_char_validate(33));
    assert_true(cosc_address_char_validate(255));
    assert_false(cosc_address_char_validate(256));
}

static void test_address_invalid(void **state)
{
    cosc_int32 invalid = 0;
    assert_false(cosc_address_validate("/he#llo/world", 1024, &invalid));
    assert_int_equal(invalid, 3);
    assert_false(cosc_address_validate("/blahbl*ah", 1024, &invalid));
    assert_int_equal(invalid, 7);
    assert_false(cosc_address_validate("hello", 1024, &invalid));
    assert_int_equal(invalid, 0);
    assert_false(cosc_address_validate("", 1024, &invalid));
    assert_int_equal(invalid, 0);
    invalid = -1;
    assert_false(cosc_address_validate(NULL, 0, &invalid));
    assert_int_equal(invalid, 0);
    assert_false(cosc_address_validate(NULL, -1, NULL));
}

#ifndef COSC_NOPATTERN

static void test_address_pattern_validate(void **state)
{
    cosc_int32 invalid = 0;
    assert_true(cosc_pattern_validate("/[ab]/{one,two}", 1024, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_pattern_validate("/\x80\xff", 3, NULL));
    assert_true(cosc_pattern_validate("/a\0[", 4, NULL));
    assert_true(cosc_pattern_validate(NULL, 0, NULL));

    assert_false(cosc_pattern_validate("/[a}", 1024, &invalid));
    assert_int_equal(invalid, 3);
    assert_false(cosc_pattern_validate("/{a]", 1024, &invalid));
    assert_int_equal(invalid, 3);
    assert_false(cosc_pattern_validate("/a]", 1024, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_pattern_validate("/{[a]}", 1024, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_pattern_validate("/[ab]", 4, &invalid));
    assert_int_equal(invalid, 4);
    assert_false(cosc_pattern_validate("/{a,b", 1024, &invalid));
    assert_int_equal(invalid, 5);
    assert_false(cosc_pattern_validate("/a b", 1024, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_pattern_validate("/[a/b]", 6, &invalid));
    assert_int_equal(invalid, 3);
    assert_false(cosc_pattern_validate("/{a/b,c}", 8, &invalid));
    assert_int_equal(invalid, 3);
    assert_false(cosc_pattern_match("/a", 2, "/[a]", 3));
    assert_false(cosc_pattern_match("/a", 2, "/{a,b}", 5));

    // A negated set needs a member and a range must not be reversed.
    // The index is that of the '!' or of the range's first byte.
    assert_false(cosc_pattern_validate("/[!]", 4, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_pattern_validate("/[a--]", 6, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_pattern_validate("/[z-a]", 6, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_pattern_validate("/x[!b-ab]", 9, &invalid));
    assert_int_equal(invalid, 4);
    assert_false(cosc_pattern_match("/-", 2, "/[a--]", 6));
    assert_false(cosc_pattern_match("/a", 2, "/[!]", 4));
    assert_false(cosc_pattern_match("/a", 2, "/[z-a]", 6));

    // Equal endpoints and a range that ends at '-' are valid.
    assert_true(cosc_pattern_validate("/[a-a]", 6, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_pattern_match("/a", 2, "/[a-a]", 6));
    assert_true(cosc_pattern_validate("/[+--]", 6, NULL));
    assert_true(cosc_pattern_match("/,", 2, "/[+--]", 6));
    assert_true(cosc_pattern_validate("/[!-]", 5, NULL));
    assert_true(cosc_pattern_match("/a", 2, "/[!-]", 5));
    assert_false(cosc_pattern_match("/-", 2, "/[!-]", 5));
}

static void test_address_match_literal_B(void **state)
{
    assert_true(cosc_pattern_match("/Bob", 4, "/Bob", 4));
    assert_false(cosc_pattern_match("/T", 2, "/B", 2));
    assert_false(cosc_pattern_match("/F", 2, "/B", 2));
}

static void test_address_match_equal(void **state)
{
    assert_true(cosc_pattern_match(NULL, 0, NULL, 0));
    assert_true(cosc_pattern_match(NULL, -1, "*", 1));
    assert_false(cosc_pattern_match("/a", 2, NULL, -1));
    assert_true(cosc_pattern_match("/hello/world", 1024, "/hello/world", 1024));
}

static void test_address_match_asterisk(void **state)
{
    assert_true(cosc_pattern_match("/hello/world", 1024, "/hello/*", 1024));
}

static void test_address_match_question(void **state)
{
    assert_true(cosc_pattern_match("/hello/world", 1024, "/hell?/wo?ld", 1024));
}

static void test_address_match_charset(void **state)
{
    assert_true(cosc_pattern_match("/hello/world", 1024, "/hell[xoy]/world", 1024));
    assert_false(cosc_pattern_match("/hello/world", 1024, "/hell[xy]/world", 1024));
}

static void test_address_ranges(void **state)
{
    assert_true(cosc_pattern_match("/aBz9", 5, "/[a-z][A-Z][a-z][0-9]", 1024));
    assert_true(cosc_pattern_match("/5", 2, "/[a-z0-9_]", 1024));
    assert_false(cosc_pattern_match("/-", 2, "/[a-z]", 1024));
    assert_true(cosc_pattern_match("/-", 2, "/[a-z-]", 1024));
    assert_true(cosc_pattern_match("/-", 2, "/[-a]", 1024));
    assert_true(cosc_pattern_match("/!", 2, "/[a!]", 1024));
    assert_true(cosc_pattern_match("/Z", 2, "/[!a-z_]", 1024));
    assert_false(cosc_pattern_match("/m", 2, "/[!a-z_]", 1024));
    assert_false(cosc_pattern_match("/_", 2, "/[!a-z_]", 1024));
    assert_true(cosc_pattern_match("/^", 2, "/[^a]", 1024));
    assert_false(cosc_pattern_match("/b", 2, "/[^a]", 1024));
    assert_true(cosc_pattern_match("/\x90", 2, "/[\x80-\xff]", 1024));
}

static void test_address_components(void **state)
{
    assert_true(cosc_pattern_match("/foo/bar", 8, "/*/*", 4));
    assert_false(cosc_pattern_match("/foo/bar", 8, "/*", 2));
    assert_false(cosc_pattern_match("/a/b", 4, "/a?b", 4));
    assert_false(cosc_pattern_match("/a/b", 4, "/a[!x]b", 1024));
    assert_false(cosc_pattern_match("/a/b", 4, "/a[.-0]b", 1024));
    assert_false(cosc_pattern_match("/a/b", 4, "/{a/b,c}", 1024));
    assert_true(cosc_pattern_match("/abc", 4, "/{a,ab}{bc,c}", 1024));
    assert_true(cosc_pattern_match("/abc", 4, "/{,a}*{bc,c}", 1024));
    assert_false(cosc_pattern_match("/abc", 4, "/{a,ab}{d,e}", 1024));
}

static void test_pattern_limit(void **state)
{
    static char pattern[COSC_PATTERN_MAX + 1];
    cosc_int32 invalid;
    memset(pattern, 'a', sizeof(pattern));
    assert_true(cosc_pattern_validate(pattern, COSC_PATTERN_MAX, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_pattern_match(pattern, COSC_PATTERN_MAX, pattern, COSC_PATTERN_MAX));
    assert_false(cosc_pattern_validate(pattern, sizeof(pattern), &invalid));
    assert_int_equal(invalid, COSC_PATTERN_MAX);
    assert_false(cosc_pattern_match(pattern, sizeof(pattern), pattern, sizeof(pattern)));
    assert_true(cosc_pattern_match(pattern, sizeof(pattern), "*", 2));
    pattern[COSC_PATTERN_MAX] = 0;
    assert_true(cosc_pattern_validate(pattern, sizeof(pattern), NULL));
    assert_true(cosc_pattern_match(pattern, sizeof(pattern), pattern, sizeof(pattern)));
}

static void test_pattern_many_wildcards(void **state)
{
    static char pattern[COSC_PATTERN_MAX];
    static char input[4096];
    memset(input, 'a', sizeof(input));
    memset(pattern, '*', sizeof(pattern));
    assert_true(cosc_pattern_match(input, sizeof(input), pattern, sizeof(pattern)));
    for (size_t i = 1; i < sizeof(pattern); i += 2)
        pattern[i] = 'a';
    pattern[sizeof(pattern) - 1] = 'b';
    assert_false(cosc_pattern_match(input, sizeof(input), pattern, sizeof(pattern)));
}

static void test_address_match_stringset(void **state)
{
    assert_true(cosc_pattern_match("/hello/world", 1024, "/hello/{abc,world,xyz}", 1024));
    assert_false(cosc_pattern_match("/hello/world", 1024, "/hello/{abc,xyz}", 1024));
}

static void test_address_match_digit(void **state)
{
    assert_true(cosc_pattern_match("/hello/0123456789/world", 1024, "/hello/##########/world", 1024));
    assert_false(cosc_pattern_match("/i", 2, "/#", 2));
}

static void test_address_match_backtracking(void **state)
{
    assert_true(cosc_pattern_match("", 0, "*", 1024));
    assert_true(cosc_pattern_match("/aab", 1024, "/*ab", 1024));
    assert_true(cosc_pattern_match("/abc", 1024, "/*?c", 1024));
    assert_true(cosc_pattern_match("/abc", 1024, "/{a,ab}c", 1024));
    assert_false(cosc_pattern_match("/a", 1024, "/[]", 1024));
    assert_true(cosc_pattern_match("/", 1024, "/[]", 1024));
}
#endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_address_valid),
        cmocka_unit_test(test_address_bytes),
        cmocka_unit_test(test_address_char_range),
        cmocka_unit_test(test_address_invalid),
#ifndef COSC_NOPATTERN
        cmocka_unit_test(test_address_pattern_validate),
        cmocka_unit_test(test_address_match_literal_B),
        cmocka_unit_test(test_address_match_equal),
        cmocka_unit_test(test_address_match_asterisk),
        cmocka_unit_test(test_address_match_question),
        cmocka_unit_test(test_address_match_charset),
        cmocka_unit_test(test_address_ranges),
        cmocka_unit_test(test_address_components),
        cmocka_unit_test(test_pattern_limit),
        cmocka_unit_test(test_pattern_many_wildcards),
        cmocka_unit_test(test_address_match_stringset),
        cmocka_unit_test(test_address_match_digit),
        cmocka_unit_test(test_address_match_backtracking),
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
