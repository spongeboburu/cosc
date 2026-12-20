#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdbool.h>
#include <cmocka.h>

#include <stdio.h>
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
    {.s = {"Hello World!", 1024}},
    {.s = {"Hello World!", 1024}},
    {.b = {"Hello World!", 12}},
#ifdef COSC_NOINT64
    {.h = COSC_64BITS_INIT(0x12345678, 0x12345678)},
    {.t = COSC_64BITS_INIT(0x87654321, 0x87654321)},
#else
    {.h = 0x1234567812345678},
    {.t = 0x8765432187654321},
#endif
#ifdef COSC_NOFLOAT64
    {.d = COSC_64BITS_INIT(1234, 5678)},
#else
    {.d = 1234.5678},
#endif
};

static const struct cosc_message WRITE_MESSAGE =
{
    "/hello", 6,
    ",ifrcmsSbhtdTFNI", 16,
    {.write = WRITE_VALUES}, 11
};

static int func_setup(void **state)
{
    memset(buffer, 0, sizeof(buffer));
    return 0;
}

static void test_message_nopsize(void **state)
{
    cosc_int32 ret;
    cosc_int32 value_count = 0;
#ifdef __cplusplus
    struct cosc_message read = {};
#else
    struct cosc_message read = {0};
#endif
    ret = cosc_write_message(
        buffer, sizeof(buffer),
        &WRITE_MESSAGE, 0,
        &value_count
    );
    assert_int_equal(ret, 120);
    ret = cosc_read_message(
        buffer, sizeof(buffer),
        &read, NULL,
        &value_count,
        false
    );
    assert_int_equal(ret, 120);
    assert_int_equal(read.address_n, 6);
    assert_string_equal(read.address, "/hello");
    assert_int_equal(read.typetag_n, 16);
    assert_string_equal(read.typetag, ",ifrcmsSbhtdTFNI");
}

static void test_message_psize(void **state)
{
    cosc_int32 ret;
    cosc_int32 value_count = 0;
#ifdef __cplusplus
    struct cosc_message read = {};
#else
    struct cosc_message read = {0};
#endif
    ret = cosc_write_message(
        buffer, sizeof(buffer),
        &WRITE_MESSAGE, -1,
        &value_count
    );
    assert_int_equal(ret, 124);
    cosc_int32 psize = 0;
    ret = cosc_read_message(
        buffer, sizeof(buffer),
        &read, &psize,
        &value_count,
        false
    );
    assert_int_equal(ret, 124);
    assert_int_equal(psize, 120);
    assert_int_equal(read.address_n, 6);
    assert_string_equal(read.address, "/hello");
    assert_int_equal(read.typetag_n, 16);
    assert_string_equal(read.typetag, ",ifrcmsSbhtdTFNI");
}

static void test_message_size_query(void **state)
{
    cosc_int32 value_count = 0;
    assert_int_equal(
        cosc_write_message(NULL, 0, &WRITE_MESSAGE, 0, &value_count),
        120
    );
    assert_int_equal(value_count, 11);
    assert_int_equal(
        cosc_write_message(NULL, 0, &WRITE_MESSAGE, -1, &value_count),
        124
    );
    assert_int_equal(value_count, 11);
}

static void test_message_size_limit(void **state)
{
    cosc_int32 count = -1;
    union cosc_value value = {.b = {NULL, COSC_SIZE_MAX - 12}};
    struct cosc_message message = {"/x", 2, ",b", 2, {.write = &value}, 1};

    // The signature and blob length take 12 bytes, plus 4 with a prefix.
    assert_int_equal(cosc_write_message(NULL, 0, &message, 0, &count), COSC_SIZE_MAX);
    assert_int_equal(count, 1);
    // The blob was sized before the prefix pushed the total over the limit.
    assert_int_equal(cosc_write_message(NULL, 0, &message, -1, &count), COSC_ESIZEMAX);
    assert_int_equal(count, 1);
    value.b.size = COSC_SIZE_MAX - 16;
    assert_int_equal(cosc_write_message(NULL, 0, &message, -1, NULL), COSC_SIZE_MAX);
    value.b.size = COSC_SIZE_MAX - 8;
    assert_int_equal(cosc_write_message(NULL, 0, &message, 0, NULL), COSC_ESIZEMAX);
    value.b.size = COSC_SIZE_MAX - 4;
    assert_int_equal(cosc_write_message(NULL, 0, &message, 0, NULL), COSC_ESIZEMAX);

    value.b.size = 4;
    assert_int_equal(cosc_write_message(buffer, 12, &message, 0, NULL), COSC_EOVERRUN);
    assert_int_equal(cosc_write_message(buffer, 16, &message, 0, NULL), 16);
    assert_int_equal(cosc_read_message(buffer, 12, NULL, NULL, NULL, false), COSC_EOVERRUN);
    assert_int_equal(cosc_write_int32(buffer + 8, 4, COSC_SIZE_MAX), 4);
    assert_int_equal(cosc_read_message(buffer, 12, NULL, NULL, NULL, false), COSC_ESIZEMAX);
}

