#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

#ifndef COSC_NOTIMETAG

static void test_timetag_to_time(void **state)
{
    cosc_uint64 timetag;
    cosc_uint32 seconds, nanos = 0xffffffff;
#ifdef COSC_NOINT64

    COSC_64BITS_SET(&timetag, 0x12345678, 0);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 0);
    timetag = cosc_time_to_timetag(seconds, nanos);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0x12345678);
    assert_int_equal(COSC_64BITS_LO(&timetag), 0);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 0);

    COSC_64BITS_SET(&timetag, 0x12345678, 0x80000000);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 500000000);
    timetag = cosc_time_to_timetag(seconds, nanos);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0x12345678);
    assert_int_equal(COSC_64BITS_LO(&timetag), 0x80000000);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 500000000);

    COSC_64BITS_SET(&timetag, 0xffffffff, 0xfffffffc);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0xffffffff);
    assert_int_equal(nanos, 999999999);
    timetag = cosc_time_to_timetag(seconds, nanos);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0xffffffff);
    assert_int_equal(COSC_64BITS_LO(&timetag), 0xfffffffc);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0xffffffff);
    assert_int_equal(nanos, 999999999);

    for (cosc_uint32 i = 0; i < 9999; i++)
    {
        cosc_uint32 tmp = i * 100000;
        timetag = cosc_time_to_timetag(0, tmp);
        cosc_timetag_to_time(timetag, &nanos);
        assert_int_equal(nanos, tmp);
    }
#else

    timetag = 0x1234567800000000ULL;
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 0);
    timetag = cosc_time_to_timetag(seconds, nanos);
    assert_int_equal(timetag, 0x1234567800000000ULL);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 0);

    timetag = 0x1234567880000000ULL;
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 500000000);
    timetag = cosc_time_to_timetag(seconds, nanos);
    assert_int_equal(timetag, 0x1234567880000000ULL);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0x12345678);
    assert_int_equal(nanos, 500000000);

    timetag = 0xfffffffffffffffcULL;
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0xffffffff);
    assert_int_equal(nanos, 999999999);
    timetag = cosc_time_to_timetag(seconds, nanos);
    assert_int_equal(timetag, 0xfffffffffffffffcULL);
    seconds = cosc_timetag_to_time(timetag, &nanos);
    assert_int_equal(seconds, 0xffffffff);
    assert_int_equal(nanos, 999999999);

    for (cosc_uint32 i = 0; i < 9999; i++)
    {
        cosc_uint32 tmp = i * 100000;
        timetag = cosc_time_to_timetag(0, tmp);
        cosc_timetag_to_time(timetag, &nanos);
        assert_int_equal(nanos, tmp);
    }
#endif
}

static void test_timetag_rounding(void **state)
{
    static const struct {
        cosc_uint32 seconds, fraction;
        cosc_uint32 expected_seconds, expected_nanos;
    } cases[] = {
        {10, 2, 10, 0},
        {10, 3, 10, 1},
        /* 2^-10 seconds is exactly 976562.5 nanoseconds. */
        {10, 0x003fffff, 10, 976562},
        {10, 0x00400000, 10, 976563},
        {10, 0x00400001, 10, 976563},
        {10, 0xfffffffd, 10, 999999999},
        {10, 0xfffffffe, 11, 0},
        {10, 0xffffffff, 11, 0},
        {0xffffffff, 0xffffffff, 0, 0},
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++)
    {
#ifdef COSC_NOINT64
        cosc_uint64 tag = COSC_64BITS_INIT(cases[i].seconds, cases[i].fraction);
#else
        cosc_uint64 tag = ((cosc_uint64)cases[i].seconds << 32) | cases[i].fraction;
#endif
        cosc_uint32 nanos;
        assert_int_equal(cosc_timetag_to_time(tag, &nanos), cases[i].expected_seconds);
        assert_int_equal(nanos, cases[i].expected_nanos);
        assert_int_equal(cosc_timetag_to_time(tag, NULL), cases[i].expected_seconds);
    }
}

static void test_time_to_timetag(void **state)
{
    cosc_uint64 timetag;
#ifndef COSC_NOINT64
    timetag = cosc_time_to_timetag(0, 0);
    assert_int_equal(timetag, 0);
    timetag = cosc_time_to_timetag(10, 500000000);
    assert_int_equal(timetag, 0x0000000a80000000ULL);
    timetag = cosc_time_to_timetag(15, 999999999);
    assert_int_equal(timetag, 0x0000000ffffffffcULL);
    timetag = cosc_time_to_timetag(0, 5);
    assert_int_equal(timetag, 21);
#else
    timetag = cosc_time_to_timetag(0, 0);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0);
    assert_int_equal(COSC_64BITS_LO(&timetag), 0);
    timetag = cosc_time_to_timetag(10, 500000000);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0xa);
    assert_int_equal(COSC_64BITS_LO(&timetag), 0x80000000);
    timetag = cosc_time_to_timetag(15, 999999999);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0xf);
    assert_int_equal(COSC_64BITS_LO(&timetag), 0xfffffffcULL);
    timetag = cosc_time_to_timetag(0, 5);
    assert_int_equal(COSC_64BITS_HI(&timetag), 0);
    assert_int_equal(COSC_64BITS_LO(&timetag), 21);
#endif
}

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_timetag_to_time),
        cmocka_unit_test(test_timetag_rounding),
        cmocka_unit_test(test_time_to_timetag),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}

#else /* !COSC_NOREADER && ! COSC_NOSWAP */
#include <stdio.h>
int main(void)
{
    printf("Built without timetag support, skipping test.\n");
    return 0;
}
#endif
