/**
 * @file cosc.h
 * @brief OSC library for C99 or C++11.
 * @copyright Copyright 2025 Peter Gebauer (MIT license)
 *
 * @section pointer_lengths Pointers and lengths
 *
 * Passing NULL with a positive length, size or capacity has undefined
 * behavior unless the API explicitly allows it. This applies to function
 * arguments and message fields. For example, a NULL input string with
 * a nonpositive length limit represents empty input.
 *
 * Some APIs give NULL a specific meaning, such as computing the required
 * size, discarding decoded values or writing zero-filled data.
 *
 * @section output_parameters Output parameters
 *
 * A function that returns a negative error code leaves its output
 * parameters untouched, unless its documentation says otherwise. The
 * exceptions are documented with each function, for example value counts
 * and values decoded before an error.
 *
 * @section build_options Build options
 *
 * Defined at compile and first include time:
 *
 * - @ref COSC_NOSTDLIB for no use of the standard library.
 *   This will also remove the dump functions.
 * - @ref COSC_NOSTDINT to omit `stdint.h`.
 * - @ref COSC_NOINT64 to typedef `cosc_int64` and `cosc_uint64` as @ref cosc_64bits.
 * - @ref COSC_NOFLOAT32 to typedef `cosc_float32` as @ref cosc_uint32.
 * - @ref COSC_NOFLOAT64 to typedef `cosc_float64` as @ref cosc_64bits.
 * - @ref COSC_NOPATTERN to remove the pattern validation and matching functions.
 * - @ref COSC_PATTERN_MAX to set the maximum pattern length in bytes.
 * - @ref COSC_NOSWAP for no endian swapping.
 * - @ref COSC_NOARRAY to remove the support for arrays.
 * - @ref COSC_NODUMP to remove the dump functions.
 * - @ref COSC_NOTIMETAG to remove timetag conversion functions.
 * - @ref COSC_NOFLTCONV to remove float conversion functions.
 * - @ref COSC_NOWRITER to remove the writer functions.
 * - @ref COSC_NOREADER to remove the reader functions.
 *
 * Type overrides (also at compile and first include time):
 *
 * - @ref COSC_TYPE_UINT32 used to override typedef @ref cosc_uint32.
 * - @ref COSC_TYPE_INT32 used to override typedef @ref cosc_int32.
 * - @ref COSC_TYPE_FLOAT32 used to override typedef @ref cosc_float32.
 * - @ref COSC_TYPE_UINT64 used to override typedef @ref cosc_uint64.
 * - @ref COSC_TYPE_INT64 used to override typedef @ref cosc_int64.
 * - @ref COSC_TYPE_FLOAT64 used to override typedef @ref cosc_float64.
 *
 * Defining a type override together with its corresponding switch is a
 * compile-time error. @ref COSC_NOINT64 prohibits both @ref COSC_TYPE_INT64
 * and @ref COSC_TYPE_UINT64. @ref COSC_NOFLOAT32 prohibits @ref COSC_TYPE_FLOAT32
 * and @ref COSC_NOFLOAT64 prohibits @ref COSC_TYPE_FLOAT64.
 *
 * @section license License
 *
 * ```unparsed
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
 * ```
 */
#ifndef COSC_H
#define COSC_H

/**
 * @example message.c
 */

/**
 * @example bundle.c
 */

/**
 * @example serial.c
 */

/**
 * Linkage for the API functions.
 * @def COSC_API
 *
 * When @ref COSC_BUILD_SHARED is defined (compiling the shared library)
 * the functions are exported. Otherwise COSC_API is empty. Define
 * COSC_API before including cosc.h to override.
 */

#ifndef COSC_API
#ifdef COSC_BUILD_SHARED
#if defined(_WIN32) || defined(__CYGWIN__)
#define COSC_API __declspec(dllexport)
#elif defined(__clang__) || defined(__GNUC__)
#define COSC_API __attribute__ ((visibility ("default")))
#else
#define COSC_API
#endif
#else /* COSC_BUILD_SHARED */
#define COSC_API
#endif /* COSC_BUILD_SHARED */
#endif /* COSC_API */

/**
 * Used to typedef @ref cosc_uint32.
 * @def COSC_TYPE_UINT32
 * @note If defined it must be at both compile and include time.
 * @note Must be exactly 32 bits in width.
 */

/**
 * Used to typedef @ref cosc_int32.
 * @def COSC_TYPE_INT32
 * @note If defined it must be at both compile and include time.
 * @note Must be exactly 32 bits in width.
 */

/**
 * Used to typedef @ref cosc_float32.
 * @def COSC_TYPE_FLOAT32
 * @note If defined it must be at both compile and include time.
 * @note Must be exactly 32 bits in width.
 */

/**
 * Used to typedef @ref cosc_uint64.
 * @def COSC_TYPE_UINT64
 * @note If defined it must be at both compile and include time.
 * @note Must be exactly 64 bits in width.
 */

/**
 * Used to typedef @ref cosc_int64.
 * @def COSC_TYPE_INT64
 * @note If defined it must be at both compile and include time.
 * @note Must be exactly 64 bits in width.
 */

/**
 * Used to typedef @ref cosc_float64.
 * @def COSC_TYPE_FLOAT64
 * @note If defined it must be at both compile and include time.
 * @note Must be exactly 64 bits in width.
 */

#ifdef COSC_NOINT64
#ifdef COSC_TYPE_INT64
#error "COSC_TYPE_INT64 cannot be defined when COSC_NOINT64 is defined"
#else
#define COSC_TYPE_INT64 struct cosc_64bits
#endif
#ifdef COSC_TYPE_UINT64
#error "COSC_TYPE_UINT64 cannot be defined when COSC_NOINT64 is defined"
#else
#define COSC_TYPE_UINT64 struct cosc_64bits
#endif
#endif

#ifdef COSC_NOFLOAT32
#ifdef COSC_TYPE_FLOAT32
#error "COSC_TYPE_FLOAT32 cannot be defined when COSC_NOFLOAT32 is defined"
#else
#define COSC_TYPE_FLOAT32 COSC_TYPE_UINT32
#endif
#endif

#ifdef COSC_NOFLOAT64
#ifdef COSC_TYPE_FLOAT64
#error "COSC_TYPE_FLOAT64 cannot be defined when COSC_NOFLOAT64 is defined"
#else
#define COSC_TYPE_FLOAT64 struct cosc_64bits
#endif
#endif

#ifndef COSC_NOSTDINT

#include <stdint.h>

#ifndef COSC_TYPE_INT32
#define COSC_TYPE_INT32 int32_t
#endif
#ifndef COSC_TYPE_UINT32
#define COSC_TYPE_UINT32 uint32_t
#endif

#ifndef COSC_TYPE_INT64
#define COSC_TYPE_INT64 int64_t
#endif
#ifndef COSC_TYPE_UINT64
#define COSC_TYPE_UINT64 uint64_t
#endif

#else /* COSC_NOSTDINT */

/* These defaults require int and unsigned int to be exactly 32 bits. */
#ifndef COSC_TYPE_INT32
#define COSC_TYPE_INT32 int
#endif
#ifndef COSC_TYPE_UINT32
#define COSC_TYPE_UINT32 unsigned int
#endif

#ifndef COSC_TYPE_INT64
#define COSC_TYPE_INT64 long long
#endif
#ifndef COSC_TYPE_UINT64
#define COSC_TYPE_UINT64 unsigned long long
#endif

#endif /* COSC_NOSTDINT */

#ifndef COSC_TYPE_FLOAT32
#define COSC_TYPE_FLOAT32 float
#endif
#ifndef COSC_TYPE_FLOAT64
#define COSC_TYPE_FLOAT64 double
#endif

/**
 * Maximum value of a signed 32-bit integer.
 */
#define COSC_INT32MAX 2147483647

/**
 * Minimum value of a signed 32-bit integer.
 */
#define COSC_INT32MIN ((-2147483647)-1)

/**
 * Maximum value of an unsigned 32-bit integer.
 */
#define COSC_UINT32MAX 4294967295U

/**
 * Maximum value of a signed 64-bit integer.
 */
#define COSC_INT64MAX 9223372036854775807LL

/**
 * Minimum value of a signed 64-bit integer.
 */
#define COSC_INT64MIN ((-9223372036854775807LL)-1)

/**
 * Maximum value of an unsigned 64-bit integer.
 */
#define COSC_UINT64MAX 18446744073709551615ULL

/**
 * Unsigned 32-bit integer.
 */
typedef COSC_TYPE_UINT32 cosc_uint32;

/**
 * Signed 32-bit integer.
 */
typedef COSC_TYPE_INT32 cosc_int32;

/**
 * Helper initializer when defining @ref cosc_64bits structs.
 * @param hi_ The 32 most significant bits.
 * @param lo_ The 32 least significant bits.
 * @returns Object initializer code.
 */
#define COSC_64BITS_INIT(hi_, lo_) {{(hi_), (lo_)}}

/**
 * Helper to set the members of a @ref cosc_64bits struct.
 * @param bits_ A pointer to the @ref cosc_64bits struct.
 * @param hi_ The 32 most significant bits.
 * @param lo_ The 32 least significant bits.
 */
#define COSC_64BITS_SET(bits_, hi_, lo_) do { COSC_64BITS_HI(bits_) = (hi_); COSC_64BITS_LO(bits_) = (lo_); } while (0)

/**
 * Helper to access the high member of a @ref cosc_64bits struct.
 * @param bits_ A pointer to the @ref cosc_64bits struct.
 */
#define COSC_64BITS_HI(bits_) ((bits_)->w[0])

/**
 * Helper to access the low member of a @ref cosc_64bits struct.
 * @param bits_ A pointer to the @ref cosc_64bits struct.
 */
#define COSC_64BITS_LO(bits_) ((bits_)->w[1])

/**
 * Initializer cosc_int64 or cosc_uint64 as zero.
 * @def COSC_INT64_INIT_ZERO
 */

