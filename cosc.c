/**
 * cosc
 * Copyright 2025 Peter Gebauer
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files
 * (the "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#include "cosc.h"

#ifdef COSC_NOSTDLIB
static void *cosc_memcpy(void *dest, const void *src, cosc_int32 n)
{
    for (cosc_int32 i = 0; i < n; i++)
        ((unsigned char *)dest)[i] = ((const unsigned char *)src)[i];
    return dest;
}
static void *cosc_memset(void *s, int c, cosc_int32 n)
{
    for (cosc_int32 i = 0; i < n; i++)
        ((unsigned char *)s)[i] = c;
    return s;
}
static cosc_int32 cosc_memcmp(const void *a, const void *b, cosc_int32 n)
{
    for (cosc_int32 i = 0; i < n; i++)
    {
        if (((const unsigned char *)a)[i] < ((const unsigned char *)b)[i])
            return -1;
        else if (((const unsigned char *)a)[i] > ((const unsigned char *)b)[i])
            return 1;
    }
    return 0;
}
#elif defined(__cplusplus)
#include <cstring>
#define cosc_memcpy std::memcpy
#define cosc_memset std::memset
#define cosc_memcmp std::memcmp
#else
#include <string.h>
#define cosc_memcpy memcpy
#define cosc_memset memset
#define cosc_memcmp memcmp
#endif

#define COSC_COPY32(dst, src) \
    do { \
        ((unsigned char *)(dst))[0] = ((const unsigned char *)(src))[0]; \
        ((unsigned char *)(dst))[1] = ((const unsigned char *)(src))[1]; \
        ((unsigned char *)(dst))[2] = ((const unsigned char *)(src))[2]; \
        ((unsigned char *)(dst))[3] = ((const unsigned char *)(src))[3]; \
    } while (0)
#define COSC_COPY64(dst, src) \
    do { \
        ((unsigned char *)(dst))[0] = ((const unsigned char *)(src))[0]; \
        ((unsigned char *)(dst))[1] = ((const unsigned char *)(src))[1]; \
        ((unsigned char *)(dst))[2] = ((const unsigned char *)(src))[2]; \
        ((unsigned char *)(dst))[3] = ((const unsigned char *)(src))[3]; \
        ((unsigned char *)(dst))[4] = ((const unsigned char *)(src))[4]; \
        ((unsigned char *)(dst))[5] = ((const unsigned char *)(src))[5]; \
        ((unsigned char *)(dst))[6] = ((const unsigned char *)(src))[6]; \
        ((unsigned char *)(dst))[7] = ((const unsigned char *)(src))[7]; \
    } while (0)
#define COSC_COPY64SWAP(dst, src) \
    do { \
        ((unsigned char *)(dst))[0] = ((const unsigned char *)(src))[7]; \
        ((unsigned char *)(dst))[1] = ((const unsigned char *)(src))[6]; \
        ((unsigned char *)(dst))[2] = ((const unsigned char *)(src))[5]; \
        ((unsigned char *)(dst))[3] = ((const unsigned char *)(src))[4]; \
        ((unsigned char *)(dst))[4] = ((const unsigned char *)(src))[3]; \
        ((unsigned char *)(dst))[5] = ((const unsigned char *)(src))[2]; \
        ((unsigned char *)(dst))[6] = ((const unsigned char *)(src))[1]; \
        ((unsigned char *)(dst))[7] = ((const unsigned char *)(src))[0]; \
    } while (0)

#if __cplusplus >= 202002L && !defined(COSC_NOSTDLIB)
#include <bit>
#define COSC_PUN(type_in_, type_out_, value_) (std::bit_cast<type_out_>((type_in_)(value_)))
#elif defined(__cplusplus)
template <typename IN, typename OUT>
inline OUT cosc_pun(IN in) { OUT out; cosc_memcpy(&out, &in, sizeof(out)); return out; }
#define COSC_PUN(type_in_, type_out_, value_) cosc_pun<type_in_, type_out_>((type_in_)(value_))
#else
#define COSC_PUN(type_in_, type_out_, value_) (((union { type_in_ in; type_out_ out; }){.in=(value_)}).out)
#endif

inline static void cosc_store_uint32(
    void *buffer,
    cosc_uint32 value
)
{
#ifdef COSC_NOSWAP
    COSC_COPY32(buffer, &value);
#else
    ((unsigned char *)(buffer))[0] = ((value) & 0xff000000) >> 24;
    ((unsigned char *)(buffer))[1] = ((value) & 0xff0000) >> 16;
    ((unsigned char *)(buffer))[2] = ((value) & 0xff00) >> 8;
    ((unsigned char *)(buffer))[3] = (value) & 0xff;
#endif
}

inline static cosc_uint32 cosc_load_uint32(
    const void *buffer
)
{
#ifdef COSC_NOSWAP
    cosc_uint32 tmp;
    COSC_COPY32(&tmp, buffer);
    return tmp;
#else
    return (
        ((cosc_uint32)((const unsigned char *)(buffer))[0] << 24)
        | ((cosc_uint32)((const unsigned char *)(buffer))[1] << 16)
        | ((cosc_uint32)((const unsigned char *)(buffer))[2] << 8)
        | ((cosc_uint32)((const unsigned char *)(buffer))[3])
    );
#endif
}

inline static void cosc_store_int32(
    void *buffer,
    cosc_int32 value
)
{
    cosc_store_uint32(buffer, COSC_PUN(cosc_int32, cosc_uint32, value));
}

inline static cosc_int32 cosc_load_int32(
    const void *buffer
)
{
    return COSC_PUN(cosc_uint32, cosc_int32, cosc_load_uint32(buffer));
}

inline static void cosc_store_uint64(
    void *buffer,
    cosc_uint64 value
)
{
#ifdef COSC_NOSWAP
    COSC_COPY64(buffer, &value);
#else
#ifdef COSC_NOINT64
    cosc_store_uint32(buffer, COSC_64BITS_HI(&value));
    cosc_store_uint32((char *)buffer + 4, COSC_64BITS_LO(&value));
#else
    ((unsigned char *)buffer)[0] = (value & 0xff00000000000000ULL) >> 56;
    ((unsigned char *)buffer)[1] = (value & 0xff000000000000ULL) >> 48;
    ((unsigned char *)buffer)[2] = (value & 0xff0000000000ULL) >> 40;
    ((unsigned char *)buffer)[3] = (value & 0xff00000000ULL) >> 32;
    ((unsigned char *)buffer)[4] = (value & 0xff000000) >> 24;
    ((unsigned char *)buffer)[5] = (value & 0xff0000) >> 16;
    ((unsigned char *)buffer)[6] = (value & 0xff00) >> 8;
    ((unsigned char *)buffer)[7] = value & 0xff;
#endif
#endif
}

inline static cosc_uint64 cosc_load_uint64(
    const void *buffer
)
{
#ifdef COSC_NOSWAP
    cosc_uint64 tmp;
    COSC_COPY64(&tmp, buffer);
    return tmp;
#else
#ifdef COSC_NOINT64
    struct cosc_64bits tmp = COSC_64BITS_INIT(cosc_load_uint32(buffer), cosc_load_uint32((char *)buffer + 4));
    return tmp;
#else
    return (
        ((cosc_uint64)((const unsigned char *)buffer)[0] << 56)
        | ((cosc_uint64)((const unsigned char *)buffer)[1] << 48)
        | ((cosc_uint64)((const unsigned char *)buffer)[2] << 40)
        | ((cosc_uint64)((const unsigned char *)buffer)[3] << 32)
        | ((cosc_uint64)((const unsigned char *)buffer)[4] << 24)
        | ((cosc_uint64)((const unsigned char *)buffer)[5] << 16)
        | ((cosc_uint64)((const unsigned char *)buffer)[6] << 8)
        | ((cosc_uint64)((const unsigned char *)buffer)[7])
    );
#endif
#endif
}

#if defined(COSC_NOINT64) && !defined(COSC_NOTIMETAG)

static struct cosc_64bits cosc_mul64(
    cosc_uint32 a,
    cosc_uint32 b
)
{
    cosc_uint32 product[4];
    cosc_uint32 factor_a[2] = {
        a & 0xffff,
        (a & 0xffff0000) >> 16
    };
    cosc_uint32 factor_b[2] = {
        b & 0xffff,
        (b & 0xffff0000) >> 16
    };
    product[0] = factor_a[0] * factor_b[0];
    product[1] = (product[0] & 0xffff0000) >> 16;
    product[0] &= 0xffff;

    product[1] += factor_a[1] * factor_b[0];
    product[2] = (product[1] & 0xffff0000) >> 16;
    product[1] &= 0xffff;

    product[1] += factor_a[0] * factor_b[1];
    product[2] += (product[1] & 0xffff0000) >> 16;
    product[1] &= 0xffff;
    product[3] = (product[2] & 0xffff0000) >> 16;
    product[2] &= 0xffff;

    product[2] += factor_a[1] * factor_b[1];
    product[3] += (product[2] & 0xffff0000) >> 16;
    product[2] &= 0xffff;
    product[3] &= 0xffff;

    struct cosc_64bits res = COSC_64BITS_INIT(
        (product[3] << 16) | product[2],
        (product[1] << 16) | product[0]
    );
    return res;
}

static void cosc_div64(struct cosc_64bits *dividend, cosc_uint32 divisor)
{
    struct cosc_64bits q = COSC_64BITS_INIT(0, 0);
    struct cosc_64bits r = COSC_64BITS_INIT(0, 0);
    if (divisor > 0)
    {
        for (cosc_int32 i = 63; i >= 0; i--)
        {
            COSC_64BITS_HI(&r) <<= 1;
            COSC_64BITS_HI(&r) |= (COSC_64BITS_LO(&r) & 0x80000000) >> 31;
            COSC_64BITS_LO(&r) <<= 1;
            if (i < 32)
                COSC_64BITS_LO(&r) |= (COSC_64BITS_LO(dividend) & ((cosc_uint32)1 << i)) >> i;
            else
                COSC_64BITS_LO(&r) |= (COSC_64BITS_HI(dividend) & ((cosc_uint32)1 << (i - 32))) >> (i - 32);
            if (COSC_64BITS_LO(&r) >= divisor || COSC_64BITS_HI(&r) > 0)
            {
                if (COSC_64BITS_LO(&r) < divisor)
                    COSC_64BITS_HI(&r)--;
                COSC_64BITS_LO(&r) -= divisor;
                if (i < 32)
                    COSC_64BITS_LO(&q) |= (cosc_uint32)1 << i;
                else
                    COSC_64BITS_HI(&q) |= (cosc_uint32)1 << (i - 32);
            }
        }
    }
    *dividend = q;
}

static void cosc_add64(struct cosc_64bits *augend, cosc_uint32 addend)
{
    if (addend > 0xffffffff - COSC_64BITS_LO(augend))
        COSC_64BITS_HI(augend)++;
    COSC_64BITS_LO(augend) += addend;
}

#endif /* COSC_NOINT64 && !COSC_NOTIMETAG */

static cosc_int32 cosc_type_is_valid(
    cosc_int32 type,
    cosc_int32 is_pattern
)
{
    switch (type)
    {
    case 'i':
    case 'f':
    case 's':
    case 'b':
    case 'h':
    case 't':
    case 'd':
    case 'S':
    case 'c':
    case 'r':
    case 'm':
    case 'T':
    case 'F':
    case 'N':
    case 'I':
        return 1;
    }
    if (is_pattern)
    {
        switch (type)
        {
        case '*':
        case '?':
        case '!':
        case '-':
        case '[':
        case ']':
        case '{':
        case '}':
        case '#':
        case 'B':
        case ',':
            return 1;
        }
    }
    return 0;
}

static cosc_int32 cosc_type_is_payload(cosc_int32 type)
{
    switch (type)
    {
    case 'i':
    case 'f':
    case 's':
    case 'b':
    case 'h':
    case 't':
    case 'd':
    case 'S':
    case 'c':
    case 'r':
    case 'm':
        return 1;
    }
    return 0;
}

//
// Public below.
//