static void test_message_error_count(void **state)
{
    struct cosc_message message = {"/x", 2, ",ii", 3, {.write = NULL}, 0};
    cosc_int32 count = -1;
    // Only the first integer fits.
    assert_int_equal(cosc_write_message(buffer, 12, &message, 0, &count), COSC_EOVERRUN);
    assert_int_equal(count, 1);
    count = -1;
    assert_int_equal(cosc_read_message(buffer, 12, NULL, NULL, &count, false), COSC_EOVERRUN);
    assert_int_equal(count, 1);

    // The requested prefix covers the signature but not both values.
    // Both values were written before the mismatch was detected.
    count = -1;
    assert_int_equal(cosc_write_message(buffer, 20, &message, 12, &count), COSC_EPSIZE);
    assert_int_equal(count, 2);
    // The signature does not fit, so no values were written.
    count = -1;
    assert_int_equal(cosc_write_message(buffer, 4, &message, 0, &count), COSC_EOVERRUN);
    assert_int_equal(count, 0);
}

#ifndef COSC_NOARRAY
static void test_array_read_limits(void **state)
{
    union cosc_value values[4];
    struct cosc_message message = {0};
    message.values.read = values;
    cosc_int32 count, psize;
    assert_int_equal(cosc_write_signature(buffer, sizeof(buffer), "/x", 2, ",[iii]", 6, 28), 16);
    for (int i = 0; i < 4; i++)
        assert_int_equal(cosc_write_int32(buffer + 16 + 4 * i, 4, i + 1), 4);
    for (int capacity = 0; capacity <= 4; capacity++)
    {
        message.values_n = capacity;
        cosc_int32 expected = capacity == 0 ? 0 : capacity == 4 ? 4 : 3;
        cosc_int32 result = capacity == 4 ? COSC_EOVERRUN : 32;
        memset(values, 0, sizeof(values));
        assert_int_equal(cosc_read_message(buffer, sizeof(buffer), &message, &psize, &count, true), result);
        assert_int_equal(count, expected);
        for (int i = 0; i < 4; i++)
            assert_int_equal(values[i].i, i < capacity ? i + 1 : 0);
#ifndef COSC_NOREADER
        struct cosc_serial reader;
        struct cosc_level level;
        cosc_reader_setup(&reader, buffer, sizeof(buffer), &level, 1, COSC_SERIAL_PSIZE);
        assert_int_equal(cosc_reader_message(&reader, &message, &count, true), result);
        assert_int_equal(count, expected);
        assert_int_equal(cosc_serial_get_size(&reader), result < 0 ? 0 : result);
#endif
    }
    assert_int_equal(cosc_read_values(buffer + 16, 16, ",[iii]", 6, NULL, 0, &count, false), COSC_EOVERRUN);
    assert_int_equal(count, 4);
    assert_int_equal(cosc_read_values(buffer + 16, 16, ",iTi[ni]", 8, values, 1, &count, true), COSC_ETYPE);
    assert_int_equal(count, 2);
    assert_int_equal(cosc_read_values(buffer + 16, 16, ",iTi[ii]", 8, values, 1, &count, true), 8);
    assert_int_equal(count, 2);
}
#endif