/**
 * Set cosc_int64 or cosc_uint64 as zero.
 * @def COSC_INT64_SET_ZERO
 * @param ptr A pointer to the cosc_int64 or cosc_uint64.
 */

#ifndef COSC_NOINT64
#define COSC_INT64_INIT_ZERO 0
#define COSC_INT64_SET_ZERO(ptr) (*(ptr) = 0)
#else
#define COSC_INT64_INIT_ZERO COSC_64BITS_INIT(0, 0)
#define COSC_INT64_SET_ZERO(ptr) COSC_64BITS_SET(ptr, 0, 0)
#endif

/**
 * Initialize cosc_float64 as zero.
 * @def COSC_FLOAT64_INIT_ZERO
 */

/**
 * Set cosc_float64 as zero.
 * @def COSC_FLOAT64_SET_ZERO
 * @param ptr A pointer to the cosc_float64.
 */

#ifndef COSC_NOFLOAT64
#define COSC_FLOAT64_INIT_ZERO 0
#define COSC_FLOAT64_SET_ZERO(ptr) (*(ptr) = 0)
#else
#define COSC_FLOAT64_INIT_ZERO COSC_64BITS_INIT(0, 0)
#define COSC_FLOAT64_SET_ZERO(ptr) COSC_64BITS_SET(ptr, 0, 0)
#endif

/**
 * Used when 64-bit types are not available.
 */
struct cosc_64bits
{

    /**
     * Most significant bits first then the least significant, i.e
     * big endian layout for the words.
     */
    cosc_uint32 w[2];

};

/**
 * Signed 64-bit integer.
 */
typedef COSC_TYPE_INT64 cosc_int64;

/**
 * Unsigned 64-bit integer.
 */
typedef COSC_TYPE_UINT64 cosc_uint64;

/**
 * 32-bit floating point.
 */
typedef COSC_TYPE_FLOAT32 cosc_float32;

/**
 * 64-bit floating point.
 */
typedef COSC_TYPE_FLOAT64 cosc_float64;

/**
 * The maximum 4 byte aligned size that fits in a signed 32-bit integer.
 */
#define COSC_SIZE_MAX 2147483644

/**
 * Get the required zero pad size for strings that require
 * a zero terminator and 4 byte alignment.
 * @param sz The byte size of the string, excluding the zero terminator.
 * @returns The number of zeroes to pad.
 */
#define COSC_PADMUST(sz) (4 - ((cosc_uint32)(sz) & 3))

/**
 * Get the required zero pad size for 4 byte alignment.
 * @param sz The byte size of the object.
 * @returns The number of zeroes to pad.
 */
#define COSC_PAD(sz) (COSC_PADMUST(sz) & 3)

/**
 * The level type is a bundle.
 */
#define COSC_LEVEL_TYPE_BUNDLE 'B'

/**
 * The level type is a message.
 */
#define COSC_LEVEL_TYPE_MESSAGE 'M'

/**
 * The level type is a blob.
 */
#define COSC_LEVEL_TYPE_BLOB 'b'

/**
 * Prefix top-level bundles and messages with a packet size.
 * Inside a bundle or blob, each bundle or message always has its
 * own four-byte size prefix, regardless of this flag.
 */
#define COSC_SERIAL_PSIZE 1

/**
 * Buffer overrun.
 */
#define COSC_EOVERRUN -2

/**
 * Size exceeds @ref COSC_SIZE_MAX.
 */
#define COSC_ESIZEMAX -3

/**
 * Invalid type.
 */
#define COSC_ETYPE -4

/**
 * Invalid packet size.
 */
#define COSC_EPSIZE -5

/**
 * Invalid argument or operation.
 */
#define COSC_EINVAL -6

/**
 * Writer or reader reached maximum level.
 */
#define COSC_ELEVELMAX -7

/**
 * Invalid operation for the current level type.
 */
#define COSC_ELEVELTYPE -8

/**
 * Trying to chain multiple bundles or messages without packet size flag.
 */
#define COSC_EPSIZEFLAG -9

/**
 * Trying to write or read a message member of the wrong or invalid type.
 */
#define COSC_EMSGTYPE -10

/**
 * A value.
 */
union cosc_value
{

    /**
     * 32-bit signed integer.
     */
    cosc_int32 i;

    /**
     * 32-bit floating point.
     */
    cosc_float32 f;

    /**
     * String and symbol.
     */
    struct
    {

        /**
         * A pointer to the string. When writing it may be NULL only if
         * @p length <= 0. When reading the string is never NULL, even
         * if the string has zero length.
         */
        const char *s;

        /**
         * When writing read at most this many bytes from @p s, when reading
         * this is the length excluding the zero terminator.
         */
        cosc_int32 length;

    } s;

    /**
     * Blob.
     */
    struct
    {

        /**
         * A pointer to the data. When writing, NULL writes @p size zero
         * bytes. When reading, NULL indicates a zero size blob.
         */
        const void *b;

        /**
         * The size of the blob data in bytes.
         */
        cosc_int32 size;

    } b;

    /**
     * 64-bit signed integer.
     */
    cosc_int64 h;

    /**
     * 64-bit unsigned integer (timetag).
     */
    cosc_uint64 t;

    /**
     * 64-bit floating point.
     */
    cosc_float64 d;

    /**
     * 8-bit unsigned integer (ASCII character).
     */
    cosc_int32 c;

    /**
     * 32-bit unsigned integer.
     */
    cosc_uint32 r;

    /**
     * MIDI message.
     * @note The last byte isn't really used in MIDI.
     */
    unsigned char m[4];

};

/**
 * A message.
 */
struct cosc_message
{

    /**
     * The address. May be NULL only if address_n <= 0.
     */
    const char *address;

    /**
     * When writing read at most this many bytes from the address,
     * when reading the length excluding the zero terminator.
     */
    cosc_int32 address_n;

    /**
     * The typetag. It must start with ',', and "," alone is a
     * typetag without types. May be NULL only if typetag_n <= 0.
     * See cosc_typetag_validate().
     */
    const char *typetag;

    /**
     * When writing read at most this many bytes from the typetag,
     * when reading the length excluding the zero terminator.
     */
    cosc_int32 typetag_n;

    /**
     * Set values.read before decoding into mutable storage. For writing
     * or dumping, either member may supply the values. Use values.write
     * for const storage. In C++, access only the member last assigned.
     */
    union
    {

        /**
         * Write values. NULL supplies zero or empty values.
         */
        const union cosc_value *write;

        /**
         * Read values. NULL discards decoded values.
         */
        union cosc_value *read;

    } values;

    /**
     * Write/read at most this many values.
     */
    cosc_int32 values_n;

};

/**
 * Macro to check if a serial is a writer.
 * @param serial_ A pointer to the serial.
 * @returns True or false.
 */
#define COSC_SERIAL_ISWRITER(serial_) ((serial_)->wbuffer != 0)

/**
 * Macro to check if a serial is a reader.
 * @param serial_ A pointer to the serial.
 * @returns True or false.
 */
#define COSC_SERIAL_ISREADER(serial_) ((serial_)->rbuffer != 0)

/**
 * Used to manage the levels of a serial.
 */
struct cosc_level
{

    /**
     * The level type.
     */
    cosc_int32 type;

    /**
     * The buffer byte offset of the level start.
     */
    cosc_int32 start;

    /**
     * The level max size.
     * @note When writing this is the buffer size - start,
     * when reading this is either buffer size - start or
     * the packet size.
     */
    cosc_int32 size_max;

    /**
     * The number of written or read bytes.
     */
    cosc_int32 size;

    /**
     * The buffer byte offset of the typetag start.
     * @note Only used if type is message.
     */
    cosc_int32 ttstart;

    /**
     * The buffer byte offset of the typetag end, including it's
     * zero terminator and pad zero bytes (i.e where the data payload starts).
     * @note Only applicable if type is message.
     */
    cosc_int32 ttend;

    /**
     * The current index in the typetag.
     * @note Only used if type is message.
     */
    cosc_int32 ttindex;

};

/**
 * A serial.
 */
struct cosc_serial
{

    /**
     * Write buffer, NULL if reading.
     */
    unsigned char *wbuffer;

    /**
     * Read buffer, NULL if writing.
     */
    const unsigned char *rbuffer;

    /**
     * Maximum number of bytes the buffer has available.
     */
    cosc_int32 buffer_size;

    /**
     * A pointer to an array of levels.
     */
    struct cosc_level *levels;

    /**
     * Maximum level.
     */
    cosc_int32 level_max;

    /**
     * Current level.
     */
    cosc_int32 level;

    /**
     * The number of written/read bytes, not including levels not yet ended.
     */
    cosc_int32 size;

    /**
     * Serial flags.
     */
    cosc_uint32 flags;

};

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Feature test for 64-bit integer support.
 * @returns Non-zero if cosc was built with 64-bit integer support.
 */
COSC_API cosc_int32 cosc_feature_int64(void);

/**
 * Feature test for 32-bit float support.
 * @returns Non-zero if cosc was built with 32-bit float support.
 */
COSC_API cosc_int32 cosc_feature_float32(void);

/**
 * Feature test for 64-bit float support.
 * @returns Non-zero if cosc was built with 64-bit float support.
 */
COSC_API cosc_int32 cosc_feature_float64(void);

/**
 * Feature test for endian swapping.
 * @returns Non-zero if cosc was built with endian swapping.
 */
COSC_API cosc_int32 cosc_feature_swap(void);

/**
 * Feature test for array support.
 * @returns Non-zero if cosc was built with array support.
 */
COSC_API cosc_int32 cosc_feature_array(void);

/**
 * Feature test for pattern support.
 * @returns Non-zero if cosc was built with pattern support.
 */
COSC_API cosc_int32 cosc_feature_pattern(void);

/**
 * Feature test for timetag conversion support.
 * @returns Non-zero if cosc was built with timetag support.
 */
COSC_API cosc_int32 cosc_feature_timetag(void);

