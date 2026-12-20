#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

// FIXME: maybe check that the read values are actually correct.

#if !defined(COSC_NOREADER) && !defined(COSC_NOSWAP)

static struct cosc_serial reader;
static struct cosc_level levels[4];
static const cosc_int32 level_max = 4;


static const unsigned char empty_bundle_noprefix[16] = {
    '#',  'b',  'u',  'n',  'd',  'l',  'e', 0x00,
    0x00, 0x00, 0x00, 0x00, 0x12,  '4',  'V',  'x',
};

static const unsigned char empty_bundle_prefix[40] = {
    0x00, 0x00, 0x00, 0x10,  '#',  'b',  'u',  'n',
    'd',  'l',  'e', 0x00, 0x00, 0x00, 0x00, 0x00,
    0x12,  '4',  'V',  'x', 0x00, 0x00, 0x00, 0x10,
    '#',  'b',  'u',  'n',  'd',  'l',  'e', 0x00,
    0x00, 0x00, 0x00, 0x00, 0x12,  '4',  'V',  'x',
};

static const unsigned char empty_message_noprefix[8] = {
    'a',  'b',  'c', 0x00,  ',', 0x00, 0x00, 0x00,
};

static const unsigned char empty_message_prefix[24] = {
    0x00, 0x00, 0x00, 0x08,  'a',  'b',  'c', 0x00,
     ',', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
     'a',  'b',  'c', 0x00,  ',', 0x00, 0x00, 0x00,
};

static const unsigned char bundle_empty_messages_noprefix[64] = {
     '#',  'b',  'u',  'n',  'd',  'l',  'e', 0x00,
    0x00, 0x00, 0x00, 0x00, 0x12,  '4',  'V',  'x',
    0x00, 0x00, 0x00, 0x08,  'a',  'b',  'c', 0x00,
     ',', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
     'a',  'b',  'c', 0x00,  ',', 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x08,  'a',  'b',  'c', 0x00,
     ',', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
     'a',  'b',  'c', 0x00,  ',', 0x00, 0x00, 0x00,
};

static const unsigned char message_noarray[88] = {
    0x00, 0x00, 0x00,  'T',  'a',  'b',  'c', 0x00,
     ',',  'i',  'f',  's',  'b',  'h',  't',  'd',
     'S',  'c',  'r',  'm',  'T',  'F',  'N',  'I',
    0x00, 0x00, 0x00, 0x00, 0x87,  'e',  'C',  '!',
     'A',  'E',  'p', 0xa4,  'a',  'b',  'c', 0x00,
    0x00, 0x00, 0x00, 0x04,  'a',  'b',  'c', 0x00,
    0x12,  '4',  'V',  'x', 0x12,  '4',  'V',  'x',
    0x87,  'e',  'C',  '!', 0x87,  'e',  'C',  '!',
    '@', 0x93,  'J',  'E',  'm',  '\\', 0xfa, 0xad,
     'a',  'b',  'c', 0x00, 0x00, 0x00, 0x00,  'c',
    0x87,  'e',  'C',  '!', 0x01, 0x02, 0x03, 0x04,
};