static void test_message_prefix_error_count(void **state)
{
    cosc_int32 count = -1, psize = 0;
    assert_int_equal(cosc_write_message(NULL, 0, &WRITE_MESSAGE, 120, &count), 124);
    assert_int_equal(count, 11);
    assert_int_equal(cosc_write_message(buffer, 124, &WRITE_MESSAGE, 120, &count), 124);
    assert_int_equal(cosc_read_int32(buffer, 4, &psize), 4);
    assert_int_equal(psize, 120);
    // A mismatched prefix is detected after all values were written or sized.
    assert_int_equal(cosc_write_message(NULL, 0, &WRITE_MESSAGE, 124, &count), COSC_EPSIZE);
    assert_int_equal(count, 11);
    assert_int_equal(cosc_write_message(buffer, 128, &WRITE_MESSAGE, 124, &count), COSC_EPSIZE);
    assert_int_equal(count, 11);
    assert_int_equal(cosc_write_message(buffer, 12, NULL, 16, &count), COSC_EPSIZE);
    count = -1;
    assert_int_equal(cosc_read_message(buffer, 4, NULL, &psize, &count, false), COSC_EOVERRUN);
    assert_int_equal(count, 0);
    count = -1;
    assert_int_equal(cosc_write_int32(buffer, 4, 5), 4);
    assert_int_equal(cosc_read_message(buffer, 12, NULL, &psize, &count, false), COSC_EPSIZE);
    assert_int_equal(count, 0);
}

// Sizes above COSC_SIZE_MAX return COSC_ESIZEMAX, invalid sizes COSC_EPSIZE.
static void test_size_prefix_error_codes(void **state)
{
    const cosc_int32 too_big = COSC_SIZE_MAX - 3;
    struct cosc_message message = {"/x", 2, ",", 1, {.write = NULL}, 0};
    cosc_int32 count = -1, psize = 0;
    cosc_uint64 timetag;
    memset(&timetag, 0, sizeof(timetag));

    // Writing with an explicit psize.
    assert_int_equal(cosc_write_bundle(buffer, 20, timetag, too_big), COSC_ESIZEMAX);
    assert_int_equal(cosc_write_bundle(buffer, 20, timetag, 12), COSC_EPSIZE);
    assert_int_equal(cosc_write_signature(buffer, 20, "/x", 2, ",", 1, too_big), COSC_ESIZEMAX);
    assert_int_equal(cosc_write_message(buffer, 20, &message, too_big, &count), COSC_ESIZEMAX);
    assert_int_equal(count, 0);
    assert_int_equal(cosc_write_message(buffer, 20, &message, 4, NULL), COSC_EPSIZE);

    // Reading a size prefix.
    memset(buffer, 0, 32);
    memcpy(buffer + 4, "#bundle", 8);
    assert_int_equal(cosc_write_int32(buffer, 4, too_big), 4);
    assert_int_equal(cosc_read_bundle(buffer, 20, NULL, &psize), COSC_ESIZEMAX);
    assert_int_equal(cosc_write_int32(buffer, 4, 13), 4);
    assert_int_equal(cosc_read_bundle(buffer, 20, NULL, &psize), COSC_EPSIZE);

    assert_int_equal(cosc_write_message(buffer, 32, &message, -1, NULL), 12);
    assert_int_equal(cosc_write_int32(buffer, 4, too_big), 4);
    assert_int_equal(cosc_read_signature(buffer, 12, NULL, NULL, NULL, NULL, &psize), COSC_ESIZEMAX);
    assert_int_equal(cosc_read_message(buffer, 12, NULL, &psize, &count, false), COSC_ESIZEMAX);
    assert_int_equal(cosc_write_int32(buffer, 4, 9), 4);
    assert_int_equal(cosc_read_signature(buffer, 12, NULL, NULL, NULL, NULL, &psize), COSC_EPSIZE);

#ifndef COSC_NOREADER
    struct cosc_level levels[2];
    struct cosc_serial reader;

    const cosc_int32 sizes[] = {too_big, 24, 17, -1};
    const cosc_int32 errors[] = {COSC_ESIZEMAX, COSC_EOVERRUN, COSC_EPSIZE, COSC_EPSIZE};
    // A valid prefix in front of a message identifies it as not a bundle.
    const cosc_int32 bundle_errors[] = {COSC_ESIZEMAX, COSC_ETYPE, COSC_EPSIZE, COSC_EPSIZE};
    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++)
    {
        assert_int_equal(cosc_write_int32(buffer, 4, sizes[i]), 4);
        cosc_reader_setup(&reader, buffer, 20, levels, 2, COSC_SERIAL_PSIZE);
        assert_int_equal(cosc_reader_start_message(&reader, NULL, NULL, NULL, NULL), errors[i]);
        assert_int_equal(cosc_reader_message(&reader, NULL, &count, false), errors[i]);
        assert_int_equal(count, 0);
        assert_int_equal(cosc_reader_start_bundle(&reader, NULL), bundle_errors[i]);
        assert_int_equal(cosc_reader_peek_bundle(&reader, NULL, NULL), bundle_errors[i]);
        assert_int_equal(cosc_serial_get_size(&reader), 0);
    }

    // Bundle prefixes through the serial reader.
    memset(buffer, 0, 32);
    memcpy(buffer + 4, "#bundle", 8);
    assert_int_equal(cosc_write_int32(buffer, 4, too_big), 4);
    cosc_reader_setup(&reader, buffer, 20, levels, 2, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_peek_bundle(&reader, NULL, NULL), COSC_ESIZEMAX);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), COSC_ESIZEMAX);
    assert_int_equal(cosc_write_int32(buffer, 4, 13), 4);
    assert_int_equal(cosc_reader_peek_bundle(&reader, NULL, NULL), COSC_EPSIZE);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), COSC_EPSIZE);

    // Blob sizes inside a message with a 'b' type.
    message.typetag = ",b";
    message.typetag_n = 2;
    assert_int_equal(cosc_write_signature(buffer, 32, "/x", 2, ",b", 2, 0), 8);
    assert_int_equal(cosc_write_int32(buffer + 8, 4, too_big), 4);
    cosc_reader_setup(&reader, buffer, 32, levels, 2, 0);
    assert_int_equal(cosc_reader_start_message(&reader, NULL, NULL, NULL, NULL), 8);
    assert_int_equal(cosc_reader_start_blob(&reader, NULL), COSC_ESIZEMAX);
    assert_int_equal(cosc_write_int32(buffer + 8, 4, -1), 4);
    assert_int_equal(cosc_reader_start_blob(&reader, NULL), COSC_EPSIZE);