/**
 * Feature test for float conversion support.
 * @returns Non-zero if cosc was built with float support.
 */
COSC_API cosc_int32 cosc_feature_fltconv(void);

/**
 * Feature test for writer support.
 * @returns Non-zero if cosc was built with writer support.
 */
COSC_API cosc_int32 cosc_feature_writer(void);

/**
 * Feature test for reader support.
 * @returns Non-zero if cosc was built with reader support.
 */
COSC_API cosc_int32 cosc_feature_reader(void);

/**
 * Check the byte order at runtime.
 * @returns Non-zero if the host is big endian, otherwise zero.
 */
COSC_API cosc_int32 cosc_big_endian(void);

/**
 * Check if an address character is valid.
 * @param c The unsigned byte value. Values outside 0 to 255 are invalid.
 * @returns Non-zero if valid or zero if invalid.
 */
COSC_API cosc_int32 cosc_address_char_validate(
    cosc_int32 c
);

/**
 * Scan address for invalid characters.
 * @param address The address. May be NULL only if @p address_n <= 0.
 * @param address_n Read at most this many bytes from @p address.
 * @param[out] invalid If non-NULL and the function returns 0
 * the index of the invalid character is stored here.
 * @returns Non-zero if valid or zero if invalid.
 * @note If the address is valid the value stored to @p invalid
 * will be -1.
 * @note An empty address or a nonpositive length limit reports index 0.
 * @note An address must be shorter than @ref COSC_SIZE_MAX bytes.
 * Reaching this limit reports index @ref COSC_SIZE_MAX.
 * @note An address must start with '/'. The first null byte ends it.
 * @note Bytes 1 through 32 and the characters "#*,?[]{}" are invalid.
 * DEL (127) and non-ASCII bytes are valid.
 * @see cosc_typetag_validate() and cosc_pattern_validate().
 */
COSC_API cosc_int32 cosc_address_validate(
    const char *address,
    cosc_int32 address_n,
    cosc_int32 *invalid
);

/**
 * Check if an typetag character is valid.
 * @param c The character.
 * @returns Non-zero if valid or zero if invalid.
 */
COSC_API cosc_int32 cosc_typetag_char_validate(
    cosc_int32 c
);

/**
 * Scan typetag for invalid characters.
 * @param typetag The typetag. May be NULL only if @p typetag_n <= 0.
 * @param typetag_n Read at most this many bytes from @p typetag.
 * @param[out] invalid If non-NULL and the function returns 0
 * the index of the invalid character is stored here.
 * @returns Non-zero if valid or zero if invalid.
 * @note A valid typetag starts with ',' and may contain at most one
 * array. Its closing ']' must be the last character. With
 * @ref COSC_NOARRAY, both array delimiters are invalid.
 * @note Empty input is invalid and reports index 0. A comma alone
 * is a valid typetag without types.
 * @note A valid typetag sets @p invalid to -1.
 * An unclosed array reports the length of the typetag. A character
 * after ']' reports the index of the first such character. A typetag
 * of @ref COSC_SIZE_MAX bytes or more is invalid and reports
 * @ref COSC_SIZE_MAX.
 * @see cosc_address_validate() and cosc_pattern_validate().
 */
COSC_API cosc_int32 cosc_typetag_validate(
    const char *typetag,
    cosc_int32 typetag_n,
    cosc_int32 *invalid
);

/**
 * Scan typetag for types with payload, ignoring the comma prefix, array
 * syntax and types T, F, N and I.
 * @param[out] s Destination for the payload types, or NULL to count only.
 * @param s_n Store at most this many bytes to @p s.
 * @param typetag The typetag. May be NULL only if @p typetag_n <= 0.
 * @param typetag_n Read at most this many bytes from @p typetag.
 * @param[out] array_members If non-NULL store the number of payload types
 * between the opening and closing array delimiters.
 * @returns The number of payload types, or @ref COSC_ETYPE if the
 * typetag is empty or does not start with ','. On error the output
 * string is empty if space permits and the array count is zero.
 * @note The remaining typetag characters are not validated.
 * @note If @p s is non-NULL and @p s_n is positive, the output is
 * zero terminated. Allow one extra byte for the terminator.
 * @note The function may return a value greater than or equal to @p s_n
 * indicating that some types may have been truncated to fit @p s.
 * @note If cosc was built with @ref COSC_NOARRAY the value stored
 * to @p array_members will always be 0.
 */
COSC_API cosc_int32 cosc_typetag_payload(
    char *s,
    cosc_int32 s_n,
    const char *typetag,
    cosc_int32 typetag_n,
    cosc_int32 *array_members
);

#ifndef COSC_NOPATTERN

/**
 * Maximum pattern length in bytes (default 1024), excluding the null
 * terminator but including any leading comma. This limit applies to
 * the pattern only. The input being matched may be longer.
 * The matcher uses two local bitsets of one bit per pattern byte plus
 * one final state, each rounded up to a whole number of 32-bit words.
 */
#ifndef COSC_PATTERN_MAX
#define COSC_PATTERN_MAX 1024
#endif
#if COSC_PATTERN_MAX < 1 || COSC_PATTERN_MAX >= COSC_SIZE_MAX
#error "COSC_PATTERN_MAX must be positive and less than COSC_SIZE_MAX"
#endif

/**
 * Check if a typetag pattern character is valid.
 * @param c The character.
 * @returns Non-zero if valid or zero if invalid.
 * @see cosc_pattern_validate() and cosc_pattern_match().
 * @remark This function is not available if @ref COSC_NOPATTERN
 * was defined when compiling.
 *
 * Valid characters are the typetag types accepted by
 * cosc_typetag_char_validate() plus the pattern characters
 * '*', '?', '[', ']', '!', '-', '{', '}', '#', 'B' and ','.
 * 'B' matches a boolean. A comma separates alternatives in braces
 * or serves as the optional prefix of a typetag pattern.
 *
 * This function applies only to typetag patterns. It rejects characters
 * allowed in address patterns, such as '/' and most letters of the
 * alphabet. It is not used by cosc_pattern_validate().
 */
COSC_API cosc_int32 cosc_pattern_char_validate(
    cosc_int32 c
);

/**
 * Validate the syntax of an address or typetag matching pattern.
 * @param s The pattern. May be NULL only if @p s_n <= 0.
 * @param s_n Read at most this many bytes from @p s.
 * @param[out] invalid If non-NULL, receives -1 for a valid pattern
 * or the error position described below.
 * @returns Non-zero if valid or zero if invalid.
 * @see cosc_address_validate(), cosc_typetag_validate() and
 * cosc_pattern_match().
 * @remark This function is not available if @ref COSC_NOPATTERN
 * was defined when compiling.
 *
 * The first null byte ends the pattern and is excluded from its length.
 * An empty pattern (@p s_n <= 0 or @p s is empty) is valid.
 *
 * A pattern is invalid if:
 *
 * - It contains a byte with an unsigned value from 1 to 32 inclusive.
 * - A '[' or '{' is not closed by its matching ']' or '}'.
 * - A ']' or '}' appears without a matching opening '[' or '{'.
 * - Brackets are nested, i.e. any '[' or '{' appears before the previous
 *   one is closed.
 * - A '/' occurs inside square brackets or braces.
 * - A set is negated but has no members, i.e. "[!]".
 * - A range in a set is reversed, i.e. its first byte is greater than
 *   its last, as in "[z-a]". The index of the range's first byte is
 *   reported.
 * - It exceeds @ref COSC_PATTERN_MAX bytes.
 *
 * All other characters are accepted. The function does not check that
 * an address pattern starts with '/' or that the characters of a typetag
 * pattern are valid types.
 *
 * For an invalid pattern, @p invalid receives the offending byte's index.
 * An unclosed group reports the pattern length. An oversized pattern
 * reports @ref COSC_PATTERN_MAX. If several rules are broken, which
 * error is reported is unspecified.
 */
COSC_API cosc_int32 cosc_pattern_validate(
    const char *s,
    cosc_int32 s_n,
    cosc_int32 *invalid
);

/**
 * Match an address or typetag.
 * @param s The address or typetag to match with. May be NULL only if
 * @p s_n <= 0.
 * @param s_n Read at most this many bytes from @p s.
 * @param pattern The matching pattern. May be NULL only if
 * @p pattern_n <= 0.
 * @param pattern_n Read at most this many bytes from @p pattern.
 * @returns Non-zero for a full match. An invalid pattern, a pattern
 * longer than @ref COSC_PATTERN_MAX or a mismatch returns zero.
 * @note A leading comma in @p s selects typetag matching. The leading
 * comma in @p pattern is optional. With array support enabled, array
 * brackets in @p s are skipped. Brackets in @p pattern denote sets.
 * @note Matching operates on bytes. In addresses, only a literal '/'
 * can match a '/' separator.
 * @remark This function is not available if @ref COSC_NOPATTERN
 * was defined when compiling.
 *
 * - `*` matches zero or more bytes and `?` matches one byte.
 * - `[abc]` matches one listed byte. Ranges such as `[a-z]` include
 *   both endpoints in unsigned byte order; the first endpoint must not
 *   be greater than the last. A trailing '-' is literal, but a '-'
 *   between two bytes forms a range, so `[a--]` is the reversed range
 *   from 'a' to '-' and is invalid.
 * - `[!abc]` matches one byte outside the set. Only an initial '!'
 *   negates a set, and `[!]` is invalid. An empty set `[]` matches the
 *   empty string.
 * - `{foo,bar}` matches either literal string. Alternatives may be empty.
 * - Inside `[]` and `{}`, '*', '?', '#' and 'B' are literal bytes.
 * - As extensions, '#' matches a decimal digit in addresses or a numeric
 *   type ('i', 'f', 'r', 'h', 't' or 'd') in typetags. 'B' matches a
 *   boolean ('T' or 'F') in typetags and is literal in addresses.
 */
