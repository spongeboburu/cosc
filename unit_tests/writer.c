#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

#ifndef COSC_NOWRITER

static struct cosc_serial writer;
static unsigned char buffer[1024];
static struct cosc_level levels[4];
static const cosc_int32 level_max = 4;

void dump_buffer(
    const struct cosc_serial *writer
)
{
    cosc_int32 sz = cosc_serial_get_size(writer);
    printf("%d\n", sz);
    cosc_int32 offset = 0;
    printf("static const unsigned char bytes[%d] = {\n", sz);
    while (offset < sz)
    {
        if (writer->wbuffer[offset] == '\\')
            printf("     '\\\\'");
        else if (writer->wbuffer[offset] >= 32 && writer->wbuffer[offset] < 128)
            printf("     '%c'", (char)writer->wbuffer[offset]);
        else
            printf("    0x%02x", writer->wbuffer[offset]);
        offset++;
        for (cosc_int32 i = 1; offset < sz && i < 8; i++)
        {
            if (writer->wbuffer[offset] == '\\')
                printf(", '\\\\'");
            else if (writer->wbuffer[offset] >= 32 && writer->wbuffer[offset] < 128)
                printf(", '%c'", (char)writer->wbuffer[offset]);
            else
                printf(", 0x%02x", writer->wbuffer[offset]);
            offset++;
        }
        printf(",\n");
    }
    printf("};\n");
}

static int func_setup(void **state)
{
    return 0;
}

static int func_teardown(void **state)
{
    return 0;
}

static void test_empty_bundle_noprefix(void **state)
{
#ifndef COSC_NOINT64
    cosc_uint64 timetag = 0x12345678;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0x12345678);
#endif
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, 0);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 16);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 16);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), COSC_EPSIZEFLAG);
}

static void test_empty_bundle_prefix(void **state)
{
#ifndef COSC_NOINT64
    cosc_uint64 timetag = 0x12345678;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0x12345678);
#endif
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 20);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 20);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 40);
}

static void test_nested_message_capacity(void **state)
{
    cosc_uint64 timetag = COSC_INT64_INIT_ZERO;
    unsigned char packet[44];
    for (cosc_int32 size = 43; size <= 44; size++)
    {
        cosc_writer_setup(&writer, packet, size, levels, level_max, COSC_SERIAL_PSIZE);
        assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",", 1), 12);
        assert_int_equal(cosc_writer_end_message(&writer), 0);
        assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 20);
        cosc_int32 result = cosc_writer_start_message(&writer, "/b", 2, ",", 1);
        if (size == 43)
        {
            assert_int_equal(result, COSC_EOVERRUN);
            assert_int_equal(cosc_serial_get_size(&writer), 32);
            continue;
        }
        assert_int_equal(result, 12);
        assert_int_equal(cosc_writer_end_message(&writer), 0);
        assert_int_equal(cosc_writer_end_bundle(&writer), 0);
        assert_int_equal(cosc_serial_get_size(&writer), 44);
    }
}

static void test_empty_message_noprefix(void **state)
{
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, 0);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 8);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 8);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), COSC_EPSIZEFLAG);
}

static void test_empty_message_prefix(void **state)
{
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 12);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 24);
}

static void test_bundle_empty_messages_noprefix(void **state)
{
#ifndef COSC_NOINT64
    cosc_uint64 timetag = 0x12345678;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0x12345678);
#endif
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, 0);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 16);
    assert_int_equal(cosc_serial_get_size(&writer), 16);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 16 + 12);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 16 + 24);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 16 + 36);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 16 + 48);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 16 + 48);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), COSC_EPSIZEFLAG);
}

static void test_bundle_empty_messages_prefix(void **state)
{
#ifndef COSC_NOINT64
    cosc_uint64 timetag = 0x12345678;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0x12345678);
#endif
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 20);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20 + 12);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20 + 24);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20 + 36);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",", 4), 12);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20 + 48);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20 + 48);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 20);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 40 + 48);
}

