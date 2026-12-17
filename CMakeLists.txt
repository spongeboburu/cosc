# cosc
# Copyright 2025 Peter Gebauer
#
# Permission is hereby granted, free of charge, to any person obtaining a
# copy of this software and associated documentation files
# (the "Software"), to deal in the Software without restriction, including
# without limitation the rights to use, copy, modify, merge, publish,
# distribute, sublicense, and/or sell copies of the Software, and to
# permit persons to whom the Software is furnished to do so, subject to
# the following conditions:
#
# The above copyright notice and this permission notice shall be included
# in all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
# OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
# MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
# IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
# CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
# TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
# SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
cmake_minimum_required(VERSION 3.20)
project(
    cosc
    DESCRIPTION "OSC library for C99 or C++11."
    VERSION 0.1.0
    LANGUAGES C
    )

option(COSC_ENABLE_CXX "Enable C++." OFF)
option(COSC_ENABLE_CXX20 "Enable C++20 features." OFF)

# Standards apply to every target: library, examples and unit tests.
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(COSC_ENABLE_CXX)
    enable_language(CXX)
    set_source_files_properties(cosc.c PROPERTIES LANGUAGE CXX)
    list(APPEND CMAKE_CXX_SOURCE_FILE_EXTENSIONS c)
    if(COSC_ENABLE_CXX20)
        set(CMAKE_CXX_STANDARD 20)
    else()
        set(CMAKE_CXX_STANDARD 11)
    endif()
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
endif()

set(targets_compile_definitions)
set(targets_compile_options)
set(targets_link_options)

set(COSC_API "" CACHE STRING "API linkage.")
if(COSC_API)
    list(APPEND targets_compile_definitions -DCOSC_API=${COSC_API})
endif()

option(COSC_ENABLE_SANITIZERS "Enable address, UB and leak sanitizers." OFF)
if(COSC_ENABLE_SANITIZERS)
    if (CMAKE_C_COMPILER_ID STREQUAL "Clang"
            OR CMAKE_C_COMPILER_ID STREQUAL "GNU")
        add_compile_options(-fsanitize=address -fsanitize=undefined -fsanitize=leak)
        add_link_options(-fsanitize=address -fsanitize=undefined -fsanitize=leak)
    elseif(MSVC)
        add_compile_options(/fsanitize=address)
    else()
        message(FATAL_ERROR "I do not know the sanitizer options for compiler ${CMAKE_C_COMPILER_ID}.")
    endif()
endif()

option(COSC_FREESTANDING "Freestanding." OFF)
if(COSC_FREESTANDING)
    if (CMAKE_C_COMPILER_ID STREQUAL "Clang"
            OR CMAKE_C_COMPILER_ID STREQUAL "GNU")
        list(APPEND targets_compile_options -ffreestanding)
    else()
        message(FATAL_ERROR "I do not know the freestanding option for compiler ${CMAKE_C_COMPILER_ID}.")
    endif()
endif()

option(COSC_NOSTDLIB "Do not use the standard library (except stdint.h); also remove dump functions." OFF)
if(COSC_NOSTDLIB)
    list(APPEND targets_compile_definitions -DCOSC_NOSTDLIB)
    if(CMAKE_C_COMPILER_ID STREQUAL "Clang"
            OR CMAKE_C_COMPILER_ID STREQUAL "GNU")
        list(APPEND targets_link_options -nostdlib)
    elseif(MSVC)
        list(APPEND targets_link_options /NODEFAULTLIB)
    else()
        message(FATAL_ERROR "I do not know the nostdlib option for compiler ${CMAKE_C_COMPILER_ID}.")
    endif()
endif()

option(COSC_NOPATTERN "Remove pattern validation and matching functions." OFF)
set(COSC_PATTERN_MAX "1024" CACHE STRING "Maximum pattern length in bytes.")
if(COSC_NOPATTERN)
    list(APPEND targets_compile_definitions -DCOSC_NOPATTERN)