cosc_int32 cosc_feature_int64(void)
{
#ifdef COSC_NOINT64
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_float32(void)
{
#ifdef COSC_NOFLOAT32
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_float64(void)
{
#ifdef COSC_NOFLOAT64
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_swap(void)
{
#ifdef COSC_NOSWAP
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_array(void)
{
#ifdef COSC_NOARRAY
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_pattern(void)
{
#ifdef COSC_NOPATTERN
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_timetag(void)
{
#ifdef COSC_NOTIMETAG
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_fltconv(void)
{
#ifdef COSC_NOFLTCONV
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_writer(void)
{
#ifdef COSC_NOWRITER
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_feature_reader(void)
{
#ifdef COSC_NOREADER
    return 0;
#else
    return 1;
#endif
}

cosc_int32 cosc_big_endian(void)
{
    const cosc_uint32 u = 1;
    return ((const unsigned char *)&u)[3];
}

cosc_int32 cosc_address_char_validate(
    cosc_int32 c
)
{
    switch (c)
    {
    case ' ':
    case '#':
    case '*':
    case ',':
    case '?':
    case '[':
    case ']':
    case '{':
    case '}':
        return 0;
    }
    return c > 32 && c <= 255 ? c : 0;
}

cosc_int32 cosc_address_validate(
    const char *address,
    cosc_int32 address_n,
    cosc_int32 *invalid
)
{
    cosc_int32 len = 0;
    if (address_n <= 0 || *address == 0)
    {
        if (invalid)
            *invalid = 0;
        return 0;
    }
    if (address[0] != '/')
    {
        if (invalid)
            *invalid = 0;
        return 0;
    }
    while (len < address_n && address[len] != 0)
    {
        if (!cosc_address_char_validate((unsigned char)address[len]))
        {
            if (invalid)
                *invalid = len;
            return 0;
        }
        len++;
    }
    if (len >= COSC_SIZE_MAX)
    {
        if (invalid)
            *invalid = COSC_SIZE_MAX;
        return 0;
    }
    if (invalid)
        *invalid = -1;
    return 1;
}

cosc_int32 cosc_typetag_char_validate(
    cosc_int32 c
)
{
    return cosc_type_is_valid(c, 0);
}

static cosc_int32 cosc_typetag_has_prefix(
    const char *typetag,
    cosc_int32 typetag_n
)
{
    return typetag_n > 0 && *typetag == ',';
}

cosc_int32 cosc_typetag_validate(
    const char *typetag,
    cosc_int32 typetag_n,
    cosc_int32 *invalid
)
{
    cosc_int32 len = 0;
    if (!cosc_typetag_has_prefix(typetag, typetag_n))
    {
        if (invalid)
            *invalid = 0;
        return 0;
    }
    len++;
#ifndef COSC_NOARRAY
    char array = 0;
#endif
    while (len < typetag_n && typetag[len] != 0)
    {
#ifndef COSC_NOARRAY
        if (typetag[len] == '[')
        {
            if (array)
            {
                if (invalid)
                    *invalid = len;
                return 0;
            }
            array = '[';
            len++;
            continue;
        }
        if (typetag[len] == ']')
        {
            if (array != '[')
            {
                if (invalid)
                    *invalid = len;
                return 0;
            }
            len++;
            if (len < typetag_n && typetag[len] != 0)
            {
                if (invalid)
                    *invalid = len;
                return 0;
            }
            array = 0;
            break;
        }
#endif
        if (!cosc_type_is_valid(typetag[len], 0))
        {
            if (invalid)
                *invalid = len;
            return 0;
        }
        len++;
    }
#ifndef COSC_NOARRAY
    if (array == '[')
    {
        if (invalid)
            *invalid = len;
        return 0;
    }
#endif
    if (len >= COSC_SIZE_MAX)
    {
        if (invalid)
            *invalid = COSC_SIZE_MAX;
        return 0;
    }
    if (invalid)
        *invalid = -1;
    return 1;
}

cosc_int32 cosc_typetag_payload(
    char *s,
    cosc_int32 s_n,
    const char *typetag,
    cosc_int32 typetag_n,
    cosc_int32 *array_members
)
{
    if (!cosc_typetag_has_prefix(typetag, typetag_n))
    {
        if (s && s_n > 0) s[0] = 0;
        if (array_members) *array_members = 0;
        return COSC_ETYPE;
    }
    cosc_int32 len = 1;
    cosc_int32 payloads = 0;
    cosc_int32 array_count = 0;
#ifndef COSC_NOARRAY
    char array_started = 0;
#endif
    while (len < typetag_n && typetag[len] != 0)
    {
#ifndef COSC_NOARRAY
        if (typetag[len] == '[')
            array_started = 1;
        else if (typetag[len] == ']')
            array_started = 0;
#endif
        if (cosc_type_is_payload(typetag[len]))
        {
            if (s && payloads < s_n)
                s[payloads] = typetag[len];
            payloads++;
#ifndef COSC_NOARRAY
            if (array_started)
                array_count++;
#endif
        }
        len++;
    }
    if (s && s_n > 0)
        s[payloads < s_n ? payloads : s_n - 1] = 0;
    if (array_members)
        *array_members = array_count;
    return payloads;
}

#ifndef COSC_NOPATTERN

cosc_int32 cosc_pattern_char_validate(
    cosc_int32 c
)
{
    return cosc_type_is_valid(c, 1);
}

// Check the contents of a [] set, parsed as in cosc_pattern_set_matches().
// Returns the index of the first invalid byte or -1 if the set is valid.
// A negation without members ("[!]") and a range whose first byte is
// greater than its last ("[z-a]") are invalid.
static cosc_int32 cosc_pattern_set_invalid(
    const unsigned char *set,
    cosc_int32 length
)
{
    cosc_int32 i = 0;
    if (length > 0 && set[0] == '!')
    {
        if (length == 1)
            return 0;
        i = 1;
    }
    while (i < length)
    {
        cosc_int32 first = i++;
        if (i + 1 < length && set[i] == '-')
        {
            if (set[first] > set[i + 1])
                return first;
            i += 2;
        }
    }
    return -1;
}

static cosc_int32 cosc_pattern_length(
    const char *s,
    cosc_int32 s_n,
    cosc_int32 *invalid
)
{
    cosc_int32 len = 0;
    cosc_int32 set_start = 0;
    char closer = 0;
    while (len < s_n && s[len] != 0)
    {
        if (len == COSC_PATTERN_MAX || (unsigned char)s[len] <= 32)
            break;
        if (s[len] == '[' || s[len] == '{')
        {
            if (closer)
                break;
            closer = s[len] == '[' ? ']' : '}';
            set_start = len + 1;
        }
        else if (s[len] == ']' || s[len] == '}')
        {
            if (s[len] != closer)
                break;
            if (closer == ']')
            {
                cosc_int32 bad = cosc_pattern_set_invalid(
                    (const unsigned char *)s + set_start, len - set_start);
                if (bad >= 0)
                {
                    if (invalid) *invalid = set_start + bad;
                    return -1;
                }
            }
            closer = 0;
        }
        else if (closer && s[len] == '/')
            break;
        len++;
    }
    if (closer || (len < s_n && s[len] != 0))
    {
        if (invalid) *invalid = len;
        return -1;
    }
    if (invalid) *invalid = -1;
    return len;
}

cosc_int32 cosc_pattern_validate(
    const char *s,
    cosc_int32 s_n,
    cosc_int32 *invalid
)
{
    return cosc_pattern_length(s, s_n, invalid) >= 0;
}

static cosc_int32 cosc_pattern_set_matches(
    const unsigned char *set,
    cosc_int32 length,
    unsigned char c
)
{
    cosc_int32 negate = set[0] == '!';
    cosc_int32 i = negate;
    while (i < length)
    {
        unsigned char first = set[i++];
        unsigned char last = first;
        if (i + 1 < length && set[i] == '-')
        {
            last = set[i + 1];
            i += 2;
        }
        if (first <= c && c <= last)
            return !negate;
    }
    return negate;
}

static cosc_int32 cosc_pattern_byte_matches(
    unsigned char token,
    unsigned char c,
    cosc_int32 is_typetag
)
{
    if (token == '?')
        return c != '/';
    if (token == '#')
    {
        if (!is_typetag)
            return c >= '0' && c <= '9';
        return c == 'i' || c == 'r' || c == 'f'
            || c == 'h' || c == 't' || c == 'd';
    }
    if (is_typetag && token == 'B')
        return c == 'T' || c == 'F';
    return token == c;
}

static void cosc_pattern_activate(cosc_uint32 *states, cosc_int32 pos)
{
    states[pos / 32] |= (cosc_uint32)1 << (pos % 32);
}

static cosc_int32 cosc_pattern_active(const cosc_uint32 *states, cosc_int32 pos)
{
    return (states[pos / 32] >> (pos % 32)) & 1;
}

// Just a note on how this bit (is supposed to) work:
// A bit at position p means that the next token to match starts at p.
// Empty transitions only move forward, so a single pass also handles
// chains of stars, empty sets and empty alternatives.
static void cosc_pattern_step(
    const unsigned char *pattern,
    cosc_int32 length,
    cosc_uint32 *current,
    cosc_uint32 *next,
    unsigned char c,
    cosc_int32 is_typetag
)
{
    for (cosc_int32 p = 0; p < length; p++)
    {
        cosc_int32 active = cosc_pattern_active(current, p);
        if (pattern[p] == '{')
        {
            cosc_int32 complete = 0;
            if (active)
                cosc_pattern_activate(current, p + 1);
            for (p++; ; p++)
            {
                if (pattern[p] == ',' || pattern[p] == '}')
                {
                    complete |= cosc_pattern_active(current, p);
                    if (pattern[p] == '}')
                        break;
                    if (active)
                        cosc_pattern_activate(current, p + 1);
                }
                else if (pattern[p] == c && cosc_pattern_active(current, p))
                    cosc_pattern_activate(next, p + 1);
            }
            if (complete)
                cosc_pattern_activate(current, p + 1);
        }
        else if (pattern[p] == '[')
        {
            cosc_int32 start = ++p;
            while (pattern[p] != ']')
                p++;
            if (active && p == start)
                cosc_pattern_activate(current, p + 1);
            else if (active && c != '/'
                     && cosc_pattern_set_matches(pattern + start, p - start, c))
                cosc_pattern_activate(next, p + 1);
        }
        else if (active && pattern[p] == '*')
        {
            cosc_pattern_activate(current, p + 1);
            if (c != '/')
                cosc_pattern_activate(next, p);
        }
        else if (active && cosc_pattern_byte_matches(pattern[p], c, is_typetag))
            cosc_pattern_activate(next, p + 1);
    }
}

cosc_int32 cosc_pattern_match(
    const char *s,
    cosc_int32 s_n,
    const char *pattern,
    cosc_int32 pattern_n
)
{
    cosc_int32 length = cosc_pattern_length(pattern, pattern_n, 0);
    if (length < 0)
        return 0;
    cosc_int32 is_typetag = cosc_typetag_has_prefix(s, s_n);
    cosc_int32 offset = is_typetag;
    if (is_typetag && length && *pattern == ',')
    {
        pattern++;
        length--;
    }

    cosc_uint32 states[2][COSC_PATTERN_MAX / 32 + 1];
    cosc_uint32 *current = states[0], *next = states[1];
    cosc_int32 bytes = (length / 32 + 1) * sizeof(cosc_uint32);
    cosc_memset(current, 0, bytes);
    cosc_pattern_activate(current, 0);
    for (;;)
    {
#ifndef COSC_NOARRAY
        if (is_typetag)
            while (offset < s_n && (s[offset] == '[' || s[offset] == ']'))
                offset++;
#endif
        unsigned char c = offset < s_n ? (unsigned char)s[offset] : 0;
        cosc_memset(next, 0, bytes);
        cosc_pattern_step((const unsigned char *)pattern, length, current, next, c, is_typetag);
        if (!c)
            return cosc_pattern_active(current, length);

        cosc_int32 word = 0;
        while (word <= length / 32 && !next[word])
            word++;
        if (word > length / 32)
            return 0;
        cosc_uint32 *tmp = current;
        current = next;
        next = tmp;
        offset++;
    }
}

cosc_int32 cosc_signature_match(
    const void *buffer,
    cosc_int32 size,
    const char *apattern,
    cosc_int32 apattern_n,
    const char *tpattern,
    cosc_int32 tpattern_n,
    cosc_int32 prefix
)
{
    const char *address, *typetag;
    cosc_int32 address_n, typetag_n, psize;
    cosc_int32 sz = cosc_read_signature(
        buffer, size,
        &address, &address_n,
        &typetag, &typetag_n,
        prefix ? &psize : 0
    );
    if (sz < 0)
        return 0;
    return cosc_pattern_match(address, address_n, apattern, apattern_n)
        && cosc_pattern_match(typetag, typetag_n, tpattern, tpattern_n);
}

#endif /* COSC_NOPATTERN */

#ifndef COSC_NOTIMETAG

cosc_uint32 cosc_timetag_to_time(
    cosc_uint64 timetag,
    cosc_uint32 *nanos
)
{
#ifdef COSC_NOINT64
    cosc_uint32 seconds = COSC_64BITS_HI(&timetag);
    struct cosc_64bits tmp = cosc_mul64(COSC_64BITS_LO(&timetag), 1000000000);
    cosc_add64(&tmp, 0x80000000);
    cosc_uint32 rounded = COSC_64BITS_HI(&tmp);
#else
    cosc_uint32 seconds = (cosc_uint32)(timetag >> 32);
    cosc_uint64 tmp = (timetag & 0xffffffff) * 1000000000;
    cosc_uint32 rounded = (cosc_uint32)((tmp + 0x80000000) >> 32);
#endif
    if (rounded == 1000000000)
    {
        seconds++;
        rounded = 0;
    }
    if (nanos)
        *nanos = rounded;
    return seconds;
}

cosc_uint64 cosc_time_to_timetag(
    cosc_uint32 seconds,
    cosc_uint32 nanos
)
{
    seconds += nanos / 1000000000;
    nanos %= 1000000000;
#ifdef COSC_NOINT64
    struct cosc_64bits res = COSC_64BITS_INIT(nanos, 0);
    cosc_add64(&res, 500000000);
    cosc_div64(&res, 1000000000);
    COSC_64BITS_HI(&res) = seconds;
    return res;
#else
    cosc_uint64 tmp = nanos;
    tmp <<= 32;
    tmp += 500000000;
    tmp /= 1000000000;
    tmp |= (cosc_uint64)seconds << 32;
    return tmp;
#endif
}

#endif /* !COSC_NOTIMETAG */

#ifndef COSC_NOFLTCONV

cosc_float32 cosc_float64_to_float32(
    cosc_float64 value
)
{
#if !defined(COSC_NOFLOAT64) && !defined(COSC_NOFLOAT32)
    return value;
#else
#ifndef COSC_NOFLOAT64
    struct cosc_64bits bits = COSC_PUN(cosc_float64, struct cosc_64bits, value);
    if (!cosc_big_endian())
    {
        cosc_uint32 tmp = COSC_64BITS_HI(&bits);
        COSC_64BITS_HI(&bits) = COSC_64BITS_LO(&bits);
        COSC_64BITS_LO(&bits) = tmp;
    }
#else
    struct cosc_64bits bits = value;
#endif
    cosc_uint32 sign = COSC_64BITS_HI(&bits) & 0x80000000;
    cosc_int32 exponent = (COSC_64BITS_HI(&bits) >> 20) & 0x7ff;
    cosc_uint32 significand_hi = COSC_64BITS_HI(&bits) & 0xfffff;
    cosc_uint32 significand_lo = COSC_64BITS_LO(&bits);
    cosc_uint32 fraction;
    if (exponent >= 0x7ff)
    {
        exponent = 0xff;
        fraction = significand_hi << 3;
        fraction |= significand_lo >> 29;
        if (significand_hi || significand_lo)
            fraction |= 0x400000;
    }
    else if (exponent == 0)
    {
        exponent = 0;
        fraction = 0;
    }
    else
    {
        exponent -= 1023;
        exponent += 127;
        significand_hi |= 0x100000;
        if (exponent >= 0xff)
        {
            exponent = 0xff;
            fraction = 0;
        }
        else if (exponent > 0)
        {
            fraction = significand_hi << 3;
            fraction |= significand_lo >> 29;
            if ((significand_lo & 0x10000000)
                && ((significand_lo & 0x0fffffff) || (fraction & 1)))
                fraction++;
            if (fraction >= 0x1000000)
            {
                /* A carry from exponent 0xfe rounds to infinity. */
                exponent++;
                fraction = 0;
            }
            else
                fraction &= 0x7fffff;
        }
        else
        {
            cosc_int32 shift = 30 - exponent;
            cosc_uint32 round_bit = 0;
            cosc_uint32 sticky = 0;

            if (shift < 32)
            {
                fraction = (significand_hi << (32 - shift))
                    | (significand_lo >> shift);
                round_bit = (significand_lo >> (shift - 1)) & 1;
                if (shift > 1)
                    sticky = significand_lo & (((cosc_uint32)1 << (shift - 1)) - 1);
            }
            else if (shift == 32)
            {
                fraction = significand_hi;
                round_bit = significand_lo >> 31;
                sticky = significand_lo & 0x7fffffff;
            }
            else if (shift <= 53)
            {
                cosc_int32 low_bits = shift - 32;
                fraction = significand_hi >> low_bits;
                round_bit = (significand_hi >> (low_bits - 1)) & 1;
                sticky = significand_lo;
                if (low_bits > 1)
                    sticky |= significand_hi & (((cosc_uint32)1 << (low_bits - 1)) - 1);
            }
            else
            {
                fraction = 0;
            }

            if (round_bit && (sticky || (fraction & 1)))
                fraction++;

            if (fraction >= 0x800000)
            {
                exponent = 1;
                fraction = 0;
            }
            else
                exponent = 0;
        }
    }
    cosc_uint32 ret = sign | ((cosc_uint32)exponent << 23) | fraction;
#ifndef COSC_NOFLOAT32
    return COSC_PUN(cosc_uint32, cosc_float32, ret);
#else
    return ret;
#endif
#endif
}

cosc_float64 cosc_float32_to_float64(
    cosc_float32 value
)
{
#if !defined(COSC_NOFLOAT64) && !defined(COSC_NOFLOAT32)
    return value;
#else
    cosc_uint32 bits = COSC_PUN(cosc_float32, cosc_uint32, value);
    cosc_uint32 sign = (bits & 0x80000000);
    cosc_int32 exponent = (bits >> 23) & 0xff;
    cosc_uint32 fraction = bits & 0x7fffff;
    if (exponent == 0xff)
    {
        exponent = 0x7ff;
        if (fraction)
            fraction |= 0x400000;
    }
    else if (exponent == 0)
    {
        if (fraction == 0)
        {
            struct cosc_64bits ret = COSC_64BITS_INIT(sign, 0);
#ifndef COSC_NOFLOAT64
            if (!cosc_big_endian())
            {
                cosc_uint32 tmp = COSC_64BITS_HI(&ret);
                COSC_64BITS_HI(&ret) = COSC_64BITS_LO(&ret);
                COSC_64BITS_LO(&ret) = tmp;
            }
            return COSC_PUN(struct cosc_64bits, cosc_float64, ret);
#else
            return ret;
#endif
        }

        cosc_int32 leading = 22;
        while ((fraction & ((cosc_uint32)1 << leading)) == 0)
            leading--;
        exponent = leading + 874;
        fraction -= (cosc_uint32)1 << leading;

        cosc_int32 shift = 52 - leading;
        struct cosc_64bits ret;
        if (shift >= 32)
        {
            COSC_64BITS_SET(&ret, 0, 0);
            COSC_64BITS_HI(&ret) = sign | ((cosc_uint32)exponent << 20)
                | (fraction << (shift - 32));
        }
        else
        {
            COSC_64BITS_SET(&ret, 0, 0);
            COSC_64BITS_HI(&ret) = sign | ((cosc_uint32)exponent << 20)
                | (fraction >> (32 - shift));
            COSC_64BITS_LO(&ret) = fraction << shift;
        }
#ifndef COSC_NOFLOAT64
        if (!cosc_big_endian())
        {
            cosc_uint32 tmp = COSC_64BITS_HI(&ret);
            COSC_64BITS_HI(&ret) = COSC_64BITS_LO(&ret);
            COSC_64BITS_LO(&ret) = tmp;
        }
        return COSC_PUN(struct cosc_64bits, cosc_float64, ret);
#else
        return ret;
#endif
    }
    else
    {
        exponent -= 127;
        exponent += 1023;
    }
    struct cosc_64bits ret = COSC_64BITS_INIT(sign | ((cosc_uint32)exponent << 20), (fraction & 0x7) << 29);
    COSC_64BITS_HI(&ret) |= fraction >> 3;
#ifndef COSC_NOFLOAT64
    if (!cosc_big_endian())
    {
        cosc_uint32 tmp = COSC_64BITS_HI(&ret);
        COSC_64BITS_HI(&ret) = COSC_64BITS_LO(&ret);
        COSC_64BITS_LO(&ret) = tmp;
    }
    return COSC_PUN(struct cosc_64bits, cosc_float64, ret);
#else
    return ret;
#endif
#endif
}

#endif /* COSC_NOFLTCONV */

cosc_int32 cosc_write_uint32(
    void *buffer,
    cosc_int32 size,
    cosc_uint32 value
)
{
    if (buffer)
    {
        if (size < 4) return COSC_EOVERRUN;
        cosc_store_uint32(buffer, value);
    }
    return 4;
}

cosc_int32 cosc_read_uint32(
    const void *buffer,
    cosc_int32 size,
    cosc_uint32 *value
)
{
    if (size < 4)
        return COSC_EOVERRUN;
    if (value) *value = cosc_load_uint32(buffer);
    return 4;
}

cosc_int32 cosc_write_int32(
    void *buffer,
    cosc_int32 size,
    cosc_int32 value
)
{
    if (buffer)
    {
        if (size < 4) return COSC_EOVERRUN;
        cosc_store_uint32(buffer, COSC_PUN(cosc_int32, cosc_uint32, value));
    }
    return 4;
}

cosc_int32 cosc_read_int32(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 *value
)
{
    if (size < 4)
        return COSC_EOVERRUN;
    if (value) *value = COSC_PUN(cosc_uint32, cosc_int32, cosc_load_uint32(buffer));
    return 4;
}

cosc_int32 cosc_write_float32(
    void *buffer,
    cosc_int32 size,
    cosc_float32 value
)
{
    if (buffer)
    {
        if (size < 4) return COSC_EOVERRUN;
        cosc_store_uint32(buffer, COSC_PUN(cosc_float32, cosc_uint32, value));
    }
    return 4;
}

cosc_int32 cosc_read_float32(
    const void *buffer,
    cosc_int32 size,
    cosc_float32 *value
)
{
    if (size < 4)
        return COSC_EOVERRUN;
    if (value) *value = COSC_PUN(cosc_uint32, cosc_float32, cosc_load_uint32(buffer));
    return 4;
}

cosc_int32 cosc_write_uint64(
    void *buffer,
    cosc_int32 size,
    cosc_uint64 value
)
{
    if (buffer)
    {
        if (size < 8) return COSC_EOVERRUN;
        cosc_store_uint64(buffer, value);
    }
    return 8;
}

cosc_int32 cosc_read_uint64(
    const void *buffer,
    cosc_int32 size,
    cosc_uint64 *value
)
{
    if (size < 8)
        return COSC_EOVERRUN;
    if (value) *value = cosc_load_uint64(buffer);
    return 8;
}

cosc_int32 cosc_write_int64(
    void *buffer,
    cosc_int32 size,
    cosc_int64 value
)
{
    if (buffer)
    {
        if (size < 8) return COSC_EOVERRUN;
        cosc_store_uint64(buffer, COSC_PUN(cosc_int64, cosc_uint64, value));
    }
    return 8;
}

cosc_int32 cosc_read_int64(
    const void *buffer,
    cosc_int32 size,
    cosc_int64 *value
)
{
    if (size < 8)
        return COSC_EOVERRUN;
    if (value) *value = COSC_PUN(cosc_uint64, cosc_int64, cosc_load_uint64(buffer));
    return 8;
}

cosc_int32 cosc_write_float64(
    void *buffer,
    cosc_int32 size,
    cosc_float64 value
)
{
    if (buffer)
    {
        if (size < 8)
            return COSC_EOVERRUN;
#if defined(COSC_NOSWAP)
        COSC_COPY64(buffer, &value);
#elif defined(COSC_NOFLOAT64)
        cosc_store_uint32(buffer, COSC_64BITS_HI(&value));
        cosc_store_uint32((char *)buffer + 4, COSC_64BITS_LO(&value));
#elif defined(COSC_NOINT64)
        if (!cosc_big_endian())
            COSC_COPY64SWAP(buffer, &value);
        else
            COSC_COPY64(buffer, &value);
#else
        cosc_store_uint64(buffer, COSC_PUN(cosc_float64, cosc_uint64, value));
#endif
    }
    return 8;
}

cosc_int32 cosc_read_float64(
    const void *buffer,
    cosc_int32 size,
    cosc_float64 *value
)
{
    if (size < 8)
        return COSC_EOVERRUN;
#if defined(COSC_NOSWAP)
    cosc_float64 tmp;
    COSC_COPY64(&tmp, buffer);
    if (value) *value = tmp;
#elif defined(COSC_NOFLOAT64)
    cosc_float64 tmp;
    COSC_64BITS_HI(&tmp) = cosc_load_uint32(buffer);
    COSC_64BITS_LO(&tmp) = cosc_load_uint32((const char *)buffer + 4);
    if (value) *value = tmp;
#elif defined(COSC_NOINT64)
    cosc_float64 tmp;
    if (!cosc_big_endian())
        COSC_COPY64SWAP(&tmp, buffer);
    else
        COSC_COPY64(&tmp, buffer);
    if (value) *value = tmp;
#else
    if (value) *value = COSC_PUN(cosc_uint64, cosc_float64, cosc_load_uint64(buffer));
#endif
    return 8;
}

cosc_int32 cosc_write_string(
    void *buffer,
    cosc_int32 size,
    const char *value,
    cosc_int32 value_n,
    cosc_int32 *length
)
{
    cosc_int32 len = 0, pad;
    if (buffer)
    {
        while (len < value_n && value[len] != 0)
        {
            if (len >= size)
                return COSC_EOVERRUN;
            ((char *)buffer)[len] = value[len];
            len++;
        }
        pad = COSC_PADMUST(len);
        if (len > COSC_SIZE_MAX - pad)
            return COSC_ESIZEMAX;
        if (len + pad > size)
            return COSC_EOVERRUN;
        cosc_memset((char *)buffer + len, 0, pad);
    }
    else
    {
        while (len < value_n && value[len] != 0)
            len++;
        pad = COSC_PADMUST(len);
        if (len > COSC_SIZE_MAX - pad)
            return COSC_ESIZEMAX;
    }
    if (length)
        *length = len;
    return len + pad;
}

cosc_int32 cosc_read_string(
    const void *buffer,
    cosc_int32 size,
    char *value,
    cosc_int32 value_n,
    cosc_int32 *length
)
{
    cosc_int32 len = 0, pad;
    if (size < 4)
        return COSC_EOVERRUN;
    while (len < size && ((const char *)buffer)[len] != 0)
        len++;
    pad = COSC_PADMUST(len);
    if (len > COSC_SIZE_MAX - pad)
        return COSC_ESIZEMAX;
    if (len + pad > size)
        return COSC_EOVERRUN;
    if (value && value_n > 0)
    {
        cosc_int32 copy = len < value_n ? len : value_n - 1;
        cosc_memcpy(value, buffer, copy);
        value[copy] = 0;
    }
    if (length)
        *length = len;
    return len + pad;
}

cosc_int32 cosc_write_blob(
    void *buffer,
    cosc_int32 size,
    const void *value,
    cosc_int32 value_n
)
{
    if (value_n < 0)
        value_n = 0;
    else if (value_n > COSC_SIZE_MAX - 4)
        return COSC_ESIZEMAX;
    cosc_int32 pad = COSC_PAD(value_n);
    if (value_n + 4 > COSC_SIZE_MAX - pad)
        return COSC_ESIZEMAX;
    if (buffer)
    {
        if (size < value_n + pad + 4)
            return COSC_EOVERRUN;
        cosc_store_int32(buffer, value_n);
        if (value)
        {
            cosc_memcpy((char *)buffer + 4, value, value_n);
            cosc_memset((char *)buffer + 4 + value_n, 0, pad);
        }
        else
            cosc_memset((char *)buffer + 4, 0, value_n + pad);
    }
    return value_n + pad + 4;
}

cosc_int32 cosc_read_blob(
    const void *buffer,
    cosc_int32 size,
    void *value,
    cosc_int32 value_n,
    const void **data,
    cosc_int32 *data_size
)
{
    if (size < 4)
        return COSC_EOVERRUN;
    cosc_int32 psize = cosc_load_int32(buffer);
    if (psize > COSC_SIZE_MAX - 4)
        return COSC_ESIZEMAX;
    if (psize < 0)
        return COSC_EPSIZE;
    cosc_int32 pad = COSC_PAD(psize);
    if (psize > COSC_SIZE_MAX - pad - 4)
        return COSC_ESIZEMAX;
    if (psize + pad > size - 4)
        return COSC_EOVERRUN;
    if (value && value_n > 0)
        cosc_memcpy(value, (const char *)buffer + 4, psize < value_n ? psize : value_n);
    if (data)
        *data = psize > 0 ? (const char *)buffer + 4 : 0;
    if (data_size)
        *data_size = psize;
    return psize + 4 + pad;
}

cosc_int32 cosc_write_char(
    void *buffer,
    cosc_int32 size,
    cosc_int32 value
)
{
    return cosc_write_uint32(buffer, size, (cosc_uint32)value & 0xff);
}

cosc_int32 cosc_read_char(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 *value
)
{
    cosc_uint32 tmp;
    cosc_int32 sz = cosc_read_uint32(buffer, size, value ? &tmp : 0);
    if (sz >= 0 && value)
        *value = tmp & 0xff;
    return sz;
}

cosc_int32 cosc_write_midi(
    void *buffer,
    cosc_int32 size,
    const unsigned char value[4]
)
{
    if (buffer)
    {
        if (size < 4)
            return COSC_EOVERRUN;
        if (value)
            cosc_memcpy(buffer, value, 4);
        else
            cosc_memset(buffer, 0, 4);
    }
    return 4;
}

cosc_int32 cosc_read_midi(
    const void *buffer,
    cosc_int32 size,
    unsigned char value[4]
)
{
    if (size < 4)
        return COSC_EOVERRUN;
    if (value)
        cosc_memcpy(value, buffer, 4);
    return 4;
}

cosc_int32 cosc_write_bundle(
    void *buffer,
    cosc_int32 size,
    cosc_uint64 timetag,
    cosc_int32 psize
)
{
    cosc_int32 req = psize != 0 ? 20 : 16;
    if (psize > 0)
    {
        if (psize > COSC_SIZE_MAX - 4)
            return COSC_ESIZEMAX;
        if (psize < 16 || COSC_PAD(psize))
            return COSC_EPSIZE;
    }
    if (buffer)
    {
        if (size < req)
            return COSC_EOVERRUN;
        if (psize != 0)
        {
            if (psize > 0)
                cosc_store_int32(buffer, psize);
            else
                cosc_store_int32(buffer, 16);
            buffer = (char *)buffer + 4;
        }
        cosc_memcpy(buffer, "#bundle", 8);
        cosc_store_uint64((unsigned char *)buffer + 8, timetag);
    }
    return req;
}

static cosc_int32 cosc_read_packet_size(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 minimum,
    cosc_int32 *psize
)
{
    *psize = cosc_load_int32(buffer);
    if (*psize > COSC_SIZE_MAX - 4)
        return COSC_ESIZEMAX;
    if (*psize < minimum || COSC_PAD(*psize))
        return COSC_EPSIZE;
    if (*psize > size - 4)
        return COSC_EOVERRUN;
    return 0;
}

cosc_int32 cosc_read_bundle(
    const void *buffer,
    cosc_int32 size,
    cosc_uint64 *timetag,
    cosc_int32 *psize
)
{
    cosc_int32 req = 16;
    cosc_int32 limit = size;
    if (psize)
    {
        if (size < 4)
        {
            *psize = 0;
            return COSC_EOVERRUN;
        }
        *psize = cosc_load_int32(buffer);
        if (*psize > COSC_SIZE_MAX - 4)
            return COSC_ESIZEMAX;
        if (*psize < 0 || COSC_PAD(*psize))
            return COSC_EPSIZE;
        limit = *psize < size - 4 ? *psize : size - 4;
        buffer = (const char *)buffer + 4;
        req += 4;
    }
    // Identify the packet from the bytes present before applying the
    // bundle size checks, so a message always reports COSC_ETYPE.
    if (limit > 0 && cosc_memcmp(buffer, "#bundle", limit < 8 ? limit : 8) != 0)
        return COSC_ETYPE;
    if (psize)
    {
        if (*psize < 16)
            return COSC_EPSIZE;
        if (*psize > size - 4)
            return COSC_EOVERRUN;
    }
    else if (size < 16)
        return COSC_EOVERRUN;
    if (timetag)
        *timetag = cosc_load_uint64((const unsigned char *)buffer + 8);
    return req;
}

cosc_int32 cosc_write_signature(
    void *buffer,
    cosc_int32 size,
    const char *address,
    cosc_int32 address_n,
    const char *typetag,
    cosc_int32 typetag_n,
    cosc_int32 psize
)
{
    cosc_int32 req = 0, sz;
    if (psize > 0)
    {
        if (psize > COSC_SIZE_MAX - 4)
            return COSC_ESIZEMAX;
        if (psize < 8 || COSC_PAD(psize))
            return COSC_EPSIZE;
    }
    if (!cosc_typetag_has_prefix(typetag, typetag_n))
        return COSC_ETYPE;
    if (buffer && psize != 0 && size < 4)
        return COSC_EOVERRUN;
    if (psize != 0)
        req += 4;
    if (buffer)
        sz = cosc_write_string((unsigned char *)buffer + req, size - req, address, address_n, 0);
    else
        sz = cosc_write_string(0, 0, address, address_n, 0);
    if (sz < 0)
        return sz;
    if (sz > COSC_SIZE_MAX - req)
        return COSC_ESIZEMAX;
    req += sz;
    if (buffer)
        sz = cosc_write_string((unsigned char *)buffer + req, size - req, typetag, typetag_n, 0);
    else
        sz = cosc_write_string(0, 0, typetag, typetag_n, 0);
    if (sz < 0)
        return sz;
    if (sz > COSC_SIZE_MAX - req)
        return COSC_ESIZEMAX;
    req += sz;
    if (psize > 0)
    {
        if (psize < req - 4 || COSC_PAD(psize))
            return COSC_EPSIZE;
        if (buffer)
            cosc_store_int32(buffer, psize);
    }
    else if (psize < 0)
    {
        if (buffer)
            cosc_store_int32(buffer, req - 4);
    }
    return req;
}

cosc_int32 cosc_read_signature(
    const void *buffer,
    cosc_int32 size,
    const char **address,
    cosc_int32 *address_n,
    const char **typetag,
    cosc_int32 *typetag_n,
    cosc_int32 *psize
)
{
    cosc_int32 req = 0, sz, available = size;
    if (size < 8)
    {
        if (psize)
            *psize = size < 4 ? 0 : cosc_load_int32(buffer);
        return COSC_EOVERRUN;
    }
    if (psize)
    {
        cosc_int32 ret = cosc_read_packet_size(buffer, size, 8, psize);
        if (ret < 0)
            return ret;
        req += 4;
        available = *psize + 4;
    }
    const char *addr = (const char *)buffer + req;
    cosc_int32 addr_n;
    sz = cosc_read_string(addr, available - req, 0, 0, &addr_n);
    if (sz < 0)
        return sz;
    req += sz;
    const char *tt = (const char *)buffer + req;
    cosc_int32 tt_n;
    sz = cosc_read_string(tt, available - req, 0, 0, &tt_n);
    if (sz < 0)
        return sz;
    if (!cosc_typetag_has_prefix(tt, tt_n))
        return COSC_ETYPE;
    req += sz;
    if (address)
        *address = addr;
    if (address_n)
        *address_n = addr_n;
    if (typetag)
        *typetag = tt;
    if (typetag_n)
        *typetag_n = tt_n;
    return req;
}

cosc_int32 cosc_write_value(
    void *buffer,
    cosc_int32 size,
    cosc_int32 type,
    const union cosc_value *value
)
{
#if defined(COSC_NOINT64) || defined(COSC_NOFLOAT64)
    static const struct cosc_64bits zero64 = COSC_64BITS_INIT(0, 0);
#endif
    if (buffer)
    {
        switch (type)
        {
        case 'i': return cosc_write_int32(buffer, size, value ? value->i : 0);
        case 'r': return cosc_write_uint32(buffer, size, value ? value->r : 0);
        case 'f': return cosc_write_float32(buffer, size, value ? value->f : 0);
#ifdef COSC_NOINT64
        case 'h': return cosc_write_int64(buffer, size, value ? value->h : zero64);
        case 't': return cosc_write_uint64(buffer, size, value ? value->t : zero64);
#else
        case 'h': return cosc_write_int64(buffer, size, value ? value->h : 0);
        case 't': return cosc_write_uint64(buffer, size, value ? value->t : 0);
#endif
#ifdef COSC_NOFLOAT64
        case 'd': return cosc_write_float64(buffer, size, value ? value->d : zero64);
#else
        case 'd': return cosc_write_float64(buffer, size, value ? value->d : 0);
#endif
        case 'c': return cosc_write_char(buffer, size, value ? value->c : 0);
        case 'm': return cosc_write_midi(buffer, size, value ? value->m : 0);
        case 's':
        case 'S': return cosc_write_string(buffer, size, value ? value->s.s : 0, value ? value->s.length : 0, 0);
        case 'b': return cosc_write_blob(buffer, size, value ? value->b.b : 0, value ? value->b.size : 0);
        case 'T':
        case 'F':
        case 'N':
        case 'I': return 0;
        }
    }
    else
    {
        switch (type)
        {
        case 'i':
        case 'r':
        case 'f':
        case 'c':
        case 'm': return 4;
        case 'h':
        case 't':
        case 'd': return 8;
        case 's':
        case 'S': return cosc_write_string(0, 0, value ? value->s.s : 0, value ? value->s.length : 0, 0);
        case 'b': return  cosc_write_blob(0, 0, value ? value->b.b : 0, value ? value->b.size : 0);
        case 'T':
        case 'F':
        case 'N':
        case 'I': return 0;
        }
    }
    return COSC_ETYPE;
}

cosc_int32 cosc_read_value(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 type,
    union cosc_value *value
)
{
    switch (type)
    {
    case 'i': return cosc_read_int32(buffer, size, value ? &value->i : 0);
    case 'r': return cosc_read_uint32(buffer, size, value ? &value->r : 0);
    case 'f': return cosc_read_float32(buffer, size, value ? &value->f : 0);
    case 'h': return cosc_read_int64(buffer, size, value ? &value->h : 0);
    case 't': return cosc_read_uint64(buffer, size, value ? &value->t : 0);
    case 'd': return cosc_read_float64(buffer, size, value ? &value->d : 0);
    case 'c': return cosc_read_char(buffer, size, value ? &value->c : 0);
    case 'm': return cosc_read_midi(buffer, size, value ? value->m : 0);
    case 's':
    case 'S':
        {
            cosc_int32 length;
            cosc_int32 sz = cosc_read_string(buffer, size, 0, 0, &length);
            if (sz >= 0 && value)
            {
                value->s.s = (const char *)buffer;
                value->s.length = length;
            }
            return sz;
        }
    case 'b':
        if (value)
            return cosc_read_blob(buffer, size, 0, 0, &value->b.b, &value->b.size);
        return cosc_read_blob(buffer, size, 0, 0, 0, 0);
    case 'T':
    case 'F':
    case 'N':
    case 'I':
        return 0;
    }
    return COSC_ETYPE;
}

cosc_int32 cosc_write_values(
    void *buffer,
    cosc_int32 size,
    const char *types,
    cosc_int32 types_n,
    const union cosc_value *values,
    cosc_int32 values_n,
    cosc_int32 *value_count
)
{
    cosc_int32 tlen = 1, vlen = 0, req = 0;
#ifndef COSC_NOARRAY
    cosc_int32 array_start = 0;
    cosc_int32 payload = 0;
#endif
    if (!cosc_typetag_has_prefix(types, types_n))
    {
        if (value_count) *value_count = 0;
        return COSC_ETYPE;
    }
    while (tlen < types_n && types[tlen] != 0)
    {
        cosc_int32 sz;
#ifndef COSC_NOARRAY
        if (types[tlen] == '[')
        {
            if (array_start)
            {
                if (value_count) *value_count = vlen;
                return COSC_ETYPE;
            }
            tlen++;
            array_start = tlen;
            payload = 0;
            if (vlen >= values_n)
                while (tlen < types_n && cosc_type_is_valid(types[tlen], 0))
                    tlen++;
            continue;
        }
        if (types[tlen] == ']')
        {
            if (!array_start || (tlen + 1 < types_n && types[tlen + 1] != 0))
            {
                if (value_count) *value_count = vlen;
                return COSC_ETYPE;
            }
            if (vlen >= values_n || payload == 0)
                break;
            tlen = array_start;
            continue;
        }
#endif
        cosc_int32 available = buffer ? size - req : 0;
        if (values && vlen < values_n)
            sz = cosc_write_value(buffer, available, types[tlen], values + vlen);
        else
            sz = cosc_write_value(buffer, available, types[tlen], 0);
        if (sz < 0)
        {
            if (value_count) *value_count = vlen;
            return sz;
        }
        if (sz > COSC_SIZE_MAX - req)
        {
            if (value_count) *value_count = vlen;
            return COSC_ESIZEMAX;
        }
        req += sz;
        if (buffer)
            buffer = (char *)buffer + sz;
        tlen++;
        if (sz > 0)
        {
#ifndef COSC_NOARRAY
            payload++;
#endif
            vlen++;
        }
    }
    if (value_count) *value_count = vlen;
#ifndef COSC_NOARRAY
    if (array_start > 0 && (tlen >= types_n || types[tlen] != ']'))
        return COSC_ETYPE;
#endif
    return req;
}

cosc_int32 cosc_read_values(
    const void *buffer,
    cosc_int32 size,
    const char *types,
    cosc_int32 types_n,
    union cosc_value *values,
    cosc_int32 values_n,
    cosc_int32 *value_count,
    cosc_int32 exit_early
)
{
    cosc_int32 tlen = 1, vlen = 0, req = 0;
#ifndef COSC_NOARRAY
    cosc_int32 array_start = 0;
    cosc_int32 payload = 0;
#else
    (void)exit_early;
#endif
    if (!cosc_typetag_has_prefix(types, types_n))
    {
        if (value_count) *value_count = 0;
        return COSC_ETYPE;
    }
    while (tlen < types_n && types[tlen] != 0)
    {
        cosc_int32 sz;
#ifndef COSC_NOARRAY
        if (types[tlen] == '[')
        {
            if (array_start)
            {
                if (value_count) *value_count = vlen;
                return COSC_ETYPE;
            }
            tlen++;
            array_start = tlen;
            payload = 0;
            if (req == size || (exit_early && vlen >= values_n))
                while (tlen < types_n && cosc_type_is_valid(types[tlen], 0))
                    tlen++;
            continue;
        }
        if (types[tlen] == ']')
        {
            if (!array_start || (tlen + 1 < types_n && types[tlen + 1] != 0))
            {
                if (value_count) *value_count = vlen;
                return COSC_ETYPE;
            }
            if ((vlen >= values_n && exit_early) || req >= size || payload == 0)
                break;
            tlen = array_start;
            continue;
        }
#endif
        if (values && vlen < values_n && cosc_type_is_payload(types[tlen]))
            sz = cosc_read_value(buffer, size - req, types[tlen], values + vlen);
        else
            sz = cosc_read_value(buffer, size - req, types[tlen], 0);
        if (sz < 0)
        {
            if (value_count) *value_count = vlen;
            return sz;
        }
        if (sz > COSC_SIZE_MAX - req)
        {
            if (value_count) *value_count = vlen;
            return COSC_ESIZEMAX;
        }
        req += sz;
        if (buffer)
            buffer = (const char *)buffer + sz;
        tlen++;
        if (sz > 0)
        {
#ifndef COSC_NOARRAY
            payload++;
#endif
            vlen++;
        }
    }
    if (value_count) *value_count = vlen;
#ifndef COSC_NOARRAY
    if (array_start && (tlen >= types_n || types[tlen] != ']'))
        return COSC_ETYPE;
#endif
    return req;
}

static const union cosc_value *cosc_message_values(const struct cosc_message *message)
{
    if (message->values_n <= 0)
        return 0;
    const union cosc_value *values;
    cosc_memcpy(&values, &message->values, sizeof(values));
    return values;
}

cosc_int32 cosc_write_message(
    void *buffer,
    cosc_int32 size,
    const struct cosc_message *message,
    cosc_int32 psize,
    cosc_int32 *value_count
)
{
    cosc_int32 req = 0, sz;
    struct cosc_message tmp_message = {0, 0, ",", 1, {0}, 0};

    if (!message)
        message = &tmp_message;
    if (!cosc_typetag_validate(message->typetag, message->typetag_n, 0))
    {
        if (value_count) *value_count = 0;
        return COSC_ETYPE;
    }
    sz = cosc_write_signature(
        buffer ? buffer : 0, buffer ? size - req : 0,
        message->address, message->address_n,
        message->typetag, message->typetag_n,
        psize
    );
    if (sz < 0)
    {
        if (value_count) *value_count = 0;
        return sz;
    }
    if (sz > COSC_SIZE_MAX - req)
    {
        if (value_count) *value_count = 0;
        return COSC_ESIZEMAX;
    }
    req += sz;
    sz = cosc_write_values(
        buffer ? (unsigned char *)buffer + req : 0, buffer ? size - req : 0,
        message->typetag, message->typetag_n,
        cosc_message_values(message), message->values_n,
        value_count
    );
    if (sz < 0)
        return sz;
    if (sz > COSC_SIZE_MAX - req)
        return COSC_ESIZEMAX;
    req += sz;
    if (psize > 0 && psize != req - 4)
        return COSC_EPSIZE;
    if (buffer && psize < 0)
        cosc_write_int32(buffer, 4, req - 4);
    return req;
}

cosc_int32 cosc_read_message(
    const void *buffer,
    cosc_int32 size,
    struct cosc_message *message,
    cosc_int32 *psize,
    cosc_int32 *value_count,
    cosc_int32 exit_early
)
{
    cosc_int32 req = 0, sz;
#ifdef __cplusplus
    struct cosc_message tmp_message{};
#else
    struct cosc_message tmp_message = {0};
#endif
    if (!message)
        message = &tmp_message;
    const char *address, *typetag;
    cosc_int32 address_n, typetag_n;
    sz = cosc_read_signature(
        buffer, size - req,
        &address, &address_n,
        &typetag, &typetag_n,
        psize
    );
    if (sz < 0)
    {
        if (value_count) *value_count = 0;
        return sz;
    }
    if (sz > COSC_SIZE_MAX - req)
    {
        if (value_count) *value_count = 0;
        return COSC_ESIZEMAX;
    }
    if (!cosc_typetag_validate(typetag, typetag_n, 0))
    {
        if (value_count) *value_count = 0;
        return COSC_ETYPE;
    }
    req += sz;
    buffer = (const char *)buffer + sz;
    if (psize)
        size = *psize + 4;
    sz = cosc_read_values(
        buffer, size - req,
        typetag, typetag_n,
        message->values_n > 0 ? message->values.read : 0, message->values_n,
        value_count, exit_early
    );
    if (sz < 0)
        return sz;
    if (sz > COSC_SIZE_MAX - req)
        return COSC_ESIZEMAX;
    req += sz;
    message->address = address;
    message->address_n = address_n;
    message->typetag = typetag;
    message->typetag_n = typetag_n;
    return psize ? *psize + 4 : req;
}

#if !defined(COSC_NOSTDLIB) && !defined(COSC_NODUMP)

#ifdef __cplusplus
#include <cstdio>
#include <climits>
#else
#include <stdio.h>
#include <limits.h>
#endif

#ifdef COSC_NOINT64
#define COSC_DUMP_INT(v_) ((long)(v_))
#define COSC_DUMP_UINT(v_) ((unsigned long)(v_))
#define COSC_DUMP_D "%ld"
#define COSC_DUMP_U "%lu"
#define COSC_DUMP_X2 "%02lx"
#define COSC_DUMP_X8 "%08lx"
#else
#define COSC_DUMP_INT(v_) ((long long)(v_))
#define COSC_DUMP_UINT(v_) ((unsigned long long)(v_))
#define COSC_DUMP_D "%lld"
#define COSC_DUMP_U "%llu"
#define COSC_DUMP_X2 "%02llx"
#define COSC_DUMP_X8 "%08llx"
#endif

static int cosc_dump_precision(cosc_int32 length)
{
    if (length <= 0)
        return 0;
    return length > INT_MAX ? INT_MAX : (int)length;
}

static cosc_int32 cosc_dump_add(cosc_int32 len, cosc_int32 add)
{
    if (add < 0)
        return len;
    return add > COSC_SIZE_MAX - len ? COSC_SIZE_MAX : len + add;
}

cosc_int32 cosc_value_dump(
    char *s,
    cosc_int32 n,
    cosc_int32 type,
    const union cosc_value *value
)
{
    if (!s || n <= 0)
    {
        s = 0;
        n = 0;
    }
    switch (type)
    {
    case 'i': return cosc_dump_add(0, snprintf(s, n, COSC_DUMP_D, COSC_DUMP_INT(value->i)));
#ifdef COSC_NOFLOAT32
    case 'f': return cosc_dump_add(0, snprintf(s, n, "0x" COSC_DUMP_X8, COSC_DUMP_UINT(value->f)));
#else
    case 'f': return cosc_dump_add(0, snprintf(s, n, "%f", (double)value->f));
#endif
    case 'S':
    case 's':
        return cosc_dump_add(0, snprintf(s, n, "\"%.*s\"",
            cosc_dump_precision(value->s.length), value->s.s ? value->s.s : ""));
#ifdef COSC_NOINT64
    case 'h': return cosc_dump_add(0, snprintf(s, n, "0x" COSC_DUMP_X8 " " COSC_DUMP_X8,
        COSC_DUMP_UINT(COSC_64BITS_HI(&value->h)), COSC_DUMP_UINT(COSC_64BITS_LO(&value->h))));
    case 't': return cosc_dump_add(0, snprintf(s, n, "0x" COSC_DUMP_X8 " " COSC_DUMP_X8,
        COSC_DUMP_UINT(COSC_64BITS_HI(&value->t)), COSC_DUMP_UINT(COSC_64BITS_LO(&value->t))));
#else
    case 'h': return cosc_dump_add(0, snprintf(s, n, COSC_DUMP_D, COSC_DUMP_INT(value->h)));
    case 't': return cosc_dump_add(0, snprintf(s, n, COSC_DUMP_U, COSC_DUMP_UINT(value->t)));
#endif
#ifdef COSC_NOFLOAT64
    case 'd': return cosc_dump_add(0, snprintf(s, n, "0x" COSC_DUMP_X8 " " COSC_DUMP_X8,
        COSC_DUMP_UINT(COSC_64BITS_HI(&value->d)), COSC_DUMP_UINT(COSC_64BITS_LO(&value->d))));
#else
    case 'd': return cosc_dump_add(0, snprintf(s, n, "%f", (double)value->d));
#endif
    case 'c':
        if (value->c >= 32 && value->c < 127)
            return cosc_dump_add(0, snprintf(s, n, "'%c'", (int)value->c));
        return cosc_dump_add(0, snprintf(s, n, "'0x" COSC_DUMP_X2 "'", COSC_DUMP_UINT(value->c & 0xff)));
    case 'r': return cosc_dump_add(0, snprintf(s, n, COSC_DUMP_U, COSC_DUMP_UINT(value->r)));
    case 'm': return cosc_dump_add(0, snprintf(s, n,
        "{0x" COSC_DUMP_X2 " 0x" COSC_DUMP_X2 " 0x" COSC_DUMP_X2 " 0x" COSC_DUMP_X2 "}",
        COSC_DUMP_UINT(value->m[0]), COSC_DUMP_UINT(value->m[1]),
        COSC_DUMP_UINT(value->m[2]), COSC_DUMP_UINT(value->m[3])));
    case 'T': return cosc_dump_add(0, snprintf(s, n, "true"));
    case 'F': return cosc_dump_add(0, snprintf(s, n, "false"));
    case 'N': return cosc_dump_add(0, snprintf(s, n, "nil"));
    case 'I': return cosc_dump_add(0, snprintf(s, n, "inf"));
    }

    if (type == 'b')
    {
        cosc_int32 size = value->b.size > 0 ? value->b.size : 0;
        cosc_int32 len = cosc_dump_add(0, snprintf(s, n, "(" COSC_DUMP_D "){", COSC_DUMP_INT(size)));
        for (cosc_int32 i = 0; i < size; i++)
        {
            if (len >= n)
            {
                cosc_int32 rest = size - i;
                cosc_int32 add = rest > (COSC_SIZE_MAX - len) / 3 ? COSC_SIZE_MAX : rest * 3 - (i ? 0 : 1);
                len = cosc_dump_add(len, add);
                break;
            }
            len = cosc_dump_add(len, snprintf(s + len, n - len,
                i ? " " COSC_DUMP_X2 : COSC_DUMP_X2,
                COSC_DUMP_UINT(value->b.b ? ((const unsigned char *)value->b.b)[i] : 0)));
        }
        return cosc_dump_add(len, snprintf(len < n ? s + len : 0, len < n ? n - len : 0, "}"));
    }

    if (s && n > 0)
        s[0] = 0;
    return 0;
}

cosc_int32 cosc_message_dump(
    char *s,
    cosc_int32 n,
    const struct cosc_message *message,
    cosc_int32 value_count
)
{
    if (!s || n <= 0)
    {
        s = 0;
        n = 0;
    }
    const union cosc_value *values = value_count > 0 ? cosc_message_values(message) : 0;
    cosc_int32 array_members;
    cosc_int32 payloads = cosc_typetag_payload(0, 0, message->typetag, message->typetag_n, &array_members);
    if (payloads < 0)
    {
        if (s) s[0] = 0;
        return 0;
    }
    if (value_count > message->values_n)
        value_count = message->values_n;
    if (value_count < 0)
        value_count = 0;
    if (value_count > payloads && (!array_members
        || !cosc_typetag_validate(message->typetag, message->typetag_n, 0)))
        value_count = payloads;
    cosc_int32 len = cosc_dump_add(0, snprintf(s, n,
        "<\"%.*s\" \"%.*s\" (" COSC_DUMP_D ")[",
        cosc_dump_precision(message->address_n),
        message->address ? message->address : "",
        cosc_dump_precision(message->typetag_n),
        message->typetag ? message->typetag : "",
        COSC_DUMP_INT(value_count)));
    cosc_int32 tindex = 0;
    cosc_int32 array_start = 0;
    for (cosc_int32 i = 0; i < value_count; i++)
    {
        while (tindex < message->typetag_n && !cosc_type_is_payload(message->typetag[tindex]))
        {
            if (value_count > payloads && message->typetag[tindex] == ']')
                tindex = array_start;
            else
                tindex++;
        }
        if (tindex >= message->typetag_n)
            break;
        if (i == payloads - array_members)
            array_start = tindex;
        if (i > 0)
            len = cosc_dump_add(len, snprintf(len < n ? s + len : 0, len < n ? n - len : 0, ", "));
        len = cosc_dump_add(len, cosc_value_dump(
            len < n ? s + len : 0, len < n ? n - len : 0,
            message->typetag[tindex],
            values + i
        ));
        tindex++;
    }
    return cosc_dump_add(len, snprintf(len < n ? s + len : 0, len < n ? n - len : 0, "]>"));
}

#undef COSC_DUMP_INT
#undef COSC_DUMP_UINT
#undef COSC_DUMP_D
#undef COSC_DUMP_U
#undef COSC_DUMP_X2
#undef COSC_DUMP_X8

#endif /* !COSC_NODUMP && !COSC_NOSTDLIB */

#if !defined(COSC_NOWRITER) || !defined(COSC_NOREADER)

#define COSC_SERIAL_DOPSIZE(serial_) ((serial_)->level >= 0 || ((serial_)->flags & COSC_SERIAL_PSIZE))

static void cosc_serial_setup(
    struct cosc_serial *serial,
    void *wbuffer,
    const void *rbuffer,
    cosc_int32 buffer_size,
    struct cosc_level *levels,
    cosc_int32 level_max,
    cosc_uint32 flags
)
{
    if (buffer_size < 0)
        buffer_size = 0;
    else if (buffer_size > COSC_SIZE_MAX)
        buffer_size = COSC_SIZE_MAX;
    if (wbuffer)
    {
        serial->wbuffer = (unsigned char *)wbuffer;
        serial->buffer_size = buffer_size;
        serial->rbuffer = 0;
    }
    else
    {
        serial->rbuffer = (const unsigned char *)rbuffer;
        serial->buffer_size = rbuffer ? buffer_size : 0;
        serial->wbuffer = 0;
    }
    serial->levels = levels;
    serial->level_max = levels && level_max > 0 ? level_max : 0;
    serial->level = -1;
    serial->size = 0;
    serial->flags = flags;
}

static cosc_int32 cosc_serial_next_msgtype(
    struct cosc_serial *serial
)
{
    if (serial->level < 0)
        return 0;
    if (serial->levels[serial->level].type != COSC_LEVEL_TYPE_MESSAGE)
        return 0;
    const unsigned char *buffer = COSC_SERIAL_ISREADER(serial) ? serial->rbuffer : serial->wbuffer;
    cosc_int32 offset = serial->levels[serial->level].ttstart;
    offset += serial->levels[serial->level].ttindex;
    if (!buffer[offset])
        return 0;
    offset++;
    if (offset >= serial->levels[serial->level].ttend)
        return 0;
    serial->levels[serial->level].ttindex = offset - serial->levels[serial->level].ttstart;
    return buffer[offset];
}

static cosc_int32 cosc_serial_get_offset(
    const struct cosc_serial *serial
)
{
    if (serial->level < 0)
        return serial->size;
    return serial->levels[serial->level].start + serial->levels[serial->level].size;
}

static cosc_int32 cosc_serial_can_start_level(
    const struct cosc_serial *serial,
    cosc_int32 level_type
)
{
    if (serial->level >= serial->level_max - 1)
        return COSC_ELEVELMAX;
    if (serial->level < 0)
    {
        if (level_type == COSC_LEVEL_TYPE_BLOB)
            return COSC_ELEVELTYPE;
        return 0;
    }
    if (level_type == COSC_LEVEL_TYPE_BLOB)
    {
        if (serial->levels[serial->level].type == COSC_LEVEL_TYPE_MESSAGE)
            return cosc_serial_get_msgtype(serial) == 'b' ? 0 : COSC_EMSGTYPE;
        return serial->levels[serial->level].type == COSC_LEVEL_TYPE_BLOB
            ? 0 : COSC_ELEVELTYPE;
    }
    if (level_type == COSC_LEVEL_TYPE_BUNDLE
        || level_type == COSC_LEVEL_TYPE_MESSAGE)
        return serial->levels[serial->level].type == COSC_LEVEL_TYPE_BUNDLE
            || serial->levels[serial->level].type == COSC_LEVEL_TYPE_BLOB
            ? 0 : COSC_ELEVELTYPE;
    return COSC_ELEVELTYPE;
}

static cosc_int32 cosc_serial_start_level(
    struct cosc_serial *serial,
    cosc_int32 level_type
)
{
    cosc_int32 allowed = cosc_serial_can_start_level(serial, level_type);
    if (allowed < 0)
        return allowed;
    cosc_int32 req_size = 0;
    switch (level_type)
    {
    case COSC_LEVEL_TYPE_BUNDLE:
        if (serial->level < 0 && serial->size > 0 && !(serial->flags & COSC_SERIAL_PSIZE))
            return COSC_EPSIZEFLAG;
        req_size = 16;
        break;
    case COSC_LEVEL_TYPE_MESSAGE:
        if (serial->level < 0 && serial->size > 0 && !(serial->flags & COSC_SERIAL_PSIZE))
            return COSC_EPSIZEFLAG;
        req_size = 8;
        break;
    case COSC_LEVEL_TYPE_BLOB:
        break;
    default:
        return COSC_ELEVELTYPE;
    }
    if (serial->level >= 0 || (serial->flags & COSC_SERIAL_PSIZE)
        || level_type == COSC_LEVEL_TYPE_BLOB)
        req_size += 4;

    struct cosc_level *level = &serial->levels[serial->level + 1];
    level->start = cosc_serial_get_offset(serial);
    level->size_max = cosc_serial_get_available(serial);
    if (req_size > level->size_max)
        return COSC_EOVERRUN;
    level->type = level_type;
    level->size = 0;
    level->ttstart = 0;
    level->ttindex = 0;
    level->ttend = 0;
    serial->level++;
    return serial->level;
}

static void cosc_serial_end_level(
    struct cosc_serial *serial
)
{
    if (serial->level > 0)
        serial->levels[serial->level - 1].size += serial->levels[serial->level].size;
    else
        serial->size += serial->levels[serial->level].size;
    serial->level--;
}

static cosc_int32 cosc_serial_accepts(
    const struct cosc_serial *serial,
    cosc_int32 type
)
{
    if (serial->level < 0)
        return COSC_ELEVELTYPE;
    if (serial->levels[serial->level].type == COSC_LEVEL_TYPE_MESSAGE)
    {
        if (type == 'S')
            type = 's';
        cosc_int32 t = cosc_serial_get_msgtype(serial);
        if (t == 'S')
            t = 's';
        if (t != type)
            return COSC_EMSGTYPE;
    }
    else if (serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    return serial->levels[serial->level].start + serial->levels[serial->level].size;
}

static cosc_int32 cosc_serial_start_scalar(
    struct cosc_serial *serial,
    cosc_int32 type,
    cosc_int32 size
)
{
    cosc_int32 offset = cosc_serial_accepts(serial, type);
    if (offset < 0)
        return offset;
    if (size > cosc_serial_get_available(serial))
        return COSC_EOVERRUN;
    return offset;
}

static cosc_int32 cosc_serial_end_scalar(
    struct cosc_serial *serial,
    cosc_int32 size
)
{
    serial->levels[serial->level].size += size;
    cosc_serial_next_msgtype(serial);
    return size;
}

static cosc_int32 cosc_serial_repeat(
    struct cosc_serial *serial
)
{
#ifndef COSC_NOARRAY
    cosc_int32 type = cosc_serial_get_msgtype(serial);
    if (type <= 0)
        return type;
    if (type != ']')
        return COSC_EMSGTYPE;
    const char *buffer = (const char *)(COSC_SERIAL_ISREADER(serial) ? serial->rbuffer : serial->wbuffer);
    cosc_int32 offset = serial->levels[serial->level].ttstart;
    offset += serial->levels[serial->level].ttindex;
    while (offset > serial->levels[serial->level].ttstart + 1 && buffer[offset] != '[')
        offset--;
    if (buffer[offset] != '[')
        return COSC_EMSGTYPE;
    serial->levels[serial->level].ttindex = offset - serial->levels[serial->level].ttstart;
#else
    (void)serial;
#endif
    return 0;
}

cosc_int32 cosc_serial_get_buffer_size(
    const struct cosc_serial *serial
)
{
    return serial->buffer_size;
}

cosc_int32 cosc_serial_get_size(
    const struct cosc_serial *serial
)
{
    if (serial->level < 0)
        return serial->size;
    return serial->levels[serial->level].start + serial->levels[serial->level].size;
}

cosc_int32 cosc_serial_get_available(
    const struct cosc_serial *serial
)
{
    if (serial->level < 0)
        return serial->buffer_size - serial->size;
    return serial->levels[serial->level].size_max - serial->levels[serial->level].size;
}

cosc_int32 cosc_serial_get_level(
    const struct cosc_serial *serial
)
{
    return serial->level;
}

cosc_int32 cosc_serial_get_msgtype(
    const struct cosc_serial *serial
)
{
    if (serial->level < 0
        || serial->levels[serial->level].type != COSC_LEVEL_TYPE_MESSAGE)
        return COSC_ELEVELTYPE;
    cosc_int32 tt = serial->levels[serial->level].ttstart;
    tt += serial->levels[serial->level].ttindex;
    if (tt >= serial->levels[serial->level].ttend)
        return 0;
    if (COSC_SERIAL_ISREADER(serial))
        return serial->rbuffer[tt];
    return serial->wbuffer[tt];
}

void cosc_serial_reset(
    struct cosc_serial *serial
)
{
    serial->size = 0;
    serial->level = -1;
}

#endif /* !COSC_NOWRITER && !COSC_NOREADER */

#ifndef COSC_NOWRITER

void cosc_writer_setup(
    struct cosc_serial *serial,
    void *buffer,
    cosc_int32 buffer_size,
    struct cosc_level *levels,
    cosc_int32 level_max,
    cosc_uint32 flags
)
{
    cosc_serial_setup(serial, buffer, 0, buffer_size, levels, level_max, flags);
}

cosc_int32 cosc_writer_start_bundle(
    struct cosc_serial *serial,
    cosc_uint64 timetag
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (!use_psize && serial->size > 0)
        return COSC_EPSIZEFLAG;
    cosc_int32 allowed = cosc_serial_can_start_level(serial, COSC_LEVEL_TYPE_BUNDLE);
    if (allowed < 0)
        return allowed;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 sz = cosc_write_bundle(serial->wbuffer + offset, available, timetag, use_psize ? -1 : 0);
    if (sz < 0)
        return sz;
    cosc_int32 level = cosc_serial_start_level(serial, COSC_LEVEL_TYPE_BUNDLE);
    if (level < 0)
        return level;
    serial->levels[level].size += sz;
    return sz;
}

cosc_int32 cosc_writer_end_bundle(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_BUNDLE)
        return COSC_ELEVELTYPE;
    if (serial->level > 0 || (serial->flags & COSC_SERIAL_PSIZE))
        cosc_store_int32(serial->wbuffer + serial->levels[serial->level].start, serial->levels[serial->level].size - 4);
    cosc_serial_end_level(serial);
    return 0;
}

cosc_int32 cosc_writer_start_message(
    struct cosc_serial *serial,
    const char *address,
    cosc_int32 address_n,
    const char *typetag,
    cosc_int32 typetag_n
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (!use_psize && serial->size > 0)
        return COSC_EPSIZEFLAG;
    cosc_int32 allowed = cosc_serial_can_start_level(serial, COSC_LEVEL_TYPE_MESSAGE);
    if (allowed < 0)
        return allowed;
    if (!cosc_typetag_validate(typetag, typetag_n, 0))
        return COSC_ETYPE;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 req = 0;
    if (available < 8)
        return COSC_EOVERRUN;
    if (use_psize)
        req += 4;
    cosc_int32 address_size = cosc_write_string(serial->wbuffer + offset + req, available - req, address, address_n, 0);
    if (address_size < 0)
        return address_size;
    req += address_size;
    cosc_int32 typetag_size = cosc_write_string(serial->wbuffer + offset + req, available - req, typetag, typetag_n, 0);
    if (typetag_size < 0)
        return typetag_size;
    req += typetag_size;
    if (use_psize)
        cosc_store_int32(serial->wbuffer + offset, req - 4);
    cosc_int32 level = cosc_serial_start_level(serial, COSC_LEVEL_TYPE_MESSAGE);
    if (level < 0)
        return level;
    serial->levels[level].size += req;
    serial->levels[level].ttstart = serial->levels[level].start + address_size;
    if (use_psize)
        serial->levels[level].ttstart += 4;
    serial->levels[level].ttend = serial->levels[level].ttstart + typetag_size;
    cosc_serial_next_msgtype(serial);
    return req;
}

cosc_int32 cosc_writer_end_message(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_MESSAGE)
        return COSC_ELEVELTYPE;
    cosc_int32 add = 0;
    cosc_int32 t;
    while ((t = cosc_serial_get_msgtype(serial)) != 0)
    {
        if (t == '[' || t == ']')
            break;
        cosc_int32 sz = cosc_writer_skip(serial);
        if (sz < 0)
            return sz;
        add += sz;
    }
    if (serial->level > 0 || (serial->flags & COSC_SERIAL_PSIZE))
        cosc_store_int32(serial->wbuffer + serial->levels[serial->level].start, serial->levels[serial->level].size - 4);
    cosc_serial_end_level(serial);
    return add;
}

cosc_int32 cosc_writer_start_blob(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 allowed = cosc_serial_can_start_level(serial, COSC_LEVEL_TYPE_BLOB);
    if (allowed < 0)
        return allowed;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 sz = cosc_write_int32(serial->wbuffer + offset, available, 0);
    if (sz < 0)
        return sz;
    cosc_int32 level = cosc_serial_start_level(serial, COSC_LEVEL_TYPE_BLOB);
    if (level < 0)
        return level;
    serial->levels[level].size += sz;
    return sz;
}

cosc_int32 cosc_writer_end_blob(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 pad = COSC_PAD(serial->levels[serial->level].size);
    if (pad > available)
        return COSC_EOVERRUN;
    if (serial->level > 0 || (serial->flags & COSC_SERIAL_PSIZE))
        cosc_store_int32(serial->wbuffer + serial->levels[serial->level].start, serial->levels[serial->level].size - 4);
    cosc_memset(serial->wbuffer + serial->levels[serial->level].start + serial->levels[serial->level].size, 0, pad);
    serial->levels[serial->level].size += pad;
    cosc_serial_end_level(serial);
    cosc_serial_next_msgtype(serial);
    return pad;
}

cosc_int32 cosc_writer_uint32(
    struct cosc_serial *serial,
    cosc_uint32 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'r', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_uint32(serial->wbuffer + offset, 4, value));
}

cosc_int32 cosc_writer_int32(
    struct cosc_serial *serial,
    cosc_int32 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'i', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_int32(serial->wbuffer + offset, 4, value));
}

cosc_int32 cosc_writer_float32(
    struct cosc_serial *serial,
    cosc_float32 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'f', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_float32(serial->wbuffer + offset, 4, value));
}

cosc_int32 cosc_writer_uint64(
    struct cosc_serial *serial,
    cosc_uint64 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 't', 8);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_uint64(serial->wbuffer + offset, 8, value));
}

cosc_int32 cosc_writer_int64(
    struct cosc_serial *serial,
    cosc_int64 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'h', 8);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_int64(serial->wbuffer + offset, 8, value));
}

cosc_int32 cosc_writer_float64(
    struct cosc_serial *serial,
    cosc_float64 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'd', 8);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_float64(serial->wbuffer + offset, 8, value));
}

