#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

static char buffer[1024];

static int func_setup(void **state)
{
    memset(buffer, 0, sizeof(buffer));
    return 0;
}

//
// 32 bit types.
//

static void test_uint32(void **state)
{
    cosc_int32 ret;
    cosc_uint32 value = 0;
    ret = cosc_write_uint32(buffer, sizeof(buffer), 0x87654321);
    assert_int_equal(ret, 4);
    ret = cosc_read_uint32(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 4);
    assert_int_equal(value, 0x87654321);
}

static void test_uint32_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_uint32(NULL, 0, 0x87654321);
    assert_int_equal(ret, 4);
    ret = cosc_read_uint32(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 4);
}

static void test_uint32_overrun(void **state)
{
    cosc_int32 ret;
    cosc_uint32 value = 0;
    ret = cosc_write_uint32(buffer, 3, 0x87654321);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_uint32(buffer, 3, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_uint32(buffer, 3, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

static void test_int32(void **state)
{
    cosc_int32 ret;
    cosc_int32 value = 0;
    ret = cosc_write_int32(buffer, sizeof(buffer), 0x12345678);
    assert_int_equal(ret, 4);
    ret = cosc_read_int32(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 4);
    assert_int_equal(value, 0x12345678);
}

static void test_int32_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_int32(NULL, 0, 0x12345678);
    assert_int_equal(ret, 4);
    ret = cosc_read_int32(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 4);
}

static void test_int32_overrun(void **state)
{
    cosc_int32 ret;
    cosc_int32 value = 0;
    ret = cosc_write_int32(buffer, 3, 0x12345678);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_int32(buffer, 3, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_int32(buffer, 3, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#ifndef COSC_NOFLOAT32

static void test_float32(void **state)
{
    cosc_int32 ret;
    cosc_float32 value = 0;
    ret = cosc_write_float32(buffer, sizeof(buffer), 12.34);
    assert_int_equal(ret, 4);
    ret = cosc_read_float32(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 4);
    assert_float_equal(value, 12.34, 0.001);
}

static void test_float32_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_float32(NULL, 0, 12.34);
    assert_int_equal(ret, 4);
    ret = cosc_read_float32(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 4);
}

static void test_float32_overrun(void **state)
{
    cosc_int32 ret;
    cosc_float32 value = 0;
    ret = cosc_write_float32(buffer, 3, 12.34);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float32(buffer, 3, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float32(buffer, 3, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#else /* COSC_NOFLOAT32 */

static void test_float32(void **state)
{
    cosc_int32 ret;
    cosc_float32 value = 0;
    ret = cosc_write_float32(buffer, sizeof(buffer), 1234);
    assert_int_equal(ret, 4);
    ret = cosc_read_float32(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 4);
    assert_int_equal(value, 1234);
}

static void test_float32_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_float32(NULL, 0, 1234);
    assert_int_equal(ret, 4);
    ret = cosc_read_float32(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 4);
}

static void test_float32_overrun(void **state)
{
    cosc_int32 ret;
    cosc_float32 value = 0;
    ret = cosc_write_float32(buffer, 3, 1234);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float32(buffer, 3, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float32(buffer, 3, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#endif /* COSC_NOFLOAT32 */

static const cosc_int32 char_values[] = {0, 0x41, 0x7f, 0x80, 0xff, 0x141};

static void test_char(void **state)
{
    cosc_int32 value;
    for (size_t i = 0; i < sizeof(char_values) / sizeof(char_values[0]); i++)
    {
        cosc_uint32 code = char_values[i] & 0xff;
        assert_int_equal(cosc_write_char(buffer, 4, char_values[i]), 4);
#ifdef COSC_NOSWAP
        assert_memory_equal(buffer, &code, 4);
#else
        const unsigned char expected[] = {0, 0, 0, (unsigned char)code};
        assert_memory_equal(buffer, expected, 4);
#endif
        assert_int_equal(cosc_read_char(buffer, 4, &value), 4);
        assert_int_equal(value, code);
    }
    assert_int_equal(cosc_write_uint32(buffer, 4, 0x12345680), 4);
    assert_int_equal(cosc_read_char(buffer, 4, &value), 4);
    assert_int_equal(value, 0x80);
}

#if !defined(COSC_NOWRITER) && !defined(COSC_NOREADER)
static void test_char_serial(void **state)
{
    struct cosc_serial serial;
    struct cosc_level level;
    for (size_t i = 0; i < sizeof(char_values) / sizeof(char_values[0]); i++)
    {
        cosc_int32 value;
        char expected[4];
        cosc_writer_setup(&serial, buffer, 12, &level, 1, 0);
        assert_int_equal(cosc_writer_start_message(&serial, "/x", 2, ",c", 2), 8);
        assert_int_equal(cosc_writer_char(&serial, char_values[i]), 4);
        assert_int_equal(cosc_writer_end_message(&serial), 0);
        assert_int_equal(cosc_write_char(expected, 4, char_values[i]), 4);
        assert_memory_equal(buffer + 8, expected, 4);

        cosc_reader_setup(&serial, buffer, 12, &level, 1, 0);
        assert_int_equal(cosc_reader_start_message(&serial, NULL, NULL, NULL, NULL), 8);
        assert_int_equal(cosc_reader_char(&serial, &value), 4);
        assert_int_equal(value, char_values[i] & 0xff);
        assert_int_equal(cosc_reader_end_message(&serial, 0), 0);
    }
}
#endif

static void test_char_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_char(NULL, 0, 'A');
    assert_int_equal(ret, 4);
    ret = cosc_read_char(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 4);
}

static void test_char_overrun(void **state)
{
    cosc_int32 ret;
    cosc_int32 value = 0;
    ret = cosc_write_char(buffer, 3, 'A');
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_char(buffer, 3, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_char(buffer, 3, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

static void test_midi(void **state)
{
    cosc_int32 ret;
    const unsigned char input[4] = {1, 2, 3, 4};
    unsigned char value[4] = {0};
    ret = cosc_write_midi(buffer, sizeof(buffer), input);
    assert_int_equal(ret, 4);
    ret = cosc_read_midi(buffer, sizeof(buffer), value);
    assert_memory_equal(value, input, 4);
}

static void test_midi_null(void **state)
{
    cosc_int32 ret;
    const unsigned char input[4] = {1, 2, 3, 4};
    ret = cosc_write_midi(NULL, 0, input);
    assert_int_equal(ret, 4);
    ret = cosc_read_midi(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 4);
}

static void test_midi_overrun(void **state)
{
    cosc_int32 ret;
    const unsigned char input[4] = {1, 2, 3, 4};
    unsigned char value[4] = {0};
    ret = cosc_write_midi(buffer, 3, input);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_midi(buffer, 3, value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_midi(buffer, 3, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

//
// 64 bit types.
//

#ifndef COSC_NOINT64

static void test_uint64(void **state)
{
    cosc_int32 ret;
    cosc_uint64 value = 0;
    ret = cosc_write_uint64(buffer, sizeof(buffer), 0x8765432187654321ULL);
    assert_int_equal(ret, 8);
    ret = cosc_read_uint64(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 8);
    assert_int_equal(value, 0x8765432187654321ULL);
}

static void test_uint64_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_uint64(NULL, 0, 0x8765432187654321ULL);
    assert_int_equal(ret, 8);
    ret = cosc_read_uint64(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 8);
}

static void test_uint64_overrun(void **state)
{
    cosc_int32 ret;
    cosc_uint64 value = 0;
    ret = cosc_write_uint64(buffer, 7, 0x1234567812345678LL);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_uint64(buffer, 7, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_uint64(buffer, 7, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

static void test_int64(void **state)
{
    cosc_int32 ret;
    cosc_int64 value = 0;
    ret = cosc_write_int64(buffer, sizeof(buffer), 0x1234567812345678LL);
    assert_int_equal(ret, 8);
    ret = cosc_read_int64(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 8);
    assert_int_equal(value, 0x1234567812345678LL);
}

static void test_int64_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_int64(NULL, 0, 0x1234567812345678LL);
    assert_int_equal(ret, 8);
    ret = cosc_read_int64(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 8);
}

static void test_int64_overrun(void **state)
{
    cosc_int32 ret;
    cosc_int64 value = 0;
    ret = cosc_write_int64(buffer, 7, 0x1234567812345678LL);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_int64(buffer, 7, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_int64(buffer, 7, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#else /* !COSC_NOINT64 */

static void test_uint64(void **state)
{
    cosc_int32 ret;
    cosc_uint64 input = COSC_64BITS_INIT(0x87654321, 0x87654321);
    cosc_uint64 value = COSC_64BITS_INIT(0, 0);
    ret = cosc_write_uint64(buffer, sizeof(buffer), input);
    assert_int_equal(ret, 8);
    ret = cosc_read_uint64(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 8);
    assert_int_equal(COSC_64BITS_HI(&value), 0x87654321);
    assert_int_equal(COSC_64BITS_LO(&value), 0x87654321);
}

static void test_uint64_null(void **state)
{
    cosc_int32 ret;
    cosc_uint64 input = COSC_64BITS_INIT(0x87654321, 0x87654321);
    ret = cosc_write_uint64(NULL, 0, input);
    assert_int_equal(ret, 8);
    ret = cosc_read_uint64(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 8);
}

static void test_uint64_overrun(void **state)
{
    cosc_int32 ret;
    cosc_uint64 input = COSC_64BITS_INIT(0x87654321, 0x87654321);
    cosc_uint64 value = COSC_64BITS_INIT(0, 0);
    ret = cosc_write_uint64(buffer, 7, input);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_uint64(buffer, 7, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_uint64(buffer, 7, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

static void test_int64(void **state)
{
    cosc_int32 ret;
    cosc_uint64 input = COSC_64BITS_INIT(0x12345678, 0x12345678);
    cosc_int64 value = COSC_64BITS_INIT(0, 0);
    ret = cosc_write_int64(buffer, sizeof(buffer), input);
    assert_int_equal(ret, 8);
    ret = cosc_read_int64(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 8);
    assert_int_equal(COSC_64BITS_HI(&value), 0x12345678);
    assert_int_equal(COSC_64BITS_LO(&value), 0x12345678);
}

static void test_int64_null(void **state)
{
    cosc_int32 ret;
    cosc_uint64 input = COSC_64BITS_INIT(0x12345678, 0x12345678);
    ret = cosc_write_int64(NULL, 0, input);
    assert_int_equal(ret, 8);
    ret = cosc_read_int64(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 8);
}

static void test_int64_overrun(void **state)
{
    cosc_int32 ret;
    cosc_uint64 input = COSC_64BITS_INIT(0x87654321, 0x87654321);
    cosc_int64 value = COSC_64BITS_INIT(0, 0);
    ret = cosc_write_int64(buffer, 7, input);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_int64(buffer, 7, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_int64(buffer, 7, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#endif /* !COSC_NOINT64 */

#ifndef COSC_NOFLOAT64

static void test_float64(void **state)
{
    cosc_int32 ret;
    cosc_float64 value = 0;
    ret = cosc_write_float64(buffer, sizeof(buffer), 1234.5678);
    assert_int_equal(ret, 8);
    ret = cosc_read_float64(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 8);
    assert_float_equal(value, 1234.5678, 0.00001);
}

static void test_float64_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_float64(NULL, 0, 1234.5678);
    assert_int_equal(ret, 8);
    ret = cosc_read_float64(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 8);
}

static void test_float64_overrun(void **state)
{
    cosc_int32 ret;
    cosc_float64 value = 0;
    ret = cosc_write_float64(buffer, 7, 1234.5678);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float64(buffer, 7, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float64(buffer, 7, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#else /* !COSC_NOFLOAT64 */

static void test_float64(void **state)
{
    cosc_int32 ret;
    cosc_float64 value = COSC_64BITS_INIT(0, 0);
    cosc_float64 input = COSC_64BITS_INIT(0x1234, 0x5678);
    ret = cosc_write_float64(buffer, sizeof(buffer), input);
    assert_int_equal(ret, 8);
    ret = cosc_read_float64(buffer, sizeof(buffer), &value);
    assert_int_equal(ret, 8);
    assert_int_equal(COSC_64BITS_HI(&value), 0x1234);
    assert_int_equal(COSC_64BITS_LO(&value), 0x5678);
}

static void test_float64_null(void **state)
{
    cosc_int32 ret;
    cosc_float64 input = COSC_64BITS_INIT(0x1234, 0x5678);
    ret = cosc_write_float64(NULL, 0, input);
    assert_int_equal(ret, 8);
    ret = cosc_read_float64(buffer, sizeof(buffer), NULL);
    assert_int_equal(ret, 8);
}

static void test_float64_overrun(void **state)
{
    cosc_int32 ret;
    cosc_float64 value = COSC_64BITS_INIT(0, 0);
    cosc_float64 input = COSC_64BITS_INIT(0x1234, 0x5678);
    ret = cosc_write_float64(buffer, 7, input);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float64(buffer, 7, &value);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_float64(buffer, 7, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

#endif /* COSC_NOFLOAT64 */

static void test_string(void **state)
{
    cosc_int32 ret;
    cosc_int32 len = -1;
    ret = cosc_write_string(buffer, sizeof(buffer), "", 1024, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 4);
    assert_int_equal(len, 0);
    ret = cosc_write_string(buffer, sizeof(buffer), "a", 1024, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 4);
    assert_int_equal(len, 1);
    ret = cosc_write_string(buffer, sizeof(buffer), "ab", 1024, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 4);
    assert_int_equal(len, 2);
    ret = cosc_write_string(buffer, sizeof(buffer), "abc", 1024, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 4);
    assert_int_equal(len, 3);
    ret = cosc_write_string(buffer, sizeof(buffer), "abcd", 1024, 0);
    assert_int_equal(ret, 8);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 8);
    assert_int_equal(len, 4);
    ret = cosc_write_string(buffer, sizeof(buffer), "abcd", 2, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 4);
    assert_int_equal(len, 2);
}

static void test_string_null(void **state)
{
    cosc_int32 ret;
    cosc_int32 len = -1;
    ret = cosc_write_string(buffer, sizeof(buffer), "abcd", 1024, 0);
    assert_int_equal(ret, 8);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, NULL);
    assert_int_equal(ret, 8);
    // NULL is only valid with a length <= 0.
    ret = cosc_write_string(buffer, sizeof(buffer), NULL, 0, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_string(buffer, sizeof(buffer), 0, 0, &len);
    assert_int_equal(ret, 4);
    assert_int_equal(len, 0);
}

static void test_string_overrun(void **state)
{
    cosc_int32 ret;
    cosc_int32 len = -1;
    ret = cosc_write_string(buffer, 7, "abcd", 1024, 0);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_string(buffer, 7, 0, 0, &len);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_string(buffer, 7, 0, 0, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

static void test_blob(void **state)
{
    cosc_int32 ret;
    cosc_int32 psize = -1;
    const unsigned char input[4] = {1, 2, 3, 4};
    const void *output = "BLEH";
    ret = cosc_write_blob(buffer, sizeof(buffer), input, 0);
    assert_int_equal(ret, 4);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, 4);
    assert_int_equal(psize, 0);
    assert_null(output);
    ret = cosc_write_blob(buffer, sizeof(buffer), input, 1);
    assert_int_equal(ret, 8);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, 8);
    assert_int_equal(psize, 1);
    assert_non_null(output);
    assert_memory_equal(output, input, 1);
    ret = cosc_write_blob(buffer, sizeof(buffer), input, 2);
    assert_int_equal(ret, 8);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, 8);
    assert_int_equal(psize, 2);
    assert_non_null(output);
    assert_memory_equal(output, input, 2);
    ret = cosc_write_blob(buffer, sizeof(buffer), input, 3);
    assert_int_equal(ret, 8);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, 8);
    assert_int_equal(psize, 3);
    assert_non_null(output);
    assert_memory_equal(output, input, 3);
    ret = cosc_write_blob(buffer, sizeof(buffer), input, 4);
    assert_int_equal(ret, 8);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, 8);
    assert_int_equal(psize, 4);
    assert_non_null(output);
    assert_memory_equal(output, input, 4);
}

static void test_blob_null(void **state)
{
    cosc_int32 ret;
    cosc_int32 psize = -1;
    const void *output = NULL;
    ret = cosc_write_blob(buffer, sizeof(buffer), NULL, 1);
    assert_int_equal(ret, 8);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, 8);
    assert_int_equal(psize, 1);
    assert_non_null(output);
    assert_int_equal(((const char *)buffer)[4], 0);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, NULL, NULL);
    assert_int_equal(ret, 8);
}

static void test_blob_overrun(void **state)
{
    cosc_int32 ret;
    cosc_int32 psize = -1;
    const unsigned char input[4] = {1, 2, 3, 4};
    const void *output = "BLEH";
    cosc_write_int32(buffer, 4, 4);
    ret = cosc_write_blob(buffer, 7, input, 4);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_blob(buffer, 7, 0, 0, &output, &psize);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_write_blob(buffer, 7, NULL, 4);
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_blob(buffer, 7, 0, 0, NULL, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
    cosc_write_int32(buffer, 4, 2048);
    ret = cosc_read_blob(buffer, 1024, 0, 0, NULL, NULL);
    assert_int_equal(ret, COSC_EOVERRUN);
}

static void test_blob_psize(void **state)
{
    cosc_int32 ret;
    cosc_int32 psize = -1;
    const void *output = "BLEH";
    cosc_write_int32(buffer, 4, -1);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, COSC_EPSIZE);
    cosc_write_int32(buffer, 4, COSC_SIZE_MAX);
    ret = cosc_read_blob(buffer, sizeof(buffer), 0, 0, &output, &psize);
    assert_int_equal(ret, COSC_ESIZEMAX);
}

#if !defined(COSC_NOWRITER) && !defined(COSC_NOREADER)
static void write_bundle_message(struct cosc_serial *writer, const char *address)
{
    assert_int_equal(cosc_writer_start_message(writer, address, 2, ",", 1), 12);
    assert_int_equal(cosc_writer_end_message(writer), 0);
}

static void read_bundle_message(struct cosc_serial *reader, const char *expected)
{
    const char *address;
    assert_int_equal(cosc_reader_start_message(reader, &address, NULL, NULL, NULL), 12);
    assert_string_equal(address, expected);
    assert_int_equal(cosc_reader_end_message(reader, 0), 0);
}

static void check_bundle_header(struct cosc_serial *reader, cosc_uint64 expected,
                                cosc_int32 size)
{
    cosc_int32 offset = cosc_serial_get_size(reader), psize;
    cosc_uint64 tag;
    cosc_int32 header = size ? 20 : 16;
    assert_int_equal(cosc_reader_peek_bundle(reader, &tag, &psize), header);
    assert_int_equal(cosc_serial_get_size(reader), offset);
    assert_int_equal(psize, size);
    assert_memory_equal(&tag, &expected, sizeof(tag));
    assert_int_equal(cosc_reader_start_bundle(reader, &tag), header);
    assert_memory_equal(&tag, &expected, sizeof(tag));
}

static void test_nested_bundles(void **state)
{
    struct cosc_serial serial;
    struct cosc_level levels[4];
#ifdef COSC_NOINT64
    const cosc_uint64 tags[] = {
        COSC_64BITS_INIT(1, 0), COSC_64BITS_INIT(2, 0), COSC_64BITS_INIT(3, 0)
    };
#else
    const cosc_uint64 tags[] = {1ULL << 32, 2ULL << 32, 3ULL << 32};
#endif
    for (int prefix = 0; prefix <= 1; prefix++)
    {
        cosc_int32 size = prefix ? 108 : 104;
        cosc_uint32 flags = prefix ? COSC_SERIAL_PSIZE : 0;
        cosc_writer_setup(&serial, buffer, size, levels, 4, flags);
        assert_int_equal(cosc_writer_start_bundle(&serial, tags[0]), prefix ? 20 : 16);
        write_bundle_message(&serial, "/1");
        assert_int_equal(cosc_writer_start_bundle(&serial, tags[1]), 20);
        write_bundle_message(&serial, "/2");
        assert_int_equal(cosc_writer_start_bundle(&serial, tags[2]), 20);
        write_bundle_message(&serial, "/3");
        assert_int_equal(cosc_writer_end_bundle(&serial), 0);
        assert_int_equal(cosc_writer_end_bundle(&serial), 0);
        write_bundle_message(&serial, "/4");
        assert_int_equal(cosc_writer_end_bundle(&serial), 0);
        assert_int_equal(cosc_serial_get_size(&serial), size);

        cosc_reader_setup(&serial, buffer, size, levels, 4, flags);
        check_bundle_header(&serial, tags[0], prefix ? 104 : 0);
        read_bundle_message(&serial, "/1");
        check_bundle_header(&serial, tags[1], 60);
        read_bundle_message(&serial, "/2");
        check_bundle_header(&serial, tags[2], 28);
        read_bundle_message(&serial, "/3");
        assert_int_equal(cosc_reader_end_bundle(&serial), 0);
        assert_int_equal(cosc_reader_end_bundle(&serial), 0);
        read_bundle_message(&serial, "/4");
        assert_int_equal(cosc_reader_end_bundle(&serial), 0);
        assert_int_equal(cosc_serial_get_size(&serial), size);

        // Skipping the middle bundle must leave its sibling readable.
        cosc_reader_setup(&serial, buffer, size, levels, 4, flags);
        check_bundle_header(&serial, tags[0], prefix ? 104 : 0);
        read_bundle_message(&serial, "/1");
        check_bundle_header(&serial, tags[1], 60);
        assert_int_equal(cosc_reader_end_bundle(&serial), 44);
        read_bundle_message(&serial, "/4");
        assert_int_equal(cosc_reader_end_bundle(&serial), 0);
    }
}

static void test_nested_bundle_limits(void **state)
{
    struct cosc_serial serial;
    struct cosc_level levels[2];
    cosc_uint64 tag = COSC_INT64_INIT_ZERO;
    cosc_writer_setup(&serial, buffer, 35, levels, 2, 0);
    assert_int_equal(cosc_writer_start_bundle(&serial, tag), 16);
    assert_int_equal(cosc_writer_start_bundle(&serial, tag), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_size(&serial), 16);

    cosc_writer_setup(&serial, buffer, 36, levels, 2, 0);
    assert_int_equal(cosc_writer_start_bundle(&serial, tag), 16);
    assert_int_equal(cosc_writer_start_bundle(&serial, tag), 20);
    assert_int_equal(cosc_writer_start_bundle(&serial, tag), COSC_ELEVELMAX);
    assert_int_equal(cosc_writer_end_bundle(&serial), 0);
    assert_int_equal(cosc_writer_end_bundle(&serial), 0);

    cosc_reader_setup(&serial, buffer, 36, levels, 1, 0);
    assert_int_equal(cosc_reader_start_bundle(&serial, NULL), 16);
    assert_int_equal(cosc_reader_peek_bundle(&serial, NULL, NULL), 20);
    assert_int_equal(cosc_reader_start_bundle(&serial, NULL), COSC_ELEVELMAX);
    assert_int_equal(cosc_serial_get_size(&serial), 16);

    cosc_reader_setup(&serial, buffer, 36, levels, 2, 0);
    check_bundle_header(&serial, tag, 0);
    check_bundle_header(&serial, tag, 16);
    assert_int_equal(cosc_reader_end_bundle(&serial), 0);
    assert_int_equal(cosc_reader_end_bundle(&serial), 0);

    // The inner size prefix claims four bytes beyond the enclosing bundle.
    assert_int_equal(cosc_write_int32(buffer + 16, 4, 20), 4);
    cosc_reader_setup(&serial, buffer, 36, levels, 2, 0);
    assert_int_equal(cosc_reader_start_bundle(&serial, NULL), 16);
    assert_int_equal(cosc_reader_peek_bundle(&serial, NULL, NULL), COSC_EOVERRUN);
    assert_int_equal(cosc_reader_start_bundle(&serial, NULL), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_size(&serial), 16);
}
#endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup(test_uint32, func_setup),
        cmocka_unit_test_setup(test_uint32_null, func_setup),
        cmocka_unit_test_setup(test_uint32_overrun, func_setup),
        cmocka_unit_test_setup(test_int32, func_setup),
        cmocka_unit_test_setup(test_int32_null, func_setup),
        cmocka_unit_test_setup(test_int32_overrun, func_setup),
        cmocka_unit_test_setup(test_float32, func_setup),
        cmocka_unit_test_setup(test_float32_null, func_setup),
        cmocka_unit_test_setup(test_float32_overrun, func_setup),
        cmocka_unit_test_setup(test_char, func_setup),
#if !defined(COSC_NOWRITER) && !defined(COSC_NOREADER)
        cmocka_unit_test_setup(test_char_serial, func_setup),
        cmocka_unit_test_setup(test_nested_bundles, func_setup),
        cmocka_unit_test_setup(test_nested_bundle_limits, func_setup),
#endif
        cmocka_unit_test_setup(test_char_null, func_setup),
        cmocka_unit_test_setup(test_char_overrun, func_setup),
        cmocka_unit_test_setup(test_midi, func_setup),
        cmocka_unit_test_setup(test_midi_null, func_setup),
        cmocka_unit_test_setup(test_midi_overrun, func_setup),
        
        cmocka_unit_test_setup(test_uint64, func_setup),
        cmocka_unit_test_setup(test_uint64_null, func_setup),
        cmocka_unit_test_setup(test_uint64_overrun, func_setup),
        cmocka_unit_test_setup(test_int64, func_setup),
        cmocka_unit_test_setup(test_int64_null, func_setup),
        cmocka_unit_test_setup(test_int64_overrun, func_setup),
        cmocka_unit_test_setup(test_float64, func_setup),
        cmocka_unit_test_setup(test_float64_null, func_setup),
        cmocka_unit_test_setup(test_float64_overrun, func_setup),

        cmocka_unit_test_setup(test_string, func_setup),
        cmocka_unit_test_setup(test_string_null, func_setup),
        cmocka_unit_test_setup(test_string_overrun, func_setup),
        cmocka_unit_test_setup(test_blob, func_setup),
        cmocka_unit_test_setup(test_blob_null, func_setup),
        cmocka_unit_test_setup(test_blob_overrun, func_setup),
        cmocka_unit_test_setup(test_blob_psize, func_setup),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