elseif(NOT COSC_PATTERN_MAX MATCHES "^[1-9][0-9]*$" OR COSC_PATTERN_MAX GREATER_EQUAL 2147483644)
    message(FATAL_ERROR "COSC_PATTERN_MAX must be an integer from 1 to 2147483643.")
else()
    list(APPEND targets_compile_definitions -DCOSC_PATTERN_MAX=${COSC_PATTERN_MAX})
endif()
option(COSC_NOSTDINT "Do not include <stdint.h> (or <cstdint> if C++)." OFF)
if(COSC_NOSTDINT)
    list(APPEND targets_compile_definitions -DCOSC_NOSTDINT)
endif()
option(COSC_NOSWAP "Disable endian swapping." OFF)
if(COSC_NOSWAP)
    list(APPEND targets_compile_definitions -DCOSC_NOSWAP)
endif()
option(COSC_NOARRAY "Remove support for arrays." OFF)
if(COSC_NOARRAY)
    list(APPEND targets_compile_definitions -DCOSC_NOARRAY)
endif()
option(COSC_NOTIMETAG "Remove timetag conversion functions." OFF)
if(COSC_NOTIMETAG)
    list(APPEND targets_compile_definitions -DCOSC_NOTIMETAG)
endif()
option(COSC_NOFLTCONV "Remove float conversion functions." OFF)
if(COSC_NOFLTCONV)
    list(APPEND targets_compile_definitions -DCOSC_NOFLTCONV)
endif()
option(COSC_NOWRITER "Remove writer functions." OFF)
if(COSC_NOWRITER)
    list(APPEND targets_compile_definitions -DCOSC_NOWRITER)
endif()
option(COSC_NOREADER "Remove reader functions." OFF)
if(COSC_NOREADER)
    list(APPEND targets_compile_definitions -DCOSC_NOREADER)
endif()
option(COSC_NODUMP "Remove dump functions." OFF)
if(COSC_NODUMP)
    list(APPEND targets_compile_definitions -DCOSC_NODUMP)
endif()
option(COSC_NOINT64 "Typedef cosc_int64 and cosc_uint64 as cosc_64bits." OFF)
if(COSC_NOINT64)
    list(APPEND targets_compile_definitions -DCOSC_NOINT64)
endif()
option(COSC_NOFLOAT32 "Typedef cosc_float32 as cosc_uint32." OFF)
if(COSC_NOFLOAT32)
    list(APPEND targets_compile_definitions -DCOSC_NOFLOAT32)
endif()
option(COSC_NOFLOAT64 "Typedef cosc_float64 as cosc_64bits." OFF)
if(COSC_NOFLOAT64)
    list(APPEND targets_compile_definitions -DCOSC_NOFLOAT64)
endif()

set(COSC_TYPE_INT32 "" CACHE STRING "Override typedef for signed 32-bit integer.")
set(COSC_TYPE_UINT32 "" CACHE STRING "Override typedef for unsigned 32-bit integer.")
set(COSC_TYPE_FLOAT32 "" CACHE STRING "Override typedef for 32-bit float.")
set(COSC_TYPE_INT64 "" CACHE STRING "Override typedef for signed 64-bit integer.")
set(COSC_TYPE_UINT64 "" CACHE STRING "Override typedef for unsigned 64-bit integer.")
set(COSC_TYPE_FLOAT64 "" CACHE STRING "Override typedef for 64-bit float.")

function(cosc_apply_definitions target)
    set(definitions ${targets_compile_definitions} ${ARGN})

    set(types INT32 UINT32 FLOAT32 INT64 UINT64 FLOAT64)
    if("-DCOSC_NOINT64" IN_LIST definitions)
        list(REMOVE_ITEM types INT64 UINT64)
    endif()
    if("-DCOSC_NOFLOAT32" IN_LIST definitions)
        list(REMOVE_ITEM types FLOAT32)
    endif()
    if("-DCOSC_NOFLOAT64" IN_LIST definitions)
        list(REMOVE_ITEM types FLOAT64)
    endif()

    foreach(type IN LISTS types)
        if(NOT "${COSC_TYPE_${type}}" STREQUAL "")
            list(APPEND definitions "-DCOSC_TYPE_${type}=${COSC_TYPE_${type}}")
        endif()
    endforeach()
    target_compile_definitions(${target} PUBLIC ${definitions})