#endif
}

static void test_message_psize_bounds_values(void **state)
{
    cosc_int32 value_count = 0;
    cosc_int32 psize;
    struct cosc_message read = {0};
    assert_int_equal(
        cosc_write_message(buffer, sizeof(buffer), &WRITE_MESSAGE, -1, &value_count),
        124
    );
    psize = 28;
    cosc_write_int32(buffer, 4, psize);
    assert_int_equal(
        cosc_read_message(buffer, sizeof(buffer), &read, &psize, &value_count, false),
        COSC_EOVERRUN
    );
}

#if !defined(COSC_NOSTDLIB) && !defined(COSC_NODUMP)
#ifndef COSC_NOINT64
static void test_dump_int64_limits(void **state)
{
    char output[21];
    union cosc_value value;
    value.h = -9223372036854775807LL - 1;
    assert_int_equal(cosc_value_dump(output, sizeof(output), 'h', &value), 20);
    assert_string_equal(output, "-9223372036854775808");
    value.t = 18446744073709551615ULL;
    assert_int_equal(cosc_value_dump(output, sizeof(output), 't', &value), 20);
    assert_string_equal(output, "18446744073709551615");
}
#endif

static void test_dumps_are_bounded(void **state)
{
    char output[128];
    char text[] = {'a', 'b', 'c', 'X'};
    union cosc_value value = {.s = {text, 3}};
    // Neither the address nor the typetag is terminated.
    char signature[] = {'/', 'a', ',', 'i', 'X'};
    union cosc_value number = {.i = 7};
    struct cosc_message message = {
        signature, 2, signature + 2, 2, {.read = &number}, 1
    };

    assert_int_equal(cosc_value_dump(output, sizeof(output), 's', &value), 5);
    assert_string_equal(output, "\"abc\"");
    value.b.b = NULL;
    value.b.size = 2;
    assert_int_equal(cosc_value_dump(output, sizeof(output), 'b', &value), 10);
    assert_string_equal(output, "(2){00 00}");
    assert_int_equal(cosc_message_dump(output, sizeof(output), &message, 1), 18);
    assert_string_equal(output, "<\"/a\" \",i\" (1)[7]>");
    // A typetag without the leading comma gives an empty dump.
    message.typetag = text + 2;
    assert_int_equal(cosc_message_dump(output, sizeof(output), &message, 1), 0);
    assert_string_equal(output, "");

    const union cosc_value source = {.i = 42};
    struct cosc_message original = {"/x", 2, ",i", 2, {.write = &source}, 1};
    union cosc_value dest;
    struct cosc_message decoded = {NULL, 0, NULL, 0, {.read = &dest}, 1};
    // So does an empty typetag.
    memcpy(output, "x", 2);
    assert_int_equal(cosc_message_dump(output, sizeof(output), &decoded, 0), 0);
    assert_string_equal(output, "");
    union cosc_value empty = {.s = {NULL, 0}};
    assert_int_equal(cosc_value_dump(output, sizeof(output), 's', &empty), 2);
    assert_string_equal(output, "\"\"");
    cosc_message_dump(output, sizeof(output), &original, 1);
    assert_string_equal(output, "<\"/x\" \",i\" (1)[42]>");
    assert_int_equal(cosc_write_message(buffer, sizeof(buffer), &original, 0, NULL), 12);
    assert_int_equal(cosc_read_message(buffer, 12, &decoded, NULL, NULL, false), 12);
    assert_int_equal(cosc_write_message(output, sizeof(output), &decoded, 0, NULL), 12);
    assert_memory_equal(output, buffer, 12);
}