static void test_message_noarray(void **state)
{
#ifndef COSC_NOINT64
    cosc_int64 i64 = 0x12345678;
    cosc_uint64 u64 = 0x12345678;
#else
    cosc_int64 i64 = COSC_64BITS_INIT(0, 0x12345678);
    cosc_uint64 u64 = COSC_64BITS_INIT(0, 0x12345678);
#endif
#if defined(COSC_NOFLOAT64)
    cosc_float64 f64 = COSC_64BITS_INIT(0, 1234);
#else
    cosc_float64 f64 = 0;
#endif
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",ifsbhtdScrmTFNI", 1024), 28);
    assert_int_equal(cosc_serial_get_size(&writer), 28);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'i');
    assert_int_equal(cosc_writer_int32(&writer, 0x87654321), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 32);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'f');
    assert_int_equal(cosc_writer_float32(&writer, 1234), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 36);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 's');
    assert_int_equal(cosc_writer_string(&writer, "abc", 4, 0), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 40);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'b');
    assert_int_equal(cosc_writer_blob(&writer, "abc", 4), 8);
    assert_int_equal(cosc_serial_get_size(&writer), 48);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'h');
    assert_int_equal(cosc_writer_int64(&writer, i64), 8);
    assert_int_equal(cosc_serial_get_size(&writer), 56);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 't');
    assert_int_equal(cosc_writer_uint64(&writer, u64), 8);
    assert_int_equal(cosc_serial_get_size(&writer), 64);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'd');
    assert_int_equal(cosc_writer_float64(&writer, f64), 8);
    assert_int_equal(cosc_serial_get_size(&writer), 72);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'S');
    assert_int_equal(cosc_writer_string(&writer, "abc", 4, 0), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 76);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'c');
    assert_int_equal(cosc_writer_char(&writer, 'c'), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 80);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'r');
    assert_int_equal(cosc_writer_uint32(&writer, 0x87654321), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 84);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'm');
    unsigned char midi[4] = {1, 2, 3, 4};
    assert_int_equal(cosc_writer_midi(&writer, midi), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 88);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'T');
    assert_int_equal(cosc_writer_skip(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 88);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'F');
    assert_int_equal(cosc_writer_skip(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 88);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'N');
    assert_int_equal(cosc_writer_skip(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 88);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'I');
    assert_int_equal(cosc_writer_skip(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 88);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 0);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 88);
    assert_int_equal(cosc_writer_end_message(&writer), COSC_ELEVELTYPE);
}

#ifndef COSC_NOARRAY
static void test_message_array(void **state)
{
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",[i][f]", 7), COSC_ETYPE);
    assert_int_equal(cosc_serial_get_size(&writer), 0);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",i[fff]", 1024), 16);
    assert_int_equal(cosc_serial_get_size(&writer), 16);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 'i');
    assert_int_equal(cosc_writer_int32(&writer, 10), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
    cosc_int32 sz = cosc_serial_get_size(&writer);
    for (int i = 0; i < 10; i++)
    {
        assert_int_equal(cosc_serial_get_msgtype(&writer), '[');
        assert_int_equal(cosc_writer_skip(&writer), 0);
        for (int j = 0; j < 3; j++)
        {
            assert_int_equal(cosc_serial_get_msgtype(&writer), 'f');
            assert_int_equal(cosc_writer_float32(&writer, 1.0), 4);
            sz += 4;
            assert_int_equal(cosc_serial_get_size(&writer), sz);
        }
        assert_int_equal(cosc_serial_get_msgtype(&writer), ']');
        assert_int_equal(cosc_writer_repeat(&writer), 0);
    }
    assert_int_equal(cosc_writer_end_message(&writer), 0);
}
#endif