cosc_int32 cosc_writer_string(
    struct cosc_serial *serial,
    const char *value,
    cosc_int32 value_n,
    cosc_int32 *length
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_accepts(serial, 's');
    if (offset < 0)
        return offset;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 sz = cosc_write_string(serial->wbuffer + offset, available, value, value_n, length);
    if (sz < 0)
        return sz;
    serial->levels[serial->level].size += sz;
    cosc_serial_next_msgtype(serial);
    return sz;
}

cosc_int32 cosc_writer_blob(
    struct cosc_serial *serial,
    const void *value,
    cosc_int32 value_n
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_accepts(serial, 'b');
    if (offset < 0)
        return offset;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 sz = cosc_write_blob(serial->wbuffer + offset, available, value, value_n);
    if (sz < 0)
        return sz;
    serial->levels[serial->level].size += sz;
    cosc_serial_next_msgtype(serial);
    return sz;
}

cosc_int32 cosc_writer_char(
    struct cosc_serial *serial,
    cosc_int32 value
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'c', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_char(serial->wbuffer + offset, 4, value));
}

cosc_int32 cosc_writer_midi(
    struct cosc_serial *serial,
    const unsigned char value[4]
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'm', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_write_midi(serial->wbuffer + offset, 4, value));
}

cosc_int32 cosc_writer_value(
    struct cosc_serial *serial,
    cosc_int32 type,
    const union cosc_value *value
)
{
#if defined(COSC_NOINT64) || defined(COSC_NOFLOAT64)
#ifndef __cplusplus
    static const struct cosc_64bits zero = {0};
#else
    static const struct cosc_64bits zero = {};
#endif
#endif
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    switch (type)
    {
    case 'i': return cosc_writer_int32(serial, value ? value->i : 0);
    case 'f': return cosc_writer_float32(serial, value ? value->f : 0);
    case 's':
    case 'S': return cosc_writer_string(serial, value ? value->s.s : 0, value ? value->s.length : 0, 0);
    case 'b': return cosc_writer_blob(serial, value ? value->b.b : 0, value ? value->b.size : 0);
#ifndef COSC_NOINT64
    case 'h': return cosc_writer_int64(serial, value ? value->h : 0);
    case 't': return cosc_writer_uint64(serial, value ? value->t : 0);
#else
    case 'h': return cosc_writer_int64(serial, value ? value->h : zero);
    case 't': return cosc_writer_uint64(serial, value ? value->t : zero);
#endif
#ifndef COSC_NOFLOAT64
    case 'd': return cosc_writer_float64(serial, value ? value->d : 0);
#else
    case 'd': return cosc_writer_float64(serial, value ? value->d : zero);
#endif
    case 'c': return cosc_writer_char(serial, value ? value->c : 0);
    case 'r': return cosc_writer_uint32(serial, value ? value->r : 0);
    case 'm': return cosc_writer_midi(serial, value ? value->m : 0);
#ifndef COSC_NOARRAY
    case '[':
    case ']':
#endif
    case 'T':
    case 'F':
    case 'N':
    case 'I':
        {
            cosc_int32 offset = cosc_serial_accepts(serial, type);
            if (offset < 0)
                return offset;
        }
        cosc_serial_next_msgtype(serial);
        return 0;
    }
    return COSC_ETYPE;
}

