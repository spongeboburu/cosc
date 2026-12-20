#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

static void test_typetag_validate(void **state)
{
    cosc_int32 invalid = 0;
    assert_true(cosc_typetag_validate(",ifsb", 1024, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_typetag_validate(",htd", 1024, &invalid));
    assert_int_equal(invalid, -1);
    assert_false(cosc_typetag_validate("ifsb", 1024, &invalid));
    assert_int_equal(invalid, 0);
    assert_false(cosc_typetag_validate(",ifsbx", 1024, &invalid));
    assert_int_equal(invalid, 5);
    // Empty input is invalid and reports index 0.
    invalid = -1;
    assert_false(cosc_typetag_validate(",ifsbx", 0, &invalid));
    assert_int_equal(invalid, 0);
    invalid = -1;
    assert_false(cosc_typetag_validate("", 1024, &invalid));
    assert_int_equal(invalid, 0);
    invalid = -1;
    assert_false(cosc_typetag_validate(NULL, 0, &invalid));
    assert_int_equal(invalid, 0);
    assert_true(cosc_typetag_validate(",", 1024, &invalid));
    assert_int_equal(invalid, -1);
#ifndef COSC_NOARRAY
    assert_true(cosc_typetag_validate(",ifsb[fff]", 1024, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_typetag_validate(",[]", 3, NULL));
    assert_true(cosc_typetag_validate(",[i]f", 4, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_typetag_validate(",[i]\0f", 6, NULL));
    assert_false(cosc_typetag_validate(",[i]f", 1024, &invalid));
    assert_int_equal(invalid, 4);
    assert_false(cosc_typetag_validate(",ifsb[fff]i", 1024, &invalid));
    assert_int_equal(invalid, 10);
    assert_false(cosc_typetag_validate(",[i][f]", 7, &invalid));
    assert_int_equal(invalid, 4);
    assert_false(cosc_typetag_validate(",[[i]]", 6, &invalid));
    assert_int_equal(invalid, 2);
    assert_false(cosc_typetag_validate(",[i]x", 1024, &invalid));
    assert_int_equal(invalid, 4);
    assert_false(cosc_typetag_validate(",]", 1024, &invalid));
    assert_int_equal(invalid, 1);
#endif
}

static void test_typetag_array_members(void **state)
{
    char types[4];
    cosc_int32 members;
    // A missing leading comma, including empty input, clears the outputs.
    memcpy(types, "xyz", 4);
    members = -1;
    assert_int_equal(cosc_typetag_payload(types, 4, NULL, 0, &members), COSC_ETYPE);
    assert_int_equal(members, 0);
    assert_string_equal(types, "");
    memcpy(types, "xyz", 4);
    members = -1;
    assert_int_equal(cosc_typetag_payload(types, 4, "if", 2, &members), COSC_ETYPE);
    assert_int_equal(members, 0);
    assert_string_equal(types, "");
    assert_int_equal(cosc_typetag_payload(NULL, 0, NULL, -1, NULL), COSC_ETYPE);
    assert_int_equal(cosc_typetag_payload(NULL, 4, ",if", 3, NULL), 2);
    // Payload extraction scans even invalid typetags.
    assert_int_equal(cosc_typetag_payload(types, 4, ",i[f]s", 6, &members), 3);
    assert_string_equal(types, "ifs");
#ifndef COSC_NOARRAY
    assert_int_equal(members, 1);
#else
    assert_int_equal(members, 0);
#endif
}

#ifndef COSC_NOPATTERN

static void test_typetag_pattern_chars(void **state)
{
    const char *valid = "ifsbhtdScrmTFNI*?[]{}#B,!-";
    for (const char *c = valid; *c; c++)
        assert_true(cosc_pattern_char_validate(*c));
    assert_false(cosc_pattern_char_validate('/'));
    assert_false(cosc_pattern_char_validate('x'));
    assert_false(cosc_pattern_char_validate('B' + 256));
    assert_false(cosc_typetag_char_validate('B'));
    assert_false(cosc_typetag_char_validate(','));
}

static void test_typetag_pattern_validate(void **state)
{
    cosc_int32 invalid = 0;
    const char *pattern = ",B[if]{s,b}";
    assert_true(cosc_pattern_validate(pattern, 1024, &invalid));
    assert_int_equal(invalid, -1);
    assert_true(cosc_pattern_match(",Tis", 1024, pattern, 1024));
    assert_true(cosc_pattern_match(",Ffb", 1024, pattern, 1024));
    assert_false(cosc_pattern_match(",Tih", 1024, pattern, 1024));
    assert_false(cosc_pattern_validate("[i{f,s}]", 1024, &invalid));
    assert_int_equal(invalid, 2);
}

static void test_typetag_match_boolean(void **state)
{
    assert_true(cosc_pattern_match(",TF", 3, "BB", 2));
    assert_true(cosc_pattern_match(",Fi", 3, ",B#", 3));
    assert_false(cosc_pattern_match(",N", 2, "B", 1));
    assert_false(cosc_pattern_match(",i", 2, "B", 1));
    assert_false(cosc_pattern_match(",", 1, "B", 1));
#ifndef COSC_NOARRAY
    assert_true(cosc_pattern_match(",[Ti]", 5, "B[if]", 5));
#endif
}

static void test_typetag_match_equal(void **state)
{
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifsb", 1024));
    assert_true(cosc_pattern_match(",", 1024, "", 1024));

    assert_true(cosc_pattern_match(",ifsb", 1024, ",ifsb", 1024));
    assert_true(cosc_pattern_match(",", 1024, ",", 1024));

    assert_false(cosc_pattern_match(",ifsb", 1024, "ifsx", 1024));
    assert_false(cosc_pattern_match(",", 1024, "i", 1024));

    assert_false(cosc_pattern_match(",ifsb", 1024, ",ifsx", 1024));
    assert_false(cosc_pattern_match(",", 1024, ",i", 1024));

#ifndef COSC_NOARRAY
    assert_true(cosc_pattern_match(",ifsb[fff]", 1024, "ifsbfff", 1024));
    assert_true(cosc_pattern_match(",[iff]", 1024, "iff", 1024));
    assert_true(cosc_pattern_match(",ifsb[fff]", 1024, ",ifsbfff", 1024));
    assert_true(cosc_pattern_match(",[iff]", 1024, ",iff", 1024));
    assert_false(cosc_pattern_match(",ifsb[fff]", 1024, "ifsbfif", 1024));
    assert_false(cosc_pattern_match(",[iff]", 1024, "iif", 1024));
    assert_false(cosc_pattern_match(",ifsb[fff]", 1024, ",ifsbfif", 1024));
    assert_false(cosc_pattern_match(",[iff]", 1024, ",iif", 1024));
#endif
}

static void test_typetag_match_asterisk(void **state)
{
    assert_true(cosc_pattern_match(",ifsb", 1024, "i*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "if*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifs*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "*ifsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifsb*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "*i*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "*if*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "*ifs*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i*fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "if*sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifs*b", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "*ifsb*", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "*i*f*s*b*", 1024));

    assert_false(cosc_pattern_match(",ifsb", 1024, "i*i", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "if*i", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "ifs*i", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "ifsb*i", 1024));
}

static void test_typetag_match_question(void **state)
{
    assert_true(cosc_pattern_match(",ifsb", 1024, "?fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i?sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "if?b", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifs?", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "??sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i??b", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "if??", 1024));

    assert_false(cosc_pattern_match(",ifsb", 1024, "ifsb?", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "?ifsb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "if?sb", 1024));
}

static void test_typetag_match_charset(void **state)
{
    assert_true(cosc_pattern_match(",i", 2, "[f-j]", 5));
    assert_false(cosc_pattern_match(",i", 2, "[!f-j]", 6));
    assert_true(cosc_pattern_match(",fT", 3, ",[!is]B", 7));
#ifndef COSC_NOARRAY
    assert_true(cosc_pattern_match(",i[fs]", 6, "{if,ii}[!b]", 1024));
#endif
    assert_true(cosc_pattern_match(",ifsb", 1024, "[iht]fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "[hit]fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "[hti]fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i[fht]sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i[hft]sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i[htf]sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifs[bht]", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifs[hbt]", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "ifs[htb]", 1024));

    assert_false(cosc_pattern_match(",ifsb", 1024, "[fht]fsb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "[hft]fsb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "[htf]fsb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "i[iht]sb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "i[hit]sb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "i[hti]sb", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "ifs[sht]", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "ifs[hst]", 1024));
    assert_false(cosc_pattern_match(",ifsb", 1024, "ifs[hts]", 1024));
}

static void test_typetag_pattern_limit(void **state)
{
    static char pattern[COSC_PATTERN_MAX + 1];
    memset(pattern, '*', sizeof(pattern));
    pattern[0] = ',';
    assert_true(cosc_pattern_match(",i", 2, pattern + 1, COSC_PATTERN_MAX));
    assert_false(cosc_pattern_match(",i", 2, pattern, sizeof(pattern)));
}

static void test_typetag_match_stringset(void **state)
{
    assert_true(cosc_pattern_match(",ifsb", 1024, "{ifsb}", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{ifsb,abcd,abcd}", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{abcd,ifsb,abcd}", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{abcd,abcd,ifsb}", 1024));
    assert_true(cosc_pattern_match(",", 1024, "{}", 1024));
    assert_true(cosc_pattern_match(",", 1024, "{,abcd,abcd}", 1024));
    assert_true(cosc_pattern_match(",", 1024, "{abcd,,abcd}", 1024));
    assert_true(cosc_pattern_match(",", 1024, "{abcd,abcd,}", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{i,a,b,c}fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{a,i,b,c}fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{a,b,i,c}fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{a,b,c,i}fsb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "{xx,if,xx}sb", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "i{xx,fs,xx}b", 1024));
    assert_true(cosc_pattern_match(",ifsb", 1024, "if{xx,sb,xx}", 1024));
}

static void test_typetag_match_scalar(void **state)
{
    assert_true(cosc_pattern_match(",irfhtd", 1024, "######", 1024));
    assert_true(cosc_pattern_match(",irfhtds", 1024, "######s", 1024));
    assert_true(cosc_pattern_match(",sirfhtd", 1024, "s######", 1024));
    assert_true(cosc_pattern_match(",sirfhtds", 1024, "s######s", 1024));
    assert_false(cosc_pattern_match(",s", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",S", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",b", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",m", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",T", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",F", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",N", 1024, "#", 1024));
    assert_false(cosc_pattern_match(",I", 1024, "#", 1024));
}

#endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_typetag_validate),
        cmocka_unit_test(test_typetag_array_members),
#ifndef COSC_NOPATTERN
        cmocka_unit_test(test_typetag_pattern_chars),
        cmocka_unit_test(test_typetag_pattern_validate),
        cmocka_unit_test(test_typetag_pattern_limit),
        cmocka_unit_test(test_typetag_match_boolean),
        cmocka_unit_test(test_typetag_match_equal),
        cmocka_unit_test(test_typetag_match_asterisk),
        cmocka_unit_test(test_typetag_match_question),
        cmocka_unit_test(test_typetag_match_charset),
        cmocka_unit_test(test_typetag_match_stringset),
        cmocka_unit_test(test_typetag_match_scalar),
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