static void test_message_unfinished_noarray(void **state)
{
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",ifsbhtdScrmTFNI", 1024), 28);
    assert_int_equal(cosc_writer_end_message(&writer), 56);
    assert_int_equal(cosc_serial_get_size(&writer), 84);
}

#ifndef COSC_NOARRAY
static void test_message_unfinished_array(void **state)
{
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",i[fff]", 1024), 16);
    assert_int_equal(cosc_writer_end_message(&writer), 4);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
}
#endif

static void test_value_type_checks(void **state)
{
    union cosc_value value = {.i = 5};
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, 0);
    // The typetag needs its leading comma.
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, "i", 1), COSC_ETYPE);
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, NULL, 0), COSC_ETYPE);
    assert_int_equal(cosc_serial_get_size(&writer), 0);
    assert_int_equal(cosc_serial_get_level(&writer), -1);
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",i", 2), 8);
    // A type above 255 is not narrowed to 'i'.
    assert_int_equal(cosc_writer_value(&writer, 'i' + 256, &value), COSC_ETYPE);
#ifdef COSC_NOARRAY
    assert_int_equal(cosc_writer_value(&writer, '[', NULL), COSC_ETYPE);
    assert_int_equal(cosc_writer_value(&writer, ']', NULL), COSC_ETYPE);
#else
    assert_int_equal(cosc_writer_value(&writer, '[', NULL), COSC_EMSGTYPE);
    assert_int_equal(cosc_writer_value(&writer, ']', NULL), COSC_EMSGTYPE);
#endif
    assert_int_equal(cosc_serial_get_size(&writer), 8);
    assert_int_equal(cosc_writer_value(&writer, 'i', &value), 4);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 12);
}

#ifndef COSC_NOARRAY
static void test_value_array_delimiters(void **state)
{
    union cosc_value value = {.i = 5};
    union cosc_value read[3];
    cosc_int32 count;
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, 0);
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",[i]", 4), 12);
    assert_int_equal(cosc_writer_value(&writer, ']', NULL), COSC_EMSGTYPE);
    for (int i = 0; i < 2; i++)
    {
        assert_int_equal(cosc_serial_get_msgtype(&writer), '[');
        assert_int_equal(cosc_writer_value(&writer, '[', NULL), 0);
        assert_int_equal(cosc_serial_get_msgtype(&writer), 'i');
        assert_int_equal(cosc_writer_value(&writer, 'i', &value), 4);
        assert_int_equal(cosc_serial_get_msgtype(&writer), ']');
        if (i == 0)
            assert_int_equal(cosc_writer_repeat(&writer), 0);
    }
    // ']' ends the array.
    assert_int_equal(cosc_writer_value(&writer, ']', NULL), 0);
    assert_int_equal(cosc_serial_get_msgtype(&writer), 0);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
    assert_int_equal(cosc_read_values(buffer + 12, 8, ",[i]", 4, read, 3, &count, 0), 8);
    assert_int_equal(count, 2);
    assert_int_equal(read[0].i, 5);
    assert_int_equal(read[1].i, 5);
}
#endif

static void test_level_accessors(void **state)
{
    cosc_uint64 timetag = COSC_INT64_INIT_ZERO;
    cosc_writer_setup(&writer, buffer, 64, levels, level_max, 0);
    assert_int_equal(cosc_serial_get_level(&writer), -1);
    assert_int_equal(cosc_serial_get_available(&writer), 64);
    assert_int_equal(cosc_writer_start_bundle(&writer, timetag), 16);
    assert_int_equal(cosc_serial_get_level(&writer), 0);
    assert_int_equal(cosc_serial_get_available(&writer), 48);
    // Inside the bundle the message gets a four-byte prefix.
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",", 1), 12);
    assert_int_equal(cosc_serial_get_level(&writer), 1);
    assert_int_equal(cosc_serial_get_available(&writer), 36);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_level(&writer), 0);
    assert_int_equal(cosc_serial_get_available(&writer), 36);
    assert_int_equal(cosc_writer_end_bundle(&writer), 0);
    assert_int_equal(cosc_serial_get_level(&writer), -1);
    assert_int_equal(cosc_serial_get_available(&writer), 36);
    cosc_serial_reset(&writer);
    assert_int_equal(cosc_serial_get_level(&writer), -1);
    assert_int_equal(cosc_serial_get_available(&writer), 64);
}