cosc_int32 cosc_writer_message(
    struct cosc_serial *serial,
    const struct cosc_message *message,
    cosc_int32 *value_count
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
    {
        if (value_count) *value_count = 0;
        return COSC_EINVAL;
    }
    if (serial->level >= 0
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BUNDLE
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
    {
        if (value_count) *value_count = 0;
        return COSC_ELEVELTYPE;
    }
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (serial->level < 0 && serial->size > 0 && !use_psize)
    {
        if (value_count) *value_count = 0;
        return COSC_EPSIZEFLAG;
    }
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 sz = cosc_write_message(serial->wbuffer + offset, available, message, use_psize ? -1 : 0, value_count);
    if (sz < 0)
        return sz;
    if (serial->level >= 0)
        serial->levels[serial->level].size += sz;
    else
        serial->size += sz;
    return sz;
}

cosc_int32 cosc_writer_bytes(
    struct cosc_serial *serial,
    const void *value,
    cosc_int32 value_n
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    cosc_int32 available = cosc_serial_get_available(serial);
    if (value_n > available)
        return COSC_EOVERRUN;
    else if (value_n < 0)
        value_n = 0;
    cosc_int32 offset = cosc_serial_get_offset(serial);
    if (value)
        cosc_memcpy(serial->wbuffer + offset, value, value_n);
    else
        cosc_memset(serial->wbuffer + offset, 0, value_n);
    serial->levels[serial->level].size += value_n;
    return value_n;
}

cosc_int32 cosc_writer_skip(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    cosc_int32 type = cosc_serial_get_msgtype(serial);
    if (type <= 0)
        return type;
#ifndef COSC_NOARRAY
    if (type == '[' || type == ']')
    {
        cosc_serial_next_msgtype(serial);
        return 0;
    }
#endif
    return cosc_writer_value(serial, type, 0);
}

cosc_int32 cosc_writer_repeat(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISWRITER(serial))
        return COSC_EINVAL;
    return cosc_serial_repeat(serial);
}