#ifndef COSC_NOARRAY
static void test_dump_arrays(void **state)
{
    char output[128];
    union cosc_value values[] = {{.i = 1}, {.i = 2}, {.i = 3}, {.i = 4}};
    struct cosc_message message = {"/a", 2, ",[i]", 4, {.read = values}, 4};
    const char *expected = "<\"/a\" \",[i]\" (3)[1, 2, 3]>";
    cosc_int32 size = (cosc_int32)strlen(expected);
    assert_int_equal(cosc_message_dump(output, sizeof(output), &message, 3), size);
    assert_string_equal(output, expected);
    assert_int_equal(cosc_message_dump(NULL, 0, &message, 3), size);
    assert_int_equal(cosc_message_dump(output, 5, &message, 3), size);
    assert_string_equal(output, "<\"/a");
    cosc_message_dump(output, sizeof(output), &message, 0);
    assert_string_equal(output, "<\"/a\" \",[i]\" (0)[]>");

    message.typetag = ",i[Tic]";
    message.typetag_n = 7;
    values[2].c = 'X';
    cosc_message_dump(output, sizeof(output), &message, 5);
    assert_string_equal(output, "<\"/a\" \",i[Tic]\" (4)[1, 2, 'X', 4]>");
    message.typetag = ",i[T]";
    cosc_message_dump(output, sizeof(output), &message, 4);
    assert_string_equal(output, "<\"/a\" \",i[T]\" (1)[1]>");
}
#endif
#endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup(test_message_nopsize, func_setup),
        cmocka_unit_test_setup(test_message_psize, func_setup),
        cmocka_unit_test_setup(test_message_size_query, func_setup),
        cmocka_unit_test_setup(test_message_size_limit, func_setup),
        cmocka_unit_test_setup(test_message_error_count, func_setup),
#ifndef COSC_NOARRAY
        cmocka_unit_test_setup(test_array_read_limits, func_setup),
#endif
        cmocka_unit_test_setup(test_message_prefix_error_count, func_setup),
        cmocka_unit_test_setup(test_message_psize_bounds_values, func_setup),
        cmocka_unit_test_setup(test_size_prefix_error_codes, func_setup),
#if !defined(COSC_NOSTDLIB) && !defined(COSC_NODUMP)
#ifndef COSC_NOINT64
        cmocka_unit_test_setup(test_dump_int64_limits, func_setup),
#endif
        cmocka_unit_test_setup(test_dumps_are_bounded, func_setup),
#ifndef COSC_NOARRAY
        cmocka_unit_test_setup(test_dump_arrays, func_setup),
#endif
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
