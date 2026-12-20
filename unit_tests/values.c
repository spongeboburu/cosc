#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdbool.h>
#include <cmocka.h>

#include <stdio.h>
#include <stdbool.h>
#include "cosc.h"

static char buffer[1024];

static const union cosc_value WRITE_VALUES[11] =
{
    {.i = 0x12345678},
#ifdef COSC_NOFLOAT32
    {.f = 1234},
#else
    {.f = 12.34},
#endif
    {.r = 0x87654321},
    {.c = 'A'},
    {.m = {1, 2, 3, 4}},
#ifdef COSC_NOINT64
    {.h = COSC_64BITS_INIT(0x12345678, 0x12345678)},
    {.t = COSC_64BITS_INIT(0x87654321, 0x87654321)},
#else
    {.h = 0x1234567812345678},
    {.t = 0x8765432187654321},
#endif
#ifdef COSC_NOFLOAT64
    {.d = COSC_64BITS_INIT(0x1234, 0x5678)},
#else
    {.d = 1234.5678},
#endif
    {.s = {"Hello World!", 1024}},
    {.s = {"Hello World!", 1024}},
    {.b = {"Hello World!", 12}},
};

static const int WRITE_TYPETAG_LEN = 16;
static const char *WRITE_TYPETAG = ",ifrcmhtdsSbTFNI";

static int func_setup(void **state)
{
    memset(buffer, 0, sizeof(buffer));
    return 0;
}

static void test_values_size_limit(void **state)
{
    union cosc_value values[] = {{.b = {NULL, COSC_SIZE_MAX - 8}}, {.i = 1}};
    cosc_int32 count = 0;
    assert_int_equal(cosc_write_values(NULL, 0, ",bi", 3, values, 2, &count),
                     COSC_SIZE_MAX);
    assert_int_equal(count, 2);
    values[0].b.size = COSC_SIZE_MAX - 4;
    assert_int_equal(cosc_write_values(NULL, 0, ",bi", 3, values, 2, &count),
                     COSC_ESIZEMAX);
    assert_int_equal(count, 1);
}

static void test_nonterminal_array(void **state)
{
    const char *types[] = {",[i]f", ",[i][f]", ",[]T"};
    for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++)
    {
        assert_int_equal(cosc_write_values(NULL, 0, types[i], 1024, NULL, 2, NULL),
                         COSC_ETYPE);
        assert_int_equal(cosc_read_values(buffer, 8, types[i], 1024, NULL, 1, NULL, true),
                         COSC_ETYPE);
    }
#ifndef COSC_NOARRAY
    assert_int_equal(cosc_write_values(NULL, 0, ",[i]f", 4, NULL, 2, NULL), 8);
    assert_int_equal(cosc_read_values(buffer, 8, ",[i]f", 4, NULL, 2, NULL, false), 8);
#endif
}

static void test_payload_free_tags(void **state)
{
    union cosc_value values[2] = {{.i = 7}, {.i = 9}};
    cosc_int32 count;
    assert_int_equal(cosc_read_values(buffer, 0, ",TFNI", 5, values, 2, &count, false), 0);
    assert_int_equal(count, 0);
    assert_int_equal(values[0].i, 7);
    assert_int_equal(cosc_read_values(buffer, 4, ",iTFNI", 6, values, 2, &count, false), 4);
    assert_int_equal(count, 1);
    assert_int_equal(values[0].i, 0);
    assert_int_equal(values[1].i, 9);
    assert_int_equal(cosc_read_value(buffer, 0, 'T', &values[1]), 0);
    assert_int_equal(values[1].i, 9);
}

static void test_type_range(void **state)
{
    union cosc_value value = {.i = 7};
    // A type above 255 is not narrowed to 'i'.
    assert_int_equal(cosc_write_value(buffer, 4, 'i' + 256, &value), COSC_ETYPE);
    assert_int_equal(cosc_write_value(NULL, 0, 'i' + 256, &value), COSC_ETYPE);
    assert_int_equal(cosc_read_value(buffer, 4, 'i' + 256, &value), COSC_ETYPE);
    assert_int_equal(value.i, 7);
#if !defined(COSC_NOSTDLIB) && !defined(COSC_NODUMP)
    char output[16] = "x";
    assert_int_equal(cosc_value_dump(output, sizeof(output), 'i' + 256, &value), 0);
    assert_string_equal(output, "");
#endif
}