#endif /* !COSC_NOWRITER */

#ifndef COSC_NOREADER

void cosc_reader_setup(
    struct cosc_serial *serial,
    const void *buffer,
    cosc_int32 buffer_size,
    struct cosc_level *levels,
    cosc_int32 level_max,
    cosc_uint32 flags
)
{
    cosc_serial_setup(serial, 0, buffer, buffer_size, levels, level_max, flags);
}

#ifndef COSC_NOARRAY
// Step past the current '['. With no bytes left the array has zero
// groups, so skip past its ']' instead of entering a group.
static cosc_int32 cosc_reader_array_start(
    struct cosc_serial *serial
)
{
    if (cosc_serial_get_msgtype(serial) == '[' && cosc_serial_get_available(serial) <= 0)
    {
        cosc_int32 t;
        while ((t = cosc_serial_next_msgtype(serial)) > 0 && t != ']')
            ;
    }
    cosc_serial_next_msgtype(serial);
    return 0;
}

// Step past the current ']'. The array is always last in the typetag, so
// any bytes left in the message belong to further groups: move back to
// '[' while bytes remain, otherwise end the array. A group without
// payload types also ends the array, since repeating it would never
// consume any bytes.
static cosc_int32 cosc_reader_array_end(
    struct cosc_serial *serial
)
{
    if (cosc_serial_get_msgtype(serial) == ']' && cosc_serial_get_available(serial) > 0)
    {
        const struct cosc_level *level = &serial->levels[serial->level];
        cosc_int32 offset = level->ttstart + level->ttindex;
        while (offset > level->ttstart + 1 && serial->rbuffer[offset] != '[')
        {
            offset--;
            if (cosc_type_is_payload(serial->rbuffer[offset]))
                return cosc_serial_repeat(serial);
        }
    }
    cosc_serial_next_msgtype(serial);
    return 0;
}
#endif