#ifndef COSC_NOARRAY
// FIXME: what is the garbage at the end??
static const unsigned char message_array[152] = {
    0x00, 0x00, 0x00, 0x94, 'a', 'b', 'c', 0x00,
     ',', 'i', '[', 'f', 'f', 'f', ']', 0x00,
    0x00, 0x00, 0x00, 0x0a, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, '?', 0x80, 0x00, 0x00,
     '?', 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

static const unsigned char message_empty_array_extra[16] = {
    0x00, 0x00, 0x00, 0x0c, 'a', 0x00, 0x00, 0x00,
    ',', '[', ']', 0x00, 0x00, 0x00, 0x00, 0x00,
};

static const unsigned char message_zero_size_array_extra[20] = {
    0x00, 0x00, 0x00, 0x10, 'a', 0x00, 0x00, 0x00,
    ',', '[', 'T', 'N', 'F', 'I', ']', 0x00,
    0x00, 0x00, 0x00, 0x00,
};

static const unsigned char message_zero_size_then_value_array[24] = {
    0x00, 0x00, 0x00, 0x14, 'a', 0x00, 0x00, 0x00,
    ',', '[', 'T', 'f', ']', 0x00, 0x00, 0x00,
    0x3f, 0x80, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};

static const unsigned char message_unmatched_array_end_extra[16] = {
    0x00, 0x00, 0x00, 0x0c, 'a', 0x00, 0x00, 0x00,
    ',', ']', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
#endif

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
    cosc_uint64 timetag = 0;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0);
#endif
    cosc_reader_setup(&reader, empty_bundle_noprefix, sizeof(empty_bundle_noprefix), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_bundle(&reader, &timetag), 16);
#ifndef COSC_NOINT64
    assert_int_equal(timetag, 0x12345678);
#else
    assert_int_equal(COSC_64BITS_LO(&timetag), 0x12345678);
#endif
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 16);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), COSC_EPSIZEFLAG);
}

static void test_empty_bundle_prefix(void **state)
{
#ifndef COSC_NOINT64
    cosc_uint64 timetag = 0;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0);
#endif
    cosc_reader_setup(&reader, empty_bundle_prefix, sizeof(empty_bundle_prefix), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_bundle(&reader, &timetag), 20);
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 20);
    assert_int_equal(cosc_reader_start_bundle(&reader, &timetag), 20);
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 40);
}

static void test_empty_message_noprefix(void **state)
{
    const char *address = "", *typetag = "";
    cosc_int32 address_n = 0, typetag_n = 0;
    cosc_reader_setup(&reader, empty_message_noprefix, sizeof(empty_message_noprefix), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), 8);
    assert_string_equal(address, "abc");
    assert_int_equal(address_n, 3);
    assert_string_equal(typetag, ",");
    assert_int_equal(typetag_n, 1);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 8);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), COSC_EPSIZEFLAG);
}

static void test_empty_message_prefix(void **state)
{
    const char *address = "", *typetag = "";
    cosc_int32 address_n = 0, typetag_n = 0;
    cosc_reader_setup(&reader, empty_message_prefix, sizeof(empty_message_prefix), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), 12);
    assert_string_equal(address, "abc");
    assert_int_equal(address_n, 3);
    assert_string_equal(typetag, ",");
    assert_int_equal(typetag_n, 1);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 12);
    address = ""; typetag = ""; address_n = 0; typetag_n = 0;
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), 12);
    assert_string_equal(address, "abc");
    assert_int_equal(address_n, 3);
    assert_string_equal(typetag, ",");
    assert_int_equal(typetag_n, 1);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 24);
}

static void test_blob_payload_limit(void **state)
{
    unsigned char packet[] = {
        '/', 'a', 0, 0, ',', 'b', 'i', 0,
        0, 0, 0, 0, 'a', 0, 0, 0,
        0, 0, 0, 42,
    };
    for (cosc_int32 size = 1; size <= 4; size++)
    {
        cosc_int32 length, value;
        char data[4];
        packet[11] = (unsigned char)size;
        cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
        assert_int_equal(cosc_reader_start_message(&reader, NULL, NULL, NULL, NULL), 8);
        assert_int_equal(cosc_reader_start_blob(&reader, &length), 4);
        assert_int_equal(length, size);
        if (size < 4)
        {
            assert_int_equal(cosc_reader_bytes(&reader, data, 4), COSC_EOVERRUN);
            assert_int_equal(cosc_reader_int32(&reader, &value), COSC_EOVERRUN);
            assert_int_equal(cosc_serial_get_size(&reader), 12);
        }
        assert_int_equal(cosc_reader_bytes(&reader, data, size), size);
        assert_memory_equal(data, packet + 12, size);
        assert_int_equal(cosc_reader_bytes(&reader, NULL, 1), COSC_EOVERRUN);
        assert_int_equal(cosc_reader_end_blob(&reader), 4 - size);
        assert_int_equal(cosc_reader_int32(&reader, &value), 4);
        assert_int_equal(value, 42);
        assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
        assert_int_equal(cosc_serial_get_size(&reader), sizeof(packet));
    }
}