COSC_API cosc_int32 cosc_pattern_match(
    const char *s,
    cosc_int32 s_n,
    const char *pattern,
    cosc_int32 pattern_n
);

/**
 * Match an address and typetag.
 * @param buffer The buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param apattern The matching pattern for the address.
 * May be NULL only if @p apattern_n <= 0.
 * @param apattern_n Read at most this many bytes from @p apattern.
 * @param tpattern The matching pattern for the typetag.
 * May be NULL only if @p tpattern_n <= 0.
 * @param tpattern_n Read at most this many bytes from @p tpattern.
 * @param prefix Non-zero to expect a message with a 32-bit signed
 * size integer prefix.
 * @returns Non-zero if both patterns match, or zero if either
 * pattern does not match or the signature cannot be read. The encoded
 * typetag must start with ','. The comma in @p tpattern is optional.
 * @remark This function is not available if @ref COSC_NOPATTERN
 * was defined when compiling.
 */
COSC_API cosc_int32 cosc_signature_match(
    const void *buffer,
    cosc_int32 size,
    const char *apattern,
    cosc_int32 apattern_n,
    const char *tpattern,
    cosc_int32 tpattern_n,
    cosc_int32 prefix
);

#endif /* !COSC_NOPATTERN */

#ifndef COSC_NOTIMETAG

/**
 * Convert a timetag to seconds and nanoseconds, rounding to the nearest
 * nanosecond. Exact half-nanosecond ties round up.
 * @param timetag The timetag.
 * @param[out] nanos If non-NULL, receives the fractional part in
 * nanoseconds, from 0 to 999999999 inclusive.
 * @returns The whole seconds after rounding, even if @p nanos is NULL.
 * @note Rounding can carry into the next second. The 32-bit seconds
 * field wraps from 0xffffffff to 0.
 * @note This function is not available if cosc was built with
 * @ref COSC_NOTIMETAG.
 */
COSC_API cosc_uint32 cosc_timetag_to_time(
    cosc_uint64 timetag,
    cosc_uint32 *nanos
);

/**
 * Convert time to a timetag, rounding to the nearest multiple of
 * 1/2^32 seconds.
 * @param seconds The time in seconds.
 * @param nanos Additional nanoseconds. Whole seconds are added to
 * @p seconds with 32-bit wraparound.
 * @returns The timetag.
 * @note This function is not available if cosc was built with
 * @ref COSC_NOTIMETAG.
 */
COSC_API cosc_uint64 cosc_time_to_timetag(
    cosc_uint32 seconds,
    cosc_uint32 nanos
);

#endif /* !COSC_NOTIMETAG */

#ifndef COSC_NOFLTCONV

/**
 * Convert a 64-bit float to a 32-bit float.
 * @param value The 64-bit float.
 * @returns The 32-bit float.
 * @note This function is only useful if either or both @ref COSC_NOFLOAT32
 * and @ref COSC_NOFLOAT64 were defined when building.
 * @remark This function is not available if cosc was built
 * with @ref COSC_NOFLTCONV.
 */
COSC_API cosc_float32 cosc_float64_to_float32(
    cosc_float64 value
);

/**
 * Convert a 32-bit float to a 64-bit float.
 * @param value The 32-bit float.
 * @returns The 64-bit float.
 * @note This function is only useful if either or both @ref COSC_NOFLOAT32
 * and @ref COSC_NOFLOAT64 were defined when building.
 * @remark This function is not available if cosc was built
 * with @ref COSC_NOFLTCONV.
 */
COSC_API cosc_float64 cosc_float32_to_float64(
    cosc_float32 value
);

#endif /* !COSC_NOFLTCONV */

/**
 * Write a 32-bit, big endian unsigned integer.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_uint32(
    void *buffer,
    cosc_int32 size,
    cosc_uint32 value
);

/**
 * Read a 32-bit big endian unsigned integer.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_uint32(
    const void *buffer,
    cosc_int32 size,
    cosc_uint32 *value
);

/**
 * Write a 32-bit big endian signed integer.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_int32(
    void *buffer,
    cosc_int32 size,
    cosc_int32 value
);

/**
 * Read a 32-bit big endian signed integer.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_int32(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 *value
);

/**
 * Write a 32-bit big endian floating point.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_float32(
    void *buffer,
    cosc_int32 size,
    cosc_float32 value
);

/**
 * Read a 32-bit big endian floating point.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_float32(
    const void *buffer,
    cosc_int32 size,
    cosc_float32 *value
);

/**
 * Write a 64-bit, big endian unsigned integer.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_uint64(
    void *buffer,
    cosc_int32 size,
    cosc_uint64 value
);

/**
 * Read a 64-bit big endian unsigned integer.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_uint64(
    const void *buffer,
    cosc_int32 size,
    cosc_uint64 *value
);

/**
 * Write a 64-bit big endian signed integer.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_int64(
    void *buffer,
    cosc_int32 size,
    cosc_int64 value
);

/**
 * Read a 64-bit big endian signed integer.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_int64(
    const void *buffer,
    cosc_int32 size,
    cosc_int64 *value
);

/**
 * Write a 64-bit big endian floating point.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_float64(
    void *buffer,
    cosc_int32 size,
    cosc_float64 value
);

/**
 * Read a 64-bit big endian floating point.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_float64(
    const void *buffer,
    cosc_int32 size,
    cosc_float64 *value
);

/**
 * Write a string.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The string. May be NULL only if @p value_n <= 0.
 * @param value_n Read at most this many bytes from @p value.
 * @param[out] length If non-NULL and the function does not return a
 * negative error code the length of the string, excluding the zero
 * terminator, is stored here.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ESIZEMAX if the string exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_write_string(
    void *buffer,
    cosc_int32 size,
    const char *value,
    cosc_int32 value_n,
    cosc_int32 *length
);

/**
 * Read a string. The terminator and all required alignment bytes must
 * fit in the buffer. The bytes after the terminator are ignored.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL store the string here.
 * @param value_n Store at most this many bytes to @p value.
 * @param[out] length If non-NULL and the function does not return a
 * negative error code the length of the string, excluding the zero
 * terminator, is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 * - @ref COSC_ESIZEMAX if an encoded string exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_read_string(
    const void *buffer,
    cosc_int32 size,
    char *value,
    cosc_int32 value_n,
    cosc_int32 *length
);

/**
 * Write a blob.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The blob data, or NULL to write @p value_n zero bytes.
 * @param value_n The size of the blob data.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ESIZEMAX if the blob exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_write_blob(
    void *buffer,
    cosc_int32 size,
    const void *value,
    cosc_int32 value_n
);

/**
 * Read a blob. All required alignment bytes must fit in the buffer.
 * Their contents are ignored.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code store the blob data here.
 * @param value_n Store at most this many bytes to @p value.
 * @param[out] data If non-NULL and the function does not return a negative
 * error code a pointer to the first byte of the blob data is stored here,
 * or NULL if the blob has zero bytes.
 * @param[out] data_size If non-NULL and the function does not return a
 * negative error code the size of the blob data is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 * - @ref COSC_ESIZEMAX if the blob size exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the blob size is negative.
 */
COSC_API cosc_int32 cosc_read_blob(
    const void *buffer,
    cosc_int32 size,
    void *value,
    cosc_int32 value_n,
    const void **data,
    cosc_int32 *data_size
);

/**
 * Write an ASCII character.
 * The low 8 bits of @p value are zero-extended to 32 bits and written
 * in big-endian order, or native order with @ref COSC_NOSWAP.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_char(
    void *buffer,
    cosc_int32 size,
    cosc_int32 value
);

/**
 * Read an ASCII character.
 * The low 8 bits of the 32-bit word give a value from 0 to 255.
 * The word uses big-endian order, or native order with @ref COSC_NOSWAP.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_char(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 *value
);

/**
 * Write a MIDI message.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param value The value or NULL to fill the message with zeroes.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 * @note The last byte isn't used by actual MIDI.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 */
COSC_API cosc_int32 cosc_write_midi(
    void *buffer,
    cosc_int32 size,
    const unsigned char value[4]
);

/**
 * Read a MIDI message.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 * @note The last byte isn't used by actual MIDI.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 */
COSC_API cosc_int32 cosc_read_midi(
    const void *buffer,
    cosc_int32 size,
    unsigned char value[4]
);

/**
 * Write an OSC bundle head.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param timetag The timetag of the bundle.
 * @param psize 0 for no packet size integer, < 0 to write a packet
 * size integer for the bundle head or > 0 to set the
 * packet size to a specific value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 * @note You can use cosc_write_int32() to store a new @p psize at
 * the beginning of the buffer at a later time.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ESIZEMAX if @p psize exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if @p psize > 0 and is invalid or too small.
 */
COSC_API cosc_int32 cosc_write_bundle(
    void *buffer,
    cosc_int32 size,
    cosc_uint64 timetag,
    cosc_int32 psize
);

/**
 * Read an OSC bundle head.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] timetag If non-NULL and the function does not return
 * a negative error code the timetag is stored here.
 * @param[out] psize If non-NULL, store the signed 32-bit size prefix
 * even on failure, or zero if @p size < 4. The prefix may be invalid.
 * Pass NULL if there is no prefix.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 * @note The "#bundle" identifier is compared against the bytes present,
 * up to the packet size, before the bundle size checks. Any packet that
 * is not a bundle, such as a message, gives @ref COSC_ETYPE whatever its
 * size. The other errors mean a bundle that is truncated or malformed.
 *
 * Possible error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small for the head or for
 *   the size in the prefix.
 * - @ref COSC_ESIZEMAX if the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the size prefix is negative, not a multiple of 4
 *   or smaller than a bundle head.
 * - @ref COSC_ETYPE if @p buffer does not start with "#bundle".
 */
COSC_API cosc_int32 cosc_read_bundle(
    const void *buffer,
    cosc_int32 size,
    cosc_uint64 *timetag,
    cosc_int32 *psize
);