cosc_int32 cosc_reader_skip_element(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    if (serial->level >= 0
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BUNDLE
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    if (!COSC_SERIAL_DOPSIZE(serial))
        return COSC_EPSIZEFLAG;

    cosc_int32 available = cosc_serial_get_available(serial);
    if (available < 4)
        return COSC_EOVERRUN;
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 psize;
    cosc_int32 ret = cosc_read_packet_size(serial->rbuffer + offset, available, 0, &psize);
    if (ret < 0)
        return ret;

    cosc_int32 sz = psize + 4;
    if (serial->level >= 0)
        serial->levels[serial->level].size += sz;
    else
        serial->size += sz;
    return sz;
}

cosc_int32 cosc_reader_peek_bundle(
    struct cosc_serial *serial,
    cosc_uint64 *timetag,
    cosc_int32 *psize
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    if (serial->level >= 0
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BUNDLE
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (!use_psize && serial->size > 0)
        return COSC_EPSIZEFLAG;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 tmp_psize = 0;
    cosc_int32 sz = cosc_read_bundle(serial->rbuffer + offset, available, timetag, use_psize ? &tmp_psize : 0);
    if (psize)
        *psize = tmp_psize;
    return sz;
}

cosc_int32 cosc_reader_start_bundle(
    struct cosc_serial *serial,
    cosc_uint64 *timetag
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (!use_psize && serial->size > 0)
        return COSC_EPSIZEFLAG;
    cosc_int32 allowed = cosc_serial_can_start_level(serial, COSC_LEVEL_TYPE_BUNDLE);
    if (allowed < 0)
        return allowed;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 psize = 0;
    cosc_uint64 tag;
    cosc_int32 sz = cosc_read_bundle(serial->rbuffer + offset, available, &tag, use_psize ? &psize : 0);
    if (sz < 0)
        return sz;
    cosc_int32 level = cosc_serial_start_level(serial, COSC_LEVEL_TYPE_BUNDLE);
    if (level < 0)
        return level;
    if (timetag)
        *timetag = tag;
    serial->levels[level].size += sz;
    if (use_psize)
        serial->levels[level].size_max = psize + 4;
    return sz;
}

cosc_int32 cosc_reader_end_bundle(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_BUNDLE)
        return COSC_ELEVELTYPE;
    cosc_int32 sz = serial->levels[serial->level].size_max - serial->levels[serial->level].size;
    serial->levels[serial->level].size = serial->levels[serial->level].size_max;
    cosc_serial_end_level(serial);
    return sz;
}

cosc_int32 cosc_reader_start_message(
    struct cosc_serial *serial,
    const char **address,
    cosc_int32 *address_n,
    const char **typetag,
    cosc_int32 *typetag_n
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (!use_psize && serial->size > 0)
        return COSC_EPSIZEFLAG;
    cosc_int32 allowed = cosc_serial_can_start_level(serial, COSC_LEVEL_TYPE_MESSAGE);
    if (allowed < 0)
        return allowed;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 psize = 0, addr_n, types_n;
    const char *addr, *types;
    cosc_int32 req = cosc_read_signature(
        serial->rbuffer + offset, available, &addr, &addr_n,
        &types, &types_n, use_psize ? &psize : 0
    );
    if (req < 0)
        return req;
    if (!cosc_typetag_validate(types, types_n, 0))
        return COSC_ETYPE;
    cosc_int32 level = cosc_serial_start_level(serial, COSC_LEVEL_TYPE_MESSAGE);
    if (level < 0)
        return level;
    if (address)
        *address = addr;
    if (address_n)
        *address_n = addr_n;
    if (typetag)
        *typetag = types;
    if (typetag_n)
        *typetag_n = types_n;
    serial->levels[level].size = req;
    if (use_psize)
        serial->levels[level].size_max = psize + 4;
    serial->levels[level].ttend = offset + req;
    serial->levels[level].ttstart = offset + req - types_n - COSC_PADMUST(types_n);
    cosc_serial_next_msgtype(serial);
    return req;
}

cosc_int32 cosc_reader_end_message(
    struct cosc_serial *serial,
    cosc_int32 exit_early
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_MESSAGE)
        return COSC_ELEVELTYPE;
    cosc_int32 add = 0;
    cosc_int32 t;
    while ((t = cosc_serial_get_msgtype(serial)) != 0)
    {
        if ((t == '[' || t == ']') && (exit_early || !cosc_serial_get_available(serial)))
            break;
        // Skipping ']' repeats the group while bytes remain, see
        // cosc_reader_array_end().
        cosc_int32 sz = cosc_reader_skip(serial);
        if (sz < 0)
            return sz;
        add += sz;
    }
    if (serial->level > 0 || (serial->flags & COSC_SERIAL_PSIZE))
    {
        struct cosc_level *level = &serial->levels[serial->level];
        add += level->size_max - level->size;
        level->size = level->size_max;
    }
    cosc_serial_end_level(serial);
    return add;
}