static void test_blob_unfinished(void **state)
{
    static const unsigned char packet[] = {
        '/', 'a', 0, 0, ',', 'b', 0, 0,
        0, 0, 0, 2, 'a', 'b', 0, 0,
    };
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, NULL, NULL, NULL, NULL), 8);
    assert_int_equal(cosc_reader_start_blob(&reader, NULL), 4);
    assert_int_equal(cosc_reader_bytes(&reader, NULL, 1), 1);
    assert_int_equal(cosc_reader_end_blob(&reader), 3);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    assert_int_equal(cosc_serial_get_size(&reader), sizeof(packet));

    // The full payload is present, but the last padding byte is missing.
    cosc_reader_setup(&reader, packet, sizeof(packet) - 1, levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, NULL, NULL, NULL, NULL), 8);
    assert_int_equal(cosc_reader_start_blob(&reader, NULL), COSC_EOVERRUN);
}

static void test_bundled_message_final_blob(void **state)
{
    static const unsigned char packet[] = {
        '#', 'b', 'u', 'n', 'd', 'l', 'e', 0,
        0, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 20, '/', 'a', 0, 0,
        ',', 'i', 'b', 0, 0, 0, 0, 42,
        0, 0, 0, 4, 'd', 'a', 't', 'a',
    };
    cosc_int32 value, size;
    char data[4];
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), 16);
    assert_int_equal(cosc_reader_start_message(&reader, NULL, NULL, NULL, NULL), 12);
    assert_int_equal(cosc_reader_int32(&reader, &value), 4);
    assert_int_equal(value, 42);
    assert_int_equal(cosc_reader_start_blob(&reader, &size), 4);
    assert_int_equal(size, 4);
    assert_int_equal(cosc_reader_bytes(&reader, data, sizeof(data)), 4);
    assert_memory_equal(data, "data", sizeof(data));
    assert_int_equal(cosc_reader_end_blob(&reader), 0);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), sizeof(packet));
}

static void test_bundle_empty_messages_noprefix(void **state)
{
#ifndef COSC_NOINT64
    cosc_uint64 timetag = 0;
#else
    cosc_uint64 timetag = COSC_64BITS_INIT(0, 0);
#endif
    const char *address = "", *typetag = "";
    cosc_int32 address_n = 0, typetag_n = 0;
    cosc_reader_setup(&reader, bundle_empty_messages_noprefix, sizeof(bundle_empty_messages_noprefix), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_bundle(&reader, &timetag), 16);
    assert_int_equal(cosc_serial_get_size(&reader), 16);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), 12);
    assert_string_equal(address, "abc");
    assert_int_equal(address_n, 3);
    assert_string_equal(typetag, ",");
    assert_int_equal(typetag_n, 1);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 16 + 12);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 16 + 24);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 16 + 36);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 16 + 48);
    assert_int_equal(cosc_reader_start_bundle(&reader, 0), COSC_EPSIZEFLAG);
}