static void test_values_require_comma(void **state)
{
    union cosc_value values[1] = {{.i = 7}};
    cosc_int32 count = -1;
    assert_int_equal(cosc_write_values(buffer, sizeof(buffer), "i", 1, values, 1, &count), COSC_ETYPE);
    assert_int_equal(count, 0);
    count = -1;
    assert_int_equal(cosc_write_values(NULL, 0, NULL, 0, NULL, 0, &count), COSC_ETYPE);
    assert_int_equal(count, 0);
    count = -1;
    assert_int_equal(cosc_read_values(buffer, sizeof(buffer), "i", 1, values, 1, &count, false), COSC_ETYPE);
    assert_int_equal(count, 0);
    count = -1;
    assert_int_equal(cosc_read_values(buffer, sizeof(buffer), "", 1024, values, 1, &count, false), COSC_ETYPE);
    assert_int_equal(count, 0);
    assert_int_equal(values[0].i, 7);
    // A comma alone is a typetag without types.
    count = -1;
    assert_int_equal(cosc_write_values(NULL, 0, ",", 1, NULL, 0, &count), 0);
    assert_int_equal(count, 0);
}

static void test_without_array(void **state)
{
    cosc_int32 ret;
    cosc_int32 value_count = 0;
    union cosc_value read_values[11] = {0};
    ret = cosc_write_values(
        buffer, sizeof(buffer),
        WRITE_TYPETAG, WRITE_TYPETAG_LEN,
        WRITE_VALUES, sizeof(WRITE_VALUES) / sizeof(*WRITE_VALUES),
        &value_count
    );
    assert_int_equal(ret, 92);
    assert_int_equal(value_count, 11);
    value_count = 0;
    ret = cosc_read_values(
        buffer, sizeof(buffer),
        WRITE_TYPETAG, WRITE_TYPETAG_LEN,
        read_values, sizeof(WRITE_VALUES) / sizeof(*WRITE_VALUES),
        &value_count,
        true
    );
    assert_int_equal(ret, 92);
    assert_int_equal(value_count, 11);
}

#ifndef COSC_NOARRAY
static void test_with_array(void **state)
{
    cosc_int32 ret;
    cosc_int32 value_count = 0;
    union cosc_value read_values[31] = {0};
    union cosc_value write_values[31];
    write_values[0].i = 10;
    for (int i = 1; i < 31; i++)
        write_values[i].f = i;
    ret = cosc_write_values(
        buffer, sizeof(buffer),
        ",i[fff]", 1024,
        write_values, 31,
        &value_count
    );
    assert_int_equal(ret, 4 + 12 * 10);
    assert_int_equal(value_count, 31);
    value_count = 0;
    ret = cosc_read_values(
        buffer, sizeof(buffer),
        ",i[fff]", 1024,
        read_values, 31,
        &value_count,
        true
    );
    assert_int_equal(ret, 4 + 12 * 10);
    assert_int_equal(value_count, 31);
    assert_int_equal(read_values[0].i, 10);
}

static void test_with_array_unfinished(void **state)
{
    cosc_int32 ret;
    cosc_int32 value_count = 0;
    union cosc_value read_values[31] = {0};
    union cosc_value write_values[31];
    write_values[0].i = 10;
    for (int i = 1; i < 31; i++)
        write_values[i].f = i;
    ret = cosc_write_values(
        buffer, sizeof(buffer),
        ",i[fff]", 1024,
        write_values, 30,
        &value_count
    );
    assert_int_equal(ret, 4 + 12 * 10);
    assert_int_equal(value_count, 31);
    value_count = 0;
    ret = cosc_read_values(
        buffer, sizeof(buffer),
        ",i[fff]", 1024,
        read_values, 30,
        &value_count,
        true
    );
    assert_int_equal(ret, 4 + 12 * 10);
    assert_int_equal(value_count, 31);
    assert_int_equal(read_values[0].i, 10);
}

static void test_with_array_early_exit(void **state)
{
    cosc_int32 ret;
    cosc_int32 value_count = 0;
    union cosc_value read_values[31] = {0};
    union cosc_value write_values[31];
    write_values[0].i = 10;
    for (int i = 1; i < 31; i++)
        write_values[i].f = i;
    ret = cosc_write_values(
        buffer, sizeof(buffer),
        ",i[fff]", 1024,
        write_values, 28,
        &value_count
    );
    assert_int_equal(ret, 4 + 12 * 9);
    assert_int_equal(value_count, 28);
    value_count = 0;
    ret = cosc_read_values(
        buffer, sizeof(buffer),
        ",i[fff]", 1024,
        read_values, 28,
        &value_count,
        true
    );
    assert_int_equal(ret, 4 + 12 * 9);
    assert_int_equal(value_count, 28);
    assert_int_equal(read_values[0].i, 10);
}

#endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup(test_without_array, func_setup),
        cmocka_unit_test_setup(test_payload_free_tags, func_setup),
        cmocka_unit_test_setup(test_values_size_limit, func_setup),
        cmocka_unit_test_setup(test_nonterminal_array, func_setup),
        cmocka_unit_test_setup(test_type_range, func_setup),
        cmocka_unit_test_setup(test_values_require_comma, func_setup),
#ifndef COSC_NOARRAY
        cmocka_unit_test_setup(test_with_array, func_setup),
        cmocka_unit_test_setup(test_with_array_unfinished, func_setup),
        cmocka_unit_test_setup(test_with_array_early_exit, func_setup),
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
    return 0;
}