cosc_int32 cosc_reader_start_blob(
    struct cosc_serial *serial,
    cosc_int32 *value_size
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 allowed = cosc_serial_can_start_level(serial, COSC_LEVEL_TYPE_BLOB);
    if (allowed < 0)
        return allowed;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 psize;
    cosc_int32 sz = cosc_read_int32(serial->rbuffer + offset, available, &psize);
    if (sz < 0)
        return sz;
    if (psize < 0)
        return COSC_EPSIZE;
    if (psize > COSC_SIZE_MAX - 4)
        return COSC_ESIZEMAX;
    cosc_int32 pad = COSC_PAD(psize);
    if (psize > available - pad - 4)
        return COSC_EOVERRUN;
    cosc_int32 level = cosc_serial_start_level(serial, COSC_LEVEL_TYPE_BLOB);
    if (level < 0)
        return level;
    if (value_size)
        *value_size = psize;
    serial->levels[level].size += sz;
    serial->levels[level].size_max = psize + 4;
    return sz;
}

cosc_int32 cosc_reader_end_blob(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    cosc_int32 pad = COSC_PAD(serial->levels[serial->level].size_max);
    serial->levels[serial->level].size_max += pad;
    cosc_int32 sz = serial->levels[serial->level].size_max - serial->levels[serial->level].size;
    serial->levels[serial->level].size = serial->levels[serial->level].size_max;
    cosc_serial_end_level(serial);
    cosc_serial_next_msgtype(serial);
    return sz;
}