static void test_message_noarray(void **state)
{
    const char *address = "", *typetag = "";
    cosc_int32 address_n = 0, typetag_n = 0;
    union cosc_value value;
    cosc_reader_setup(&reader, message_noarray, sizeof(message_noarray), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), 28);
    assert_int_equal(cosc_serial_get_size(&reader), 28);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'i');
    assert_int_equal(cosc_reader_int32(&reader, &value.i), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 32);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'f');
    assert_int_equal(cosc_reader_float32(&reader, &value.f), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 36);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 's');
    assert_int_equal(cosc_reader_string(&reader, 0, 0, &value.s.length), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 40);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'b');
    assert_int_equal(cosc_reader_blob(&reader, 0, 0, &value.b.b, &value.b.size), 8);
    assert_int_equal(cosc_serial_get_size(&reader), 48);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'h');
    assert_int_equal(cosc_reader_int64(&reader, &value.h), 8);
    assert_int_equal(cosc_serial_get_size(&reader), 56);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 't');
    assert_int_equal(cosc_reader_uint64(&reader, &value.t), 8);
    assert_int_equal(cosc_serial_get_size(&reader), 64);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'd');
    assert_int_equal(cosc_reader_float64(&reader, &value.d), 8);
    assert_int_equal(cosc_serial_get_size(&reader), 72);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'S');
    assert_int_equal(cosc_reader_string(&reader, 0, 0, &value.s.length), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 76);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'c');
    assert_int_equal(cosc_reader_char(&reader, &value.c), 4);
    assert_int_equal(value.c, 'c');
    assert_int_equal(cosc_serial_get_size(&reader), 80);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'r');
    assert_int_equal(cosc_reader_uint32(&reader, &value.r), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 84);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'm');
    assert_int_equal(cosc_reader_midi(&reader, value.m), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'T');
    assert_int_equal(cosc_reader_skip(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'F');
    assert_int_equal(cosc_reader_skip(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'N');
    assert_int_equal(cosc_reader_skip(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'I');
    assert_int_equal(cosc_reader_skip(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 0);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
}

#ifndef COSC_NOARRAY
static void test_message_array(void **state)
{
    const char *address = "", *typetag = "";
    cosc_int32 address_n = 0, typetag_n = 0;
    union cosc_value value;
    cosc_reader_setup(&reader, message_array, sizeof(message_array), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), 16);
    assert_int_equal(cosc_serial_get_size(&reader), 16);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 'i');
    assert_int_equal(cosc_reader_int32(&reader, &value.i), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 20);
    cosc_int32 sz = cosc_serial_get_size(&reader);
    for (int i = 0; i < 10; i++)
    {
        assert_int_equal(cosc_serial_get_msgtype(&reader), '[');
        assert_int_equal(cosc_reader_skip(&reader), 0);
        for (int j = 0; j < 3; j++)
        {
            assert_int_equal(cosc_serial_get_msgtype(&reader), 'f');
            assert_int_equal(cosc_reader_float32(&reader, &value.f), 4);
            sz += 4;
            assert_int_equal(cosc_serial_get_size(&reader), sz);
        }
        assert_int_equal(cosc_serial_get_msgtype(&reader), ']');
        assert_int_equal(cosc_reader_repeat(&reader), 0);
    }
    // The 12 zero bytes after the last member are inside the size prefix.
    assert_int_equal(cosc_reader_end_message(&reader, 1), 12);
    assert_int_equal(cosc_serial_get_size(&reader), sizeof(message_array));
}

static void test_message_end_array_edge_cases(void **state)
{
    (void) state;

    static const char trailing_type[] = "/a\0\0,[i]f\0\0";
    cosc_reader_setup(&reader, trailing_type, sizeof(trailing_type),
        levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), COSC_ETYPE);
    assert_int_equal(cosc_serial_get_size(&reader), 0);

    cosc_reader_setup(&reader, message_empty_array_extra,
        sizeof(message_empty_array_extra), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    // The extra bytes are inside the size prefix and are skipped.
    assert_int_equal(cosc_reader_end_message(&reader, 0), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 16);

    cosc_reader_setup(&reader, message_zero_size_array_extra,
        sizeof(message_zero_size_array_extra), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 16);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 4);
    assert_int_equal(cosc_serial_get_size(&reader), 20);

    cosc_reader_setup(&reader, message_zero_size_then_value_array,
        sizeof(message_zero_size_then_value_array), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 16);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 8);
    assert_int_equal(cosc_serial_get_size(&reader), 24);

    cosc_reader_setup(&reader, message_unmatched_array_end_extra,
        sizeof(message_unmatched_array_end_extra), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), COSC_ETYPE);
    assert_int_equal(cosc_serial_get_size(&reader), 0);
}
#endif

