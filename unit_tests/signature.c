#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>

#include <stdio.h>
#include "cosc.h"

static char buffer[1024];

static const struct cosc_message WRITE_MESSAGE =
{
    "/hello", 6,
    ",ifrcmsSbhtdTFNI", 16,
    {.write=NULL},
    0
};

static int func_setup(void **state)
{
    memset(buffer, 0, sizeof(buffer));
    return 0;
}

static void test_signature(void **state)
{
    cosc_int32 ret;
    const char *address = NULL, *typetag = NULL;
    cosc_int32 address_len = 0, typetag_len = 0;
    ret = cosc_write_signature(
        buffer, sizeof(buffer),
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        0
    );
    assert_int_equal(ret, 28);
    ret = cosc_read_signature(
        buffer, sizeof(buffer),
        &address, &address_len,
        &typetag, &typetag_len,
        NULL
    );
    assert_int_equal(ret, 28);
    assert_non_null(address);
    assert_int_equal(address_len, WRITE_MESSAGE.address_n);
    assert_string_equal(address, WRITE_MESSAGE.address);
    assert_non_null(typetag);
    assert_int_equal(typetag_len, WRITE_MESSAGE.typetag_n);
    assert_string_equal(typetag, WRITE_MESSAGE.typetag);
}

static void test_signature_null(void **state)
{
    cosc_int32 ret;
    ret = cosc_write_signature(
        NULL, 0,
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        0
    );
    assert_int_equal(ret, 28);
    ret = cosc_write_signature(
        NULL, 0,
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        -1
    );
    assert_int_equal(ret, 32);
    ret = cosc_write_signature(
        NULL, 0,
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        32
    );
    assert_int_equal(ret, 32);
    ret = cosc_read_signature(
        buffer, sizeof(buffer),
        NULL, NULL,
        NULL, NULL,
        NULL
    );
}

static void test_signature_overrun(void **state)
{
    cosc_int32 ret;
    const char *address = NULL, *typetag = NULL;
    cosc_int32 address_len = 0, typetag_len = 0;
    ret = cosc_write_signature(
        buffer, sizeof(buffer),
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        0
    );
    assert_int_equal(ret, 28);
    ret = cosc_write_signature(
        buffer, 27,
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        0
    );
    assert_int_equal(ret, COSC_EOVERRUN);
    ret = cosc_read_signature(
        buffer, 27,
        &address, &address_len,
        &typetag, &typetag_len,
        NULL
    );
}

static void test_signature_psize(void **state)
{
    cosc_int32 ret, psize = -1;
    const char *address = NULL, *typetag = NULL;
    cosc_int32 address_len = 0, typetag_len = 0;
    ret = cosc_write_signature(
        buffer, sizeof(buffer),
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        -1
    );
    assert_int_equal(ret, 32);
    ret = cosc_read_signature(
        buffer, sizeof(buffer),
        &address, &address_len,
        &typetag, &typetag_len,
        &psize
    );
    assert_int_equal(ret, 32);
    assert_int_equal(psize, 28);
    assert_non_null(address);
    assert_int_equal(address_len, WRITE_MESSAGE.address_n);
    assert_string_equal(address, WRITE_MESSAGE.address);
    assert_non_null(typetag);
    assert_int_equal(typetag_len, WRITE_MESSAGE.typetag_n);
    assert_string_equal(typetag, WRITE_MESSAGE.typetag);
}

static void test_signature_invalid_psize(void **state)
{
    cosc_int32 ret, psize = -1;
    const char *address = NULL, *typetag = NULL;
    cosc_int32 address_len = 0, typetag_len = 0;
    ret = cosc_write_signature(
        buffer, sizeof(buffer),
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        -1
    );
    assert_int_equal(ret, 32);
    ret = cosc_write_signature(
        buffer, sizeof(buffer),
        WRITE_MESSAGE.address, WRITE_MESSAGE.address_n,
        WRITE_MESSAGE.typetag, WRITE_MESSAGE.typetag_n,
        27
    );
    assert_int_equal(ret, COSC_EPSIZE);
    cosc_write_int32(buffer, 4, 27);
    ret = cosc_read_signature(
        buffer, sizeof(buffer),
        &address, &address_len,
        &typetag, &typetag_len,
        &psize
    );
    assert_int_equal(ret, COSC_EPSIZE);
}