/**
 * Write an OSC message signature.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param address The address. May be NULL only if @p address_n <= 0.
 * @param address_n Read at most this many bytes from @p address.
 * @param typetag The typetag. May be NULL only if @p typetag_n <= 0.
 * @param typetag_n Read at most this many bytes from @p typetag.
 * @param psize 0 for no packet size integer, < 0 to write a packet
 * size integer based on the signature data or > 0 to set the
 * packet size to a specific value.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 * @note You can use cosc_write_int32() to store a new @p psize at
 * the beginning of the buffer at a later time.
 * @note Only the leading comma of the typetag is checked. The address
 * and the remaining typetag characters are not validated.
 *
 * Possible error codes:
 *
 * - @ref COSC_ETYPE if the typetag is empty or does not start with ','.
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX
 *   or @p psize exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if @p psize > 0 and is invalid or too small.
 */
COSC_API cosc_int32 cosc_write_signature(
    void *buffer,
    cosc_int32 size,
    const char *address,
    cosc_int32 address_n,
    const char *typetag,
    cosc_int32 typetag_n,
    cosc_int32 psize
);

/**
 * Read an OSC message signature.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param[out] address If non-NULL and the function does not return
 * a negative error code the address pointer is stored here.
 * @param[out] address_n If non-NULL and the function does not return
 * a negative error code the address length, excluding the zero terminator,
 * is stored here.
 * @param[out] typetag If non-NULL and the function does not return
 * a negative error code the typetag pointer is stored here.
 * @param[out] typetag_n If non-NULL and the function does not return
 * a negative error code the typetag length, excluding the zero terminator,
 * is stored here.
 * @param[out] psize If non-NULL, store the signed 32-bit size prefix
 * even on failure, or zero if @p size < 4. The prefix may be invalid.
 * Pass NULL if there is no prefix.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 * @note Only the leading comma of the typetag is checked. The address
 * and the remaining typetag characters are not validated.
 *
 * Possible error codes:
 *
 * - @ref COSC_ETYPE if the typetag is empty or does not start with ','.
 * - @ref COSC_EOVERRUN if @p size is too small.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX
 *   or the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the size prefix is invalid.
 */
COSC_API cosc_int32 cosc_read_signature(
    const void *buffer,
    cosc_int32 size,
    const char **address,
    cosc_int32 *address_n,
    const char **typetag,
    cosc_int32 *typetag_n,
    cosc_int32 *psize
);

/**
 * Write an OSC value.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param type The type.
 * @param value The value or NULL for zeroed/empty.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 *
 * Error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ETYPE if @p type is invalid.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_write_value(
    void *buffer,
    cosc_int32 size,
    cosc_int32 type,
    const union cosc_value *value
);

/**
 * Read an OSC value.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param type The type.
 * @param[out] value If non-NULL and the function does not return
 * zero or a negative error code store the read values here.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 *
 * Error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 * - @ref COSC_ETYPE if @p type is invalid.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_EPSIZE if a blob size is negative.
 */
COSC_API cosc_int32 cosc_read_value(
    const void *buffer,
    cosc_int32 size,
    cosc_int32 type,
    union cosc_value *value
);

/**
 * Write OSC values.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param types The typetag, including the required leading comma.
 * Use "," for no values. May be NULL only if @p types_n <= 0.
 * @param types_n Read at most this many bytes from @p types.
 * @param values The values, or NULL to write zero or empty values.
 * @param values_n Read at most this many members from @p values.
 * @param[out] value_count If non-NULL, receives the number of payload
 * values successfully written or sized, even on failure. Errors before
 * the first payload value report zero. T, F, N and I do not count.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 * @note Missing required values are written as zero or empty. If no
 * values remain at the start of an array, no groups are written.
 * A partially supplied group is completed with zero or empty values.
 * @note Only one array is allowed, at the end of the type list.
 * With @ref COSC_NOARRAY, array delimiters cause @ref COSC_ETYPE.
 *
 * Error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_ETYPE if the leading comma is missing, a type is invalid,
 *   an array is nested or the array is not at the end.
 */
COSC_API cosc_int32 cosc_write_values(
    void *buffer,
    cosc_int32 size,
    const char *types,
    cosc_int32 types_n,
    const union cosc_value *values,
    cosc_int32 values_n,
    cosc_int32 *value_count
);

/**
 * Read OSC values.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param types The typetag, including the required leading comma.
 * Use "," for no values. May be NULL only if @p types_n <= 0.
 * @param types_n Read at most this many bytes from @p types.
 * @param[out] values If non-NULL, store payload values here. T, F, N
 * and I leave the destination untouched.
 * @param values_n Store at most this many members to @p values.
 * @param[out] value_count If non-NULL, receives the number of successfully
 * decoded payload values, including discarded values, even on failure.
 * Errors before decoding report zero. T, F, N and I do not count.
 * @param exit_early If non-zero, stop before the next array group,
 * including the first, once the decoded count reaches or exceeds
 * @p values_n. If zero, decode the entire array.
 * @returns The number of read bytes or a negative error code if the
 * operation fails.
 * @note The reader always decodes required values before the array
 * and finishes each group it starts, so the count can exceed
 * @p values_n. The reader discards values beyond this storage limit.
 * Successfully stored values remain valid after an error.
 * @note Only one array is allowed, at the end of the type list.
 * With @ref COSC_NOARRAY, array delimiters cause @ref COSC_ETYPE.
 * @note An array may contain zero groups. Input ending at the start
 * of the array is valid. If input runs out while decoding a group,
 * the function returns @ref COSC_EOVERRUN.
 * @note The value of @p exit_early has no effect if @ref COSC_NOARRAY was
 * defined when building.
 *
 * Error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_ETYPE if the leading comma is missing, a type is invalid,
 *   an array is nested or the array is not at the end.
 * - @ref COSC_EPSIZE if a blob size is negative.
 */
COSC_API cosc_int32 cosc_read_values(
    const void *buffer,
    cosc_int32 size,
    const char *types,
    cosc_int32 types_n,
    union cosc_value *values,
    cosc_int32 values_n,
    cosc_int32 *value_count,
    cosc_int32 exit_early
);

/**
 * Write an OSC message.
 * @param[out] buffer If non-NULL store the OSC data here, if NULL
 * then no bytes are stored.
 * @param size Store at most this many bytes to @p buffer.
 * @param message The message or NULL for an empty message, written
 * with an empty address and the typetag ",".
 * @param psize Zero omits the four-byte size prefix. A negative value
 * computes the prefix from the encoded signature and payload. A positive
 * value must equal their combined size, excluding the prefix, both when
 * writing and when sizing with a NULL buffer.
 * @param[out] value_count If non-NULL, receives the number of payload
 * values successfully written or sized, even on failure. Errors before
 * the first payload value report zero. T, F, N and I do not count.
 * @returns The number of written bytes if @p buffer is non-NULL,
 * the required size if @p buffer is NULL or a negative error code
 * if the operation fails.
 * @note The message address is NOT validated.
 * @note For each supplied payload value, initialize the union member
 * selected by the corresponding typetag character.
 * @note Missing required values are written as zero or empty. If no
 * values remain at the start of an array, no groups are written.
 * A partially supplied group is completed with zero or empty values.
 * @note Only one array is allowed, at the end of the type list.
 * With @ref COSC_NOARRAY, array delimiters cause @ref COSC_ETYPE.
 *
 * Error codes:
 *
 * - @ref COSC_EOVERRUN if @p buffer is non-NULL and @p size is too small.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX
 *   or @p psize exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_ETYPE if the message typetag is invalid, see
 *   cosc_typetag_validate().
 * - @ref COSC_EPSIZE if a positive @p psize differs from the message size.
 */
COSC_API cosc_int32 cosc_write_message(
    void *buffer,
    cosc_int32 size,
    const struct cosc_message *message,
    cosc_int32 psize,
    cosc_int32 *value_count
);

/**
 * Read an OSC message.
 * @param buffer Read bytes from this buffer.
 * @param size Read at most this many bytes from @p buffer.
 * @param message The message or NULL to discard the message.
 * @param[out] psize If non-NULL, store the signed 32-bit size prefix
 * even on failure, or zero if @p size < 4. The prefix may be invalid.
 * Pass NULL if there is no prefix.
 * @param[out] value_count If non-NULL, receives the number of successfully
 * decoded payload values, including discarded values, even on failure.
 * Errors before decoding report zero. T, F, N and I do not count.
 * @param exit_early If non-zero, stop before the next array group,
 * including the first, once the decoded count reaches or exceeds
 * message.values_n. If zero, decode the entire array.
 * @returns The number of bytes consumed or a negative error code on
 * failure. With a size prefix, the count includes the prefix and any
 * bytes skipped to reach the declared packet boundary. Skipped bytes
 * are not validated. Without a prefix, only decoded bytes count.
 * @note The message address is NOT validated.
 * @note The reader always decodes required values before the array
 * and finishes each group it starts, so the count can exceed
 * message.values_n. The reader discards values beyond this storage limit.
 * Successfully stored values remain valid after an error.
 * @note Only one array is allowed, at the end of the type list.
 * With @ref COSC_NOARRAY, array delimiters cause @ref COSC_ETYPE.
 * @note An array may contain zero groups. Input ending at the start
 * of the array is valid. If input runs out while decoding a group,
 * the function returns @ref COSC_EOVERRUN.
 * @note The value of @p exit_early has no effect if @ref COSC_NOARRAY was
 * defined when building.
 *
 * Error codes:
 *
 * - @ref COSC_EOVERRUN if @p size is too small.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX
 *   or the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_ETYPE if the message typetag is invalid, see
 *   cosc_typetag_validate().
 * - @ref COSC_EPSIZE if the packet size prefix is invalid or a blob size
 *   is negative.
 */
COSC_API cosc_int32 cosc_read_message(
    const void *buffer,
    cosc_int32 size,
    struct cosc_message *message,
    cosc_int32 *psize,
    cosc_int32 *value_count,
    cosc_int32 exit_early
);