static void test_message_missing_payload(void **state)
{
    static const unsigned char missing_blob[] = {
        '/', 'a', 0, 0, ',', 'b', 0, 0,
    };
    static const unsigned char missing_second_value[] = {
        0, 0, 0, 12, '/', 'a', 0, 0, ',', 'i', 's', 0,
        0, 0, 0, 42, 0, 0, 0, 8,
    };
    for (int early = 0; early <= 1; early++)
    {
        cosc_reader_setup(&reader, missing_blob, sizeof(missing_blob),
            levels, level_max, 0);
        assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 8);
        assert_int_equal(cosc_reader_end_message(&reader, early), COSC_EOVERRUN);
        assert_int_equal(cosc_serial_get_msgtype(&reader), 'b');

        // Bytes beyond the packet boundary cannot supply the missing string.
        cosc_reader_setup(&reader, missing_second_value, sizeof(missing_second_value),
            levels, level_max, COSC_SERIAL_PSIZE);
        assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
        assert_int_equal(cosc_reader_end_message(&reader, early), COSC_EOVERRUN);
        assert_int_equal(cosc_serial_get_size(&reader), 16);
        assert_int_equal(cosc_serial_get_msgtype(&reader), 's');
    }
}

static void test_message_no_payload_required(void **state)
{
    static const unsigned char packet[] = {
        '/', 'a', 0, 0, ',', 'T', 'F', 'N', 'I', 0, 0, 0,
    };
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
}

#ifndef COSC_NOARRAY
static void test_message_array_payload_boundary(void **state)
{
    static const unsigned char packet[] = {
        '/', 'a', 0, 0, ',', '[', 'i', 'i', ']', 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 2,
    };
    // An empty array and a complete pair are valid. A partial pair is not.
    cosc_reader_setup(&reader, packet, 12, levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    cosc_reader_setup(&reader, packet, 16, levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 0), COSC_EOVERRUN);
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 8);
}
#endif

static void test_message_unfinished_noarray(void **state)
{
    cosc_reader_setup(&reader, message_noarray, sizeof(message_noarray), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 28);
    assert_int_equal(cosc_reader_end_message(&reader, 1), 60);
    assert_int_equal(cosc_serial_get_size(&reader), 88);
}

static void test_value_type_checks(void **state)
{
    static const unsigned char packet[] = {
        '/', 'a', 0, 0, ',', 'i', 0, 0, 0, 0, 0, 7,
    };
    union cosc_value value = {.i = -1};
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 8);
    // A type above 255 is not narrowed to 'i'.
    assert_int_equal(cosc_reader_value(&reader, 'i' + 256, &value), COSC_ETYPE);
#ifdef COSC_NOARRAY
    assert_int_equal(cosc_reader_value(&reader, '[', &value), COSC_ETYPE);
    assert_int_equal(cosc_reader_value(&reader, ']', &value), COSC_ETYPE);
#else
    assert_int_equal(cosc_reader_value(&reader, '[', &value), COSC_EMSGTYPE);
    assert_int_equal(cosc_reader_value(&reader, ']', &value), COSC_EMSGTYPE);
#endif
    assert_int_equal(value.i, -1);
    assert_int_equal(cosc_serial_get_size(&reader), 8);
    assert_int_equal(cosc_reader_value(&reader, 'i', &value), 4);
    assert_int_equal(value.i, 7);
}