static void test_signature_requires_comma(void **state)
{
    const char *address = NULL, *typetag = NULL;
    cosc_int32 address_n = -1, typetag_n = -1;
    assert_int_equal(cosc_write_signature(buffer, sizeof(buffer), "/a", 2, "i", 1, 0), COSC_ETYPE);
    assert_int_equal(cosc_write_signature(NULL, 0, "/a", 2, "i", 1, -1), COSC_ETYPE);
    assert_int_equal(cosc_write_signature(NULL, 0, "/a", 2, NULL, 0, 0), COSC_ETYPE);
    assert_int_equal(cosc_write_signature(NULL, 0, "/a", 2, ",", 1, 0), 8);

    memcpy(buffer, "/a\0\0i\0\0\0", 8);
    assert_int_equal(cosc_read_signature(buffer, 8, &address, &address_n, &typetag, &typetag_n, NULL), COSC_ETYPE);
    // An empty typetag string has no comma either.
    memcpy(buffer, "/a\0\0\0\0\0\0", 8);
    assert_int_equal(cosc_read_signature(buffer, 8, &address, &address_n, &typetag, &typetag_n, NULL), COSC_ETYPE);
    assert_null(address);
    assert_int_equal(address_n, -1);
    assert_null(typetag);
    assert_int_equal(typetag_n, -1);

#ifndef COSC_NOPATTERN
    // Without the comma the typetag would be matched as an address.
    memcpy(buffer, "/a\0\0" "1\0\0\0", 8);
    assert_false(cosc_signature_match(buffer, 8, "/a", 2, "#", 1, 0));
    memcpy(buffer, "/a\0\0i\0\0\0", 8);
    assert_false(cosc_signature_match(buffer, 8, "/a", 2, "i", 1, 0));
    assert_false(cosc_signature_match(buffer, 8, "/a", 2, ",i", 2, 0));
#endif
}

static void test_signature_psize_on_failure(void **state)
{
    cosc_int32 psize, count;

    // Fewer than four bytes hold no prefix.
    assert_int_equal(cosc_write_int32(buffer, 4, 20), 4);
    memcpy(buffer + 4, "#bundle", 8);
    psize = -1;
    assert_int_equal(cosc_read_signature(buffer, 3, NULL, NULL, NULL, NULL, &psize), COSC_EOVERRUN);
    assert_int_equal(psize, 0);
    psize = -1;
    assert_int_equal(cosc_read_bundle(buffer, 3, NULL, &psize), COSC_EOVERRUN);
    assert_int_equal(psize, 0);
    psize = -1;
    assert_int_equal(cosc_read_message(buffer, 3, NULL, &psize, NULL, 0), COSC_EOVERRUN);
    assert_int_equal(psize, 0);

    // A complete prefix is stored even when the read fails.
    psize = -1;
    assert_int_equal(cosc_read_signature(buffer, 6, NULL, NULL, NULL, NULL, &psize), COSC_EOVERRUN);
    assert_int_equal(psize, 20);
    psize = -1;
    assert_int_equal(cosc_read_bundle(buffer, 6, NULL, &psize), COSC_EOVERRUN);
    assert_int_equal(psize, 20);
    psize = -1;
    assert_int_equal(cosc_read_message(buffer, 6, NULL, &psize, NULL, 0), COSC_EOVERRUN);
    assert_int_equal(psize, 20);

    // Invalid prefixes are stored as read.
    const cosc_int32 sizes[] = {27, -4, COSC_SIZE_MAX};
    const cosc_int32 errors[] = {COSC_EPSIZE, COSC_EPSIZE, COSC_ESIZEMAX};
    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++)
    {
        assert_int_equal(cosc_write_int32(buffer, 4, sizes[i]), 4);
        psize = 0;
        assert_int_equal(cosc_read_signature(buffer, sizeof(buffer), NULL, NULL, NULL, NULL, &psize), errors[i]);
        assert_int_equal(psize, sizes[i]);
        psize = 0;
        assert_int_equal(cosc_read_bundle(buffer, sizeof(buffer), NULL, &psize), errors[i]);
        assert_int_equal(psize, sizes[i]);
        psize = 0;
        assert_int_equal(cosc_read_message(buffer, sizeof(buffer), NULL, &psize, NULL, 0), errors[i]);
        assert_int_equal(psize, sizes[i]);
    }

    // A valid prefix in front of a message that fails later.
    assert_int_equal(cosc_write_signature(buffer, sizeof(buffer), "/a", 2, ",x", 2, -1), 12);
    psize = -1;
    count = -1;
    assert_int_equal(cosc_read_message(buffer, 12, NULL, &psize, &count, 0), COSC_ETYPE);
    assert_int_equal(psize, 8);
    assert_int_equal(count, 0);
    psize = -1;
    assert_int_equal(cosc_read_bundle(buffer, 12, NULL, &psize), COSC_ETYPE);
    assert_int_equal(psize, 8);
}