#if !defined(COSC_NOSTDLIB) && !defined(COSC_NODUMP)

/**
 * Dump an OSC value to string.
 * @param[out] s If non-NULL store to this string.
 * @param n Store at most this many bytes to @p s.
 * @param type The OSC typetag type.
 * @param value The value. Must not be NULL.
 * @returns The length of the complete dump, excluding the zero
 * terminator, even if it was truncated to fit @p n. A value >= @p n
 * means the output was truncated. With @p s NULL or @p n <= 0 nothing
 * is written and the required length is returned. Lengths above
 * @ref COSC_SIZE_MAX are reported as @ref COSC_SIZE_MAX.
 * @note An unknown @p type gives an empty string and returns 0.
 * @remark This function is not available if @ref COSC_NOSTDLIB or @ref COSC_NODUMP
 * were defined when compiling.
 */
COSC_API cosc_int32 cosc_value_dump(
    char *s,
    cosc_int32 n,
    cosc_int32 type,
    const union cosc_value *value
);

/**
 * Dump an OSC message to string.
 * @param[out] s If non-NULL store to this string.
 * @param n Store at most this many bytes to @p s.
 * @param message The message. Must not be NULL.
 * @param value_count Number of payload values to display. If positive,
 * the message's values pointer must not be NULL. After reading, pass
 * the count returned by the reader or zero if all values were discarded.
 * For a manually constructed message, pass the number of initialized values.
 * @note At most message.values_n values are displayed. Array groups
 * repeat up to this limit or @p value_count, whichever is smaller.
 * A nonpositive count gives an empty value list without reading the
 * values pointer.
 * @note An empty typetag or a missing leading comma gives an empty
 * string and returns 0.
 * @returns The length of the complete dump, excluding the zero
 * terminator, even if it was truncated to fit @p n. A value >= @p n
 * means the output was truncated. With @p s NULL or @p n <= 0 nothing
 * is written and the required length is returned. Lengths above
 * @ref COSC_SIZE_MAX are reported as @ref COSC_SIZE_MAX.
 * @remark This function is not available if @ref COSC_NOSTDLIB or @ref COSC_NODUMP
 * were defined when compiling.
 */
COSC_API cosc_int32 cosc_message_dump(
    char *s,
    cosc_int32 n,
    const struct cosc_message *message,
    cosc_int32 value_count
);

#endif /* !COSC_NOSTDLIB && !COSC_NODUMP */

#if !defined(COSC_NOWRITER) || !defined(COSC_NOREADER)

/**
 * The maximum number of bytes that can be written/read to/from the buffer.
 * @param serial The serial.
 * @returns The maximum number of bytes to write/read.
 * @remark This function is not available if both @ref COSC_NOWRITER
 * and @ref COSC_NOREADER were defined when compiling.
 */
COSC_API cosc_int32 cosc_serial_get_buffer_size(
    const struct cosc_serial *serial
);

/**
 * Get the number of written or read bytes.
 * @param serial The serial.
 * @returns The number of written/read bytes.
 * @remark This function is not available if both @ref COSC_NOWRITER
 * and @ref COSC_NOREADER were defined when compiling.
 */
COSC_API cosc_int32 cosc_serial_get_size(
    const struct cosc_serial *serial
);

/**
 * Get the number of bytes available for reading or writing.
 * @param serial The serial.
 * @returns The bytes remaining in the current level, or in the buffer
 * if no level is open.
 * @remark This function is not available if both @ref COSC_NOWRITER
 * and @ref COSC_NOREADER were defined when compiling.
 */
COSC_API cosc_int32 cosc_serial_get_available(
    const struct cosc_serial *serial
);

/**
 * Get the current level index.
 * @param serial The serial.
 * @returns The zero-based index of the innermost open level, or -1
 * if no level is open.
 * @remark This function is not available if both @ref COSC_NOWRITER
 * and @ref COSC_NOREADER were defined when compiling.
 */
COSC_API cosc_int32 cosc_serial_get_level(
    const struct cosc_serial *serial
);

/**
 * Get the current typetag type of a message level.
 * @param serial The serial.
 * @returns The current message typetag type, @ref COSC_ELEVELTYPE
 * if the current level is not a message or 0 if the typetag has
 * reached its end.
 * @remark This function is not available if both @ref COSC_NOWRITER
 * and @ref COSC_NOREADER were defined when compiling.
 */
COSC_API cosc_int32 cosc_serial_get_msgtype(
    const struct cosc_serial *serial
);

/**
 * Reset serial.
 * @param serial The serial.
 * @remark This function is not available if both @ref COSC_NOWRITER
 * and @ref COSC_NOREADER were defined when compiling.
 */
COSC_API void cosc_serial_reset(
    struct cosc_serial *serial
);

#endif /* !COSC_NOWRITER && !COSC_NOREADER */

#ifndef COSC_NOWRITER

/**
 * Setup a serial for writing.
 * @param[out] serial The serial.
 * @param buffer A writable buffer, must not be NULL.
 * @param buffer_size The buffer size in bytes. Negative sizes are treated
 * as zero and sizes above @ref COSC_SIZE_MAX are capped at that limit.
 * @param levels An array of levels, or NULL if no levels are needed.
 * @param level_max The number of elements in @p levels. No levels are
 * available if @p levels is NULL or @p level_max is nonpositive.
 * @param flags Serial flags, see COSC_SERIAL_* macros.
 * @see @ref COSC_SERIAL_PSIZE.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 */
COSC_API void cosc_writer_setup(
    struct cosc_serial *serial,
    void *buffer,
    cosc_int32 buffer_size,
    struct cosc_level *levels,
    cosc_int32 level_max,
    cosc_uint32 flags
);

/**
 * Start a new bundle level.
 * A bundle can start at the top level, inside another bundle or inside
 * a blob. Nested bundles always include a four-byte size prefix.
 * @param serial The serial.
 * @param timetag A timetag for the bundle.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @note The timetag is not checked against an enclosing bundle. OSC
 * requires a nested bundle's timetag to be no earlier than the
 * enclosing one; ensuring that is up to the caller.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELMAX the maximum number of levels is reached.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a bundle.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 */
COSC_API cosc_int32 cosc_writer_start_bundle(
    struct cosc_serial *serial,
    cosc_uint64 timetag
);

/**
 * End a bundle level.
 * @param serial The serial.
 * @returns Zero on success,
 * or a negative error code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_ELEVELTYPE if the current level is not a bundle.
 */
COSC_API cosc_int32 cosc_writer_end_bundle(
    struct cosc_serial *serial
);

/**
 * Start a new message level.
 * @param serial The serial.
 * @param address The address. May be NULL only if @p address_n <= 0.
 * @param address_n Read at most this many bytes from @p address.
 * @param typetag The typetag. May be NULL only if @p typetag_n <= 0.
 * @param typetag_n Read at most this many bytes from @p typetag.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELMAX the maximum number of levels is reached.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a message.
 * - @ref COSC_ETYPE if the typetag is invalid.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 * - @ref COSC_ESIZEMAX if an encoded string exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_writer_start_message(
    struct cosc_serial *serial,
    const char *address,
    cosc_int32 address_n,
    const char *typetag,
    cosc_int32 typetag_n
);

/**
 * End a message level.
 * @param serial The serial.
 * @returns The number of bytes written for the remaining values or a
 * negative error code on failure.
 * @note Remaining values up to the next array delimiter or the end of
 * the typetag are written as zero or empty values. Advancing past '['
 * starts a group. This function completes any group already started
 * without starting another.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_ELEVELTYPE if the current level is not a message.
 * - @ref COSC_EOVERRUN if a remaining value does not fit.
 */
COSC_API cosc_int32 cosc_writer_end_message(
    struct cosc_serial *serial
);

/**
 * Start a new blob level.
 * @param serial The serial.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 * @note The writer prefixes each message or bundle inside the blob
 * with its four-byte packet size, even without @ref COSC_SERIAL_PSIZE.
 * The blob size includes these prefixes. Each packet size excludes
 * its own prefix. Use cosc_writer_bytes() to write raw bytes.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELMAX the maximum number of levels is reached.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a blob.
 * - @ref COSC_EMSGTYPE if inside a message whose current type is not 'b'.
 */
COSC_API cosc_int32 cosc_writer_start_blob(
    struct cosc_serial *serial
);

/**
 * End a blob level.
 * @param serial The serial.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer, this
 *   can happen if the blob needs to add pad bytes.
 * - @ref COSC_ELEVELTYPE if the current level is not a blob.
 */
COSC_API cosc_int32 cosc_writer_end_blob(
    struct cosc_serial *serial
);