cosc_int32 cosc_reader_uint32(
    struct cosc_serial *serial,
    cosc_uint32 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'r', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_uint32(serial->rbuffer + offset, 4, value));
}

cosc_int32 cosc_reader_int32(
    struct cosc_serial *serial,
    cosc_int32 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'i', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_int32(serial->rbuffer + offset, 4, value));
}

cosc_int32 cosc_reader_float32(
    struct cosc_serial *serial,
    cosc_float32 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'f', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_float32(serial->rbuffer + offset, 4, value));
}

cosc_int32 cosc_reader_uint64(
    struct cosc_serial *serial,
    cosc_uint64 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 't', 8);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_uint64(serial->rbuffer + offset, 8, value));
}

cosc_int32 cosc_reader_int64(
    struct cosc_serial *serial,
    cosc_int64 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'h', 8);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_int64(serial->rbuffer + offset, 8, value));
}

cosc_int32 cosc_reader_float64(
    struct cosc_serial *serial,
    cosc_float64 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'd', 8);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_float64(serial->rbuffer + offset, 8, value));
}

cosc_int32 cosc_reader_string(
    struct cosc_serial *serial,
    char *value,
    cosc_int32 value_n,
    cosc_int32 *length
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_accepts(serial, 's');
    if (offset < 0)
        return offset;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 sz = cosc_read_string(serial->rbuffer + offset, available, value, value_n, length);
    if (sz < 0)
        return sz;
    serial->levels[serial->level].size += sz;
    cosc_serial_next_msgtype(serial);
    return sz;
}

cosc_int32 cosc_reader_blob(
    struct cosc_serial *serial,
    void *value,
    cosc_int32 value_n,
    const void **data,
    cosc_int32 *data_size
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_accepts(serial, 'b');
    if (offset < 0)
        return offset;
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 sz = cosc_read_blob(serial->rbuffer + offset, available, value, value_n, data, data_size);
    if (sz < 0)
        return sz;
    serial->levels[serial->level].size += sz;
    cosc_serial_next_msgtype(serial);
    return sz;
}

cosc_int32 cosc_reader_char(
    struct cosc_serial *serial,
    cosc_int32 *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'c', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_char(serial->rbuffer + offset, 4, value));
}

cosc_int32 cosc_reader_midi(
    struct cosc_serial *serial,
    unsigned char value[4]
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 offset = cosc_serial_start_scalar(serial, 'm', 4);
    if (offset < 0)
        return offset;
    return cosc_serial_end_scalar(serial, cosc_read_midi(serial->rbuffer + offset, 4, value));
}

cosc_int32 cosc_reader_value(
    struct cosc_serial *serial,
    cosc_int32 type,
    union cosc_value *value
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    union cosc_value discard;
    if (!value)
        value = &discard;
    switch (type)
    {
    case 'i': return cosc_reader_int32(serial, &value->i);
    case 'f': return cosc_reader_float32(serial, &value->f);
    case 's':
    case 'S':
        {
            const char *s = (const char *)serial->rbuffer + cosc_serial_get_offset(serial);
            cosc_int32 length;
            cosc_int32 sz = cosc_reader_string(serial, 0, 0, &length);
            if (sz >= 0)
            {
                value->s.s = s;
                value->s.length = length;
            }
            return sz;
        }
    case 'b': return cosc_reader_blob(serial, 0, 0, &value->b.b, &value->b.size);
    case 'h': return cosc_reader_int64(serial, &value->h);
    case 't': return cosc_reader_uint64(serial, &value->t);
    case 'd': return cosc_reader_float64(serial, &value->d);
    case 'c': return cosc_reader_char(serial, &value->c);
    case 'r': return cosc_reader_uint32(serial, &value->r);
    case 'm': return cosc_reader_midi(serial, value->m);
#ifndef COSC_NOARRAY
    case '[':
    case ']':
#endif
    case 'T':
    case 'F':
    case 'N':
    case 'I':
        {
            cosc_int32 offset = cosc_serial_accepts(serial, type);
            if (offset < 0)
                return offset;
        }
#ifndef COSC_NOARRAY
        if (type == ']')
            return cosc_reader_array_end(serial);
        if (type == '[')
            return cosc_reader_array_start(serial);
#endif
        cosc_serial_next_msgtype(serial);
        return 0;
    }
    return COSC_ETYPE;
}

cosc_int32 cosc_reader_message(
    struct cosc_serial *serial,
    struct cosc_message *message,
    cosc_int32 *value_count,
    cosc_int32 exit_early
)
{
    if (!COSC_SERIAL_ISREADER(serial))
    {
        if (value_count) *value_count = 0;
        return COSC_EINVAL;
    }
    if (serial->level >= 0
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BUNDLE
        && serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
    {
        if (value_count) *value_count = 0;
        return COSC_ELEVELTYPE;
    }
    cosc_int32 use_psize = COSC_SERIAL_DOPSIZE(serial);
    if (serial->level < 0 && serial->size > 0 && !use_psize)
    {
        if (value_count) *value_count = 0;
        return COSC_EPSIZEFLAG;
    }
    cosc_int32 available = cosc_serial_get_available(serial);
    cosc_int32 offset = cosc_serial_get_offset(serial);
    cosc_int32 tmp_psize = 0;
    cosc_int32 sz = cosc_read_message(serial->rbuffer + offset, available, message, use_psize ? &tmp_psize : 0, value_count, exit_early);
    if (sz < 0)
        return sz;
    if (serial->level >= 0)
        serial->levels[serial->level].size += sz;
    else
        serial->size += sz;
    return sz;
}

cosc_int32 cosc_reader_bytes(
    struct cosc_serial *serial,
    void *value,
    cosc_int32 value_n
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    if (serial->level < 0 || serial->levels[serial->level].type != COSC_LEVEL_TYPE_BLOB)
        return COSC_ELEVELTYPE;
    cosc_int32 available = cosc_serial_get_available(serial);
    if (value_n > available)
        return COSC_EOVERRUN;
    else if (value_n < 0)
        value_n = 0;
    cosc_int32 offset = cosc_serial_get_offset(serial);
    if (value)
        cosc_memcpy(value, serial->rbuffer + offset, value_n);
    serial->levels[serial->level].size += value_n;
    return value_n;
}

cosc_int32 cosc_reader_skip(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    cosc_int32 type = cosc_serial_get_msgtype(serial);
    if (type <= 0)
        return type;
#ifndef COSC_NOARRAY
    if (type == ']')
        return cosc_reader_array_end(serial);
    if (type == '[')
        return cosc_reader_array_start(serial);
#endif
    return cosc_reader_value(serial, type, 0);
}

cosc_int32 cosc_reader_repeat(
    struct cosc_serial *serial
)
{
    if (!COSC_SERIAL_ISREADER(serial))
        return COSC_EINVAL;
    return cosc_serial_repeat(serial);
}

#endif /* !COSC_NOREADER */