static void test_blob_exact_fit(void **state)
{
    unsigned char packet[16];
    for (cosc_int32 size = 0; size <= 4; size++)
    {
        cosc_int32 capacity = size == 0 ? 12 : 16;
        cosc_int32 stored_size;
        memset(packet, 0xff, sizeof(packet));
        cosc_writer_setup(&writer, packet, capacity, levels, level_max, 0);
        assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",b", 2), 8);
        assert_int_equal(cosc_writer_start_blob(&writer), 4);
        assert_int_equal(cosc_writer_bytes(&writer, "abcd", size), size);
        assert_int_equal(cosc_writer_end_blob(&writer), capacity - 12 - size);
        assert_int_equal(cosc_writer_end_message(&writer), 0);
        assert_int_equal(cosc_serial_get_size(&writer), capacity);
        assert_int_equal(cosc_read_int32(packet + 8, 4, &stored_size), 4);
        assert_int_equal(stored_size, size);
        assert_memory_equal(packet + 12, "abcd", size);
        for (cosc_int32 i = 12 + size; i < capacity; i++)
            assert_int_equal(packet[i], 0);
    }
}

static void test_blob_insufficient_padding(void **state)
{
    unsigned char packet[16];
    memset(packet, 0xff, sizeof(packet));
    cosc_writer_setup(&writer, packet, 15, levels, level_max, 0);
    assert_int_equal(cosc_writer_start_message(&writer, "/a", 2, ",b", 2), 8);
    assert_int_equal(cosc_writer_start_blob(&writer), 4);
    assert_int_equal(cosc_writer_bytes(&writer, "ab", 2), 2);
    assert_int_equal(cosc_writer_end_blob(&writer), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_size(&writer), 14);
    assert_int_equal(packet[14], 0xff);
    assert_int_equal(packet[15], 0xff);
}

static void test_blob_unfinished(void **state)
{
    cosc_writer_setup(&writer, buffer, sizeof(buffer), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",b", 1024), 12);
    assert_int_equal(cosc_writer_start_blob(&writer), 4);
    assert_int_equal(cosc_writer_bytes(&writer, "abcd", 4), 4);
    assert_int_equal(cosc_writer_end_blob(&writer), 0);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
    cosc_serial_reset(&writer);
    assert_int_equal(cosc_writer_start_message(&writer, "abc", 4, ",b", 1024), 12);
    assert_int_equal(cosc_writer_start_blob(&writer), 4);
    assert_int_equal(cosc_writer_bytes(&writer, "ab", 2), 2);
    assert_int_equal(cosc_writer_end_blob(&writer), 2);
    assert_int_equal(cosc_writer_end_message(&writer), 0);
    assert_int_equal(cosc_serial_get_size(&writer), 20);
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_empty_bundle_noprefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_empty_bundle_prefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_nested_message_capacity, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_empty_message_noprefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_empty_message_prefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_bundle_empty_messages_noprefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_bundle_empty_messages_prefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_noarray, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_unfinished_noarray, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_blob_exact_fit, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_blob_insufficient_padding, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_blob_unfinished, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_value_type_checks, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_level_accessors, func_setup, func_teardown),
#ifndef COSC_NOARRAY
        cmocka_unit_test_setup_teardown(test_message_array, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_unfinished_array, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_value_array_delimiters, func_setup, func_teardown),
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
    return 0;
}

#else /* !COSC_NOWRITER */
#include <stdio.h>
int main(void)
{
    printf("Built without writer support, skipping test.\n");
    return 0;
}
#endif