#ifndef COSC_NOPATTERN
static void test_signature_match(void **state)
{
    for (cosc_int32 prefix = 0; prefix <= 1; prefix++)
    {
        cosc_int32 size = cosc_write_signature(
            buffer, sizeof(buffer), "/x", 2, ",i", 2, prefix ? -1 : 0
        );
        assert_int_equal(size, prefix ? 12 : 8);
        assert_int_equal(cosc_signature_match(
            buffer, size, "/x", 2, "i", 1, prefix
        ), 1);
        assert_int_equal(cosc_signature_match(
            buffer, size, "/y", 2, "i", 1, prefix
        ), 0);
        assert_int_equal(cosc_signature_match(
            buffer, size, "/x", 2, "f", 1, prefix
        ), 0);
    }
}

static void test_signature_match_unterminated_address(void **state)
{
    assert_int_equal(cosc_signature_match("abcdefgh", 8, "*", 1, "*", 1, 0), 0);
    assert_int_equal(cosc_write_int32(buffer, 4, 8), 4);
    memcpy(buffer + 4, "abcdefgh", 8);
    assert_int_equal(cosc_signature_match(buffer, 12, "*", 1, "*", 1, 1), 0);
}

static void test_signature_match_incomplete_typetag(void **state)
{
    assert_int_equal(cosc_signature_match("/hello\0", 8, "/hello", 6, "*", 1, 0), 0);
    assert_int_equal(cosc_signature_match("/x\0\0,iii", 8, "/x", 2, "iii", 3, 0), 0);
    assert_int_equal(cosc_signature_match("/x\0\0,iii", 9, "/x", 2, "iii", 3, 0), 0);

    // The typetag terminator is in the buffer but outside the packet.
    assert_int_equal(cosc_write_int32(buffer, 4, 8), 4);
    memcpy(buffer + 4, "/x\0\0,iii", 8);
    assert_int_equal(cosc_signature_match(buffer, 16, "/x", 2, "iii", 3, 1), 0);
}

static void test_signature_match_prefix_bounds(void **state)
{
    cosc_int32 ret;

    ret = cosc_write_signature(
        buffer + 4, sizeof(buffer) - 4,
        "", 0, ",", 1, 0
    );
    assert_int_equal(ret, 8);
    cosc_write_int32(buffer, 4, 32);
    assert_false(cosc_signature_match(
        buffer, 12, "", 1024, "", 1024, 1
    ));

    ret = cosc_write_signature(
        buffer + 4, sizeof(buffer) - 4,
        "/hello", 6, ",i", 2, 0
    );
    assert_int_equal(ret, 12);
    cosc_write_int32(buffer, 4, 8);
    assert_false(cosc_signature_match(
        buffer, 20, "/hello", 1024, "i", 1024, 1
    ));
}
#endif

int main(void)
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup(test_signature, func_setup),
        cmocka_unit_test_setup(test_signature_null, func_setup),
        cmocka_unit_test_setup(test_signature_overrun, func_setup),
        cmocka_unit_test_setup(test_signature_psize, func_setup),
        cmocka_unit_test_setup(test_signature_invalid_psize, func_setup),
        cmocka_unit_test_setup(test_signature_requires_comma, func_setup),
        cmocka_unit_test_setup(test_signature_psize_on_failure, func_setup),
#ifndef COSC_NOPATTERN
        cmocka_unit_test_setup(test_signature_match, func_setup),
        cmocka_unit_test_setup(test_signature_match_unterminated_address, func_setup),
        cmocka_unit_test_setup(test_signature_match_incomplete_typetag, func_setup),
        cmocka_unit_test_setup(test_signature_match_prefix_bounds, func_setup),
#endif
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