endfunction()

option(COSC_BUILD_STATIC "Build static library for target ALL." ON)
option(COSC_BUILD_SHARED "Build shared library for target ALL." OFF)
option(COSC_BUILD_EXAMPLES "Build examples for target ALL." OFF)
option(COSC_BUILD_TESTS "Build unit tests for target ALL." OFF)

if(CMAKE_C_COMPILER_ID STREQUAL "Clang"
        OR CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-Wall -Wextra -pedantic -Wno-unused-parameter -Wno-unused-function)
elseif(MSVC)
    add_compile_options(/Wall)
endif()

include(ExternalProject)

# Static.
add_library(cosc-static STATIC ${CMAKE_CURRENT_SOURCE_DIR}/cosc.c)
set_target_properties(
    cosc-static PROPERTIES
    OUTPUT_NAME cosc
    POSITION_INDEPENDENT_CODE TRUE
    )
cosc_apply_definitions(cosc-static)
target_include_directories(cosc-static PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(cosc-static PUBLIC ${targets_compile_options})
if(NOT COSC_BUILD_STATIC)
    set_target_properties(cosc-static PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

# Shared.
if(EMSCRIPTEN)
    add_executable(cosc-shared ${CMAKE_CURRENT_SOURCE_DIR}/cosc.c)
    set_target_properties(
        cosc-shared PROPERTIES
        OUTPUT_NAME cosc
        )
else()
    add_library(cosc-shared SHARED ${CMAKE_CURRENT_SOURCE_DIR}/cosc.c)
    set_target_properties(
        cosc-shared PROPERTIES
        OUTPUT_NAME cosc
        POSITION_INDEPENDENT_CODE TRUE
        )
endif()
cosc_apply_definitions(cosc-shared)
target_include_directories(cosc-shared PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(cosc-shared PRIVATE COSC_BUILD_SHARED)
target_compile_options(cosc-shared PUBLIC ${targets_compile_options})
target_link_options(cosc-shared PRIVATE ${targets_link_options})
if(NOT COSC_BUILD_SHARED)
    set_target_properties(cosc-shared PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

set_target_properties(
    cosc-static cosc-shared PROPERTIES
    C_VISIBILITY_PRESET hidden
    CXX_VISIBILITY_PRESET hidden
    )

#
# Examples.
#
#
# The examples use the writer, reader, dump functions, timetags and
# native 32/64-bit types, so they are only built when all are enabled.
set(examples_unsupported)
foreach(option COSC_NOWRITER COSC_NOREADER COSC_NODUMP COSC_NOSTDLIB
        COSC_NOTIMETAG COSC_NOINT64 COSC_NOFLOAT32 COSC_NOFLOAT64)
    if(${option})
        list(APPEND examples_unsupported ${option})
    endif()
endforeach()
if(EMSCRIPTEN)
    list(APPEND examples_unsupported EMSCRIPTEN)
endif()
if(NOT examples_unsupported)
    include(${CMAKE_CURRENT_SOURCE_DIR}/examples/examples.cmake)
elseif(COSC_BUILD_EXAMPLES)
    list(JOIN examples_unsupported ", " examples_unsupported)
    message(FATAL_ERROR "COSC_BUILD_EXAMPLES is not supported with: ${examples_unsupported}")
endif()

#
# Unit tests.
#
if(NOT EMSCRIPTEN)
    include(${CMAKE_CURRENT_SOURCE_DIR}/unit_tests/unit_tests.cmake)
elseif(COSC_BUILD_TESTS)
    message(FATAL_ERROR "COSC_BUILD_TESTS is not supported with: EMSCRIPTEN")
endif()

find_package(Doxygen)
if(DOXYGEN_FOUND)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)
    add_custom_target(
        docs
        ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Generating API documentation with Doxygen."
        )
else (DOXYGEN_FOUND)
    message(STATUS "No doxygen = no docs!")
endif (DOXYGEN_FOUND)