#ifndef COSC_NOARRAY
static void test_value_array_delimiters(void **state)
{
    // Two groups of one integer each.
    static const unsigned char packet[] = {
        '/', 'a', 0, 0, ',', '[', 'i', ']', 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 2,
    };
    union cosc_value value;
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_value(&reader, ']', NULL), COSC_EMSGTYPE);
    for (int i = 1; i <= 2; i++)
    {
        assert_int_equal(cosc_serial_get_msgtype(&reader), '[');
        assert_int_equal(cosc_reader_value(&reader, '[', NULL), 0);
        assert_int_equal(cosc_serial_get_msgtype(&reader), 'i');
        assert_int_equal(cosc_reader_value(&reader, 'i', &value), 4);
        assert_int_equal(value.i, i);
        assert_int_equal(cosc_serial_get_msgtype(&reader), ']');
        // ']' moves back to '[' while bytes are left, otherwise it ends the array.
        assert_int_equal(cosc_reader_value(&reader, ']', NULL), 0);
    }
    assert_int_equal(cosc_serial_get_msgtype(&reader), 0);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    assert_int_equal(cosc_serial_get_size(&reader), sizeof(packet));

    // With no bytes left, '[' skips the whole array.
    cosc_reader_setup(&reader, packet, 12, levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_value(&reader, '[', NULL), 0);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 0);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);

    // A group without payload types ends at ']' even with bytes left.
    static const unsigned char no_payload[] = {
        '/', 'a', 0, 0, ',', '[', 'T', ']', 0, 0, 0, 0,
        0, 0, 0, 0,
    };
    cosc_reader_setup(&reader, no_payload, sizeof(no_payload), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_reader_value(&reader, '[', NULL), 0);
    assert_int_equal(cosc_reader_value(&reader, 'T', NULL), 0);
    assert_int_equal(cosc_reader_value(&reader, ']', NULL), 0);
    assert_int_equal(cosc_serial_get_msgtype(&reader), 0);
}
#endif

static void test_start_message_requires_comma(void **state)
{
    static const unsigned char packet[] = {
        '/', 'a', 0, 0, 'i', 0, 0, 0, 0, 0, 0, 7,
    };
    const char *address = NULL, *typetag = NULL;
    cosc_int32 address_n = -1, typetag_n = -1;
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, &address, &address_n, &typetag, &typetag_n), COSC_ETYPE);
    assert_null(address);
    assert_int_equal(address_n, -1);
    assert_null(typetag);
    assert_int_equal(typetag_n, -1);
    assert_int_equal(cosc_serial_get_size(&reader), 0);
    assert_int_equal(cosc_serial_get_level(&reader), -1);
}

static void test_skip_element(void **state)
{
    // A message with an unknown type, then a valid empty message.
    static const unsigned char packets[] = {
        0, 0, 0, 8, '/', 'a', 0, 0, ',', 'x', 0, 0,
        0, 0, 0, 8, '/', 'b', 0, 0, ',', 0, 0, 0,
    };
    const char *address = NULL;
    cosc_reader_setup(&reader, packets, sizeof(packets), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), COSC_ETYPE);
    assert_int_equal(cosc_serial_get_size(&reader), 0);
    assert_int_equal(cosc_reader_skip_element(&reader), 12);
    assert_int_equal(cosc_serial_get_size(&reader), 12);
    assert_int_equal(cosc_reader_start_message(&reader, &address, 0, 0, 0), 12);
    assert_string_equal(address, "/b");
    // Only whole elements can be skipped, not message contents.
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_ELEVELTYPE);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    assert_int_equal(cosc_serial_get_size(&reader), 24);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_size(&reader), 24);

    // A top-level element without the prefix flag has no size to skip by.
    cosc_reader_setup(&reader, packets, sizeof(packets), levels, level_max, 0);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EPSIZEFLAG);

    // An invalid or truncated element leaves the reader unchanged.
    static const unsigned char bad_size[] = {0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0};
    static const unsigned char negative_size[] = {0xff, 0xff, 0xff, 0xfc, 0, 0, 0, 0};
    static const unsigned char truncated[] = {0, 0, 0, 12, 0, 0, 0, 0, 0, 0, 0, 0};
    cosc_reader_setup(&reader, bad_size, sizeof(bad_size), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EPSIZE);
    assert_int_equal(cosc_serial_get_size(&reader), 0);
    cosc_reader_setup(&reader, negative_size, sizeof(negative_size), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EPSIZE);
    assert_int_equal(cosc_serial_get_size(&reader), 0);
    cosc_reader_setup(&reader, truncated, sizeof(truncated), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_size(&reader), 0);
    cosc_reader_setup(&reader, truncated, 3, levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_size(&reader), 0);

    // Inside a bundle, elements are skipped up to the bundle's end.
    static const unsigned char bundle[] = {
        0, 0, 0, 40, '#', 'b', 'u', 'n', 'd', 'l', 'e', 0,
        0, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 8, '/', 'a', 0, 0, ',', 'x', 0, 0,
        0, 0, 0, 8, '/', 'b', 0, 0, ',', 0, 0, 0,
    };
    cosc_reader_setup(&reader, bundle, sizeof(bundle), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), 20);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), COSC_ETYPE);
    assert_int_equal(cosc_reader_skip_element(&reader), 12);
    assert_int_equal(cosc_reader_skip_element(&reader), 12);
    assert_int_equal(cosc_serial_get_available(&reader), 0);
    assert_int_equal(cosc_reader_skip_element(&reader), COSC_EOVERRUN);
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_size(&reader), sizeof(bundle));
}