/**
 * Write an unsigned 32-bit integer.
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_uint32(
    struct cosc_serial *serial,
    cosc_uint32 value
);

/**
 * Write a signed 32-bit integer.
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_int32(
    struct cosc_serial *serial,
    cosc_int32 value
);

/**
 * Write a 32-bit float.
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_float32(
    struct cosc_serial *serial,
    cosc_float32 value
);

/**
 * Write an unsigned 64-bit integer.
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_uint64(
    struct cosc_serial *serial,
    cosc_uint64 value
);

/**
 * Write a signed 64-bit integer.
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_int64(
    struct cosc_serial *serial,
    cosc_int64 value
);

/**
 * Write a 64-bit float.
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_float64(
    struct cosc_serial *serial,
    cosc_float64 value
);

/**
 * Write a string.
 * @param serial The serial.
 * @param value The string. May be NULL only if @p value_n <= 0.
 * @param value_n Read at most this many bytes from @p value.
 * @param[out] length If non-NULL and the function does not return
 * a negative error code the length, excluding the zero terminator,
 * of the string is stored here.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 * - @ref COSC_ESIZEMAX if an encoded string exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_writer_string(
    struct cosc_serial *serial,
    const char *value,
    cosc_int32 value_n,
    cosc_int32 *length
);

/**
 * Write a blob.
 * @param serial The serial.
 * @param value The blob data, or NULL to write @p value_n zero bytes.
 * @param value_n The byte size of the blob data.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @note To write raw bytes to a started blob level use
 * cosc_writer_bytes().
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_writer_blob(
    struct cosc_serial *serial,
    const void *value,
    cosc_int32 value_n
);

/**
 * Write an ASCII character.
 * Uses the same encoding as cosc_write_char().
 * @param serial The serial.
 * @param value The value.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_char(
    struct cosc_serial *serial,
    cosc_int32 value
);

/**
 * Write a MIDI message.
 * @param serial The serial.
 * @param value The value or NULL for all zeroes.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @note Normally the fourth byte isn't used in MIDI.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_midi(
    struct cosc_serial *serial,
    const unsigned char value[4]
);

/**
 * Write a value.
 * @param serial The serial.
 * @param type The value typetag type.
 * @param value The value or NULL for zero/empty.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @note Types without payload ('T', 'F', 'N', 'I') and the array
 * delimiters '[' and ']' only advance the typetag. As with
 * cosc_writer_skip(), '[' starts a group and ']' ends the array. Call
 * cosc_writer_repeat() while the current type is ']' to start another
 * group.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 * - @ref COSC_ETYPE if @p type is invalid, or an array delimiter when
 *   cosc was built with @ref COSC_NOARRAY.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_writer_value(
    struct cosc_serial *serial,
    cosc_int32 type,
    const union cosc_value *value
);

/**
 * Write an OSC message.
 * @param serial The serial.
 * @param message The message or NULL for an empty message, written
 * with an empty address and the typetag ",".
 * @param[out] value_count If non-NULL, receives the number of payload
 * values successfully written, even on failure. Errors before the
 * first payload value report zero. T, F, N and I do not count.
 * @returns The number of written bytes or a negative error code if
 * the operation fails.
 * @note The message address is NOT validated.
 * @note For each supplied payload value, initialize the union member
 * selected by the corresponding typetag character.
 * @note Missing required values are written as zero or empty. If no
 * values remain at the start of an array, no groups are written.
 * A partially supplied group is completed with zero or empty values.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation would overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a message.
 * - @ref COSC_ETYPE if the message typetag is invalid, see
 *   cosc_typetag_validate().
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 */
COSC_API cosc_int32 cosc_writer_message(
    struct cosc_serial *serial,
    const struct cosc_message *message,
    cosc_int32 *value_count
);

/**
 * Write bytes to a started blob level.
 * @param serial The serial.
 * @param value The bytes, or NULL to write @p value_n zero bytes.
 * @param value_n The number of bytes to write.
 * @returns The number of written bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 */
COSC_API cosc_int32 cosc_writer_bytes(
    struct cosc_serial *serial,
    const void *value,
    cosc_int32 value_n
);

/**
 * Skip a value. If the value has a payload, its bytes are zeroes.
 * @param serial The serial.
 * @returns The number of bytes written or a negative error code on failure.
 * @note Skipping 'T', 'F', 'N', 'I', '[' or ']' advances the typetag
 * and returns 0. At the end of the typetag, this function returns 0
 * without advancing. Check cosc_serial_get_msgtype() before skipping
 * to distinguish these cases.
 * @note Skipping '[' starts an array group. Skipping ']' ends the array.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_writer_skip(
    struct cosc_serial *serial
);

/**
 * Move from the closing ']' of the current array back to its opening '['.
 * @param serial The serial.
 * @returns 0 on success, also when the typetag has ended, or a negative
 * error code on failure.
 * @note Call this function while the current type is ']', before skipping
 * it. The next group starts only when you advance past '['. If the
 * typetag has already ended, this function leaves it unchanged.
 * @note If cosc was built with @ref COSC_NOARRAY defined this function does
 * nothing and returns 0, or @ref COSC_EINVAL for the wrong serial type.
 * @remark This function is not available if @ref COSC_NOWRITER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a reader.
 * - @ref COSC_ELEVELTYPE if the current level is not a message.
 * - @ref COSC_EMSGTYPE if the current type is neither ']' nor the end
 *   of the typetag, or if ']' has no matching '['.
 */
COSC_API cosc_int32 cosc_writer_repeat(
    struct cosc_serial *serial
);

#endif /* !COSC_NOWRITER */

#ifndef COSC_NOREADER

/**
 * Setup a serial for reading.
 * @param[out] serial The serial.
 * @param buffer A readable buffer, must not be NULL.
 * @param buffer_size The buffer size in bytes. Negative sizes are treated
 * as zero and sizes above @ref COSC_SIZE_MAX are capped at that limit.
 * @param levels An array of levels, or NULL if no levels are needed.
 * @param level_max The number of elements in @p levels. No levels are
 * available if @p levels is NULL or @p level_max is nonpositive.
 * @param flags Serial flags, see COSC_SERIAL_* macros.
 * @see @ref COSC_SERIAL_PSIZE.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 */
COSC_API void cosc_reader_setup(
    struct cosc_serial *serial,
    const void *buffer,
    cosc_int32 buffer_size,
    struct cosc_level *levels,
    cosc_int32 level_max,
    cosc_uint32 flags
);

/**
 * Skip the next size-prefixed element without checking its contents.
 * This works inside bundles and blobs, and at the top level with
 * @ref COSC_SERIAL_PSIZE. No additional level is needed.
 * @param serial The serial.
 * @returns The number of bytes skipped, including the four-byte prefix,
 * or a negative error code on failure. Failure leaves the reader unchanged.
 * @note Use this to recover from a failed cosc_reader_start_message()
 * or cosc_reader_message() when the size prefix is trustworthy. A size
 * of zero skips just the prefix. A size of four skips eight bytes.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial is a writer.
 * - @ref COSC_ELEVELTYPE if the current level is a message.
 * - @ref COSC_EPSIZEFLAG at the top level without @ref COSC_SERIAL_PSIZE.
 * - @ref COSC_EOVERRUN if the prefix or element exceeds the available bytes.
 * - @ref COSC_EPSIZE if the size is negative or not a multiple of four.
 * - @ref COSC_ESIZEMAX if the size exceeds @ref COSC_SIZE_MAX - 4.
 */
COSC_API cosc_int32 cosc_reader_skip_element(
    struct cosc_serial *serial
);

/**
 * Check for a bundle at the current position without advancing the reader.
 * This works at the top level and inside bundles and blobs, even when
 * no more levels are available.
 * @param serial The serial.
 * @param[out] timetag If non-NULL, receives the timetag on success.
 * @param[out] psize If non-NULL, receives the signed 32-bit size prefix
 * even if packet inspection fails. The prefix excludes its own four bytes
 * and may be invalid. Receives zero if no prefix is expected or fewer than
 * four bytes are available. Left unchanged on @ref COSC_EINVAL,
 * @ref COSC_ELEVELTYPE or @ref COSC_EPSIZEFLAG.
 * @returns The header size including any prefix, or a negative error code.
 * @note Uses the same checks as cosc_read_bundle(): an element that is
 * not a bundle always gives @ref COSC_ETYPE, whatever its size.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a bundle.
 * - @ref COSC_ETYPE if the next element is not a bundle.
 * - @ref COSC_ESIZEMAX if the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the size prefix is invalid.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 */
COSC_API cosc_int32 cosc_reader_peek_bundle(
    struct cosc_serial *serial,
    cosc_uint64 *timetag,
    cosc_int32 *psize
);

/**
 * Start a new bundle level.
 * A bundle can start at the top level, inside another bundle or inside
 * a blob. Nested bundles always require a four-byte size prefix.
 * @param serial The serial.
 * @param[out] timetag If non-NULL and the function does not return a
 * negative error code the timestamp is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @note The timetag is not checked against an enclosing bundle. OSC
 * requires a nested bundle's timetag to be no earlier than the
 * enclosing one; ensuring that is up to the caller.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELMAX the maximum number of levels is reached.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a bundle.
 * - @ref COSC_ETYPE if it's not a bundle.
 * - @ref COSC_ESIZEMAX if the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the size prefix is invalid.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 */
COSC_API cosc_int32 cosc_reader_start_bundle(
    struct cosc_serial *serial,
    cosc_uint64 *timetag
);

/**
 * End a bundle level.
 * @param serial The serial.
 * @returns The number of unread bytes skipped in the bundle on success,
 * or a negative error code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_ELEVELTYPE if the current level is not a bundle.
 */
COSC_API cosc_int32 cosc_reader_end_bundle(
    struct cosc_serial *serial
);

/**
 * Start a new message level.
 * @param serial The serial.
 * @param[out] address If non-NULL and the function does not return a
 * negative error code a pointer to the address is stored here.
 * @param[out] address_n If non-NULL and the function does not return a
 * negative error code the length, excluding the zero terminator,
 * of the address is stored here.
 * @param[out] typetag If non-NULL and the function does not return a
 * negative error code a pointer to the typetag is stored here.
 * @param[out] typetag_n If non-NULL and the function does not return a
 * negative error code the length, excluding the zero terminator,
 * of the typetag is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the signature or declared packet exceeds the
 *   remaining space.
 * - @ref COSC_ELEVELMAX the maximum number of levels is reached.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a message.
 * - @ref COSC_ETYPE if the typetag is invalid, see
 *   cosc_typetag_validate().
 * - @ref COSC_ESIZEMAX if the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the size prefix is too small or misaligned.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 */
COSC_API cosc_int32 cosc_reader_start_message(
    struct cosc_serial *serial,
    const char **address,
    cosc_int32 *address_n,
    const char **typetag,
    cosc_int32 *typetag_n
);

/**
 * End a message level.
 * @param serial The serial.
 * @param exit_early If non-zero, stop at the next array boundary
 * ('[' or ']'). Any values before that boundary are still required.
 * @returns The number of bytes read or skipped or a negative error
 * code on failure.
 * @note Advancing past '[' starts an array group. This function reads
 * any remaining members of that group even if @p exit_early is non-zero.
 * @note For a message with a size prefix, any bytes left unread are
 * skipped, so the enclosing level continues after the message.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_ELEVELTYPE if the current level is not a message.
 * - @ref COSC_EOVERRUN if the message ends before a required value
 *   can be read.
 * - @ref COSC_EMSGTYPE or @ref COSC_ETYPE if a remaining value cannot
 *   be skipped.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_EPSIZE if a blob size is negative.
 */
COSC_API cosc_int32 cosc_reader_end_message(
    struct cosc_serial *serial,
    cosc_int32 exit_early
);

/**
 * Start a new blob level.
 * @param serial The serial.
 * @param[out] value_size If non-NULL and the function does not return
 * a negative error code the BLOB data size is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @note The entire blob, including its padding, must fit in the
 * enclosing level. Only the payload is available for reading.
 * Use cosc_reader_bytes() to read raw payload bytes.
 * @note The reader expects a four-byte size prefix before each message
 * or bundle inside the blob, even without @ref COSC_SERIAL_PSIZE.
 * @p value_size includes these prefixes. Each packet size excludes
 * its own prefix.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELMAX the maximum number of levels is reached.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a blob.
 * - @ref COSC_EMSGTYPE if inside a message whose current type is not 'b'.
 * - @ref COSC_ESIZEMAX if the blob size exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZE if the blob size is negative.
 */
COSC_API cosc_int32 cosc_reader_start_blob(
    struct cosc_serial *serial,
    cosc_int32 *value_size
);

/**
 * End a blob level.
 * @param serial The serial.
 * @returns The number of bytes skipped, including unread payload and
 * padding, or a negative error code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_ELEVELTYPE if the current level is not a blob.
 */
COSC_API cosc_int32 cosc_reader_end_blob(
    struct cosc_serial *serial
);

/**
 * Read an unsigned 32-bit integer.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_uint32(
    struct cosc_serial *serial,
    cosc_uint32 *value
);

/**
 * Read a signed 32-bit integer.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_int32(
    struct cosc_serial *serial,
    cosc_int32 *value
);

/**
 * Read a 32-bit float.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_float32(
    struct cosc_serial *serial,
    cosc_float32 *value
);

/**
 * Read an unsigned 64-bit integer.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_uint64(
    struct cosc_serial *serial,
    cosc_uint64 *value
);

/**
 * Read a signed 64-bit integer.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_int64(
    struct cosc_serial *serial,
    cosc_int64 *value
);

/**
 * Read a 64-bit float.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_float64(
    struct cosc_serial *serial,
    cosc_float64 *value
);

/**
 * Read a string.
 * @param serial The serial.
 * @param[out] value If non-NULL store the string here.
 * @param value_n Store at most this many bytes to @p value, including
 * its zero terminator.
 * @param[out] length If non-NULL and the function does not return a
 * negative error code the length of the string, excluding the zero
 * terminator, is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 * - @ref COSC_ESIZEMAX if an encoded string exceeds @ref COSC_SIZE_MAX.
 */
COSC_API cosc_int32 cosc_reader_string(
    struct cosc_serial *serial,
    char *value,
    cosc_int32 value_n,
    cosc_int32 *length
);

/**
 * Read a blob.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code store the blob data here.
 * @param value_n Store at most this many bytes to @p value.
 * @param[out] data If non-NULL and the function does not return a negative
 * error code a pointer to the first byte of the blob data is stored here,
 * or NULL if the blob has zero bytes.
 * @param[out] data_size If non-NULL and the function does not return a
 * negative error code the size of the blob data is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @note To read raw bytes to a started blob level use
 * cosc_reader_bytes().
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_EPSIZE if a blob size is negative.
 */
COSC_API cosc_int32 cosc_reader_blob(
    struct cosc_serial *serial,
    void *value,
    cosc_int32 value_n,
    const void **data,
    cosc_int32 *data_size
);

/**
 * Read an ASCII character.
 * Uses the same decoding as cosc_read_char().
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_char(
    struct cosc_serial *serial,
    cosc_int32 *value
);

/**
 * Read a MIDI message.
 * @param serial The serial.
 * @param[out] value If non-NULL and the function does not return a
 * negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @note Normally the fourth byte isn't used in MIDI.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 */
COSC_API cosc_int32 cosc_reader_midi(
    struct cosc_serial *serial,
    unsigned char value[4]
);

/**
 * Read a value.
 * @param serial The serial.
 * @param type The value typetag type.
 * @param[out] value If non-NULL and the function does not return
 * a negative error code the value is stored here.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @note Types without payload ('T', 'F', 'N', 'I') and the array
 * delimiters '[' and ']' read no bytes. The delimiters follow the same
 * rules as in cosc_reader_skip(), so reading every current type until
 * cosc_serial_get_msgtype() returns 0 reads all array groups.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if trying to add the value to a message where
 *   the value type does not match the typetag.
 * - @ref COSC_ETYPE if @p type is invalid, or an array delimiter when
 *   cosc was built with @ref COSC_NOARRAY.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_EPSIZE if a blob size is negative.
 */
COSC_API cosc_int32 cosc_reader_value(
    struct cosc_serial *serial,
    cosc_int32 type,
    union cosc_value *value
);

/**
 * Read an OSC message.
 * @param serial The serial.
 * @param message The message or NULL to discard the message.
 * @param[out] value_count If non-NULL, receives the number of successfully
 * decoded payload values, including discarded values, even on failure.
 * Errors before decoding report zero. T, F, N and I do not count.
 * @param exit_early If non-zero, stop before the next array group,
 * including the first, once the decoded count reaches or exceeds
 * message.values_n. If zero, decode the entire array.
 * @returns The number of bytes consumed or a negative error code on
 * failure. With a size prefix, the count includes the prefix and any
 * bytes skipped to reach the declared packet boundary. Skipped bytes
 * are not validated. Without a prefix, only decoded bytes count.
 * @note The message address is NOT validated.
 * @note The reader always decodes required values before the array
 * and finishes each group it starts, so the count can exceed
 * message.values_n. The reader discards values beyond this storage limit.
 * Successfully stored values remain valid after an error.
 * @note An array may contain zero groups. Input ending at the start
 * of the array is valid. If input runs out while decoding a group,
 * the function returns @ref COSC_EOVERRUN.
 * @note The value of @p exit_early has no effect if @ref COSC_NOARRAY was
 * defined when building.
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept a message.
 * - @ref COSC_ETYPE if the message typetag is invalid, see
 *   cosc_typetag_validate().
 * - @ref COSC_EPSIZE if the packet size prefix is invalid or a blob size
 *   is negative.
 * - @ref COSC_ESIZEMAX if the encoded size exceeds @ref COSC_SIZE_MAX
 *   or the size prefix exceeds @ref COSC_SIZE_MAX - 4.
 * - @ref COSC_EPSIZEFLAG if a top-level packet follows another one
 *   without the @ref COSC_SERIAL_PSIZE flag.
 */
COSC_API cosc_int32 cosc_reader_message(
    struct cosc_serial *serial,
    struct cosc_message *message,
    cosc_int32 *value_count,
    cosc_int32 exit_early
);

/**
 * Read bytes from the current blob payload.
 * @param serial The serial.
 * @param[out] value If non-NULL store read bytes here
 * or NULL to discard the bytes.
 * @param value_n The number of bytes to read.
 * @returns The number of read bytes or a negative error
 * code on failure.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if @p value_n exceeds the remaining payload.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 */
COSC_API cosc_int32 cosc_reader_bytes(
    struct cosc_serial *serial,
    void *value,
    cosc_int32 value_n
);

/**
 * Skip a value. If the value has a payload, its bytes are discarded.
 * @param serial The serial.
 * @returns The number of bytes read or a negative error code on failure.
 * @note Skipping 'T', 'F', 'N', 'I', '[' or ']' advances the typetag
 * and returns 0. At the end of the typetag, this function returns 0
 * without advancing. Check cosc_serial_get_msgtype() before skipping
 * to distinguish these cases.
 * @note The array is always last in the typetag, so bytes left in the
 * message belong to further groups. Skipping '[' starts a group, or skips
 * the whole array if the message has no bytes left. Skipping ']' moves
 * back to '[' for the next group while the message has bytes left and
 * the group has payload types. Otherwise it ends the array.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_EOVERRUN if the operation will overrun the buffer.
 * - @ref COSC_ELEVELTYPE if the current level does not accept the value.
 * - @ref COSC_EMSGTYPE if the value type does not match the typetag.
 * - @ref COSC_ETYPE if the value type is invalid.
 * - @ref COSC_ESIZEMAX if the encoded value exceeds @ref COSC_SIZE_MAX.
 * - @ref COSC_EPSIZE if a blob size is negative.
 */
COSC_API cosc_int32 cosc_reader_skip(
    struct cosc_serial *serial
);

/**
 * Move from the closing ']' of the current array back to its opening '['.
 * @param serial The serial.
 * @returns 0 on success, also when the typetag has ended, or a negative
 * error code on failure.
 * @note Call this function while the current type is ']', before skipping
 * it. The next group starts only when you advance past '['. If the
 * typetag has already ended, this function leaves it unchanged.
 * @note If cosc was built with @ref COSC_NOARRAY defined this function does
 * nothing and returns 0, or @ref COSC_EINVAL for the wrong serial type.
 * @remark This function is not available if @ref COSC_NOREADER
 * was defined when compiling.
 *
 * Error codes:
 *
 * - @ref COSC_EINVAL if the serial was setup as a writer.
 * - @ref COSC_ELEVELTYPE if the current level is not a message.
 * - @ref COSC_EMSGTYPE if the current type is neither ']' nor the end
 *   of the typetag, or if ']' has no matching '['.
 */
COSC_API cosc_int32 cosc_reader_repeat(
    struct cosc_serial *serial
);

#endif /* !COSC_NOREADER */

#ifdef __cplusplus
}
#endif

#endif