static void test_peek_bundle_outputs(void **state)
{
    static const unsigned char message[] = {
        0, 0, 0, 8, '/', 'a', 0, 0, ',', 0, 0, 0,
    };
    static const unsigned char two_messages[] = {
        '/', 'a', 0, 0, ',', 0, 0, 0, '/', 'b', 0, 0, ',', 0, 0, 0,
    };
    static const unsigned char bundle[] = {
        0, 0, 0, 16, '#', 'b', 'u', 'n', 'd', 'l', 'e', 0,
        0, 0, 0, 0, 0, 0, 0, 1,
    };
    cosc_int32 psize;
    cosc_uint64 timetag, untouched;
    memset(&untouched, 0xab, sizeof(untouched));
    memcpy(&timetag, &untouched, sizeof(timetag));

    // A message reports its prefix but not a timetag, and is not consumed.
    cosc_reader_setup(&reader, message, sizeof(message), levels, level_max, COSC_SERIAL_PSIZE);
    psize = -1;
    assert_int_equal(cosc_reader_peek_bundle(&reader, &timetag, &psize), COSC_ETYPE);
    assert_int_equal(psize, 8);
    assert_memory_equal(&timetag, &untouched, sizeof(timetag));
    assert_int_equal(cosc_serial_get_size(&reader), 0);

    // Fewer than four bytes give zero.
    cosc_reader_setup(&reader, message, 3, levels, level_max, COSC_SERIAL_PSIZE);
    psize = -1;
    assert_int_equal(cosc_reader_peek_bundle(&reader, &timetag, &psize), COSC_EOVERRUN);
    assert_int_equal(psize, 0);

    // An unprefixed packet gives zero.
    cosc_reader_setup(&reader, message + 4, sizeof(message) - 4, levels, level_max, 0);
    psize = -1;
    assert_int_equal(cosc_reader_peek_bundle(&reader, &timetag, &psize), COSC_ETYPE);
    assert_int_equal(psize, 0);
    assert_memory_equal(&timetag, &untouched, sizeof(timetag));

    // A bundle succeeds without advancing the reader.
    cosc_reader_setup(&reader, bundle, sizeof(bundle), levels, level_max, COSC_SERIAL_PSIZE);
    psize = -1;
    assert_int_equal(cosc_reader_peek_bundle(&reader, &timetag, &psize), 20);
    assert_int_equal(psize, 16);
    assert_memory_not_equal(&timetag, &untouched, sizeof(timetag));
    assert_int_equal(cosc_serial_get_size(&reader), 0);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), 20);

    // Reader state errors leave the outputs untouched.
    memcpy(&timetag, &untouched, sizeof(timetag));
    cosc_reader_setup(&reader, message, sizeof(message), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    psize = -1;
    assert_int_equal(cosc_reader_peek_bundle(&reader, &timetag, &psize), COSC_ELEVELTYPE);
    assert_int_equal(psize, -1);
    cosc_reader_setup(&reader, two_messages, sizeof(two_messages), levels, level_max, 0);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 8);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    assert_int_equal(cosc_reader_peek_bundle(&reader, &timetag, &psize), COSC_EPSIZEFLAG);
    assert_int_equal(psize, -1);
#ifndef COSC_NOWRITER
    unsigned char out[8];
    struct cosc_serial writer;
    cosc_writer_setup(&writer, out, sizeof(out), levels, level_max, 0);
    assert_int_equal(cosc_reader_peek_bundle(&writer, &timetag, &psize), COSC_EINVAL);
    assert_int_equal(psize, -1);
#endif
    assert_memory_equal(&timetag, &untouched, sizeof(timetag));
}

static void test_level_accessors(void **state)
{
    // A bundle with one empty message, followed by four spare bytes.
    static const unsigned char packet[] = {
        0, 0, 0, 28, '#', 'b', 'u', 'n', 'd', 'l', 'e', 0,
        0, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 8, '/', 'a', 0, 0, ',', 0, 0, 0,
        0, 0, 0, 0,
    };
    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_serial_get_level(&reader), -1);
    assert_int_equal(cosc_serial_get_available(&reader), 36);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), 20);
    assert_int_equal(cosc_serial_get_level(&reader), 0);
    assert_int_equal(cosc_serial_get_available(&reader), 12);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    assert_int_equal(cosc_serial_get_level(&reader), 1);
    assert_int_equal(cosc_serial_get_available(&reader), 0);
    assert_int_equal(cosc_reader_end_message(&reader, 0), 0);
    assert_int_equal(cosc_serial_get_level(&reader), 0);
    // The bundle is exhausted, which a peek alone would report as an overrun.
    assert_int_equal(cosc_serial_get_available(&reader), 0);
    assert_int_equal(cosc_reader_peek_bundle(&reader, NULL, NULL), COSC_EOVERRUN);
    assert_int_equal(cosc_reader_end_bundle(&reader), 0);
    assert_int_equal(cosc_serial_get_level(&reader), -1);
    assert_int_equal(cosc_serial_get_available(&reader), 4);

    // A truncated bundle is not started, so no level opens.
    cosc_reader_setup(&reader, packet, 30, levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), COSC_EOVERRUN);
    assert_int_equal(cosc_serial_get_level(&reader), -1);
    assert_int_equal(cosc_serial_get_available(&reader), 30);

    cosc_reader_setup(&reader, packet, sizeof(packet), levels, level_max, COSC_SERIAL_PSIZE);
    assert_int_equal(cosc_reader_start_bundle(&reader, NULL), 20);
    assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 12);
    cosc_serial_reset(&reader);
    assert_int_equal(cosc_serial_get_level(&reader), -1);
    assert_int_equal(cosc_serial_get_available(&reader), 36);
}

// FIXME: perhaps the message is broken?
// #ifndef COSC_NOARRAY
// static void test_message_unfinished_array(void **state)
// {
//     cosc_reader_setup(&reader, message_array, sizeof(message_array), levels, level_max, COSC_SERIAL_PSIZE);
//     assert_int_equal(cosc_reader_start_message(&reader, 0, 0, 0, 0), 16);
//     assert_int_equal(cosc_reader_end_message(&reader, 0), 120);
//     assert_int_equal(cosc_serial_get_size(&reader), 32);
// }
// #endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_empty_bundle_noprefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_empty_bundle_prefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_empty_message_noprefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_empty_message_prefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_bundle_empty_messages_noprefix, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_bundled_message_final_blob, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_blob_payload_limit, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_blob_unfinished, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_noarray, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_unfinished_noarray, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_missing_payload, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_no_payload_required, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_value_type_checks, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_start_message_requires_comma, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_skip_element, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_peek_bundle_outputs, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_level_accessors, func_setup, func_teardown),
#ifndef COSC_NOARRAY
        cmocka_unit_test_setup_teardown(test_message_array_payload_boundary, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_array, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_message_end_array_edge_cases, func_setup, func_teardown),
        cmocka_unit_test_setup_teardown(test_value_array_delimiters, func_setup, func_teardown),
        // cmocka_unit_test_setup_teardown(test_message_unfinished_array, func_setup, func_teardown),
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
    return 0;
}

#else /* !COSC_NOREADER && !COSC_NOSWAP */
#include <stdio.h>
int main(void)
{
    printf("Built without reader (or swap) support, skipping test.\n");
    return 0;
}
#endif
