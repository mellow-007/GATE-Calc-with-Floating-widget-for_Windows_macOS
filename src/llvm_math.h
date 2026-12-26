// Maths routines from LLVM libc (https://llvm.org), merged from many headers into one file.
// Apache License v2.0 with LLVM Exceptions: see llvm_math_LICENSE.txt
#pragma once
//===-- Shared log function -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_LOG_H
#define LLVM_LIBC_SHARED_MATH_LOG_H

//===-- Common defines for sharing LLVM libc with LLVM projects -*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_LIBC_COMMON_H
#define LLVM_LIBC_SHARED_LIBC_COMMON_H

// Use system errno by default in non-full builds.
#if !defined(LIBC_ERRNO_MODE) && !defined(LIBC_FULL_BUILD)
#define LIBC_ERRNO_MODE LIBC_ERRNO_MODE_SYSTEM_INLINE
#endif // !defined(LIBC_ERRNO_MODE) && !defined(LIBC_FULL_BUILD)

// Use system fenv functions in math implementations.
#ifndef LIBC_MATH_USE_SYSTEM_FENV
#define LIBC_MATH_USE_SYSTEM_FENV
#endif // LIBC_MATH_USE_SYSTEM_FENV

#ifndef LIBC_NAMESPACE
#define LIBC_NAMESPACE __llvm_libc
#endif // LIBC_NAMESPACE

#endif // LLVM_LIBC_SHARED_LIBC_COMMON_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Double-precision log function.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_LOG_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_LOG_H

//===-- Definition of macros from errno.h ---------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_ERRNO_MACROS_H
#define LLVM_LIBC_HDR_ERRNO_MACROS_H

#ifdef LIBC_FULL_BUILD

#ifdef __linux__
#include <linux/errno.h>

#include "include/llvm-libc-macros/error-number-macros.h"
#elif defined(__APPLE__)
#include <sys/errno.h>
#else // __APPLE__
#include "include/llvm-libc-macros/generic-error-number-macros.h"
#endif

#else // Overlay mode

#include <errno.h>

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_ERRNO_MACROS_H

//===-- Definition of macros from fenv.h ----------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_FENV_MACROS_H
#define LLVM_LIBC_HDR_FENV_MACROS_H

#ifdef LIBC_FULL_BUILD

#include "include/llvm-libc-macros/fenv-macros.h"

#else // Overlay mode

#include <fenv.h>

// In some environment, FE_ALL_EXCEPT is set to 0 and the remaining exceptions
// FE_* are missing.
#ifndef FE_DIVBYZERO
#define FE_DIVBYZERO 0
#endif // FE_DIVBYZERO

#ifndef FE_INEXACT
#define FE_INEXACT 0
#endif // FE_INEXACT

#ifndef FE_INVALID
#define FE_INVALID 0
#endif // FE_INVALID

#ifndef FE_OVERFLOW
#define FE_OVERFLOW 0
#endif // FE_OVERFLOW

#ifndef FE_UNDERFLOW
#define FE_UNDERFLOW 0
#endif // FE_UNDERFLOW

// Rounding mode macros might be missing.
#ifndef FE_DOWNWARD
#define FE_DOWNWARD 0x400
#endif // FE_DOWNWARD

#ifndef FE_TONEAREST
#define FE_TONEAREST 0
#endif // FE_TONEAREST

#ifndef FE_TOWARDZERO
#define FE_TOWARDZERO 0xC00
#endif // FE_TOWARDZERO

#ifndef FE_UPWARD
#define FE_UPWARD 0x800
#endif // FE_UPWARD

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_FENV_MACROS_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Floating-point environment manipulation functions.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_FENVIMPL_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_FENVIMPL_H

//===-- Definition of macros from math.h ----------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_MATH_MACROS_H
#define LLVM_LIBC_HDR_MATH_MACROS_H

#ifdef LIBC_FULL_BUILD

#include "include/llvm-libc-macros/math-macros.h"

#else // Overlay mode

// GCC will include CXX headers when __cplusplus is defined. This behavior
// can be suppressed by defining _GLIBCXX_INCLUDE_NEXT_C_HEADERS.
#if defined(__GNUC__) && !defined(__clang__)
#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS
#endif
#include <math.h>

// Some older math.h header does not have FP_INT_* constants yet.
#ifndef FP_INT_UPWARD
#define FP_INT_UPWARD 0
#endif // FP_INT_UPWARD

#ifndef FP_INT_DOWNWARD
#define FP_INT_DOWNWARD 1
#endif // FP_INT_DOWNWARD

#ifndef FP_INT_TOWARDZERO
#define FP_INT_TOWARDZERO 2
#endif // FP_INT_TOWARDZERO

#ifndef FP_INT_TONEARESTFROMZERO
#define FP_INT_TONEARESTFROMZERO 3
#endif // FP_INT_TONEARESTFROMZERO

#ifndef FP_INT_TONEAREST
#define FP_INT_TONEAREST 4
#endif // FP_INT_TONEAREST

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_MATH_MACROS_H

//===-- Definition of macros from fenv_t.h --------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_TYPES_FENV_T_H
#define LLVM_LIBC_HDR_TYPES_FENV_T_H

#ifdef LIBC_FULL_BUILD

#include "include/llvm-libc-types/fenv_t.h"

#else // Overlay mode

#include <fenv.h>

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_TYPES_FENV_T_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Self contained C++ type_traits.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_H

//===-- add_lvalue_reference type_traits ------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_LVALUE_REFERENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_LVALUE_REFERENCE_H

//===-- type_identity type_traits -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_TYPE_IDENTITY_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_TYPE_IDENTITY_H

//===-- Portable attributes -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
// This header file defines a set of macros for checking the presence of
// important compiler and platform features. Such macros can be used to
// produce portable code by parameterizing compilation based on the presence or
// lack of a given feature.

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_CONFIG_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_CONFIG_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Compile-time target architecture detection.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_ARCHITECTURES_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_ARCHITECTURES_H

#if defined(__AMDGPU__)
#define LIBC_TARGET_ARCH_IS_AMDGPU
#endif

#if defined(__SPIRV__)
#define LIBC_TARGET_ARCH_IS_SPIRV
#endif

#if defined(__NVPTX__)
#define LIBC_TARGET_ARCH_IS_NVPTX
#endif

#if defined(LIBC_TARGET_ARCH_IS_NVPTX) ||                                      \
    defined(LIBC_TARGET_ARCH_IS_AMDGPU) || defined(LIBC_TARGET_ARCH_IS_SPIRV)
#define LIBC_TARGET_ARCH_IS_GPU
#endif

#if defined(__CLR_VER) || defined(LIBC_TARGET_ARCH_IS_GPU)
#define LIBC_TARGET_ARCH_IS_VM
#endif

#if (defined(_M_IX86) || defined(__i386__)) && !defined(LIBC_TARGET_ARCH_IS_VM)
#define LIBC_TARGET_ARCH_IS_X86_32
#endif

#if (defined(_M_X64) || defined(__x86_64__)) && !defined(LIBC_TARGET_ARCH_IS_VM)
#define LIBC_TARGET_ARCH_IS_X86_64
#endif

#if defined(LIBC_TARGET_ARCH_IS_X86_32) || defined(LIBC_TARGET_ARCH_IS_X86_64)
#define LIBC_TARGET_ARCH_IS_X86
#endif

#if (defined(__arm__) || defined(_M_ARM))
#define LIBC_TARGET_ARCH_IS_ARM
#endif

#if defined(__wasm__)
#define LIBC_TARGET_ARCH_IS_WASM
#endif

#if defined(__aarch64__) || defined(__arm64__) || defined(_M_ARM64)
#define LIBC_TARGET_ARCH_IS_AARCH64
#endif

#if defined(LIBC_TARGET_ARCH_IS_AARCH64) || defined(LIBC_TARGET_ARCH_IS_ARM)
#define LIBC_TARGET_ARCH_IS_ANY_ARM
#endif

#if defined(__riscv) && (__riscv_xlen == 64)
#define LIBC_TARGET_ARCH_IS_RISCV64
#endif

#if defined(__riscv) && (__riscv_xlen == 32)
#define LIBC_TARGET_ARCH_IS_RISCV32
#endif

#if defined(LIBC_TARGET_ARCH_IS_RISCV64) || defined(LIBC_TARGET_ARCH_IS_RISCV32)
#define LIBC_TARGET_ARCH_IS_ANY_RISCV
#endif

#if defined(__hexagon__)
#define LIBC_TARGET_ARCH_IS_HEXAGON
#endif

#if defined(__powerpc64__) || defined(__PPC64__)
#define LIBC_TARGET_ARCH_IS_POWERPC64
#elif defined(__powerpc__) || defined(__PPC__) || defined(_ARCH_PPC)
#define LIBC_TARGET_ARCH_IS_POWERPC32
#endif // PowerPC

#if defined(LIBC_TARGET_ARCH_IS_POWERPC64) ||                                  \
    defined(LIBC_TARGET_ARCH_IS_POWERPC32)
#define LIBC_TARGET_ARCH_IS_ANY_POWERPC
#endif // LIBC_TARGET_ARCH_IS_ANY_POWERPC

#if defined(__loongarch__) && (__loongarch_grlen == 64)
#define LIBC_TARGET_ARCH_IS_LOONGARCH64
#elif defined(__loongarch__) && (__loongarch_grlen == 32)
#define LIBC_TARGET_ARCH_IS_LOONGARCH32
#endif // LoongArch

#if defined(LIBC_TARGET_ARCH_IS_LOONGARCH64) ||                                \
    defined(LIBC_TARGET_ARCH_IS_LOONGARCH32)
#define LIBC_TARGET_ARCH_IS_ANY_LOONGARCH
#endif // LIBC_TARGET_ARCH_IS_ANY_LOONGARCH

#if defined(__s390x__)
#define LIBC_TARGET_ARCH_IS_S390X
#endif // __s390x__

#if defined(__LFI__)
#define LIBC_TARGET_ARCH_IS_LFI
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_ARCHITECTURES_H

//===-- Compile time compiler detection -------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_COMPILER_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_COMPILER_H

// Example usage of compiler version checks
// #if defined(LIBC_COMPILER_CLANG_VER)
// #  if LIBC_COMPILER_CLANG_VER < 1500
// #    warning "Libc only supports Clang 15 and later"
// #  endif
// #elif defined(LIBC_COMPILER_GCC_VER)
// #  if LIBC_COMPILER_GCC_VER < 1500
// #    warning "Libc only supports GCC 15 and later"
// #  endif
// #elif defined(LIBC_COMPILER_MSC_VER)
// #  if LIBC_COMPILER_MSC_VER < 1930
// #    warning "Libc only supports Visual Studio 2022 RTW (17.0) and later"
// #  endif
// #endif

#if defined(__clang__)
#define LIBC_COMPILER_IS_CLANG
#define LIBC_COMPILER_CLANG_VER (__clang_major__ * 100 + __clang_minor__)
#endif

#if defined(__GNUC__) && !defined(__clang__)
#define LIBC_COMPILER_IS_GCC
#define LIBC_COMPILER_GCC_VER (__GNUC__ * 100 + __GNUC_MINOR__)
#endif

#if defined(_MSC_VER) && !defined(__clang__)
#define LIBC_COMPILER_IS_MSVC
// https://learn.microsoft.com/en-us/cpp/preprocessor/predefined-macros
#define LIBC_COMPILER_MSVC_VER (_MSC_VER)
#ifdef _M_X64
#define LIBC_COMPILER_IS_MSVC_X64
#elif defined(_M_IX86)
#define LIBC_COMPILER_IS_MSVC_X86
#endif
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_COMPILER_H


#ifdef LIBC_COMPILER_IS_MSVC
#include <intrin.h>
#endif // LIBC_COMPILER_IS_MSVC

// Workaround for compilers that do not support builtin detection.
// FIXME: This is only required for the GPU portion which should be moved.
#ifndef __has_builtin
#define __has_builtin(b) 0
#endif

#ifndef __has_warning
#define __has_warning(w) 0
#endif

// Compiler feature-detection.
// clang.llvm.org/docs/LanguageExtensions.html#has-feature-and-has-extension
#ifdef __has_feature
#define LIBC_HAS_FEATURE(f) __has_feature(f)
#else
#define LIBC_HAS_FEATURE(f) 0
#endif

#ifdef LIBC_COMPILER_IS_MSVC

// __builtin_trap replacement
#ifdef LIBC_TARGET_ARCH_IS_X86
#define __builtin_trap __ud2
#else // arm64
#define __builtin_trap() __break(1)
#endif

#define __builtin_expect(value, expectation) (value)
#define __builtin_unreachable() __assume(0)

#define __builtin_prefetch(X, Y, Z)

#define LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED 1
#define LIBC_HAS_BUILTIN_IS_ASSIGNABLE 1
#define LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE 1

#endif // LIBC_COMPILER_IS_MSVC

#ifdef __clang__
// Declare a LIBC_NAMESPACE with hidden visibility. `namespace
// LIBC_NAMESPACE_DECL {` should be used around all declarations and definitions
// for libc internals as opposed to just `namespace LIBC_NAMESPACE {`. This
// ensures that all declarations within this namespace have hidden
// visibility, which optimizes codegen for uses of symbols defined in other
// translation units in ways that can be necessary for correctness by avoiding
// dynamic relocations. This does not affect the public C symbols which are
// controlled independently via `LLVM_LIBC_FUNCTION_ATTR`.
#define LIBC_NAMESPACE_DECL [[gnu::visibility("hidden")]] LIBC_NAMESPACE
#else
// TODO(#98548): GCC emits a warning when using the visibility attribute which
// needs to be diagnosed and addressed.
#define LIBC_NAMESPACE_DECL LIBC_NAMESPACE
#endif

// IMPORTANT (USE WITH CAUTION): This macro is intended to be used at the top of
// the file and set to 1. It alters the signatures of some functions to have
// constexpr qualifier and forces the use of constexpr-compatible
// implementation, which might be a completely different code path or
// instructions. Some of these functions exploit platform-specific non-constexpr
// implementations to achieve certain goals, thus it is disabled by default.
#ifndef LIBC_ENABLE_CONSTEXPR
#define LIBC_ENABLE_CONSTEXPR 0
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_CONFIG_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// type_identity
template <typename T> struct type_identity {
  using type = T;
};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_TYPE_IDENTITY_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// add_lvalue_reference
namespace detail {
template <class T> // Note that `cv void&` is a substitution failure
auto try_add_lvalue_reference(int) -> cpp::type_identity<T &>;
template <class T> // Handle T = cv void case
auto try_add_lvalue_reference(...) -> cpp::type_identity<T>;
} // namespace detail
template <class T>
struct add_lvalue_reference : decltype(detail::try_add_lvalue_reference<T>(0)) {
};
template <class T>
using add_lvalue_reference_t = typename add_lvalue_reference<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_LVALUE_REFERENCE_H

//===-- add_pointer type_traits ---------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_POINTER_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_POINTER_H

//===-- remove_reference type_traits ----------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_REFERENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// remove_reference
template <class T> struct remove_reference : cpp::type_identity<T> {};
template <class T> struct remove_reference<T &> : cpp::type_identity<T> {};
template <class T> struct remove_reference<T &&> : cpp::type_identity<T> {};
template <class T>
using remove_reference_t = typename remove_reference<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// add_pointer
namespace detail {
template <class T>
auto try_add_pointer(int) -> cpp::type_identity<cpp::remove_reference_t<T> *>;
template <class T> auto try_add_pointer(...) -> cpp::type_identity<T>;
} // namespace detail
template <class T>
struct add_pointer : decltype(detail::try_add_pointer<T>(0)) {};
template <class T> using add_pointer_t = typename add_pointer<T>::type;
} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_POINTER_H

//===-- add_rvalue_reference type_traits ------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_RVALUE_REFERENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_RVALUE_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// add_rvalue_reference
namespace detail {
template <class T>
auto try_add_rvalue_reference(int) -> cpp::type_identity<T &&>;
template <class T> auto try_add_rvalue_reference(...) -> cpp::type_identity<T>;
} // namespace detail
template <class T>
struct add_rvalue_reference : decltype(detail::try_add_rvalue_reference<T>(0)) {
};
template <class T>
using add_rvalue_reference_t = typename add_rvalue_reference<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ADD_RVALUE_REFERENCE_H

//===-- aligned_storage type_traits    --------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ALIGNED_STORAGE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ALIGNED_STORAGE_H

#include <stddef.h> // size_t

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

template <size_t Len, size_t Align> struct aligned_storage {
  struct type {
    alignas(Align) unsigned char data[Len];
  };
};

template <size_t Len, size_t Align>
using aligned_storage_t = typename aligned_storage<Len, Align>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ALIGNED_STORAGE_H

//===-- bool_constant type_traits -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_BOOL_CONSTANT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_BOOL_CONSTANT_H

//===-- integral_constant type_traits ---------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INTEGRAL_CONSTANT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INTEGRAL_CONSTANT_H

//===-- Portable attributes -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
// This header file defines macros for declaring attributes for functions,
// types, and variables.
//
// These macros are used within llvm-libc and allow the compiler to optimize,
// where applicable, certain function calls.
//
// Most macros here are exposing GCC or Clang features, and are stubbed out for
// other compilers.

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_ATTRIBUTES_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_ATTRIBUTES_H


#ifndef __has_attribute
#define __has_attribute(x) 0
#endif

#ifndef __has_cpp_attribute
#define __has_cpp_attribute(x) 0
#endif

#define LIBC_INLINE inline
#define LIBC_INLINE_VAR inline
#define LIBC_UNUSED [[maybe_unused]]

#if defined(LIBC_TARGET_ARCH_IS_AARCH64) && defined(__linux__)
#define LIBC_VECTOR_PCS __attribute__((aarch64_vector_pcs))
#else
#define LIBC_VECTOR_PCS
#endif

#if __has_attribute(always_inline)
#define LIBC_ALWAYS_INLINE LIBC_INLINE __attribute__((always_inline))
#elif defined(LIBC_COMPILER_IS_MSVC) || defined(_MSC_VER)
#define LIBC_ALWAYS_INLINE __forceinline
#else
#define LIBC_ALWAYS_INLINE LIBC_INLINE
#endif // __has_attribute(always_inline)

#if __has_attribute(noinline)
#define LIBC_NOINLINE __attribute__((noinline))
#elif defined(LIBC_COMPILER_IS_MSVC) || defined(_MSC_VER)
#define LIBC_NOINLINE __declspec(noinline)
#else
#define LIBC_NOINLINE
#endif // __has_attribute(noinline)

#if __has_attribute(cold)
#define LIBC_COLD __attribute__((cold))
#else
#define LIBC_COLD
#endif // __has_attribute(cold)

#if __has_attribute(flatten)
#define LIBC_FLATTEN __attribute__((flatten))
#else
#define LIBC_FLATTEN
#endif // __has_attribute(flatten)

#if __has_attribute(may_alias)
#define LIBC_MAY_ALIAS __attribute__((may_alias))
#else
#define LIBC_MAY_ALIAS
#endif // __has_attribute(may_alias)

#ifndef LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#if (defined(LIBC_COMPILER_IS_GCC) && (LIBC_COMPILER_GCC_VER >= 900)) ||       \
    (defined(LIBC_COMPILER_IS_CLANG) && LIBC_COMPILER_CLANG_VER >= 900)
#define LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED 1
#else
#define LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED                                 \
  (__has_builtin(__builtin_is_constant_evaluated))
#endif // (defined(LIBC_COMPILER_IS_GCC) && (LIBC_COMPILER_GCC_VER >= 900)) ||
       // (defined(LIBC_COMPILER_IS_CLANG) && LIBC_COMPILER_CLANG
#endif // LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED

#ifndef LIBC_HAS_BUILTIN_BIT_CAST
#if __has_builtin(__builtin_bit_cast) || defined(LIBC_COMPILER_IS_MSVC)
#define LIBC_HAS_BUILTIN_BIT_CAST 1
#else
#define LIBC_HAS_BUILTIN_BIT_CAST 0
#endif // has_builtin(__builtin_bit_cast)
#endif // LIBC_HAS_BUILTIN_BIT_CAST

#if LIBC_HAS_BUILTIN_BIT_CAST
#define LIBC_BIT_CAST_CONSTEXPR constexpr
#define LIBC_BIT_CAST_CONSTEXPR_VAR constexpr
#else
#define LIBC_BIT_CAST_CONSTEXPR
#define LIBC_BIT_CAST_CONSTEXPR_VAR const
#endif // LIBC_HAS_BUILTIN_BIT_CAST

#ifndef LIBC_HAS_CONSTANT_EVALUATION
#define LIBC_HAS_CONSTANT_EVALUATION                                           \
  (LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED && LIBC_HAS_BUILTIN_BIT_CAST)
#endif // LIBC_HAS_CONSTANT_EVALUATION

#if LIBC_HAS_CONSTANT_EVALUATION
#define LIBC_CONSTEXPR_DEFAULT constexpr
#define LIBC_CONSTEXPR_VAR_DEFAULT constexpr
#else
#define LIBC_CONSTEXPR_DEFAULT
#define LIBC_CONSTEXPR_VAR_DEFAULT const
#endif // LIBC_HAS_CONSTANT_EVALUATION

// TODO: Remove the macro once Clang/LLVM bump their minimum compilers' version.
// The reason for indirection is GCC is known to fail with constexpr qualified
// functions that doesn't produce constant expression.
// Also, there are some circular dependency in the generic functions without
// __builtin_func for the following functions:
//   fputil::fma
//   fputil::sqrt
#if LIBC_ENABLE_CONSTEXPR && LIBC_HAS_CONSTANT_EVALUATION
#define LIBC_USE_CONSTEXPR
#define LIBC_CONSTEXPR constexpr
#define LIBC_CONSTEXPR_VAR constexpr
#else
#define LIBC_CONSTEXPR
#define LIBC_CONSTEXPR_VAR const
#endif // LIBC_USE_CONSTEXPR

#ifndef LIBC_HAS_BUILTIN_IS_ASSIGNABLE
#if (__has_builtin(__is_assignable) ||                                         \
     (defined(LIBC_COMPILER_IS_GCC) && (LIBC_COMPILER_GCC_VER >= 800)))
#define LIBC_HAS_BUILTIN_IS_ASSIGNABLE 1
#else
#define LIBC_HAS_BUILTIN_IS_ASSIGNABLE 0
#endif
#endif // LIBC_HAS_BUILTIN_IS_ASSIGNABLE

#ifndef LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE
#if (__has_builtin(__is_constructible) ||                                      \
     (defined(LIBC_COMPILER_IS_GCC) && (LIBC_COMPILER_GCC_VER >= 800)))
#define LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE 1
#else
#define LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE 0
#endif
#endif // LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE

// Uses the platform specific specialization
#define LIBC_THREAD_MODE_PLATFORM 0

// Mutex guards nothing, used in single-threaded implementations
#define LIBC_THREAD_MODE_SINGLE 1

// Vendor provides implementation
#define LIBC_THREAD_MODE_EXTERNAL 2

// libcxx doesn't define LIBC_THREAD_MODE, unless that is passed in the command
// line in the CMake invocation. This defaults to the original implementation
// (before changes in https://github.com/llvm/llvm-project/pull/145358)
#ifndef LIBC_THREAD_MODE
#define LIBC_THREAD_MODE LIBC_THREAD_MODE_PLATFORM
#endif // LIBC_THREAD_MODE

#if LIBC_THREAD_MODE != LIBC_THREAD_MODE_PLATFORM &&                           \
    LIBC_THREAD_MODE != LIBC_THREAD_MODE_SINGLE &&                             \
    LIBC_THREAD_MODE != LIBC_THREAD_MODE_EXTERNAL
#error LIBC_THREAD_MODE must be one of the following values: \
LIBC_THREAD_MODE_PLATFORM, \
LIBC_THREAD_MODE_SINGLE, \
LIBC_THREAD_MODE_EXTERNAL.
#endif

#if LIBC_THREAD_MODE == LIBC_THREAD_MODE_SINGLE
#define LIBC_THREAD_LOCAL
#else
#define LIBC_THREAD_LOCAL thread_local
#endif

#if __cplusplus >= 202002L
#define LIBC_CONSTINIT constinit
#elif __has_attribute(__require_constant_initialization__)
#define LIBC_CONSTINIT __attribute__((__require_constant_initialization__))
#else
#define LIBC_CONSTINIT
#endif

#if defined(__clang__) && __has_attribute(preferred_type)
#define LIBC_PREFERED_TYPE(TYPE) [[clang::preferred_type(TYPE)]]
#else
#define LIBC_PREFERED_TYPE(TYPE)
#endif

#if __has_cpp_attribute(no_unique_address)
#define LIBC_NO_UNIQUE_ADDRESS [[no_unique_address]]
#else
#define LIBC_NO_UNIQUE_ADDRESS
#endif

#if __has_cpp_attribute(clang::lifetimebound)
#define LIBC_LIFETIMEBOUND [[clang::lifetimebound]]
#else
#define LIBC_LIFETIMEBOUND
#endif

// Clang 11-19 have false positives for gsl::Owner/gsl::Pointer types (e.g.
// returning a gsl::Pointer copied out of a local owner of pointers), so only
// enable these annotations on Clang 20 and later.
#if defined(__clang__) && __clang_major__ >= 20 &&                             \
    __has_cpp_attribute(gsl::Owner)
#define LIBC_GSL_OWNER [[gsl::Owner]]
#else
#define LIBC_GSL_OWNER
#endif

#if defined(__clang__) && __clang_major__ >= 20 &&                             \
    __has_cpp_attribute(gsl::Pointer)
#define LIBC_GSL_POINTER [[gsl::Pointer]]
#else
#define LIBC_GSL_POINTER
#endif

#if __has_attribute(trivial_abi)
#define LIBC_TRIVIAL_ABI [[clang::trivial_abi]]
#else
#define LIBC_TRIVIAL_ABI
#endif

#if __has_attribute(ext_vector_type) &&                                        \
    LIBC_HAS_FEATURE(ext_vector_type_boolean)
#define LIBC_HAS_VECTOR_TYPE 1
#else
#define LIBC_HAS_VECTOR_TYPE 0
#endif

// Disable regular and hardware-supported ASan for functions that may
// intentionally make out-of-bounds access. Disable TSan as well, as it detects
// out-of-bounds accesses to heap memory. Disable MSan on Clang, as over-reads
// past the end of an object may load uninitialized bytes (GCC does not support
// MSan and rejects "memory" under -Werror=attributes).
// Embeds LIBC_INLINE so it cannot be combined with LIBC_ALWAYS_INLINE: both
// Clang and GCC let always_inline override sanitizer-attribute compatibility
// checks, force-inlining the callee into sanitized callers and stripping
// no_sanitize. Avoid calling these via [[clang::always_inline]] or from
// LIBC_FLATTEN callers for the same reason.
#if __has_attribute(no_sanitize)
#ifdef LIBC_COMPILER_IS_CLANG
#define LIBC_INLINE_NO_SANITIZE_OOB_ACCESS                                     \
  LIBC_INLINE                                                                  \
  __attribute__((no_sanitize("address", "hwaddress", "thread", "memory")))
#else
#define LIBC_INLINE_NO_SANITIZE_OOB_ACCESS                                     \
  LIBC_INLINE __attribute__((no_sanitize("address", "hwaddress", "thread")))
#endif // LIBC_COMPILER_IS_CLANG
#else
#define LIBC_INLINE_NO_SANITIZE_OOB_ACCESS LIBC_INLINE
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_ATTRIBUTES_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// integral_constant
template <typename T, T v> struct integral_constant {
  using value_type = T;
  LIBC_INLINE_VAR static constexpr T value = v;
};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INTEGRAL_CONSTANT_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// bool_constant
template <bool V> using bool_constant = cpp::integral_constant<bool, V>;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_BOOL_CONSTANT_H

//===-- conditional type_traits ---------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_CONDITIONAL_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_CONDITIONAL_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// conditional
template <bool B, typename T, typename F>
struct conditional : type_identity<T> {};
template <typename T, typename F>
struct conditional<false, T, F> : type_identity<F> {};
template <bool B, typename T, typename F>
using conditional_t = typename conditional<B, T, F>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_CONDITIONAL_H

//===-- decay type_traits ---------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_DECAY_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_DECAY_H


//===-- is_array type_traits ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ARRAY_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ARRAY_H

//===-- false_type type_traits ----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_FALSE_TYPE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_FALSE_TYPE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// false_type
using false_type = cpp::bool_constant<false>;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_FALSE_TYPE_H

//===-- true_type type_traits -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_TRUE_TYPE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_TRUE_TYPE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// true_type
using true_type = cpp::bool_constant<true>;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_TRUE_TYPE_H


#include <stddef.h> // For size_t

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_array
template <class T> struct is_array : false_type {};
template <class T> struct is_array<T[]> : true_type {};
template <class T, size_t N> struct is_array<T[N]> : true_type {};
template <class T>
LIBC_INLINE_VAR constexpr bool is_array_v = is_array<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ARRAY_H

//===-- is_function type_traits ---------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FUNCTION_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FUNCTION_H

//===-- is_const type_traits ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONST_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONST_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_const
template <class T> struct is_const : cpp::false_type {};
template <class T> struct is_const<const T> : cpp::true_type {};
template <class T>
LIBC_INLINE_VAR constexpr bool is_const_v = is_const<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONST_H

//===-- is_reference type_traits --------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_REFERENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_reference
#if __has_builtin(__is_reference)
template <typename T> struct is_reference : bool_constant<__is_reference(T)> {};
#else
template <typename T> struct is_reference : public false_type {};
template <typename T> struct is_reference<T &> : public true_type {};
template <typename T> struct is_reference<T &&> : public true_type {};
#endif
template <class T>
LIBC_INLINE_VAR constexpr bool is_reference_v = is_reference<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_function
#if __has_builtin(__is_function)
template <typename T>
struct is_function : integral_constant<bool, __is_function(T)> {};
#else
template <typename T>
struct is_function
    : public bool_constant<!(is_reference_v<T> || is_const_v<const T>)> {};
#endif
template <class T>
LIBC_INLINE_VAR constexpr bool is_function_v = is_function<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FUNCTION_H

//===-- remove_cv type_traits -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_CV_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_CV_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// remove_cv
template <class T> struct remove_cv : cpp::type_identity<T> {};
template <class T> struct remove_cv<const T> : cpp::type_identity<T> {};
template <class T> struct remove_cv<volatile T> : cpp::type_identity<T> {};
template <class T>
struct remove_cv<const volatile T> : cpp::type_identity<T> {};
template <class T> using remove_cv_t = typename remove_cv<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_CV_H

//===-- remove_extent type_traits -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_EXTENT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_EXTENT_H

#include "stddef.h" // size_t

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// remove_extent
template <class T> struct remove_extent : cpp::type_identity<T> {};
template <class T> struct remove_extent<T[]> : cpp::type_identity<T> {};
template <class T, size_t N>
struct remove_extent<T[N]> : cpp::type_identity<T> {};
template <class T> using remove_extent_t = typename remove_extent<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_EXTENT_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// decay
template <class T> class decay {
  using U = cpp::remove_reference_t<T>;

public:
  using type = conditional_t<
      cpp::is_array_v<U>, cpp::add_pointer_t<cpp::remove_extent_t<U>>,
      cpp::conditional_t<cpp::is_function_v<U>, cpp::add_pointer_t<U>,
                         cpp::remove_cv_t<U>>>;
};
template <class T> using decay_t = typename decay<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_DECAY_H

//===-- enable_if type_traits -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ENABLE_IF_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ENABLE_IF_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// enable_if
template <bool B, typename T = void> struct enable_if;
template <typename T> struct enable_if<true, T> : type_identity<T> {};
template <bool B, typename T = void>
using enable_if_t = typename enable_if<B, T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ENABLE_IF_H

//===-- has_unique_object_representations type_traits ------------*- C++-*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_HAS_UNIQUE_OBJECT_REPRESENTATIONS_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_HAS_UNIQUE_OBJECT_REPRESENTATIONS_H

//===-- remove_all_extents type_traits --------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_ALL_EXTENTS_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_ALL_EXTENTS_H


#include <stddef.h> // size_t

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// remove_all_extents
#if __has_builtin(__remove_all_extents)
template <typename T> using remove_all_extents_t = __remove_all_extents(T);
template <typename T>
struct remove_all_extents : cpp::type_identity<remove_all_extents_t<T>> {};
#else
template <typename T> struct remove_all_extents {
  using type = T;
};
template <typename T> struct remove_all_extents<T[]> {
  using type = typename remove_all_extents<T>::type;
};
template <typename T, size_t _Np> struct remove_all_extents<T[_Np]> {
  using type = typename remove_all_extents<T>::type;
};
template <typename T>
using remove_all_extents_t = typename remove_all_extents<T>::type;
#endif

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_ALL_EXTENTS_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

template <class T>
struct has_unique_object_representations
    : public integral_constant<bool, __has_unique_object_representations(
                                         remove_all_extents_t<T>)> {};

template <class T>
LIBC_INLINE_VAR constexpr bool has_unique_object_representations_v =
    has_unique_object_representations<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_HAS_UNIQUE_OBJECT_REPRESENTATIONS_H

//===-- invoke type_traits --------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INVOKE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INVOKE_H

//===-- convenient static_assert(false) helper ------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ALWAYS_FALSE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ALWAYS_FALSE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// This is technically not part of the standard but it come often enough that
// it's convenient to have around.
//
// https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p2593r0.html#valid-workaround
//
// This will be fixed in C++23 according to [CWG
// 2518](https://cplusplus.github.io/CWG/issues/2518.html).

// Usage `static_assert(cpp::always_false<T>, "error message");`
template <typename...> LIBC_INLINE_VAR constexpr bool always_false = false;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_ALWAYS_FALSE_H

//===-- is_base_of type_traits ----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_BASE_OF_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_BASE_OF_H

//===-- is_class type_traits ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CLASS_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CLASS_H

//===-- is_union type_traits ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_UNION_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_UNION_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_union
template <class T> struct is_union : bool_constant<__is_union(T)> {};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_union_v = is_union<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_UNION_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_class
namespace detail {
template <class T> cpp::bool_constant<!cpp::is_union_v<T>> test(int T::*);
template <class> cpp::false_type test(...);
} // namespace detail
template <class T> struct is_class : decltype(detail::test<T>(nullptr)) {};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_class_v = is_class<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CLASS_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_base_of
namespace detail {
template <typename B> cpp::true_type __test_ptr_conv(const volatile B *);
template <typename> cpp::false_type __test_ptr_conv(const volatile void *);

template <typename B, typename D>
auto is_base_of(int) -> decltype(__test_ptr_conv<B>(static_cast<D *>(nullptr)));

template <typename, typename>
auto is_base_of(...) -> cpp::true_type; // private or ambiguous base

} // namespace detail

template <typename Base, typename Derived>
struct is_base_of
    : cpp::bool_constant<
          cpp::is_class_v<Base> &&
          cpp::is_class_v<Derived> &&decltype(detail::is_base_of<Base, Derived>(
              0))::value> {};
template <typename Base, typename Derived>
LIBC_INLINE_VAR constexpr bool is_base_of_v = is_base_of<Base, Derived>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_BASE_OF_H

//===-- is_pointer type_traits ----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_POINTER_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_POINTER_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_pointer
template <typename T> struct is_pointer : cpp::false_type {};
template <typename T> struct is_pointer<T *> : cpp::true_type {};
template <typename T> struct is_pointer<T *const> : cpp::true_type {};
template <typename T> struct is_pointer<T *volatile> : cpp::true_type {};
template <typename T> struct is_pointer<T *const volatile> : cpp::true_type {};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_pointer_v = is_pointer<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_POINTER_H

//===-- is_same type_traits -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SAME_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SAME_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_same
template <typename T, typename U> struct is_same : cpp::false_type {};
template <typename T> struct is_same<T, T> : cpp::true_type {};
template <typename T, typename U>
LIBC_INLINE_VAR constexpr bool is_same_v = is_same<T, U>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SAME_H

//===-- forward utility -----------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_FORWARD_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_FORWARD_H

//===-- is_lvalue_reference type_traits -------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_LVALUE_REFERENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_LVALUE_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_lvalue_reference
#if __has_builtin(__is_lvalue_reference)
template <typename T>
struct is_lvalue_reference : bool_constant<__is_lvalue_reference(T)> {};
#else
template <typename T> struct is_lvalue_reference : public false_type {};
template <typename T> struct is_lvalue_reference<T &> : public true_type {};
#endif
template <class T>
LIBC_INLINE_VAR constexpr bool is_lvalue_reference_v =
    is_lvalue_reference<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_LVALUE_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// forward
template <typename T>
LIBC_INLINE constexpr T &&
forward(remove_reference_t<T> &value LIBC_LIFETIMEBOUND) {
  return static_cast<T &&>(value);
}

template <typename T>
LIBC_INLINE constexpr T &&
forward(remove_reference_t<T> &&value LIBC_LIFETIMEBOUND) {
  static_assert(!is_lvalue_reference_v<T>,
                "cannot forward an rvalue as an lvalue");
  return static_cast<T &&>(value);
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_FORWARD_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

namespace detail {

// Catch all function and functor types.
template <class FunctionPtrType> struct invoke_dispatcher {
  template <class T, class... Args,
            typename = cpp::enable_if_t<
                cpp::is_same_v<cpp::decay_t<T>, FunctionPtrType>>>
  LIBC_INLINE static decltype(auto) call(T &&fun, Args &&...args) {
    return cpp::forward<T>(fun)(cpp::forward<Args>(args)...);
  }
};

// Catch pointer to member function types.
template <class Class, class FunctionReturnType>
struct invoke_dispatcher<FunctionReturnType Class::*> {
  using FunctionPtrType = FunctionReturnType Class::*;

  template <class T, class... Args, class DecayT = cpp::decay_t<T>>
  LIBC_INLINE static decltype(auto) call(FunctionPtrType fun, T &&t1,
                                         Args &&...args) {
    if constexpr (cpp::is_base_of_v<Class, DecayT>) {
      // T is a (possibly cv ref) type.
      return (cpp::forward<T>(t1).*fun)(cpp::forward<Args>(args)...);
    } else if constexpr (cpp::is_pointer_v<T>) {
      // T is a pointer type.
      return (*cpp::forward<T>(t1).*fun)(cpp::forward<Args>(args)...);
    } else {
      static_assert(cpp::always_false<T>);
    }
  }
};

} // namespace detail
template <class Function, class... Args>
decltype(auto) invoke(Function &&fun, Args &&...args) {
  return detail::invoke_dispatcher<cpp::decay_t<Function>>::call(
      cpp::forward<Function>(fun), cpp::forward<Args>(args)...);
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INVOKE_H

//===-- invoke_result type_traits -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INVOKE_RESULT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INVOKE_RESULT_H

//===-- declval utility -----------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_DECLVAL_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_DECLVAL_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// declval
template <typename T> cpp::add_rvalue_reference_t<T> declval() {
  static_assert(cpp::always_false<T>,
                "declval not allowed in an evaluated context");
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_DECLVAL_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

template <class F, class... Args>
struct invoke_result : cpp::type_identity<decltype(cpp::invoke(
                           cpp::declval<F>(), cpp::declval<Args>()...))> {};

template <class F, class... Args>
using invoke_result_t = typename invoke_result<F, Args...>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_INVOKE_RESULT_H

//===-- is_arithmetic type_traits -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ARITHMETIC_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ARITHMETIC_H

//===-- is_floating_point type_traits ---------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FLOATING_POINT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FLOATING_POINT_H

//===-- Types support -------------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
// Types detection and support.

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_TYPES_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_TYPES_H

//===-- Definition of macros from math.h ----------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_FLOAT_MACROS_H
#define LLVM_LIBC_HDR_FLOAT_MACROS_H

#ifdef LIBC_FULL_BUILD

//===-- Definition of macros from float.h ---------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_MACROS_FLOAT_MACROS_H
#define LLVM_LIBC_MACROS_FLOAT_MACROS_H

// __has_builtin is a Clang extension; GCC < 10 doesn't define it, which
// turns a bare `#if __has_builtin(...)` into a preprocessor syntax error.
#ifndef __has_builtin
#define __has_builtin(x) 0
#endif

#ifndef FLT_RADIX
#define FLT_RADIX __FLT_RADIX__
#endif // FLT_RADIX

#ifndef FLT_EVAL_METHOD
#define FLT_EVAL_METHOD __FLT_EVAL_METHOD__
#endif // FLT_EVAL_METHOD

#ifndef FLT_ROUNDS
#if __has_builtin(__builtin_flt_rounds)
#define FLT_ROUNDS __builtin_flt_rounds()
#else
#define FLT_ROUNDS 1
#endif
#endif // FLT_ROUNDS

#ifndef FLT_DECIMAL_DIG
#define FLT_DECIMAL_DIG __FLT_DECIMAL_DIG__
#endif // FLT_DECIMAL_DIG

#ifndef DBL_DECIMAL_DIG
#define DBL_DECIMAL_DIG __DBL_DECIMAL_DIG__
#endif // DBL_DECIMAL_DIG

#ifndef LDBL_DECIMAL_DIG
#define LDBL_DECIMAL_DIG __LDBL_DECIMAL_DIG__
#endif // LDBL_DECIMAL_DIG

#ifndef DECIMAL_DIG
#define DECIMAL_DIG __DECIMAL_DIG__
#endif // DECIMAL_DIG

#ifndef FLT_DIG
#define FLT_DIG __FLT_DIG__
#endif // FLT_DIG

#ifndef DBL_DIG
#define DBL_DIG __DBL_DIG__
#endif // DBL_DIG

#ifndef LDBL_DIG
#define LDBL_DIG __LDBL_DIG__
#endif // LDBL_DIG

#ifndef FLT_MANT_DIG
#define FLT_MANT_DIG __FLT_MANT_DIG__
#endif // FLT_MANT_DIG

#ifndef DBL_MANT_DIG
#define DBL_MANT_DIG __DBL_MANT_DIG__
#endif // DBL_MANT_DIG

#ifndef LDBL_MANT_DIG
#define LDBL_MANT_DIG __LDBL_MANT_DIG__
#endif // LDBL_MANT_DIG

#ifndef FLT_MIN
#define FLT_MIN __FLT_MIN__
#endif // FLT_MIN

#ifndef DBL_MIN
#define DBL_MIN __DBL_MIN__
#endif // DBL_MIN

#ifndef LDBL_MIN
#define LDBL_MIN __LDBL_MIN__
#endif // LDBL_MIN

#ifndef FLT_MAX
#define FLT_MAX __FLT_MAX__
#endif // FLT_MAX

#ifndef DBL_MAX
#define DBL_MAX __DBL_MAX__
#endif // DBL_MAX

#ifndef LDBL_MAX
#define LDBL_MAX __LDBL_MAX__
#endif // LDBL_MAX

#ifndef FLT_TRUE_MIN
#define FLT_TRUE_MIN __FLT_DENORM_MIN__
#endif // FLT_TRUE_MIN

#ifndef DBL_TRUE_MIN
#define DBL_TRUE_MIN __DBL_DENORM_MIN__
#endif // DBL_TRUE_MIN

#ifndef LDBL_TRUE_MIN
#define LDBL_TRUE_MIN __LDBL_DENORM_MIN__
#endif // LDBL_TRUE_MIN

#ifndef FLT_EPSILON
#define FLT_EPSILON __FLT_EPSILON__
#endif // FLT_EPSILON

#ifndef DBL_EPSILON
#define DBL_EPSILON __DBL_EPSILON__
#endif // DBL_EPSILON

#ifndef LDBL_EPSILON
#define LDBL_EPSILON __LDBL_EPSILON__
#endif // LDBL_EPSILON

#ifndef FLT_MIN_EXP
#define FLT_MIN_EXP __FLT_MIN_EXP__
#endif // FLT_MIN_EXP

#ifndef DBL_MIN_EXP
#define DBL_MIN_EXP __DBL_MIN_EXP__
#endif // DBL_MIN_EXP

#ifndef LDBL_MIN_EXP
#define LDBL_MIN_EXP __LDBL_MIN_EXP__
#endif // LDBL_MIN_EXP

#ifndef FLT_MIN_10_EXP
#define FLT_MIN_10_EXP __FLT_MIN_10_EXP__
#endif // FLT_MIN_10_EXP

#ifndef DBL_MIN_10_EXP
#define DBL_MIN_10_EXP __DBL_MIN_10_EXP__
#endif // DBL_MIN_10_EXP

#ifndef LDBL_MIN_10_EXP
#define LDBL_MIN_10_EXP __LDBL_MIN_10_EXP__
#endif // LDBL_MIN_10_EXP

#ifndef FLT_MAX_EXP
#define FLT_MAX_EXP __FLT_MAX_EXP__
#endif // FLT_MAX_EXP

#ifndef DBL_MAX_EXP
#define DBL_MAX_EXP __DBL_MAX_EXP__
#endif // DBL_MAX_EXP

#ifndef LDBL_MAX_EXP
#define LDBL_MAX_EXP __LDBL_MAX_EXP__
#endif // LDBL_MAX_EXP

#ifndef FLT_MAX_10_EXP
#define FLT_MAX_10_EXP __FLT_MAX_10_EXP__
#endif // FLT_MAX_10_EXP

#ifndef DBL_MAX_10_EXP
#define DBL_MAX_10_EXP __DBL_MAX_10_EXP__
#endif // DBL_MAX_10_EXP

#ifndef LDBL_MAX_10_EXP
#define LDBL_MAX_10_EXP __LDBL_MAX_10_EXP__
#endif // LDBL_MAX_10_EXP

#ifndef FLT_HAS_SUBNORM
#define FLT_HAS_SUBNORM __FLT_HAS_DENORM__
#endif // FLT_HAS_SUBNORM

#ifndef DBL_HAS_SUBNORM
#define DBL_HAS_SUBNORM __DBL_HAS_DENORM__
#endif // DBL_HAS_SUBNORM

#ifndef LDBL_HAS_SUBNORM
#define LDBL_HAS_SUBNORM __LDBL_HAS_DENORM__
#endif // LDBL_HAS_SUBNORM

// TODO: Add FLT16 and FLT128 constants.

#endif // LLVM_LIBC_MACROS_FLOAT_MACROS_H


#else // Overlay mode

#include <float.h>

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_FLOAT_MACROS_H

//===-- stdint.h ----------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_STDINT_PROXY_H
#define LLVM_LIBC_HDR_STDINT_PROXY_H

// This target is to make sure we have correct build order in full build mode,
// that is `libc.include.stdint` is added to the dependency of all targets
// that use <stdint.h> header.

#include <stdint.h>

#endif // LLVM_LIBC_HDR_STDINT_PROXY_H

//===-- Detection of _Float16 compiler builtin type -----------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_MACROS_FLOAT16_MACROS_H
#define LLVM_LIBC_MACROS_FLOAT16_MACROS_H

//===-- Definition of float128 type ---------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_TYPES_FLOAT128_H
#define LLVM_LIBC_TYPES_FLOAT128_H


// Currently, C23 `_Float128` type is only defined as a built-in type in GCC 7
// or later, and only for C.  For C++, or for clang, `__float128` is defined
// instead, and only on x86-64 targets.
//
// TODO: Update C23 `_Float128` type detection again when clang supports it.
//   https://github.com/llvm/llvm-project/issues/80195
#if defined(__STDC_IEC_60559_BFP__) && !defined(__clang__) &&                  \
    !defined(__cplusplus)
#define LIBC_TYPES_HAS_NATIVE_FLOAT128
typedef _Float128 float128;
#elif defined(__FLOAT128__) || defined(__SIZEOF_FLOAT128__)
// Use __float128 type.  gcc and clang sometime use __SIZEOF_FLOAT128__ to
// notify the availability of __float128.
// clang also uses __FLOAT128__ macro to notify the availability of __float128
// type: https://reviews.llvm.org/D15120
// Disable on x86_64 Clang version less than 18.1 due to issue passing
// __float128 via varargs prior to
// https://github.com/llvm/llvm-project/pull/75156.
#if !(defined(__clang__) &&                                                    \
      (__clang_major__ * 100 + __clang_minor__ < 1801) && defined(__x86_64__))
#define LIBC_TYPES_HAS_NATIVE_FLOAT128
typedef __float128 float128;
#endif // !(Clang < 18.1 on x86_64)
#elif (LDBL_MANT_DIG == 113)
#define LIBC_TYPES_HAS_NATIVE_FLOAT128
typedef long double float128;
#endif

#endif // LLVM_LIBC_TYPES_FLOAT128_H


// LIBC_TYPES_HAS_FLOAT16 is defined only when the compiler provides a usable
// native _Float16: GCC 13+ or Clang 12+ (Clang 20+ on RISC-V), and not on
// targets where _Float16 is missing or has ABI problems (32-bit ARM, Windows,
// and i386 without SSE2). When it is not defined, the internal software type
// fputil::Float16 is used instead.
#if defined(__FLT16_MANT_DIG__) &&                                             \
    (!defined(__GNUC__) || __GNUC__ >= 13 ||                                   \
     (defined(__clang__) && __clang_major__ >= 12)) &&                         \
    !defined(__arm__) && !defined(_M_ARM) &&                                   \
    (!defined(__riscv) || !defined(__clang__) || __clang_major__ >= 20) &&     \
    !defined(_WIN32) && (!defined(__i386__) || defined(__SSE2__))
#define LIBC_TYPES_HAS_FLOAT16
#endif

// Defined when both native _Float16 and native float128 are available, for
// functions that take or return both types (e.g. f16sqrtf128).
// TODO: This would no longer be required if HdrGen let us guard function
// declarations with multiple macros.
#if defined(LIBC_TYPES_HAS_FLOAT16) && defined(LIBC_TYPES_HAS_NATIVE_FLOAT128)
#define LIBC_TYPES_HAS_FLOAT16_AND_FLOAT128
#endif // LIBC_TYPES_HAS_FLOAT16 && LIBC_TYPES_HAS_NATIVE_FLOAT128

#endif // LLVM_LIBC_MACROS_FLOAT16_MACROS_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Target CPU feature definitions introspected from compiler macros.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_CPU_FEATURES_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_CPU_FEATURES_H


// -----------------------------------------------------------------------------
// x86 / x86_64
// -----------------------------------------------------------------------------
#if defined(LIBC_TARGET_ARCH_IS_X86)

#if defined(__SSE2__) || defined(_M_X64) ||                                    \
    (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#define LIBC_TARGET_CPU_HAS_SSE2
#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#if defined(__SSE2__)
#define LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX 128
#endif // __SSE2__
#endif // SSE2

#if defined(__SSE4_1__) || defined(__AVX__)
#define LIBC_TARGET_CPU_HAS_SSE4_1
#endif // SSE4.1

#if defined(__SSE4_2__) || defined(__AVX__)
#define LIBC_TARGET_CPU_HAS_SSE4_2
#endif // SSE4.2

#if defined(__AVX__)
#define LIBC_TARGET_CPU_HAS_AVX
#ifndef LIBC_COMPILER_IS_MSVC
#undef LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX
#define LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX 256
#endif // !LIBC_COMPILER_IS_MSVC
#endif // __AVX__

#if defined(__AVX2__)
#define LIBC_TARGET_CPU_HAS_AVX2
#endif // __AVX2__

#if defined(__AVX512F__)
#define LIBC_TARGET_CPU_HAS_AVX512F
#ifndef LIBC_COMPILER_IS_MSVC
#undef LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX
#define LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX 512
#endif // !LIBC_COMPILER_IS_MSVC
#endif // __AVX512F__

#if defined(__AVX512BW__)
#define LIBC_TARGET_CPU_HAS_AVX512BW
#endif // __AVX512BW__

#if defined(__AVX512FP16__)
#define LIBC_TARGET_CPU_HAS_AVX512FP16
#define LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#define LIBC_TARGET_CPU_HAS_FPU_HALF
#endif // __AVX512FP16__

#if defined(__AVX512F__) || defined(__AVX2__)
#define LIBC_TARGET_CPU_HAS_GATHER
#endif // __AVX512F__ || __AVX2__

#if defined(__FMA__) || defined(__FMA4__) || defined(__AVX512F__) ||           \
    (defined(LIBC_COMPILER_IS_MSVC) && defined(__AVX2__))
#if defined(LIBC_TARGET_CPU_HAS_FPU_HALF)
#define LIBC_TARGET_CPU_HAS_FMA_HALF
#endif // LIBC_TARGET_CPU_HAS_FPU_HALF
#if defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT)
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#endif // LIBC_TARGET_CPU_HAS_FPU_FLOAT
#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#endif // x86 FMA

#if defined(LIBC_TARGET_ARCH_IS_X86_64) && defined(LIBC_TARGET_CPU_HAS_SSE4_2)
#define LIBC_TARGET_CPU_HAS_NEAREST_INT
#endif // x86_64 && SSE4.2

#endif // LIBC_TARGET_ARCH_IS_X86

// -----------------------------------------------------------------------------
// ARM / AArch64
// -----------------------------------------------------------------------------
#if defined(LIBC_TARGET_ARCH_IS_ANY_ARM) || defined(_M_ARM64EC)

#if defined(__ARM_FEATURE_FP16_SCALAR_ARITHMETIC)
#define LIBC_TARGET_CPU_HAS_FULLFP16
#endif // __ARM_FEATURE_FP16_SCALAR_ARITHMETIC

#if defined(__ARM_FEATURE_SVE)
#define LIBC_TARGET_CPU_HAS_SVE
#endif // __ARM_FEATURE_SVE

#if defined(__ARM_FEATURE_SVE2)
#define LIBC_TARGET_CPU_HAS_SVE2
#endif // __ARM_FEATURE_SVE2

// __ARM_FEATURE_MVE is a bitfield.
#if defined(__ARM_FEATURE_MVE)
#if (__ARM_FEATURE_MVE & 0x1)
#define LIBC_TARGET_CPU_HAS_MVE
#endif // LIBC_TARGET_CPU_HAS_MVE
#if (__ARM_FEATURE_MVE & 0x2)
#define LIBC_TARGET_CPU_HAS_MVE_FP
#endif // LIBC_TARGET_CPU_HAS_MVE_FP
#endif // __ARM_FEATURE_MVE

#if defined(__ARM_FEATURE_MOPS)
#define LIBC_TARGET_CPU_HAS_MOPS
#endif // __ARM_FEATURE_MOPS

#if defined(__ARM_FEATURE_UNALIGNED)
#define LIBC_TARGET_CPU_HAS_ARM_UNALIGNED
#endif // __ARM_FEATURE_UNALIGNED

#if defined(__ARM_FP)
// (__ARM_FP & 0x2) indicates hardware scalar FP16 <-> FP32 conversion support;
// native scalar FP16 arithmetic requires __ARM_FEATURE_FP16_SCALAR_ARITHMETIC.
#if (__ARM_FP & 0x2)
#define LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#endif // (__ARM_FP & 0x2)
#if defined(LIBC_TARGET_CPU_HAS_FULLFP16)
#define LIBC_TARGET_CPU_HAS_ARM_FPU_HALF
#define LIBC_TARGET_CPU_HAS_FPU_HALF
#ifndef LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#define LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#endif // !LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#endif // LIBC_TARGET_CPU_HAS_ARM_FPU_HALF
#if (__ARM_FP & 0x4)
#define LIBC_TARGET_CPU_HAS_ARM_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#endif // LIBC_TARGET_CPU_HAS_ARM_FPU_FLOAT
#if (__ARM_FP & 0x8)
#define LIBC_TARGET_CPU_HAS_ARM_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#endif // LIBC_TARGET_CPU_HAS_ARM_FPU_DOUBLE
#elif defined(_M_ARM64) || defined(_M_ARM64EC)
#define LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#define LIBC_TARGET_CPU_HAS_ARM_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#define LIBC_TARGET_CPU_HAS_ARM_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#endif // __ARM_FP

#if defined(__ARM_NEON) || defined(_M_ARM64) || defined(_M_ARM64EC)
#define LIBC_TARGET_CPU_HAS_ARM_NEON
#if defined(__ARM_NEON)
#define LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX 512
#endif // __ARM_NEON
#endif // ARM NEON

#if defined(__ARM_FEATURE_FMA) || defined(_M_ARM64) || defined(_M_ARM64EC)
#if defined(LIBC_TARGET_CPU_HAS_FPU_HALF)
#define LIBC_TARGET_CPU_HAS_FMA_HALF
#endif // LIBC_TARGET_CPU_HAS_FPU_HALF
#if defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT)
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#endif // LIBC_TARGET_CPU_HAS_FPU_FLOAT
#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#endif // ARM FMA

#if defined(LIBC_TARGET_ARCH_IS_AARCH64) || defined(_M_ARM64EC) ||             \
    defined(__ARM_FPV5__)
#if defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT)
#define LIBC_TARGET_CPU_HAS_ROUND_FLOAT
#endif // LIBC_TARGET_CPU_HAS_FPU_FLOAT
#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
#define LIBC_TARGET_CPU_HAS_ROUND_DOUBLE
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#endif // AArch64 || _M_ARM64EC || __ARM_FPV5__

#if defined(LIBC_TARGET_ARCH_IS_AARCH64)
#define LIBC_TARGET_CPU_HAS_NEAREST_INT
#endif // LIBC_TARGET_ARCH_IS_AARCH64

#endif // LIBC_TARGET_ARCH_IS_ANY_ARM || _M_ARM64EC

// -----------------------------------------------------------------------------
// RISC-V
// -----------------------------------------------------------------------------
#if defined(LIBC_TARGET_ARCH_IS_ANY_RISCV)

#if defined(__riscv_flen)
// https://github.com/riscv-non-isa/riscv-c-api-doc/blob/main/src/c-api.adoc
#if defined(__riscv_zfhmin) || defined(__riscv_zfh)
#define LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#endif // __riscv_zfhmin || __riscv_zfh
#if defined(__riscv_zfh)
#define LIBC_TARGET_CPU_HAS_RISCV_FPU_HALF
#define LIBC_TARGET_CPU_HAS_FPU_HALF
#define LIBC_TARGET_CPU_HAS_FMA_HALF
#endif // LIBC_TARGET_CPU_HAS_RISCV_FPU_HALF
#if (__riscv_flen >= 32)
#define LIBC_TARGET_CPU_HAS_RISCV_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#define LIBC_TARGET_CPU_HAS_ROUND_FLOAT
#endif // LIBC_TARGET_CPU_HAS_RISCV_FPU_FLOAT
#if (__riscv_flen >= 64)
#define LIBC_TARGET_CPU_HAS_RISCV_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
// RV32D without Zfa lacks a 64-bit integer conversion instruction for round().
#if defined(LIBC_TARGET_ARCH_IS_RISCV64) || defined(__riscv_zfa)
#define LIBC_TARGET_CPU_HAS_ROUND_DOUBLE
#endif // RISCV64 || __riscv_zfa
#endif // LIBC_TARGET_CPU_HAS_RISCV_FPU_DOUBLE
#endif // __riscv_flen

#if defined(__riscv_v_min_vlen)
#define LIBC_TARGET_CPU_GENERIC_VECTOR_SIZE_MAX __riscv_v_min_vlen
#endif // __riscv_v_min_vlen

#endif // LIBC_TARGET_ARCH_IS_ANY_RISCV

// -----------------------------------------------------------------------------
// GPU (NVPTX, AMDGPU, SPIR-V)
// -----------------------------------------------------------------------------
#if defined(LIBC_TARGET_ARCH_IS_GPU)

#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#define LIBC_TARGET_CPU_HAS_ROUND_FLOAT
#define LIBC_TARGET_CPU_HAS_ROUND_DOUBLE
#define LIBC_TARGET_CPU_HAS_FLOAT16_CVT
#if (defined(__NVPTX__) && defined(__CUDA_ARCH__) &&                           \
     (__CUDA_ARCH__ >= 530)) ||                                                \
    (defined(__AMDGCN__) && defined(__amdgcn_processor__) &&                   \
     !defined(__GFX6__) && !defined(__GFX7__))
#define LIBC_TARGET_CPU_HAS_FPU_HALF
#define LIBC_TARGET_CPU_HAS_FMA_HALF
#endif // GPU native FP16

#endif // LIBC_TARGET_ARCH_IS_GPU

// -----------------------------------------------------------------------------
// PowerPC
// -----------------------------------------------------------------------------
#if defined(LIBC_TARGET_ARCH_IS_ANY_POWERPC) && !defined(_SOFT_FLOAT) &&       \
    !defined(__NO_FPRS__)

#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#if !defined(_SOFT_DOUBLE)
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#endif // !_SOFT_DOUBLE

#if defined(_ARCH_PPCSQ) || defined(_ARCH_PPC64) || defined(__VSX__)
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#endif // PowerPC fsqrt

#if defined(_ARCH_PWR5X) || defined(__VSX__)
#define LIBC_TARGET_CPU_HAS_ROUND_FLOAT
#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
#define LIBC_TARGET_CPU_HAS_ROUND_DOUBLE
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#endif // PowerPC fri*

#endif // LIBC_TARGET_ARCH_IS_ANY_POWERPC && hard-float

// -----------------------------------------------------------------------------
// LoongArch
// -----------------------------------------------------------------------------
#if defined(LIBC_TARGET_ARCH_IS_ANY_LOONGARCH) && defined(__loongarch_frlen)

#if (__loongarch_frlen >= 32)
#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#endif // __loongarch_frlen >= 32
#if (__loongarch_frlen >= 64)
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#endif // __loongarch_frlen >= 64

#endif // LIBC_TARGET_ARCH_IS_ANY_LOONGARCH && __loongarch_frlen

// -----------------------------------------------------------------------------
// SystemZ (s390x)
// -----------------------------------------------------------------------------
// Note: Clang does not predefine a soft-float macro under -msoft-float on
// s390x.
#if defined(LIBC_TARGET_ARCH_IS_S390X) && !defined(__SOFT_FLOAT__) &&          \
    !defined(_SOFT_FLOAT)

#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#define LIBC_TARGET_CPU_HAS_SQRT_FLOAT
#define LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT
#define LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#if defined(__ARCH__) && (__ARCH__ >= 9)
#define LIBC_TARGET_CPU_HAS_ROUND_FLOAT
#define LIBC_TARGET_CPU_HAS_ROUND_DOUBLE
#endif // s390x z196+

#endif // LIBC_TARGET_ARCH_IS_S390X && hard-float

// -----------------------------------------------------------------------------
// Hexagon
// -----------------------------------------------------------------------------
// Hexagon has hardware single-precision FPU and FMA (sfmpy), but no hardware
// sqrt, round, or double-precision FMA.
#if defined(LIBC_TARGET_ARCH_IS_HEXAGON)

#define LIBC_TARGET_CPU_HAS_FPU_FLOAT
#define LIBC_TARGET_CPU_HAS_FMA_FLOAT

#endif // LIBC_TARGET_ARCH_IS_HEXAGON

// Compatibility alias for callers not yet migrated to per-type
// LIBC_TARGET_CPU_HAS_FMA_{HALF,FLOAT,DOUBLE}. Excluded on Hexagon because
// Hexagon only has float FMA while existing callers assume double FMA.
#if (defined(LIBC_TARGET_CPU_HAS_FMA_FLOAT) ||                                 \
     defined(LIBC_TARGET_CPU_HAS_FMA_DOUBLE)) &&                               \
    !defined(LIBC_TARGET_ARCH_IS_HEXAGON)
#define LIBC_TARGET_CPU_HAS_FMA
#endif // FMA alias

// Target hardware FPU underflow detection at the minimum normal boundary
// (IEEE 754-2019 Section 7.5): x86, RISC-V, Hexagon, and LoongArch detect
// underflow after rounding; ARM/AArch64, PowerPC, SPARC, s390x, and MIPS
// detect underflow before rounding.
#if defined(LIBC_TARGET_ARCH_IS_X86) ||                                        \
    defined(LIBC_TARGET_ARCH_IS_ANY_RISCV) ||                                  \
    defined(LIBC_TARGET_ARCH_IS_HEXAGON) ||                                    \
    defined(LIBC_TARGET_ARCH_IS_ANY_LOONGARCH)
#define LIBC_TARGET_CPU_HAS_UNDERFLOW_AFTER_ROUNDING
#endif // LIBC_TARGET_CPU_HAS_UNDERFLOW_AFTER_ROUNDING

namespace LIBC_NAMESPACE_DECL {

template <typename T> struct TargetCpuHasFma {
  static constexpr bool VALUE = false;
};

#ifdef LIBC_TARGET_CPU_HAS_FMA_FLOAT
template <> struct TargetCpuHasFma<float> {
  static constexpr bool VALUE = true;
};
#endif // LIBC_TARGET_CPU_HAS_FMA_FLOAT

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
template <> struct TargetCpuHasFma<double> {
  static constexpr bool VALUE = true;
};
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_CPU_FEATURES_H

//===-- Target OS detection -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_OS_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_OS_H

#if (defined(__freebsd__) || defined(__FreeBSD__))
#define LIBC_TARGET_OS_IS_FREEBSD
#endif

#if defined(__ANDROID__)
#define LIBC_TARGET_OS_IS_ANDROID
#endif

#if defined(__linux__) && !defined(LIBC_TARGET_OS_IS_FREEBSD) &&               \
    !defined(LIBC_TARGET_OS_IS_ANDROID)
#define LIBC_TARGET_OS_IS_LINUX
#endif

#if (defined(_WIN64) || defined(_WIN32))
#define LIBC_TARGET_OS_IS_WINDOWS
#endif

#if defined(__Fuchsia__)
#define LIBC_TARGET_OS_IS_FUCHSIA
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_OS_H


// Wide character encoding.
#if defined(LIBC_COMPILER_IS_CLANG) || defined(LIBC_COMPILER_IS_GCC)
#if defined(__SIZEOF_WCHAR_T__)
#if __SIZEOF_WCHAR_T__ == 4
#define LIBC_TYPES_WCHAR_T_IS_UTF32
#elif __SIZEOF_WCHAR_T__ == 2
#define LIBC_TYPES_WCHAR_T_IS_UTF16
#endif
#endif // __SIZEOF_WCHAR_T__
#elif defined(LIBC_COMPILER_IS_MSVC)
#define LIBC_TYPES_WCHAR_T_IS_UTF16
#endif // LIBC_COMPILER

// 'long double' properties.
//
// Note: we cannot distinguish between f64 and f80 by just checking for a 53-bit
// mantissa. On FreeBSD, `long double` is an fp80, but the FPU rounds the
// mantissa to 53 bits. On GCC this is TARGET_96_ROUND_53_LONG_DOUBLE, which
// reports LDBL_MANT_DIG == 53. As such, we must also check the exponent's range
// to distinguish between f64 and 53-bit rounded f80 for `long double`.
#if (LDBL_MANT_DIG == 53) && (LDBL_MAX_EXP == 1024)
#define LIBC_TYPES_LONG_DOUBLE_IS_FLOAT64
#elif (LDBL_MANT_DIG == 64) ||                                                 \
    ((LDBL_MANT_DIG == 53) && (LDBL_MAX_EXP == 16384))
#define LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80
#elif (LDBL_MANT_DIG == 113)
#define LIBC_TYPES_LONG_DOUBLE_IS_FLOAT128
#elif (LDBL_MANT_DIG == 106)
#define LIBC_TYPES_LONG_DOUBLE_IS_DOUBLE_DOUBLE
#endif

#if defined(LIBC_TYPES_HAS_NATIVE_FLOAT128) &&                                 \
    !defined(LIBC_TYPES_LONG_DOUBLE_IS_FLOAT128)
#define LIBC_TYPES_FLOAT128_IS_NOT_LONG_DOUBLE
#endif

// int64 / uint64 support
#if defined(UINT64_MAX)
#define LIBC_TYPES_HAS_INT64
#endif // UINT64_MAX

// int128 / uint128 support
#if defined(__SIZEOF_INT128__) && !defined(LIBC_TARGET_OS_IS_WINDOWS)
#define LIBC_TYPES_HAS_INT128
#endif // defined(__SIZEOF_INT128__)

// -- float16 support ---------------------------------------------------------
// LIBC_TYPES_HAS_FLOAT16 is provided by
// "include/llvm-libc-macros/float16-macros.h"
#ifdef LIBC_TYPES_HAS_FLOAT16
// Type alias for internal use.
using float16 = _Float16;
#endif // LIBC_TYPES_HAS_FLOAT16

// -- Emulated float16 support ------------------------------------------------
// Float16 is always available regardless of built-in float16 type support in
// the compiler.
namespace LIBC_NAMESPACE_DECL {
namespace fputil {
struct Float16;
} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

// -- float128 support --------------------------------------------------------
// LIBC_TYPES_HAS_NATIVE_FLOAT128 and 'float128' type are provided by
// "include/llvm-libc-types/float128.h"

// -- Emulated float128 support ------------------------------------------------
// Float128 is always available regardless of built-in float128 type support in
// the compiler.
namespace LIBC_NAMESPACE_DECL {
namespace fputil {
struct Float128;
}
} // namespace LIBC_NAMESPACE_DECL

// #ifndef LIBC_TYPES_HAS_NATIVE_FLOAT128
// using float128 = LIBC_NAMESPACE::fputil::Float128;
// #endif // LIBC_TYPES_HAS_NATIVE_FLOAT128
// TODO: Commented till we modify all required functions to support emulated
// Float128.

// -- Emulated float80 support ------------------------------------------------

namespace LIBC_NAMESPACE_DECL {
namespace fputil {
struct Float80;
}
} // namespace LIBC_NAMESPACE_DECL

using float80 = LIBC_NAMESPACE::fputil::Float80;

// -- bfloat16 support ---------------------------------------------------------

namespace LIBC_NAMESPACE_DECL {
namespace fputil {
struct BFloat16;
}
} // namespace LIBC_NAMESPACE_DECL

using bfloat16 = LIBC_NAMESPACE::fputil::BFloat16;

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_TYPES_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_floating_point
template <typename T> struct is_floating_point {
private:
  template <typename Head, typename... Args>
  LIBC_INLINE_VAR static constexpr bool __is_unqualified_any_of() {
    return (... || is_same_v<remove_cv_t<Head>, Args>);
  }

public:
  LIBC_INLINE_VAR static constexpr bool value =
      __is_unqualified_any_of<T, float, double, long double
#ifdef LIBC_TYPES_HAS_FLOAT16
                              ,
                              // TODO: Remove this once all functions are
                              // modified to use the emulated float128 instead
                              // of the alias to either built-in or emulated
                              // float128
                              float16
#endif
#ifdef LIBC_TYPES_HAS_NATIVE_FLOAT128
                              ,
                              float128
#endif
                              ,
                              bfloat16

                              ,
                              fputil::Float16

                              ,
                              fputil::Float128

                              ,
                              fputil::Float80>();
};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_floating_point_v =
    is_floating_point<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FLOATING_POINT_H

//===-- is_integral type_traits ---------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_INTEGRAL_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_INTEGRAL_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_integral
template <typename T> struct is_integral {
private:
  template <typename Head, typename... Args>
  LIBC_INLINE_VAR static constexpr bool __is_unqualified_any_of() {
    return (... || is_same_v<remove_cv_t<Head>, Args>);
  }

public:
  LIBC_INLINE_VAR static constexpr bool value =
      __is_unqualified_any_of<T,
#ifdef LIBC_TYPES_HAS_INT128
                              __int128_t, __uint128_t,
#endif
#ifdef __cpp_char8_t
                              char8_t,
#endif
                              char16_t, char32_t, wchar_t, char, signed char,
                              unsigned char, short, unsigned short, int,
                              unsigned int, long, unsigned long, long long,
                              unsigned long long, bool>();
};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_integral_v = is_integral<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_INTEGRAL_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_arithmetic
template <typename T>
struct is_arithmetic : cpp::bool_constant<(cpp::is_integral_v<T> ||
                                           cpp::is_floating_point_v<T>)> {};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_arithmetic_v = is_arithmetic<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ARITHMETIC_H

//===------------------------------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// \file
// This file contains a free-standing implementation of is_assignable
// type trait.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ASSIGNABLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ASSIGNABLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

namespace is_assignable_detail {

#if LIBC_HAS_BUILTIN_IS_ASSIGNABLE

template <typename T, typename U>
struct is_assignable_impl : public bool_constant<__is_assignable(T, U)> {};

#else
// Fallback SFINAE implementation for GCC 7 and older toolchains

template <typename T, typename U> struct is_assignable_impl {
private:
  template <typename T1, typename U1>
  LIBC_INLINE static auto test(int)
      -> decltype(declval<T1>() = declval<U1>(), bool_constant<true>());

  template <typename, typename>
  LIBC_INLINE static auto test(...) -> bool_constant<false>;

public:
  using type = decltype(test<T, U>(0));
};

#endif // LIBC_HAS_BUILTIN_IS_ASSIGNABLE

} // namespace is_assignable_detail

// is_assignable
template <typename T, typename U>
struct is_assignable : public is_assignable_detail::is_assignable_impl<T, U> {};

template <typename T, typename U>
LIBC_INLINE_VAR constexpr bool is_assignable_v = is_assignable<T, U>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ASSIGNABLE_H

//===-- is_complex type_traits ----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COMPLEX_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COMPLEX_H

// LIBC_TYPES_HAS_CFLOAT16 && LIBC_TYPES_HAS_CFLOAT128
//===-- Complex Types support -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
// Complex Types detection and support.

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_CTYPES_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_CTYPES_H

//===-- Definition of cfloat128 type --------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_TYPES_CFLOAT128_H
#define LLVM_LIBC_TYPES_CFLOAT128_H

//===-- Detection of _Complex _Float128 compiler builtin type -------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_MACROS_CFLOAT128_MACROS_H
#define LLVM_LIBC_MACROS_CFLOAT128_MACROS_H


// Currently, the complex variant of C23 `_Float128` type is only defined as a
// built-in type in GCC 7 or later, for C and in GCC 13 or later, for C++. For
// clang, the complex variant of `__float128` is defined instead, and only on
// x86-64 targets for clang 18.1 or later.
//
// TODO: Update the complex variant of C23 `_Float128` type detection again when
// clang supports it.
#ifdef __clang__
#if (__clang_major__ * 100 + __clang_minor__ >= 1801) &&                       \
    (defined(__FLOAT128__) || defined(__SIZEOF_FLOAT128__))
// Use _Complex __float128 type. clang uses __SIZEOF_FLOAT128__ or __FLOAT128__
// macro to notify the availability of __float128 type:
// https://reviews.llvm.org/D15120
#define LIBC_TYPES_HAS_CFLOAT128
#endif
#elif defined(__GNUC__)
#if (defined(__STDC_IEC_60559_COMPLEX__) && defined(__SIZEOF_FLOAT128__)) &&   \
    (__GNUC__ >= 13 || (!defined(__cplusplus)))
#define LIBC_TYPES_HAS_CFLOAT128
#endif
#endif

#if !defined(LIBC_TYPES_HAS_CFLOAT128) && (LDBL_MANT_DIG == 113)
#define LIBC_TYPES_HAS_CFLOAT128
#define LIBC_TYPES_CFLOAT128_IS_COMPLEX_LONG_DOUBLE
#endif

#endif // LLVM_LIBC_MACROS_CFLOAT128_MACROS_H


#ifdef LIBC_TYPES_HAS_CFLOAT128
#ifndef LIBC_TYPES_CFLOAT128_IS_COMPLEX_LONG_DOUBLE
#if defined(__GNUC__) && !defined(__clang__)
// Remove the workaround when https://gcc.gnu.org/PR32187 gets fixed.
typedef __typeof__(_Complex __float128) cfloat128;
#else  // ^^^ workaround / no workaround vvv
typedef _Complex __float128 cfloat128;
#endif // ^^^ no workaround ^^^
#else
typedef _Complex long double cfloat128;
#endif // LIBC_TYPES_CFLOAT128_IS_COMPLEX_LONG_DOUBLE
#endif // LIBC_TYPES_HAS_CFLOAT128

#endif // LLVM_LIBC_TYPES_CFLOAT128_H

//===-- Definition of cfloat16 type ---------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_TYPES_CFLOAT16_H
#define LLVM_LIBC_TYPES_CFLOAT16_H

//===-- Detection of _Complex _Float16 compiler builtin type --------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_MACROS_CFLOAT16_MACROS_H
#define LLVM_LIBC_MACROS_CFLOAT16_MACROS_H

// RISC-V requires Clang >= 20 or GCC >= 13.
#if defined(__FLT16_MANT_DIG__) &&                                             \
    (!defined(__GNUC__) || __GNUC__ >= 13 ||                                   \
     (defined(__clang__) && __clang_major__ >= 14)) &&                         \
    !defined(__arm__) && !defined(_M_ARM) &&                                   \
    (!defined(__riscv) || !defined(__clang__) || __clang_major__ >= 20) &&     \
    !defined(_WIN32)
#define LIBC_TYPES_HAS_CFLOAT16
#endif

#endif // LLVM_LIBC_MACROS_CFLOAT16_MACROS_H


#ifdef LIBC_TYPES_HAS_CFLOAT16
typedef _Complex _Float16 cfloat16;
#endif // LIBC_TYPES_HAS_CFLOAT16

#endif // LLVM_LIBC_TYPES_CFLOAT16_H


// -- cfloat16 support --------------------------------------------------------
// LIBC_TYPES_HAS_CFLOAT16 and 'cfloat16' type is provided by
// "include/llvm-libc-types/cfloat16.h"

// -- cfloat128 support -------------------------------------------------------
// LIBC_TYPES_HAS_CFLOAT128 and 'cfloat128' type are provided by
// "include/llvm-libc-types/cfloat128.h"

#if defined(LIBC_TYPES_HAS_CFLOAT128) &&                                       \
    !defined(LIBC_TYPES_CFLOAT128_IS_COMPLEX_LONG_DOUBLE)
#define LIBC_TYPES_CFLOAT128_IS_NOT_COMPLEX_LONG_DOUBLE
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_PROPERTIES_CTYPES_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_complex
#ifdef LIBC_COMPILER_IS_MSVC
// TODO: Add support for complex types with MSVC.
template <typename T> struct is_complex : false_type {};
#else
template <typename T> struct is_complex {
private:
  template <typename Head, typename... Args>
  LIBC_INLINE_VAR static constexpr bool __is_unqualified_any_of() {
    return (... || is_same_v<remove_cv_t<Head>, Args>);
  }

public:
  LIBC_INLINE_VAR static constexpr bool value =
      __is_unqualified_any_of<T, _Complex float, _Complex double,
                              _Complex long double
#ifdef LIBC_TYPES_HAS_CFLOAT16
                              ,
                              cfloat16
#endif
#ifdef LIBC_TYPES_HAS_CFLOAT128
                              ,
                              cfloat128
#endif
                              >();
};
#endif // LIBC_COMPILER_IS_MSVC

template <typename T>
LIBC_INLINE_VAR constexpr bool is_complex_v = is_complex<T>::value;
template <typename T1, typename T2>
LIBC_INLINE_VAR constexpr bool is_complex_type_same() {
  return is_same_v<remove_cv_t<T1>, T2>;
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COMPLEX_H

//===-- is_constant_evaluated type_traits -----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONSTANT_EVALUATED_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONSTANT_EVALUATED_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

LIBC_INLINE constexpr bool is_constant_evaluated() {
#if LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED
  return __builtin_is_constant_evaluated();
#else
  return false;
#endif
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONSTANT_EVALUATED_H

//===-- is_convertible type_traits ------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONVERTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONVERTIBLE_H

//===-- is_void type_traits -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_VOID_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_VOID_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_void
template <typename T> struct is_void : is_same<void, remove_cv_t<T>> {};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_void_v = is_void<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_VOID_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_convertible
namespace detail {
template <class T>
auto test_returnable(int)
    -> decltype(void(static_cast<T (*)()>(nullptr)), cpp::true_type{});
template <class> auto test_returnable(...) -> cpp::false_type;

template <class From, class To>
auto test_implicitly_convertible(int)
    -> decltype(void(cpp::declval<void (&)(To)>()(cpp::declval<From>())),
                cpp::true_type{});
template <class, class>
auto test_implicitly_convertible(...) -> cpp::false_type;
} // namespace detail

template <class From, class To>
struct is_convertible
    : cpp::bool_constant<
          (decltype(detail::test_returnable<To>(0))::value &&
           decltype(detail::test_implicitly_convertible<From, To>(0))::value) ||
          (cpp::is_void_v<From> && cpp::is_void_v<To>)> {};

template <class From, class To>
LIBC_INLINE_VAR constexpr bool is_convertible_v =
    is_convertible<From, To>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONVERTIBLE_H

//===-- is_copy_assignable type_traits --------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COPY_ASSIGNABLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COPY_ASSIGNABLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is copy assignable
template <class T>
struct is_copy_assignable
    : public cpp::is_assignable<cpp::add_lvalue_reference_t<T>,
                                cpp::add_lvalue_reference_t<const T>> {};

template <class T>
LIBC_INLINE_VAR constexpr bool is_copy_assignable_v =
    is_copy_assignable<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COPY_ASSIGNABLE_H

//===-- is_copy_constructible type_traits -----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COPY_CONSTRUCTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COPY_CONSTRUCTIBLE_H

//===------------------------------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// \file
// This file contains a free-standing implementation of is_constructible
// type trait.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONSTRUCTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONSTRUCTIBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

namespace is_contructible_detail {

#if LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE

template <typename T, typename... Args>
struct is_constructible_impl
    : public bool_constant<__is_constructible(T, Args...)> {};

#else
// Fallback SFINAE implementation for GCC 7 and older toolchains

template <typename T, typename... Args> struct is_constructible_impl {
private:
  template <typename T1, typename... Args1>
  LIBC_INLINE static auto test(int)
      -> decltype(T1(declval<Args1>()...), bool_constant<true>());

  template <typename, typename...>
  LIBC_INLINE static auto test(...) -> bool_constant<false>;

public:
  using type = decltype(test<T, Args...>(0));
};

#endif // LIBC_HAS_BUILTIN_IS_CONSTRUCTIBLE

} // namespace is_contructible_detail

template <typename T, typename... Args>
struct is_constructible
    : public is_contructible_detail::is_constructible_impl<T, Args...> {};

template <typename T, typename... Args>
LIBC_INLINE_VAR constexpr bool is_constructible_v =
    is_constructible<T, Args...>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_CONSTRUCTIBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is copy constructible
template <class T>
struct is_copy_constructible
    : public cpp::is_constructible<T, cpp::add_lvalue_reference_t<const T>> {};

template <class T>
LIBC_INLINE_VAR constexpr bool is_copy_constructible_v =
    is_copy_constructible<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_COPY_CONSTRUCTIBLE_H

//===-- is_destructible type_traits -----------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_DESTRUCTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_DESTRUCTIBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_destructible
#if __has_builtin(__is_destructible) || defined(LIBC_COMPILER_IS_MSVC)
template <typename T>
struct is_destructible : bool_constant<__is_destructible(T)> {};
#else
//  if it's a   reference,              return true
//  if it's a   function,               return false
//  if it's     void,                   return false
//  if it's an  array of unknown bound, return false
//  Otherwise, return "declval<T&>().~T()" is well-formed
//    where T is remove_all_extents<T>::type
template <typename> struct __is_destructible_apply : cpp::type_identity<int> {};
template <typename T> struct __is_destructor_wellformed {
  template <typename T1>
  static cpp::true_type __test(
      typename __is_destructible_apply<decltype(declval<T1 &>().~T1())>::type);
  template <typename T1> static cpp::false_type __test(...);
  static const bool value = decltype(__test<T>(12))::value;
};
template <typename T, bool> struct __destructible_imp;
template <typename T>
struct __destructible_imp<T, false>
    : public bool_constant<
          __is_destructor_wellformed<cpp::remove_all_extents_t<T>>::value> {};
template <typename T>
struct __destructible_imp<T, true> : public cpp::true_type {};
template <typename T, bool> struct __destructible_false;
template <typename T>
struct __destructible_false<T, false>
    : public __destructible_imp<T, is_reference<T>::value> {};
template <typename T>
struct __destructible_false<T, true> : public cpp::false_type {};
template <typename T>
struct is_destructible : public __destructible_false<T, is_function<T>::value> {
};
template <typename T> struct is_destructible<T[]> : public false_type {};
template <> struct is_destructible<void> : public false_type {};
#endif
template <class T>
LIBC_INLINE_VAR constexpr bool is_destructible_v = is_destructible<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_DESTRUCTIBLE_H

//===-- is_enum type_traits -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ENUM_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ENUM_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_enum
template <typename T> struct is_enum : bool_constant<__is_enum(T)> {};
template <typename T>
LIBC_INLINE_VAR constexpr bool is_enum_v = is_enum<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_ENUM_H

//===-- is_fixed_point type_traits ------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FIXED_POINT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FIXED_POINT_H


//===-- Definitions from stdfix.h -----------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_MACROS_STDFIX_MACROS_H
#define LLVM_LIBC_MACROS_STDFIX_MACROS_H

#if defined(__FRACT_FBIT__) && defined(__clang__)
// _Fract and _Accum types are available
#define LIBC_COMPILER_HAS_FIXED_POINT
#endif // __FRACT_FBIT__

#ifdef LIBC_COMPILER_HAS_FIXED_POINT

#define fract _Fract
#define accum _Accum
#define sat _Sat

// Default values: from ISO/IEC TR 18037:2008 standard - Annex A.3 - Typical
// desktop processor.

#ifdef __SFRACT_FBIT__
#define SFRACT_FBIT __SFRACT_FBIT__
#else
#define SFRACT_FBIT 7
#endif // SFRACT_FBIT

#ifdef __SFRACT_MIN__
#define SFRACT_MIN __SFRACT_MIN__
#else
#define SFRACT_MIN (-0.5HR - 0.5HR)
#endif // SFRACT_MIN

#ifdef __SFRACT_MAX__
#define SFRACT_MAX __SFRACT_MAX__
#else
#define SFRACT_MAX 0x1.FCp-1HR
#endif // SFRACT_MAX

#ifdef __SFRACT_EPSILON__
#define SFRACT_EPSILON __SFRACT_EPSILON__
#else
#define SFRACT_EPSILON 0x1.0p-7HR
#endif // SFRACT_EPSILON

#ifdef __USFRACT_FBIT__
#define USFRACT_FBIT __USFRACT_FBIT__
#else
#define USFRACT_FBIT 8
#endif // USFRACT_FBIT

#define USFRACT_MIN 0.0UHR

#ifdef __USFRACT_MAX__
#define USFRACT_MAX __USFRACT_MAX__
#else
#define USFRACT_MAX 0x1.FEp-1UHR
#endif // USFRACT_MAX

#ifdef __USFRACT_EPSILON__
#define USFRACT_EPSILON __USFRACT_EPSILON__
#else
#define USFRACT_EPSILON 0x1.0p-8UHR
#endif // USFRACT_EPSILON

#ifdef __FRACT_FBIT__
#define FRACT_FBIT __FRACT_FBIT__
#else
#define FRACT_FBIT 15
#endif // FRACT_FBIT

#ifdef __FRACT_MIN__
#define FRACT_MIN __FRACT_MIN__
#else
#define FRACT_MIN (-0.5R - 0.5R)
#endif // FRACT_MIN

#ifdef __FRACT_MAX__
#define FRACT_MAX __FRACT_MAX__
#else
#define FRACT_MAX 0x1.FFFCp-1R
#endif // FRACT_MAX

#ifdef __FRACT_EPSILON__
#define FRACT_EPSILON __FRACT_EPSILON__
#else
#define FRACT_EPSILON 0x1.0p-15R
#endif // FRACT_EPSILON

#ifdef __UFRACT_FBIT__
#define UFRACT_FBIT __UFRACT_FBIT__
#else
#define UFRACT_FBIT 16
#endif // UFRACT_FBIT

#define UFRACT_MIN 0.0UR

#ifdef __UFRACT_MAX__
#define UFRACT_MAX __UFRACT_MAX__
#else
#define UFRACT_MAX 0x1.FFFEp-1UR
#endif // UFRACT_MAX

#ifdef __UFRACT_EPSILON__
#define UFRACT_EPSILON __UFRACT_EPSILON__
#else
#define UFRACT_EPSILON 0x1.0p-16UR
#endif // UFRACT_EPSILON

#ifdef __LFRACT_FBIT__
#define LFRACT_FBIT __LFRACT_FBIT__
#else
#define LFRACT_FBIT 31
#endif // LFRACT_FBIT

#ifdef __LFRACT_MIN__
#define LFRACT_MIN __LFRACT_MIN__
#else
#define LFRACT_MIN (-0.5LR - 0.5LR)
#endif // LFRACT_MIN

#ifdef __LFRACT_MAX__
#define LFRACT_MAX __LFRACT_MAX__
#else
#define LFRACT_MAX 0x1.FFFFFFFCp-1LR
#endif // LFRACT_MAX

#ifdef __LFRACT_EPSILON__
#define LFRACT_EPSILON __LFRACT_EPSILON__
#else
#define LFRACT_EPSILON 0x1.0p-31LR
#endif // LFRACT_EPSILON

#ifdef __ULFRACT_FBIT__
#define ULFRACT_FBIT __ULFRACT_FBIT__
#else
#define ULFRACT_FBIT 32
#endif // ULFRACT_FBIT

#define ULFRACT_MIN 0.0ULR

#ifdef __ULFRACT_MAX__
#define ULFRACT_MAX __ULFRACT_MAX__
#else
#define ULFRACT_MAX 0x1.FFFFFFFEp-1ULR
#endif // ULFRACT_MAX

#ifdef __ULFRACT_EPSILON__
#define ULFRACT_EPSILON __ULFRACT_EPSILON__
#else
#define ULFRACT_EPSILON 0x1.0p-32ULR
#endif // ULFRACT_EPSILON

#ifdef __SACCUM_FBIT__
#define SACCUM_FBIT __SACCUM_FBIT__
#else
#define SACCUM_FBIT 7
#endif // SACCUM_FBIT

#ifdef __SACCUM_IBIT__
#define SACCUM_IBIT __SACCUM_IBIT__
#else
#define SACCUM_IBIT 8
#endif // SACCUM_IBIT

#ifdef __SACCUM_MIN__
#define SACCUM_MIN __SACCUM_MIN__
#else
#define SACCUM_MIN (-0x1.0p+7HK - 0x1.0p+7HK)
#endif // SACCUM_MIN

#ifdef __SACCUM_MAX__
#define SACCUM_MAX __SACCUM_MAX__
#else
#define SACCUM_MAX 0x1.FFFCp+7HK
#endif // SACCUM_MAX

#ifdef __SACCUM_EPSILON__
#define SACCUM_EPSILON __SACCUM_EPSILON__
#else
#define SACCUM_EPSILON 0x1.0p-7HK
#endif // SACCUM_EPSILON

#ifdef __USACCUM_FBIT__
#define USACCUM_FBIT __USACCUM_FBIT__
#else
#define USACCUM_FBIT 8
#endif // USACCUM_FBIT

#ifdef __USACCUM_IBIT__
#define USACCUM_IBIT __USACCUM_IBIT__
#else
#define USACCUM_IBIT 8
#endif // USACCUM_IBIT

#define USACCUM_MIN 0.0UHK

#ifdef __USACCUM_MAX__
#define USACCUM_MAX __USACCUM_MAX__
#else
#define USACCUM_MAX 0x1.FFFEp+7UHK
#endif // USACCUM_MAX

#ifdef __USACCUM_EPSILON__
#define USACCUM_EPSILON __USACCUM_EPSILON__
#else
#define USACCUM_EPSILON 0x1.0p-8UHK
#endif // USACCUM_EPSILON

#ifdef __ACCUM_FBIT__
#define ACCUM_FBIT __ACCUM_FBIT__
#else
#define ACCUM_FBIT 15
#endif // ACCUM_FBIT

#ifdef __ACCUM_IBIT__
#define ACCUM_IBIT __ACCUM_IBIT__
#else
#define ACCUM_IBIT 16
#endif // ACCUM_IBIT

#ifdef __ACCUM_MIN__
#define ACCUM_MIN __ACCUM_MIN__
#else
#define ACCUM_MIN (-0x1.0p+15K - 0x1.0p+15K)
#endif // ACCUM_MIN

#ifdef __ACCUM_MAX__
#define ACCUM_MAX __ACCUM_MAX__
#else
#define ACCUM_MAX 0x1.FFFFFFFCp+15K
#endif // ACCUM_MAX

#ifdef __ACCUM_EPSILON__
#define ACCUM_EPSILON __ACCUM_EPSILON__
#else
#define ACCUM_EPSILON 0x1.0p-15K
#endif // ACCUM_EPSILON

#ifdef __UACCUM_FBIT__
#define UACCUM_FBIT __UACCUM_FBIT__
#else
#define UACCUM_FBIT 16
#endif // UACCUM_FBIT

#ifdef __UACCUM_IBIT__
#define UACCUM_IBIT __UACCUM_IBIT__
#else
#define UACCUM_IBIT 16
#endif // UACCUM_IBIT

#define UACCUM_MIN 0.0UK

#ifdef __UACCUM_MAX__
#define UACCUM_MAX __UACCUM_MAX__
#else
#define UACCUM_MAX 0x1.FFFFFFFEp+15UK
#endif // UACCUM_MAX

#ifdef __UACCUM_EPSILON__
#define UACCUM_EPSILON __UACCUM_EPSILON__
#else
#define UACCUM_EPSILON 0x1.0p-16UK
#endif // UACCUM_EPSILON

#ifdef __LACCUM_FBIT__
#define LACCUM_FBIT __LACCUM_FBIT__
#else
#define LACCUM_FBIT 31
#endif // LACCUM_FBIT

#ifdef __LACCUM_IBIT__
#define LACCUM_IBIT __LACCUM_IBIT__
#else
#define LACCUM_IBIT 32
#endif // LACCUM_IBIT

#ifdef __LACCUM_MIN__
#define LACCUM_MIN __LACCUM_MIN__
#else
#define LACCUM_MIN (-0x1.0p+31LK - 0x1.0p+31LK)
#endif // LACCUM_MIN

#ifdef __LACCUM_MAX__
#define LACCUM_MAX __LACCUM_MAX__
#else
#define LACCUM_MAX 0x1.FFFFFFFFFFFFFFFCp+31LK
#endif // LACCUM_MAX

#ifdef __LACCUM_EPSILON__
#define LACCUM_EPSILON __LACCUM_EPSILON__
#else
#define LACCUM_EPSILON 0x1.0p-31LK
#endif // LACCUM_EPSILON

#ifdef __ULACCUM_FBIT__
#define ULACCUM_FBIT __ULACCUM_FBIT__
#else
#define ULACCUM_FBIT 32
#endif // ULACCUM_FBIT

#ifdef __ULACCUM_IBIT__
#define ULACCUM_IBIT __ULACCUM_IBIT__
#else
#define ULACCUM_IBIT 32
#endif // ULACCUM_IBIT

#define ULACCUM_MIN 0.0ULK

#ifdef __ULACCUM_MAX__
#define ULACCUM_MAX __ULACCUM_MAX__
#else
#define ULACCUM_MAX 0x1.FFFFFFFFFFFFFFFEp+31ULK
#endif // ULACCUM_MAX

#ifdef __ULACCUM_EPSILON__
#define ULACCUM_EPSILON __ULACCUM_EPSILON__
#else
#define ULACCUM_EPSILON 0x1.0p-32ULK
#endif // ULACCUM_EPSILON

#define absfx(x)                                                               \
  _Generic((x),                                                                \
      fract: absr,                                                             \
      short fract: abshr,                                                      \
      long fract: abslr,                                                       \
      accum: absk,                                                             \
      short accum: abshk,                                                      \
      long accum: abslk)(x)

#define countlsfx(x)                                                           \
  _Generic((x),                                                                \
      fract: countlsr,                                                         \
      short fract: countlshr,                                                  \
      long fract: countlslr,                                                   \
      accum: countlsk,                                                         \
      short accum: countlshk,                                                  \
      long accum: countlslk,                                                   \
      unsigned fract: countlsur,                                               \
      unsigned short fract: countlsuhr,                                        \
      unsigned long fract: countlsulr,                                         \
      unsigned accum: countlsuk,                                               \
      unsigned short accum: countlsuhk,                                        \
      unsigned long accum: countlsulk)(x)

#define roundfx(x, y)                                                          \
  _Generic((x),                                                                \
      fract: roundr,                                                           \
      short fract: roundhr,                                                    \
      long fract: roundlr,                                                     \
      accum: roundk,                                                           \
      short accum: roundhk,                                                    \
      long accum: roundlk,                                                     \
      unsigned fract: roundur,                                                 \
      unsigned short fract: rounduhr,                                          \
      unsigned long fract: roundulr,                                           \
      unsigned accum: rounduk,                                                 \
      unsigned short accum: rounduhk,                                          \
      unsigned long accum: roundulk)(x, y)

#endif // LIBC_COMPILER_HAS_FIXED_POINT

#endif // LLVM_LIBC_MACROS_STDFIX_MACROS_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_fixed_point
#ifdef LIBC_COMPILER_HAS_FIXED_POINT
template <typename T> struct is_fixed_point {
private:
  template <typename Head, typename... Args>
  LIBC_INLINE static constexpr bool __is_unqualified_any_of() {
    return (... || is_same_v<remove_cv_t<Head>, Args>);
  }

public:
  LIBC_INLINE_VAR static constexpr bool value = __is_unqualified_any_of<
      T, short fract, fract, long fract, unsigned short fract, unsigned fract,
      unsigned long fract, short accum, accum, long accum, unsigned short accum,
      unsigned accum, unsigned long accum, short sat fract, sat fract,
      long sat fract, unsigned short sat fract, unsigned sat fract,
      unsigned long sat fract, short sat accum, sat accum, long sat accum,
      unsigned short sat accum, unsigned sat accum, unsigned long sat accum>();
};
#else
template <typename T> struct is_fixed_point : false_type {};
#endif // LIBC_COMPILER_HAS_FIXED_POINT

template <typename T>
LIBC_INLINE_VAR constexpr bool is_fixed_point_v = is_fixed_point<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_FIXED_POINT_H

//===-- is_member_pointer type_traits ---------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MEMBER_POINTER_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MEMBER_POINTER_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_member_pointer
template <class T> struct is_member_pointer_helper : cpp::false_type {};
template <class T, class U>
struct is_member_pointer_helper<T U::*> : cpp::true_type {};
template <class T>
struct is_member_pointer : is_member_pointer_helper<cpp::remove_cv_t<T>> {};
template <class T>
LIBC_INLINE_VAR constexpr bool is_member_pointer_v =
    is_member_pointer<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MEMBER_POINTER_H

//===-- is_move_assignable type_traits --------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MOVE_ASSIGNABLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MOVE_ASSIGNABLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is move assignable
template <class T>
struct is_move_assignable
    : public cpp::is_assignable<cpp::add_lvalue_reference_t<T>,
                                cpp::add_rvalue_reference_t<T>> {};

template <class T>
LIBC_INLINE_VAR constexpr bool is_move_assignable_v =
    is_move_assignable<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MOVE_ASSIGNABLE_H

//===-- is_move_constructible type_traits ------------------------*- C++-*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MOVE_CONSTRUCTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MOVE_CONSTRUCTIBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is move constructible
template <class T>
struct is_move_constructible
    : public cpp::is_constructible<T, cpp::add_rvalue_reference_t<T>> {};

template <class T>
LIBC_INLINE_VAR constexpr bool is_move_constructible_v =
    is_move_constructible<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_MOVE_CONSTRUCTIBLE_H

//===-- is_null_pointer type_traits -----------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_NULL_POINTER_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_NULL_POINTER_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation of cpp::nullptr_t.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_CSTDDEF_NULLPTR_T_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_CSTDDEF_NULLPTR_T_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

using nullptr_t = decltype(nullptr);

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_CSTDDEF_NULLPTR_T_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_null_pointer
template <class T>
struct is_null_pointer : cpp::is_same<cpp::nullptr_t, cpp::remove_cv_t<T>> {};
template <class T>
LIBC_INLINE_VAR constexpr bool is_null_pointer_v = is_null_pointer<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_NULL_POINTER_H

//===-- is_object type_traits -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_OBJECT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_OBJECT_H

//===-- is_scalar type_traits -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SCALAR_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SCALAR_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_scalar
template <class T>
struct is_scalar
    : cpp::bool_constant<cpp::is_arithmetic_v<T> || cpp::is_enum_v<T> ||
                         cpp::is_pointer_v<T> || cpp::is_member_pointer_v<T> ||
                         cpp::is_null_pointer_v<T>> {};
template <class T>
LIBC_INLINE_VAR constexpr bool is_scalar_v = is_scalar<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SCALAR_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_object
template <class T>
struct is_object
    : cpp::bool_constant<cpp::is_scalar_v<T> || cpp::is_array_v<T> ||
                         cpp::is_union_v<T> || cpp::is_class_v<T>> {};
template <class T>
LIBC_INLINE_VAR constexpr bool is_object_v = is_object<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_OBJECT_H

//===-- is_rvalue_reference type_traits -------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_RVALUE_REFERENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_RVALUE_REFERENCE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_rvalue_reference
#if __has_builtin(__is_rvalue_reference)
template <typename T>
struct is_rvalue_reference : bool_constant<__is_rvalue_reference(T)> {};
#else
template <typename T> struct is_rvalue_reference : public false_type {};
template <typename T> struct is_rvalue_reference<T &&> : public true_type {};
#endif
template <class T>
LIBC_INLINE_VAR constexpr bool is_rvalue_reference_v =
    is_rvalue_reference<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_RVALUE_REFERENCE_H

//===-- is_signed type_traits -----------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SIGNED_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SIGNED_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

#ifndef LIBC_COMPILER_HAS_FIXED_POINT
template <typename T>
struct is_signed : bool_constant<(is_arithmetic_v<T> && (T(-1) < T(0)))> {
  LIBC_INLINE constexpr operator bool() const { return is_signed::value; }
  LIBC_INLINE constexpr bool operator()() const { return is_signed::value; }
};
#else
template <typename T> struct is_signed {
private:
  template <typename Head, typename... Args>
  LIBC_INLINE static constexpr bool __is_unqualified_any_of() {
    return (... || is_same_v<remove_cv_t<Head>, Args>);
  }

public:
  LIBC_INLINE_VAR static constexpr bool value =
      (is_arithmetic_v<T> && (T(-1) < T(0))) ||
      __is_unqualified_any_of<T, short fract, fract, long fract, short accum,
                              accum, long accum, short sat fract, sat fract,
                              long sat fract, short sat accum, sat accum,
                              long sat accum>();
  LIBC_INLINE constexpr operator bool() const { return is_signed::value; }
  LIBC_INLINE constexpr bool operator()() const { return is_signed::value; }
};
#endif // LIBC_COMPILER_HAS_FIXED_POINT

template <typename T>
LIBC_INLINE_VAR constexpr bool is_signed_v = is_signed<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_SIGNED_H

//===-- is_trivially_constructible type_traits ------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_CONSTRUCTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_CONSTRUCTIBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_trivially_constructible
template <class T, class... Args>
struct is_trivially_constructible
    : integral_constant<bool, __is_trivially_constructible(T, Args...)> {};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_CONSTRUCTIBLE_H

//===-- is_trivially_copyable type_traits -----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_COPYABLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_COPYABLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_trivially_copyable
template <class T>
struct is_trivially_copyable
    : public integral_constant<bool, __is_trivially_copyable(T)> {};

template <class T>
LIBC_INLINE_VAR constexpr bool is_trivially_copyable_v =
    is_trivially_copyable<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_COPYABLE_H

//===-- is_trivially_destructible type_traits -------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_DESTRUCTIBLE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_DESTRUCTIBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// is_trivially_destructible
#if __has_builtin(__is_trivially_destructible)
template <typename T>
struct is_trivially_destructible
    : public bool_constant<__is_trivially_destructible(T)> {};
#else
template <typename T>
struct is_trivially_destructible
    : public bool_constant<cpp::is_destructible_v<T> &&__has_trivial_destructor(
          T)> {};
#endif // __has_builtin(__is_trivially_destructible)
template <typename T>
LIBC_INLINE_VAR constexpr bool is_trivially_destructible_v =
    is_trivially_destructible<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_TRIVIALLY_DESTRUCTIBLE_H

//===-- is_unsigned type_traits ---------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_UNSIGNED_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_UNSIGNED_H


#include <stddef.h>

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

#ifndef LIBC_COMPILER_HAS_FIXED_POINT
template <typename T>
struct is_unsigned : bool_constant<(is_integral_v<T> && (T(-1) > T(0)))> {
  LIBC_INLINE constexpr operator bool() const { return is_unsigned::value; }
  LIBC_INLINE constexpr bool operator()() const { return is_unsigned::value; }
};
#else
template <typename T> struct is_unsigned {
private:
  template <typename Head, typename... Args>
  LIBC_INLINE static constexpr bool __is_unqualified_any_of() {
    return (... || is_same_v<remove_cv_t<Head>, Args>);
  }

public:
  LIBC_INLINE_VAR static constexpr bool value =
      (is_integral_v<T> && (T(-1) > T(0))) ||
      __is_unqualified_any_of<T, unsigned short fract, unsigned fract,
                              unsigned long fract, unsigned short accum,
                              unsigned accum, unsigned long accum,
                              unsigned short sat fract, unsigned sat fract,
                              unsigned long sat fract, unsigned short sat accum,
                              unsigned sat accum, unsigned long sat accum>();
  LIBC_INLINE constexpr operator bool() const { return is_unsigned::value; }
  LIBC_INLINE constexpr bool operator()() const { return is_unsigned::value; }
};
#endif // LIBC_COMPILER_HAS_FIXED_POINT
#if LIBC_HAS_VECTOR_TYPE
template <typename T, size_t N>
struct is_unsigned<T [[clang::ext_vector_type(N)]]> : bool_constant<false> {};
#endif

template <typename T>
LIBC_INLINE_VAR constexpr bool is_unsigned_v = is_unsigned<T>::value;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_IS_UNSIGNED_H

//===-- make_signed type_traits ---------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_MAKE_SIGNED_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_MAKE_SIGNED_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// make_signed
template <typename T> struct make_signed;
template <> struct make_signed<char> : type_identity<char> {};
template <> struct make_signed<signed char> : type_identity<char> {};
template <> struct make_signed<short> : type_identity<short> {};
template <> struct make_signed<int> : type_identity<int> {};
template <> struct make_signed<long> : type_identity<long> {};
template <> struct make_signed<long long> : type_identity<long long> {};
template <> struct make_signed<unsigned char> : type_identity<char> {};
template <> struct make_signed<unsigned short> : type_identity<short> {};
template <> struct make_signed<unsigned int> : type_identity<int> {};
template <> struct make_signed<unsigned long> : type_identity<long> {};
template <>
struct make_signed<unsigned long long> : type_identity<long long> {};
#ifdef LIBC_TYPES_HAS_INT128
template <> struct make_signed<__int128_t> : type_identity<__int128_t> {};
template <> struct make_signed<__uint128_t> : type_identity<__int128_t> {};
#endif
template <typename T> using make_signed_t = typename make_signed<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_MAKE_SIGNED_H

//===-- make_unsigned type_traits -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_MAKE_UNSIGNED_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_MAKE_UNSIGNED_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// make_unsigned

template <typename T> struct make_unsigned;
template <> struct make_unsigned<char> : type_identity<unsigned char> {};
template <> struct make_unsigned<signed char> : type_identity<unsigned char> {};
template <> struct make_unsigned<short> : type_identity<unsigned short> {};
template <> struct make_unsigned<int> : type_identity<unsigned int> {};
template <> struct make_unsigned<long> : type_identity<unsigned long> {};
template <>
struct make_unsigned<long long> : type_identity<unsigned long long> {};
template <>
struct make_unsigned<unsigned char> : type_identity<unsigned char> {};
template <>
struct make_unsigned<unsigned short> : type_identity<unsigned short> {};
template <> struct make_unsigned<unsigned int> : type_identity<unsigned int> {};
template <>
struct make_unsigned<unsigned long> : type_identity<unsigned long> {};
template <>
struct make_unsigned<unsigned long long> : type_identity<unsigned long long> {};
#ifdef LIBC_TYPES_HAS_INT128
template <> struct make_unsigned<__int128_t> : type_identity<__uint128_t> {};
template <> struct make_unsigned<__uint128_t> : type_identity<__uint128_t> {};
#endif
template <typename T> using make_unsigned_t = typename make_unsigned<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_MAKE_UNSIGNED_H

//===-- remove_cvref type_traits --------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_CVREF_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_CVREF_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// remove_cvref
template <typename T> struct remove_cvref {
  using type = remove_cv_t<remove_reference_t<T>>;
};
template <typename T> using remove_cvref_t = typename remove_cvref<T>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_REMOVE_CVREF_H

//===-- void_t type_traits --------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_VOID_T_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_VOID_T_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// void_t

namespace detail {
template <typename... Ts> struct make_void : cpp::type_identity<void> {};
} // namespace detail

template <typename... Ts>
using void_t = typename detail::make_void<Ts...>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_VOID_T_H


#endif // LLVM_LIBC_SRC___SUPPORT_CPP_TYPE_TRAITS_H

//===-- Implementation header for libc_errno --------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_LIBC_ERRNO_H
#define LLVM_LIBC_SRC___SUPPORT_LIBC_ERRNO_H

// This header is to be consumed by internal implementations, in which all of
// them should refer to `libc_errno` instead of using `errno` directly from
// <errno.h> header.

// Unit and hermetic tests should:
// - #include "src/__support/libc_errno.h"
// - NOT #include <errno.h>
// - Only use `libc_errno` in the code
// - `libc.src.errno.errno` is linked automatically by test rules

// Integration tests should:
// - NOT #include "src/__support/libc_errno.h"
// - #include <errno.h>
// - Use regular `errno` in the code
// - `libc.src.errno.errno` is linked automatically by test rules

// libc uses a fallback default value, either system or thread local.
#define LIBC_ERRNO_MODE_DEFAULT 0
// libc never stores a value; `libc_errno` is a no-op returning 0, while public
// `<errno.h>` macro uses get a link-time failure.
#define LIBC_ERRNO_MODE_UNDEFINED 1
// libc maintains per-thread state (requires C++ `thread_local` support).
#define LIBC_ERRNO_MODE_THREAD_LOCAL 2
// libc maintains shared state used by all threads, contrary to standard C
// semantics unless always single-threaded; nothing prevents data races.
#define LIBC_ERRNO_MODE_SHARED 3
// libc doesn't maintain any internal state, instead the embedder must define
// `int *__llvm_libc_errno(void);` C function.
#define LIBC_ERRNO_MODE_EXTERNAL 4
// DEPRECATED: #define LIBC_ERRNO_MODE_SYSTEM 5
// In this mode, the libc_errno is simply a macro resolved to `errno` from the
// system header <errno.h>.  There is no need to link against the
// `libc.src.errno.errno` object, and public C++ symbol
// `LIBC_NAMESPACE::libc_errno` doesn't exist.
#define LIBC_ERRNO_MODE_SYSTEM_INLINE 6

#if !defined(LIBC_ERRNO_MODE) || LIBC_ERRNO_MODE == LIBC_ERRNO_MODE_DEFAULT
#undef LIBC_ERRNO_MODE
#if defined(LIBC_FULL_BUILD) || !defined(LIBC_COPT_PUBLIC_PACKAGING)
#define LIBC_ERRNO_MODE LIBC_ERRNO_MODE_THREAD_LOCAL
#else
#define LIBC_ERRNO_MODE LIBC_ERRNO_MODE_SYSTEM_INLINE
#endif
#endif // LIBC_ERRNO_MODE

#if LIBC_ERRNO_MODE != LIBC_ERRNO_MODE_DEFAULT &&                              \
    LIBC_ERRNO_MODE != LIBC_ERRNO_MODE_UNDEFINED &&                            \
    LIBC_ERRNO_MODE != LIBC_ERRNO_MODE_THREAD_LOCAL &&                         \
    LIBC_ERRNO_MODE != LIBC_ERRNO_MODE_SHARED &&                               \
    LIBC_ERRNO_MODE != LIBC_ERRNO_MODE_EXTERNAL &&                             \
    LIBC_ERRNO_MODE != LIBC_ERRNO_MODE_SYSTEM_INLINE
#error LIBC_ERRNO_MODE must be one of the following values: \
LIBC_ERRNO_MODE_DEFAULT, \
LIBC_ERRNO_MODE_UNDEFINED, \
LIBC_ERRNO_MODE_THREAD_LOCAL, \
LIBC_ERRNO_MODE_SHARED, \
LIBC_ERRNO_MODE_EXTERNAL, \
LIBC_ERRNO_MODE_SYSTEM_INLINE.
#endif

#if LIBC_ERRNO_MODE == LIBC_ERRNO_MODE_SYSTEM_INLINE

#include <errno.h>

#define libc_errno errno

#else // !LIBC_ERRNO_MODE_SYSTEM_INLINE


namespace LIBC_NAMESPACE_DECL {

extern "C" int *__llvm_libc_errno() noexcept;

struct Errno {
#if LIBC_ERRNO_MODE == LIBC_ERRNO_MODE_UNDEFINED
  LIBC_INLINE constexpr void operator=(int) const noexcept {}
  LIBC_INLINE constexpr operator int() const noexcept { return 0; }
  LIBC_INLINE constexpr int *operator&() const noexcept { return nullptr; }
#else
  LIBC_INLINE void operator=(int a) const noexcept { *__llvm_libc_errno() = a; }
  LIBC_INLINE operator int() const noexcept { return *__llvm_libc_errno(); }
  LIBC_INLINE int *operator&() const noexcept { return __llvm_libc_errno(); }
#endif
};

LIBC_INLINE_VAR constexpr Errno libc_errno{};

} // namespace LIBC_NAMESPACE_DECL

using LIBC_NAMESPACE::libc_errno;

#endif // LIBC_ERRNO_MODE_SYSTEM_INLINE

#endif // LLVM_LIBC_SRC___SUPPORT_LIBC_ERRNO_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This header file defines portable macros for performance optimization.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_OPTIMIZATION_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_OPTIMIZATION_H


// We use a template to implement likely/unlikely to make sure that we don't
// accidentally pass an integer.
// Note that `__builtin_expect` requires the second argument to be a constant
// expression.
namespace LIBC_NAMESPACE_DECL {
namespace details {
template <typename T>
LIBC_ALWAYS_INLINE constexpr bool expects_bool_condition(T value) = delete;

template <>
LIBC_ALWAYS_INLINE constexpr bool expects_bool_condition<bool>(bool value) {
  return value;
}

template <typename T> void do_not_optimize_impl(T &) = delete;

// Zero-cost SSA value barrier for float and double: keeps `val` in its native
// register class without spilling to memory or moving across GPR/FPR banks,
// while preventing the optimizer from looking through or duplicating `val`.
// Kept in non-constexpr helpers because C++17 rejects inline `asm` statements
// directly inside `constexpr` functions (`-Wc++20-extensions`). Skipped on
// `cl.exe` (`LIBC_COMPILER_IS_MSVC`, which excludes `clang-cl`) because MSVC
// does not support GNU extended `asm` register constraints.
LIBC_ALWAYS_INLINE void do_not_optimize_impl(LIBC_UNUSED float &val) {
#if !defined(LIBC_COMPILER_IS_MSVC)
#if defined(LIBC_TARGET_CPU_HAS_ARM_FPU_FLOAT)
  asm("" : "+w"(val));
#elif defined(LIBC_TARGET_ARCH_IS_X86) && defined(LIBC_TARGET_CPU_HAS_SSE2)
  asm("" : "+x"(val));
#elif defined(LIBC_TARGET_ARCH_IS_X86)
  asm("" : "+t"(val));
#elif defined(LIBC_TARGET_CPU_HAS_RISCV_FPU_FLOAT) ||                          \
    defined(LIBC_TARGET_ARCH_IS_NVPTX) ||                                      \
    ((defined(LIBC_TARGET_ARCH_IS_ANY_POWERPC) ||                              \
      defined(LIBC_TARGET_ARCH_IS_ANY_LOONGARCH) ||                            \
      defined(LIBC_TARGET_ARCH_IS_S390X)) &&                                   \
     defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT))
  asm("" : "+f"(val));
#elif defined(LIBC_TARGET_ARCH_IS_AMDGPU)
  asm("" : "+v"(val));
#elif defined(LIBC_TARGET_ARCH_IS_ARM) ||                                      \
    defined(LIBC_TARGET_ARCH_IS_ANY_RISCV) ||                                  \
    defined(LIBC_TARGET_ARCH_IS_WASM) ||                                       \
    defined(LIBC_TARGET_ARCH_IS_HEXAGON) ||                                    \
    defined(LIBC_TARGET_ARCH_IS_ANY_POWERPC) ||                                \
    defined(LIBC_TARGET_ARCH_IS_ANY_LOONGARCH) ||                              \
    defined(LIBC_TARGET_ARCH_IS_S390X)
  asm("" : "+r"(val));
#endif // target arch
#endif // !LIBC_COMPILER_IS_MSVC
}

LIBC_ALWAYS_INLINE void do_not_optimize_impl(LIBC_UNUSED double &val) {
#if !defined(LIBC_COMPILER_IS_MSVC)
#if defined(LIBC_TARGET_CPU_HAS_ARM_FPU_DOUBLE)
  asm("" : "+w"(val));
#elif defined(LIBC_TARGET_ARCH_IS_X86) && defined(LIBC_TARGET_CPU_HAS_SSE2)
  asm("" : "+x"(val));
#elif defined(LIBC_TARGET_ARCH_IS_X86)
  asm("" : "+t"(val));
#elif defined(LIBC_TARGET_CPU_HAS_RISCV_FPU_DOUBLE) ||                         \
    ((defined(LIBC_TARGET_ARCH_IS_ANY_POWERPC) ||                              \
      defined(LIBC_TARGET_ARCH_IS_ANY_LOONGARCH) ||                            \
      defined(LIBC_TARGET_ARCH_IS_S390X)) &&                                   \
     defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE))
  asm("" : "+f"(val));
#elif defined(LIBC_TARGET_ARCH_IS_AMDGPU)
  asm("" : "+v"(val));
#elif defined(LIBC_TARGET_ARCH_IS_NVPTX)
  asm("" : "+d"(val));
#elif defined(LIBC_TARGET_ARCH_IS_RISCV64) ||                                  \
    defined(LIBC_TARGET_ARCH_IS_WASM) ||                                       \
    defined(LIBC_TARGET_ARCH_IS_HEXAGON) ||                                    \
    defined(LIBC_TARGET_ARCH_IS_POWERPC64) ||                                  \
    defined(LIBC_TARGET_ARCH_IS_LOONGARCH64) ||                                \
    defined(LIBC_TARGET_ARCH_IS_S390X)
  asm("" : "+r"(val));
#endif // target arch
#endif // !LIBC_COMPILER_IS_MSVC
}

template <typename T, typename... Ts>
LIBC_ALWAYS_INLINE LIBC_CONSTEXPR_DEFAULT void do_not_optimize(T &first,
                                                               Ts &...rest) {
#if LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED
  if (!__builtin_is_constant_evaluated())
#endif // LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED
    (do_not_optimize_impl(first), ..., do_not_optimize_impl(rest));
}

template <typename T, typename... Ts>
LIBC_ALWAYS_INLINE constexpr auto do_not_optimize_noop(T &first, Ts &...rest)
    -> decltype((do_not_optimize_impl(first), ...,
                 do_not_optimize_impl(rest))) {
  (static_cast<void>(first), ..., static_cast<void>(rest));
}

// Hide the base pointer of a constant table from the optimizer on targets
// where loading paired constants from memory (such as AArch64 ldp) is cheaper
// than materializing each floating-point constant individually.
// Intentionally not `constexpr`: its argument is typically a constant address
// `&TABLE`, so a `constexpr` wrapper guarded by `is_constant_evaluated()`
// would be constant-evaluated by the front-end for `const T &c = *...`,
// dropping the barrier.
template <typename T>
LIBC_ALWAYS_INLINE const T *load_constants_from(const T *table) {
#if defined(LIBC_TARGET_ARCH_IS_AARCH64) && !defined(LIBC_COMPILER_IS_MSVC)
  asm("" : "+r"(table));
#endif // LIBC_TARGET_ARCH_IS_AARCH64 && !LIBC_COMPILER_IS_MSVC
  return table;
}

} // namespace details
} // namespace LIBC_NAMESPACE_DECL

#define LIBC_DO_NOT_OPTIMIZE(...)                                              \
  LIBC_NAMESPACE::details::do_not_optimize(__VA_ARGS__)

#define LIBC_LIKELY(x)                                                         \
  (__builtin_expect(LIBC_NAMESPACE::details::expects_bool_condition((x)), true))
#define LIBC_UNLIKELY(x)                                                       \
  (__builtin_expect(LIBC_NAMESPACE::details::expects_bool_condition((x)),      \
                    false))

#if defined(LIBC_COMPILER_IS_CLANG)
#define LIBC_LOOP_NOUNROLL _Pragma("nounroll")
#define LIBC_LOOP_UNROLL _Pragma("unroll")
#elif defined(LIBC_COMPILER_IS_GCC)
#if LIBC_COMPILER_GCC_VER >= 800
#define LIBC_LOOP_NOUNROLL _Pragma("GCC unroll 0")
#define LIBC_LOOP_UNROLL _Pragma("GCC unroll 2048")
#else
#define LIBC_LOOP_NOUNROLL
#define LIBC_LOOP_UNROLL
#endif
#elif defined(LIBC_COMPILER_IS_MSVC)
#define LIBC_LOOP_NOUNROLL
#define LIBC_LOOP_UNROLL
#else
#error "Unhandled compiler"
#endif

// Defining optimization options for math functions.
// TODO: Exporting this to public generated headers?
#define LIBC_MATH_SKIP_ACCURATE_PASS 0x01
#define LIBC_MATH_SMALL_TABLES 0x02
#define LIBC_MATH_NO_ERRNO 0x04
#define LIBC_MATH_NO_EXCEPT 0x08
#define LIBC_MATH_INTERMEDIATE_COMP_IN_FLOAT 0x10
#define LIBC_MATH_ASSUME_ROUND_NEAREST_ONLY 0x20
#define LIBC_MATH_FAST                                                         \
  (LIBC_MATH_SKIP_ACCURATE_PASS | LIBC_MATH_SMALL_TABLES |                     \
   LIBC_MATH_NO_ERRNO | LIBC_MATH_NO_EXCEPT |                                  \
   LIBC_MATH_ASSUME_ROUND_NEAREST_ONLY)

#ifndef LIBC_MATH
#define LIBC_MATH 0
#endif // LIBC_MATH

#if ((LIBC_MATH) & LIBC_MATH_SKIP_ACCURATE_PASS)
#define LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#endif

#if ((LIBC_MATH) & LIBC_MATH_SMALL_TABLES)
#define LIBC_MATH_HAS_SMALL_TABLES
#define LIBC_MATH_SMALL_TABLES_INLINE LIBC_NOINLINE LIBC_INLINE
#else
#define LIBC_MATH_SMALL_TABLES_INLINE LIBC_ALWAYS_INLINE
#endif

#if ((LIBC_MATH) & LIBC_MATH_INTERMEDIATE_COMP_IN_FLOAT)
#define LIBC_MATH_HAS_INTERMEDIATE_COMP_IN_FLOAT
#endif

#if ((LIBC_MATH) & LIBC_MATH_NO_ERRNO)
#define LIBC_MATH_HAS_NO_ERRNO
#endif

#if ((LIBC_MATH) & LIBC_MATH_NO_EXCEPT)
#define LIBC_MATH_HAS_NO_EXCEPT
#endif

#if ((LIBC_MATH) & LIBC_MATH_ASSUME_ROUND_NEAREST_ONLY)
#define LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
#define LIBC_DO_NOT_OPTIMIZE_ROUNDING(...)                                     \
  LIBC_NAMESPACE::details::do_not_optimize_noop(__VA_ARGS__)
#else
#define LIBC_DO_NOT_OPTIMIZE_ROUNDING(...) LIBC_DO_NOT_OPTIMIZE(__VA_ARGS__)
#endif // ((LIBC_MATH) & LIBC_MATH_ASSUME_ROUND_NEAREST_ONLY)

// Helper macros to compare math implementation namespace tokens in #if
// directives (e.g. when LIBC_MATH_<FUNC>_IMPL is overridden via -D).
#define LIBC_MATH_IMPL_ID_double_eval 1
#define LIBC_MATH_IMPL_ID_double_eval_fast 2
#define LIBC_MATH_IMPL_ID_double_eval_small 3
#define LIBC_MATH_IMPL_ID_float_eval 4
#define LIBC_MATH_IMPL_ID_float_eval_cr_rn 5
#define LIBC_MATH_IMPL_ID_integer_eval 6

#define LIBC_MATH_IMPL_CONCAT_INNER(a, b) a##b
#define LIBC_MATH_IMPL_CONCAT(a, b) LIBC_MATH_IMPL_CONCAT_INNER(a, b)
#define LIBC_MATH_IMPL_IS(impl, target)                                        \
  (LIBC_MATH_IMPL_CONCAT(LIBC_MATH_IMPL_ID_, impl) ==                          \
   LIBC_MATH_IMPL_CONCAT(LIBC_MATH_IMPL_ID_, target))

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_OPTIMIZATION_H


#ifdef LIBC_COMPILER_HAS_STDC_FENV_ACCESS
#define LIBC_FENV_ACCESS_ON _Pragma("STDC FENV_ACCESS ON")
#else
#define LIBC_FENV_ACCESS_ON
#endif

// IEEE 754-2019 Section 7.5 underflow boundary detection modes (non-zero
// values so undefined macro names in #if fail validation below):
// - LIBC_MATH_UNDERFLOW_BOUNDARY_DEFAULT: match target CPU hardware FPU.
// - LIBC_MATH_UNDERFLOW_BOUNDARY_BEFORE_ROUNDING: raise underflow for inexact
//   results with 0 < |v| < 2^E_min.
// - LIBC_MATH_UNDERFLOW_BOUNDARY_AFTER_ROUNDING: raise underflow for inexact
//   results with 0 < |R_{p,inf}(v)| < 2^E_min, where R_{p,inf}(v) rounds v to
//   p significant bits with unbounded exponent.
#define LIBC_MATH_UNDERFLOW_BOUNDARY_DEFAULT 1
#define LIBC_MATH_UNDERFLOW_BOUNDARY_BEFORE_ROUNDING 2
#define LIBC_MATH_UNDERFLOW_BOUNDARY_AFTER_ROUNDING 3

#if !defined(LIBC_MATH_UNDERFLOW_BOUNDARY) ||                                  \
    LIBC_MATH_UNDERFLOW_BOUNDARY == LIBC_MATH_UNDERFLOW_BOUNDARY_DEFAULT
#undef LIBC_MATH_UNDERFLOW_BOUNDARY
#ifdef LIBC_TARGET_CPU_HAS_UNDERFLOW_AFTER_ROUNDING
#define LIBC_MATH_UNDERFLOW_BOUNDARY LIBC_MATH_UNDERFLOW_BOUNDARY_AFTER_ROUNDING
#else
#define LIBC_MATH_UNDERFLOW_BOUNDARY                                           \
  LIBC_MATH_UNDERFLOW_BOUNDARY_BEFORE_ROUNDING
#endif // LIBC_TARGET_CPU_HAS_UNDERFLOW_AFTER_ROUNDING
#endif // !defined(LIBC_MATH_UNDERFLOW_BOUNDARY) || DEFAULT

#if LIBC_MATH_UNDERFLOW_BOUNDARY !=                                            \
        LIBC_MATH_UNDERFLOW_BOUNDARY_BEFORE_ROUNDING &&                        \
    LIBC_MATH_UNDERFLOW_BOUNDARY !=                                            \
        LIBC_MATH_UNDERFLOW_BOUNDARY_AFTER_ROUNDING
#error "LIBC_MATH_UNDERFLOW_BOUNDARY must be "                                 \
       "LIBC_MATH_UNDERFLOW_BOUNDARY_DEFAULT, "                                \
       "LIBC_MATH_UNDERFLOW_BOUNDARY_BEFORE_ROUNDING, or "                     \
       "LIBC_MATH_UNDERFLOW_BOUNDARY_AFTER_ROUNDING."
#endif // LIBC_MATH_UNDERFLOW_BOUNDARY validation

// In full build mode we are the system fenv in libc. GPU targets also do not
// provide system fenv.h functions.
#if defined(LIBC_FULL_BUILD) || defined(LIBC_TARGET_ARCH_IS_GPU)
#undef LIBC_MATH_USE_SYSTEM_FENV
#endif // defined(LIBC_FULL_BUILD) || defined(LIBC_TARGET_ARCH_IS_GPU)

#if defined(LIBC_MATH_USE_SYSTEM_FENV) && !defined(LIBC_MATH_HAS_NO_EXCEPT)

// Simply call the system libc fenv.h functions, only for those that are used in
// math function implementations.
// To be used as an option for math function implementation, not to be used to
// implement fenv.h functions themselves.

#include <fenv.h>

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

LIBC_INLINE int clear_except(int excepts) {
  LIBC_FENV_ACCESS_ON
  return feclearexcept(excepts);
}

LIBC_INLINE int test_except(int excepts) {
  LIBC_FENV_ACCESS_ON
  return fetestexcept(excepts);
}

LIBC_INLINE int get_except() {
  LIBC_FENV_ACCESS_ON
  fexcept_t excepts = 0;
  fegetexceptflag(&excepts, FE_ALL_EXCEPT);
  return static_cast<int>(excepts);
}

LIBC_INLINE int set_except(int excepts) {
  LIBC_FENV_ACCESS_ON
  fexcept_t exc = static_cast<fexcept_t>(excepts);
  return fesetexceptflag(&exc, FE_ALL_EXCEPT);
}

LIBC_INLINE int raise_except(int excepts) {
  LIBC_FENV_ACCESS_ON
  return feraiseexcept(excepts);
}

LIBC_INLINE int enable_except(int) { return 0; }

LIBC_INLINE int disable_except(int) { return 0; }

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT int get_round() {
  if (cpp::is_constant_evaluated()) {
    return FE_TONEAREST;
  } else {
    LIBC_FENV_ACCESS_ON
    return fegetround();
  }
}

LIBC_INLINE int set_round(int rounding_mode) {
  LIBC_FENV_ACCESS_ON
  return fesetround(rounding_mode);
}

LIBC_INLINE int get_env(fenv_t *env) {
  LIBC_FENV_ACCESS_ON
  return fegetenv(env);
}

LIBC_INLINE int set_env(const fenv_t *env) {
  LIBC_FENV_ACCESS_ON
  return fesetenv(env);
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#else // !LIBC_MATH_USE_SYSTEM_FENV

#if defined(LIBC_TARGET_ARCH_IS_AARCH64) && defined(__ARM_FP)
#if defined(__APPLE__)
#include "src/__support/FPUtil/aarch64/fenv_darwin_impl.h"
#else
#include "src/__support/FPUtil/aarch64/FEnvImpl.h"
#endif

// The extra !defined(APPLE) condition is to cause x86_64 MacOS builds to use
// the dummy implementations below. Once a proper x86_64 darwin fenv is set up,
// the apple condition here should be removed.
// TODO: fully support fenv for MSVC.
#elif defined(LIBC_TARGET_ARCH_IS_X86) && !defined(__APPLE__)
#include "src/__support/FPUtil/x86_64/FEnvImpl.h"
#elif defined(LIBC_TARGET_ARCH_IS_ARM) && defined(__ARM_FP) &&                 \
    !defined(LIBC_COMPILER_IS_MSVC)
#include "src/__support/FPUtil/arm/FEnvImpl.h"
#elif defined(LIBC_TARGET_ARCH_IS_ANY_RISCV) && defined(__riscv_flen)
#include "src/__support/FPUtil/riscv/FEnvImpl.h"
#elif defined(LIBC_TARGET_ARCH_IS_HEXAGON)
#include "src/__support/FPUtil/hexagon/FEnvImpl.h"
#else
#define LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

// All dummy functions silently succeed.

LIBC_INLINE int clear_except(int) { return 0; }

LIBC_INLINE int test_except(int) { return 0; }

LIBC_INLINE int get_except() { return 0; }

LIBC_INLINE int set_except(int) { return 0; }

LIBC_INLINE int raise_except(int) { return 0; }

LIBC_INLINE int enable_except(int) { return 0; }

LIBC_INLINE int disable_except(int) { return 0; }

LIBC_INLINE constexpr int get_round() { return FE_TONEAREST; }

LIBC_INLINE int set_round(int rounding_mode) {
  return (rounding_mode == FE_TONEAREST) ? 0 : 1;
}

LIBC_INLINE int get_env(fenv_t *) { return 0; }

LIBC_INLINE int set_env(const fenv_t *) { return 0; }

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL
#endif

#endif // LIBC_MATH_USE_SYSTEM_FENV

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

#ifdef LIBC_TARGET_CPU_HAS_UNDERFLOW_AFTER_ROUNDING
LIBC_INLINE_VAR constexpr bool TARGET_CPU_UNDERFLOW_AFTER_ROUNDING = true;
#else
LIBC_INLINE_VAR constexpr bool TARGET_CPU_UNDERFLOW_AFTER_ROUNDING = false;
#endif // LIBC_TARGET_CPU_HAS_UNDERFLOW_AFTER_ROUNDING

LIBC_INLINE_VAR constexpr bool UNDERFLOW_AFTER_ROUNDING =
    (LIBC_MATH_UNDERFLOW_BOUNDARY ==
     LIBC_MATH_UNDERFLOW_BOUNDARY_AFTER_ROUNDING);

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT int
clear_except_if_required([[maybe_unused]] int excepts) {
  if (cpp::is_constant_evaluated()) {
    return 0;
  } else {
#ifndef LIBC_MATH_HAS_NO_EXCEPT
    if (math_errhandling & MATH_ERREXCEPT)
      return clear_except(excepts);
#endif // LIBC_MATH_HAS_NO_EXCEPT
    return 0;
  }
}

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT int
set_except_if_required([[maybe_unused]] int excepts) {
  if (cpp::is_constant_evaluated()) {
    return 0;
  } else {
#ifndef LIBC_MATH_HAS_NO_EXCEPT
    if (math_errhandling & MATH_ERREXCEPT)
      return set_except(excepts);
#endif // LIBC_MATH_HAS_NO_EXCEPT
    return 0;
  }
}

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT int
raise_except_if_required([[maybe_unused]] int excepts) {
  if (cpp::is_constant_evaluated()) {
    return 0;
  } else {
#ifndef LIBC_MATH_HAS_NO_EXCEPT
    if (math_errhandling & MATH_ERREXCEPT)
      return raise_except(excepts);
#endif // LIBC_MATH_HAS_NO_EXCEPT
    return 0;
  }
}

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void
set_errno_if_required([[maybe_unused]] int err) {
  if (!cpp::is_constant_evaluated()) {
#ifndef LIBC_MATH_HAS_NO_ERRNO
    if (math_errhandling & MATH_ERRNO)
      libc_errno = err;
#endif // LIBC_MATH_HAS_NO_ERRNO
  }
}

namespace internal {

template <typename T> LIBC_INLINE_VAR constexpr bool HAS_HW_FPU = false;
template <typename T> LIBC_INLINE_VAR constexpr T OVERFLOW_FACTOR = T(0);
template <typename T> LIBC_INLINE_VAR constexpr T UNDERFLOW_FACTOR = T(0);

#if defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT)
template <> LIBC_INLINE_VAR constexpr bool HAS_HW_FPU<float> = true;
// 2^97 * (+/-2^97) = +/-2^194 (> max_normal = (2 - 2^-23) * 2^127).
template <> LIBC_INLINE_VAR constexpr float OVERFLOW_FACTOR<float> = 0x1.0p+97f;
// 2^-95 * (+/-2^-95) = +/-2^-190 (strictly inside (-2^-150, 2^-150)).
template <>
LIBC_INLINE_VAR constexpr float UNDERFLOW_FACTOR<float> = 0x1.0p-95f;
#endif // LIBC_TARGET_CPU_HAS_FPU_FLOAT

#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
template <> LIBC_INLINE_VAR constexpr bool HAS_HW_FPU<double> = true;
// 2^769 * (+/-2^769) = +/-2^1538 (> max_normal = (2 - 2^-52) * 2^1023).
template <>
LIBC_INLINE_VAR constexpr double OVERFLOW_FACTOR<double> = 0x1.0p+769;
// 2^-767 * (+/-2^-767) = +/-2^-1534 (strictly inside (-2^-1075, 2^-1075)).
template <>
LIBC_INLINE_VAR constexpr double UNDERFLOW_FACTOR<double> = 0x1.0p-767;
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE

template <typename T>
LIBC_INLINE_VAR const volatile T OVERFLOW_VAL[2] = {OVERFLOW_FACTOR<T>,
                                                    -OVERFLOW_FACTOR<T>};

template <typename T>
LIBC_INLINE_VAR const volatile T UNDERFLOW_VAL[2] = {UNDERFLOW_FACTOR<T>,
                                                     -UNDERFLOW_FACTOR<T>};

} // namespace internal

template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void raise_overflow_except_if_required() {
  raise_except_if_required(FE_OVERFLOW | FE_INEXACT);
}

template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void raise_underflow_except_if_required() {
  raise_except_if_required(FE_UNDERFLOW | FE_INEXACT);
}

#if !defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                       \
    !defined(LIBC_MATH_USE_SYSTEM_FENV) &&                                     \
    !defined(LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL)
#if defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT)
template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void
raise_overflow_except_if_required<float>() {
  if (!cpp::is_constant_evaluated()) {
    if (math_errhandling & MATH_ERREXCEPT) {
      float v = internal::OVERFLOW_VAL<float>[0];
      [[maybe_unused]] volatile float r = v * v;
    }
  }
}

template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void
raise_underflow_except_if_required<float>() {
  if (!cpp::is_constant_evaluated()) {
    if (math_errhandling & MATH_ERREXCEPT) {
      float v = internal::UNDERFLOW_VAL<float>[0];
      [[maybe_unused]] volatile float r = v * v;
    }
  }
}
#endif // LIBC_TARGET_CPU_HAS_FPU_FLOAT

#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void
raise_overflow_except_if_required<double>() {
  if (!cpp::is_constant_evaluated()) {
    if (math_errhandling & MATH_ERREXCEPT) {
      double v = internal::OVERFLOW_VAL<double>[0];
      [[maybe_unused]] volatile double r = v * v;
    }
  }
}

template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT void
raise_underflow_except_if_required<double>() {
  if (!cpp::is_constant_evaluated()) {
    if (math_errhandling & MATH_ERREXCEPT) {
      double v = internal::UNDERFLOW_VAL<double>[0];
      [[maybe_unused]] volatile double r = v * v;
    }
  }
}
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE
#endif // !LIBC_MATH_HAS_NO_EXCEPT && !LIBC_MATH_USE_SYSTEM_FENV &&
       // !LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL

#undef LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_FENVIMPL_H

//===-- Abstract class for bit manipulation of float numbers. ---*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// -----------------------------------------------------------------------------
//                               **** WARNING ****
// This file is shared with libc++. You should also be careful when adding
// dependencies to this file, since it needs to build for all libc++ targets.
// -----------------------------------------------------------------------------

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_FPBITS_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_FPBITS_H

//===-- Implementation of the C++20 bit header  -----------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
// This is inspired by LLVM ADT/bit.h header.
// Some functions are missing, we can add them as needed.

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_BIT_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_BIT_H

//===-- A self contained equivalent of <limits> ----------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_LIMITS_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_LIMITS_H

//===-- Definition of macros from limits.h --------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_HDR_LIMITS_MACROS_H
#define LLVM_LIBC_HDR_LIMITS_MACROS_H

#ifdef LIBC_FULL_BUILD

#include "include/llvm-libc-macros/limits-macros.h"

#else // Overlay mode

#include <limits.h>

#ifndef _POSIX2_RE_DUP_MAX
#define _POSIX2_RE_DUP_MAX 255
#endif // _POSIX2_RE_DUP_MAX

#ifndef RE_DUP_MAX
#define RE_DUP_MAX _POSIX2_RE_DUP_MAX
#endif // RE_DUP_MAX

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_LIMITS_MACROS_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

namespace internal {

template <typename T, bool is_integral> struct numeric_limits_impl {};

template <typename T> struct numeric_limits_impl<T, true> {
  LIBC_INLINE_VAR static constexpr bool is_signed = T(-1) < T(0);

  LIBC_INLINE_VAR static constexpr int digits =
      (CHAR_BIT * sizeof(T)) - is_signed;

  LIBC_INLINE static constexpr T min() {
    if constexpr (is_signed) {
      return T(T(1) << digits);
    } else {
      return 0;
    }
  }

  LIBC_INLINE static constexpr T max() {
    if constexpr (is_signed) {
      return T(T(~0) ^ min());
    } else {
      return T(~0);
    }
  }
};

} // namespace internal

template <typename T>
struct numeric_limits
    : public internal::numeric_limits_impl<T, is_integral_v<T>> {};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_LIMITS_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Sanitizer detection and annotation macros for internal libc use.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_SANITIZER_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_SANITIZER_H


//-----------------------------------------------------------------------------
// Functions to unpoison memory
//-----------------------------------------------------------------------------

#if LIBC_HAS_FEATURE(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
#define LIBC_HAS_ADDRESS_SANITIZER
#endif

#if LIBC_HAS_FEATURE(memory_sanitizer)
#define LIBC_HAS_MEMORY_SANITIZER
#endif

#if LIBC_HAS_FEATURE(thread_sanitizer) || defined(__SANITIZE_THREAD__)
#define LIBC_HAS_THREAD_SANITIZER
#endif

#if LIBC_HAS_FEATURE(hwaddress_sanitizer) || defined(__SANITIZE_HWADDRESS__)
#define LIBC_HAS_HWADDRESS_SANITIZER
#endif

// Shadow-memory sanitizers (ASan, MSan, TSan, HWASan).
#if defined(LIBC_HAS_ADDRESS_SANITIZER) ||                                     \
    defined(LIBC_HAS_MEMORY_SANITIZER) ||                                      \
    defined(LIBC_HAS_THREAD_SANITIZER) ||                                      \
    defined(LIBC_HAS_HWADDRESS_SANITIZER)
#define LIBC_HAS_SANITIZER
#endif

#ifdef LIBC_HAS_MEMORY_SANITIZER
// Only perform MSAN unpoison in non-constexpr context.
#include <sanitizer/msan_interface.h>
#define LIBC_MSAN_UNPOISON(addr, size)                                         \
  do {                                                                         \
    if (!__builtin_is_constant_evaluated())                                    \
      __msan_unpoison(addr, size);                                             \
  } while (0)
#else
#define LIBC_MSAN_UNPOISON(ptr, size)                                          \
  do {                                                                         \
    (void)(ptr);                                                               \
    (void)(size);                                                              \
  } while (0)
#endif

#ifdef LIBC_HAS_ADDRESS_SANITIZER
#include <sanitizer/asan_interface.h>
#define LIBC_ASAN_POISON_MEMORY_REGION(addr, size)                             \
  __asan_poison_memory_region((addr), (size))
#define LIBC_ASAN_UNPOISON_MEMORY_REGION(addr, size)                           \
  __asan_unpoison_memory_region((addr), (size))
#else
#define LIBC_ASAN_POISON_MEMORY_REGION(addr, size) ((void)(addr), (void)(size))
#define LIBC_ASAN_UNPOISON_MEMORY_REGION(addr, size)                           \
  ((void)(addr), (void)(size))
#endif

// Suppress indirect-call sanitizer checks (cfi-icall, kcfi on Clang 16+, and
// UBSan function) for functions that invoke external code lacking compiler
// type hashes, such as kernel vDSO symbols.  Guarded on LIBC_COMPILER_IS_CLANG
// because GCC supports __has_attribute(no_sanitize) but rejects "cfi-icall"
// and "function" under -Werror=attributes.
#if defined(LIBC_COMPILER_IS_CLANG) && __has_attribute(no_sanitize)
#if LIBC_COMPILER_CLANG_VER >= 1600
#define LIBC_NO_SANITIZE_CFI_FUNCTION                                          \
  __attribute__((no_sanitize("cfi-icall", "kcfi", "function")))
#else
#define LIBC_NO_SANITIZE_CFI_FUNCTION                                          \
  __attribute__((no_sanitize("cfi-icall", "function")))
#endif
#else
#define LIBC_NO_SANITIZE_CFI_FUNCTION
#endif

//-----------------------------------------------------------------------------
// Linux syscall sanitizer hooks
//-----------------------------------------------------------------------------

#if (defined(LIBC_HAS_ADDRESS_SANITIZER) ||                                    \
     defined(LIBC_HAS_MEMORY_SANITIZER) ||                                     \
     LIBC_HAS_FEATURE(hwaddress_sanitizer) ||                                  \
     LIBC_HAS_FEATURE(thread_sanitizer) || defined(__SANITIZE_THREAD__)) &&    \
    defined(__linux__) && __has_include(<sanitizer/linux_syscall_hooks.h>)
#include <sanitizer/linux_syscall_hooks.h>
#define LIBC_SANITIZER_SYSCALL_PRE(name, ...)                                  \
  __sanitizer_syscall_pre_##name(__VA_ARGS__)
#define LIBC_SANITIZER_SYSCALL_PRE_0(name) __sanitizer_syscall_pre_##name()
#define LIBC_SANITIZER_SYSCALL_POST(name, ...)                                 \
  __sanitizer_syscall_post_##name(__VA_ARGS__)
#else
#define LIBC_SANITIZER_SYSCALL_PRE(name, ...)                                  \
  do {                                                                         \
  } while (0)
#define LIBC_SANITIZER_SYSCALL_PRE_0(name)                                     \
  do {                                                                         \
  } while (0)
#define LIBC_SANITIZER_SYSCALL_POST(name, ...)                                 \
  do {                                                                         \
  } while (0)
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_SANITIZER_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

#if __has_builtin(__builtin_memcpy_inline)
#define LLVM_LIBC_HAS_BUILTIN_MEMCPY_INLINE
#endif

template <unsigned N>
LIBC_INLINE constexpr void inline_copy(const char *from, char *to) {
#if __has_builtin(__builtin_memcpy_inline) &&                                  \
    defined(LIBC_HAS_BUILTIN_IS_CONSTANT_EVALUATED)
  if (cpp::is_constant_evaluated())
    for (unsigned i = 0; i < N; ++i)
      to[i] = from[i];
  else
    __builtin_memcpy_inline(to, from, N);
#else
  for (unsigned i = 0; i < N; ++i)
    to[i] = from[i];
#endif // __has_builtin(__builtin_memcpy_inline)
}

// This implementation of bit_cast requires trivially-constructible To, to avoid
// UB in the implementation.
template <typename To, typename From>
LIBC_INLINE static constexpr cpp::enable_if_t<
    (sizeof(To) == sizeof(From)) &&
        cpp::is_trivially_constructible<To>::value &&
        cpp::is_trivially_copyable<To>::value &&
        cpp::is_trivially_copyable<From>::value,
    To>
bit_cast(const From &from) {
#if LIBC_HAS_BUILTIN_BIT_CAST
  return __builtin_bit_cast(To, from);
#else
  To to{};
  char *dst = reinterpret_cast<char *>(&to);
  const char *src = reinterpret_cast<const char *>(&from);
  inline_copy<sizeof(From)>(src, dst);
  return to;
#endif // __has_builtin(__builtin_bit_cast)
}

// The following simple bit copy from a smaller type to maybe-larger type.
template <typename To, typename From>
LIBC_INLINE cpp::enable_if_t<(sizeof(To) >= sizeof(From)) &&
                                 cpp::is_trivially_constructible<To>::value &&
                                 cpp::is_trivially_copyable<To>::value &&
                                 cpp::is_trivially_copyable<From>::value,
                             void>
bit_copy(const From &from, To &to) {
  char *dst = reinterpret_cast<char *>(&to);
  const char *src = reinterpret_cast<const char *>(&from);
  inline_copy<sizeof(From)>(src, dst);
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>,
                                                     bool>
has_single_bit(T value) {
  return (value != 0) && ((value & (value - 1)) == 0);
}

// A temporary macro to add template function specialization when compiler
// builtin is available.
#define ADD_SPECIALIZATION(NAME, TYPE, BUILTIN)                                \
  template <> [[nodiscard]] LIBC_INLINE constexpr int NAME<TYPE>(TYPE value) { \
    static_assert(cpp::is_unsigned_v<TYPE>);                                   \
    return value == 0 ? cpp::numeric_limits<TYPE>::digits : BUILTIN(value);    \
  }

/// Count number of 0's from the least significant bit to the most
///   stopping at the first 1.
///
/// Only unsigned integral types are allowed.
///
/// Returns cpp::numeric_limits<T>::digits on an input of 0.
// clang-19+, gcc-14+
#if __has_builtin(__builtin_ctzg)
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
countr_zero(T value) {
  return __builtin_ctzg(value, cpp::numeric_limits<T>::digits);
}
#else
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
countr_zero(T value) {
  if (!value)
    return cpp::numeric_limits<T>::digits;
  if (value & 0x1)
    return 0;
  // Bisection method.
  unsigned zero_bits = 0;
  unsigned shift = cpp::numeric_limits<T>::digits >> 1;
  T mask = cpp::numeric_limits<T>::max() >> shift;
  while (shift) {
    if ((value & mask) == 0) {
      value >>= shift;
      zero_bits |= shift;
    }
    shift >>= 1;
    mask >>= shift;
  }
  return static_cast<int>(zero_bits);
}
#if __has_builtin(__builtin_ctzs)
ADD_SPECIALIZATION(countr_zero, unsigned short, __builtin_ctzs)
#endif // __has_builtin(__builtin_ctzs)
#if __has_builtin(__builtin_ctz)
ADD_SPECIALIZATION(countr_zero, unsigned int, __builtin_ctz)
#endif // __has_builtin(__builtin_ctz)
#if __has_builtin(__builtin_ctzl)
ADD_SPECIALIZATION(countr_zero, unsigned long, __builtin_ctzl)
#endif // __has_builtin(__builtin_ctzl)
#if __has_builtin(__builtin_ctzll)
ADD_SPECIALIZATION(countr_zero, unsigned long long, __builtin_ctzll)
#endif // __has_builtin(__builtin_ctzll)
#endif // __has_builtin(__builtin_ctzg)

/// Count number of 0's from the most significant bit to the least
///   stopping at the first 1.
///
/// Only unsigned integral types are allowed.
///
/// Returns cpp::numeric_limits<T>::digits on an input of 0.
// clang-19+, gcc-14+
#if __has_builtin(__builtin_clzg)
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
countl_zero(T value) {
  return __builtin_clzg(value, cpp::numeric_limits<T>::digits);
}
#else
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
countl_zero(T value) {
  if (!value)
    return cpp::numeric_limits<T>::digits;
  // Bisection method.
  unsigned zero_bits = 0;
  for (unsigned shift = cpp::numeric_limits<T>::digits >> 1; shift;
       shift >>= 1) {
    T tmp = value >> shift;
    if (tmp)
      value = tmp;
    else
      zero_bits |= shift;
  }
  return static_cast<int>(zero_bits);
}
#if __has_builtin(__builtin_clzs)
ADD_SPECIALIZATION(countl_zero, unsigned short, __builtin_clzs)
#endif // __has_builtin(__builtin_clzs)
#if __has_builtin(__builtin_clz)
ADD_SPECIALIZATION(countl_zero, unsigned int, __builtin_clz)
#endif // __has_builtin(__builtin_clz)
#if __has_builtin(__builtin_clzl)
ADD_SPECIALIZATION(countl_zero, unsigned long, __builtin_clzl)
#endif // __has_builtin(__builtin_clzl)
#if __has_builtin(__builtin_clzll)
ADD_SPECIALIZATION(countl_zero, unsigned long long, __builtin_clzll)
#endif // __has_builtin(__builtin_clzll)
#endif // __has_builtin(__builtin_clzg)

#undef ADD_SPECIALIZATION

/// Count the number of ones from the most significant bit to the first
/// zero bit.
///
/// Ex. countl_one(0xFF0FFF00) == 8.
/// Only unsigned integral types are allowed.
///
/// Returns cpp::numeric_limits<T>::digits on an input of all ones.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
countl_one(T value) {
  return cpp::countl_zero<T>(static_cast<T>(~value));
}

/// Count the number of ones from the least significant bit to the first
/// zero bit.
///
/// Ex. countr_one(0x00FF00FF) == 8.
/// Only unsigned integral types are allowed.
///
/// Returns cpp::numeric_limits<T>::digits on an input of all ones.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
countr_one(T value) {
  return cpp::countr_zero<T>(static_cast<T>(~value));
}

/// Returns the number of bits needed to represent value if value is nonzero.
/// Returns 0 otherwise.
///
/// Ex. bit_width(5) == 3.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
bit_width(T value) {
  return cpp::numeric_limits<T>::digits - cpp::countl_zero(value);
}

/// Returns the largest integral power of two no greater than value if value is
/// nonzero.  Returns 0 otherwise.
///
/// Ex. bit_floor(5) == 4.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
bit_floor(T value) {
  if (!value)
    return 0;
  return static_cast<T>(T(1) << (cpp::bit_width(value) - 1));
}

/// Returns the smallest integral power of two no smaller than value if value is
/// nonzero.  Returns 1 otherwise.
///
/// Ex. bit_ceil(5) == 8.
///
/// The return value is undefined if the input is larger than the largest power
/// of two representable in T.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
bit_ceil(T value) {
  if (value < 2)
    return 1;
  return static_cast<T>(T(1) << cpp::bit_width(value - 1U));
}

// Rotate algorithms make use of "Safe, Efficient, and Portable Rotate in C/C++"
// from https://blog.regehr.org/archives/1063.

// Forward-declare rotr so that rotl can use it.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
rotr(T value, int rotate);

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
rotl(T value, int rotate) {
  constexpr int N = cpp::numeric_limits<T>::digits;
  rotate = rotate % N;
  if (!rotate)
    return value;
  if (rotate < 0)
    return cpp::rotr<T>(value, -rotate);
  return static_cast<T>((value << rotate) | (value >> (N - rotate)));
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
rotr(T value, int rotate) {
  constexpr int N = cpp::numeric_limits<T>::digits;
  rotate = rotate % N;
  if (!rotate)
    return value;
  if (rotate < 0)
    return cpp::rotl<T>(value, -rotate);
  return static_cast<T>((value >> rotate) | (value << (N - rotate)));
}

// TODO: Do we need this function at all? How is it different from
// 'static_cast'?
template <class To, class From>
LIBC_INLINE constexpr To bit_or_static_cast(const From &from) {
  if constexpr (sizeof(To) == sizeof(From)) {
    return bit_cast<To>(from);
  } else {
    return static_cast<To>(from);
  }
}

/// Count number of 1's aka population count or Hamming weight.
///
/// Only unsigned integral types are allowed.
// clang-19+, gcc-14+
#if __has_builtin(__builtin_popcountg)
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
popcount(T value) {
  return __builtin_popcountg(value);
}
#else // !__has_builtin(__builtin_popcountg)
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
popcount(T value) {
  int count = 0;
  while (value) {
    value &= value - 1;
    ++count;
  }
  return count;
}
#define ADD_SPECIALIZATION(TYPE, BUILTIN)                                      \
  template <>                                                                  \
  [[nodiscard]] LIBC_INLINE constexpr int popcount<TYPE>(TYPE value) {         \
    return BUILTIN(value);                                                     \
  }
#if __has_builtin(__builtin_popcount)
ADD_SPECIALIZATION(unsigned char, __builtin_popcount)
ADD_SPECIALIZATION(unsigned short, __builtin_popcount)
ADD_SPECIALIZATION(unsigned, __builtin_popcount)
#endif // __builtin_popcount
#if __has_builtin(__builtin_popcountl)
ADD_SPECIALIZATION(unsigned long, __builtin_popcountl)
#endif // __builtin_popcountl
#if __has_builtin(__builtin_popcountll)
ADD_SPECIALIZATION(unsigned long long, __builtin_popcountll)
#endif // __builtin_popcountll
#endif // __builtin_popcountg
#undef ADD_SPECIALIZATION

/// Reverses the bytes in the given integer value.
///
/// All integral types are allowed, matching C++23 std::byteswap semantics.
/// Signed types delegate to the unsigned path via static_cast.
///
/// The recursive decomposition generates optimal 'bswap' or 'rolw'
/// instructions on Clang at -O2 without requiring compiler intrinsics.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_integral_v<T>, T>
byteswap(T value) {
  static_assert(sizeof(T) <= 16, "byteswap: unsupported type size");
  if constexpr (!cpp::is_unsigned_v<T>) {
    using U = cpp::make_unsigned_t<T>;
    return static_cast<T>(byteswap(static_cast<U>(value)));
  } else if constexpr (sizeof(T) == 1) {
    return value;
  } else {
    constexpr unsigned half_bits = sizeof(T) * 8 / 2;
    using Half = cpp::conditional_t<
        sizeof(T) == 2, uint8_t,
        cpp::conditional_t<
            sizeof(T) == 4, uint16_t,
            cpp::conditional_t<sizeof(T) == 8, uint32_t, uint64_t>>>;
    Half lo = static_cast<Half>(value);
    Half hi = static_cast<Half>(value >> half_bits);
    return static_cast<T>((static_cast<T>(byteswap(lo)) << half_bits) |
                          static_cast<T>(byteswap(hi)));
  }
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_BIT_H

//===-- Common internal contructs -------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_COMMON_H
#define LLVM_LIBC_SRC___SUPPORT_COMMON_H

#ifndef LIBC_NAMESPACE
#error "LIBC_NAMESPACE macro is not defined."
#endif

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// \file
// Hardning mode macros.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_HARDENING_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_HARDENING_H

// Avoid C++14 digit separators in these macros because clang-scan-deps before
// Clang 23 fails to lex them in preprocessor conditionals (LLVM #88896).
#define LIBC_HARDENING_MODE_NONE 0x0000000F
#define LIBC_HARDENING_MODE_FAST 0x000000F0
#define LIBC_HARDENING_MODE_EXTENSIVE 0x00000F00
#define LIBC_HARDENING_MODE_DEBUG 0x0000F000

#ifndef LIBC_COPT_HARDENING_MODE
#define LIBC_COPT_HARDENING_MODE LIBC_HARDENING_MODE_NONE
#endif

#if (LIBC_COPT_HARDENING_MODE != LIBC_HARDENING_MODE_NONE &&                   \
     LIBC_COPT_HARDENING_MODE != LIBC_HARDENING_MODE_FAST &&                   \
     LIBC_COPT_HARDENING_MODE != LIBC_HARDENING_MODE_EXTENSIVE &&              \
     LIBC_COPT_HARDENING_MODE != LIBC_HARDENING_MODE_DEBUG)
#error                                                                         \
    "LIBC_COPT_HARDENING_MODE must be defined with one of the following values: \
LIBC_HARDENING_MODE_NONE, LIBC_HARDENING_MODE_FAST, \
LIBC_HARDENING_MODE_EXTENSIVE, LIBC_HARDENING_MODE_DEBUG"
#endif

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_HARDENING_H


#if defined(__APPLE__) || (defined(LIBC_TARGET_OS_IS_WINDOWS) &&               \
                           defined(LIBC_TARGET_ARCH_IS_X86_32))
#define LIBC_TARGET_USES_LEADING_UNDERSCORE
#endif

#ifndef LLVM_LIBC_FUNCTION_ATTR
#define LLVM_LIBC_FUNCTION_ATTR
#endif

#ifndef LLVM_LIBC_VARIABLE_ATTR
#define LLVM_LIBC_VARIABLE_ATTR
#endif

// clang-format off
// Allow each function `func` to have extra attributes specified by defining:
// `LLVM_LIBC_FUNCTION_ATTR_func` macro, which should always start with
// "LLVM_LIBC_EMPTY, "
//
// For examples:
// #define LLVM_LIBC_FUNCTION_ATTR_memcpy LLVM_LIBC_EMPTY, [[gnu::weak]]
// #define LLVM_LIBC_FUNCTION_ATTR_memchr LLVM_LIBC_EMPTY, [[gnu::weak]] [[gnu::visibility("default")]]
// clang-format on
#define LLVM_LIBC_EMPTY

#define GET_NOTHING(...) 0
#define GET_SECOND(first, second, ...) second
#define GET_FIFTH(first, second, third, fourth, fifth, ...) fifth
#define EXPAND_THEN_SECOND(name) GET_SECOND(name, LLVM_LIBC_EMPTY)

#define LLVM_LIBC_ATTR(name) EXPAND_THEN_SECOND(LLVM_LIBC_FUNCTION_ATTR_##name)

// Export both `func` and `LIBC_NAMESPACE::func` using an alias symbol.
// This does not work on platfors with LIBC_TARGET_USES_LEADING_UNDERSCORE
// so there this only exports `_func`.
#if defined(LIBC_COPT_PUBLIC_PACKAGING) && !defined(LIBC_COMPILER_IS_MSVC)
#ifndef LIBC_TARGET_USES_LEADING_UNDERSCORE
#define LLVM_LIBC_FUNCTION_IMPL_4(type, name, arglist, c_alias)                \
  LLVM_LIBC_ATTR(name)                                                         \
  LLVM_LIBC_FUNCTION_ATTR decltype(LIBC_NAMESPACE::name)                       \
      __##name##_impl__ asm(c_alias);                                          \
  decltype(LIBC_NAMESPACE::name) name [[gnu::alias(c_alias)]];                 \
  type __##name##_impl__ arglist

#define LLVM_LIBC_ADD_FUNCTION_C_ALIAS(name, c_alias)                          \
  extern "C" LLVM_LIBC_FUNCTION_ATTR decltype(LIBC_NAMESPACE::name) c_alias    \
      [[gnu::alias(#name)]]

#else // LIBC_TARGET_USES_LEADING_UNDERSCORE
#define LLVM_LIBC_FUNCTION_IMPL_4(type, name, arglist, c_alias)                \
  LLVM_LIBC_ATTR(name)                                                         \
  LLVM_LIBC_FUNCTION_ATTR decltype(LIBC_NAMESPACE::name) name asm(             \
      "_" c_alias);                                                            \
  type name arglist

// clang-format off
#define LLVM_LIBC_ADD_FUNCTION_C_ALIAS(name, c_alias)                          \
  asm(".text\n"                                                                \
      ".global " "_" #c_alias "\n"                                             \
      ".type " "_" #c_alias ", @function\n"                                    \
      "_" #c_alias " = " "_" #name "\n")
// clang-format on
#endif // LIBC_TARGET_USES_LEADING_UNDERSCORE

#else  // LIBC_COPT_PUBLIC_PACKAGING
#define LLVM_LIBC_FUNCTION_IMPL_4(type, name, arglist, c_alias)                \
  type name arglist

// Add an extra C alias `c_alias` for `LIBC_NAMESPACE::name` at file scope when
// a function needs multiple exported names (omitted in non-packaging builds).
#define LLVM_LIBC_ADD_FUNCTION_C_ALIAS(name, c_alias)                          \
  extern "C" using __llvm_libc_unused_alias_##c_alias =                        \
      decltype(LIBC_NAMESPACE::name)

#endif // LIBC_COPT_PUBLIC_PACKAGING

#define LLVM_LIBC_FUNCTION_IMPL_3(type, name, arglist)                         \
  LLVM_LIBC_FUNCTION_IMPL_4(type, name, arglist, #name)

// LLVM_LIBC_FUNCTION(type, name, arglist) is equivalent to
// LLVM_LIBC_FUNCTION(type, name, arglist, #name)
#define LLVM_LIBC_FUNCTION(...)                                                \
  GET_FIFTH(__VA_ARGS__, LLVM_LIBC_FUNCTION_IMPL_4, LLVM_LIBC_FUNCTION_IMPL_3, \
            GET_NOTHING)(__VA_ARGS__)

// See comment on LLVM_LIBC_FUNCTION_IMPL_4 for why this checks
// LIBC_TARGET_USES_LEADING_UNDERSCORE.
#if defined(LIBC_COPT_PUBLIC_PACKAGING) && !defined(LIBC_COMPILER_IS_MSVC)
#ifndef LIBC_TARGET_USES_LEADING_UNDERSCORE
#define LLVM_LIBC_VARIABLE_IMPL(type, name)                                    \
  LLVM_LIBC_ATTR(name)                                                         \
  extern LLVM_LIBC_VARIABLE_ATTR decltype(LIBC_NAMESPACE::name)                \
      __##name##_impl__ asm(#name);                                            \
  extern decltype(LIBC_NAMESPACE::name) name [[gnu::alias(#name)]];            \
  type __##name##_impl__
#else // LIBC_TARGET_USES_LEADING_UNDERSCORE
#define LLVM_LIBC_VARIABLE_IMPL(type, name)                                    \
  LLVM_LIBC_ATTR(name)                                                         \
  extern LLVM_LIBC_VARIABLE_ATTR decltype(LIBC_NAMESPACE::name) name asm(      \
      "_" #name);                                                              \
  type name
#endif // LIBC_TARGET_USES_LEADING_UNDERSCORE
#else  // LIBC_COPT_PUBLIC_PACKAGING
#define LLVM_LIBC_VARIABLE_IMPL(type, name) type name
#endif // LIBC_COPT_PUBLIC_PACKAGING

#define LLVM_LIBC_VARIABLE(type, name) LLVM_LIBC_VARIABLE_IMPL(type, name)

#endif // LLVM_LIBC_SRC___SUPPORT_COMMON_H

//===-- Definition of a libc internal assert macro --------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_LIBC_ASSERT_H
#define LLVM_LIBC_SRC___SUPPORT_LIBC_ASSERT_H

//===-- Macros used by other macros ----------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MACROS_MACRO_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_MACROS_MACRO_UTILS_H

// Stringify the argument after an extra pass of macro expansion.
#define LLVM_LIBC_STRINGIFY(x) LLVM_LIBC_STRINGIFY_IMPL(x)
#define LLVM_LIBC_STRINGIFY_IMPL(x) #x

#endif // LLVM_LIBC_SRC___SUPPORT_MACROS_MACRO_UTILS_H


#ifdef LIBC_FULL_BUILD
#include "src/__support/OSUtil/exit.h"
#include "src/__support/OSUtil/io.h"
#include "src/__support/integer_to_string.h"
#endif

//===----------------------------------------------------------------------===//
// LIBC_REQUIRE(COND, MSG) (always-on assert regardless of NDEBUG)
//===----------------------------------------------------------------------===//
#ifndef LIBC_FULL_BUILD
#ifdef LIBC_TARGET_OS_IS_LINUX
// __assert_fail is in Linux Standard Base (LSB), hence we should always be able
// to use it here.
#include <assert.h>
#define LIBC_REQUIRE(COND, MSG)                                                \
  do {                                                                         \
    if (LIBC_UNLIKELY(!(COND)))                                                \
      __assert_fail(MSG, __FILE__, __LINE__, __PRETTY_FUNCTION__);             \
  } while (false)
#else
// Fallback path will just trap: we cannot reliably do anything else.
#define LIBC_REQUIRE(COND, MSG)                                                \
  do {                                                                         \
    if (LIBC_UNLIKELY(!(COND)))                                                \
      __builtin_trap();                                                        \
  } while (false)
#endif // LIBC_TARGET_OS_IS_LINUX
#else
// FIXME: Calling abort on assertion is actually required by standards like LSB.
// Calling exit also confuses the debugger as exiting will not trigger
// debugger's stop-on-signal behavior by default. Currently, adding abort will
// result in cyclic dependency.
#define LIBC_REQUIRE(COND, MSG)                                                \
  do {                                                                         \
    if (LIBC_UNLIKELY(!(COND))) {                                              \
      LIBC_NAMESPACE::write_to_stderr(__FILE__ ":" LLVM_LIBC_STRINGIFY(        \
          __LINE__) ": Assertion failed: '" MSG "' in function: '");           \
      LIBC_NAMESPACE::write_to_stderr(__PRETTY_FUNCTION__);                    \
      LIBC_NAMESPACE::write_to_stderr("'\n");                                  \
      LIBC_NAMESPACE::internal::exit(0xFF);                                    \
    }                                                                          \
  } while (false)
#endif // LIBC_FULL_BUILD

//===----------------------------------------------------------------------===//
// LIBC_ASSERT(COND) (NDEBUG guarded assertion)
//===----------------------------------------------------------------------===//
#if defined(LIBC_COPT_USE_C_ASSERT) || !defined(LIBC_FULL_BUILD)

// The build is configured to just use the public <assert.h> API
// for libc's internal assertions.
#ifndef LIBC_ASSERT
#include <assert.h>
#define LIBC_ASSERT(COND) assert(COND)
#endif // LIBC_ASSERT

#else // Not LIBC_COPT_USE_C_ASSERT
namespace LIBC_NAMESPACE_DECL {

// This is intended to be removed in a future patch to use a similar design to
// below, but it's necessary for the external assert.
LIBC_INLINE void report_assertion_failure(const char *assertion,
                                          const char *filename, unsigned line,
                                          const char *funcname) {
  const IntegerToString<unsigned> line_buffer(line);
  write_to_stderr(filename);
  write_to_stderr(":");
  write_to_stderr(line_buffer.view());
  write_to_stderr(": Assertion failed: '");
  write_to_stderr(assertion);
  write_to_stderr("' in function: '");
  write_to_stderr(funcname);
  write_to_stderr("'\n");
}

} // namespace LIBC_NAMESPACE_DECL

#ifdef LIBC_ASSERT
#error "Unexpected: LIBC_ASSERT macro already defined"
#endif

#ifdef NDEBUG
#define LIBC_ASSERT(COND)                                                      \
  do {                                                                         \
  } while (false)
#else
// Forward to LIBC_REQUIRE with the condition stringified.
#define LIBC_ASSERT(COND) LIBC_REQUIRE(COND, #COND)
#endif // NDEBUG

#endif // LIBC_COPT_USE_C_ASSERT

//===----------------------------------------------------------------------===//
// Hardening runtime check
//===----------------------------------------------------------------------===//

#if LIBC_COPT_HARDENING_MODE == LIBC_HARDENING_MODE_NONE
#define LIBC_HEAP_INTEGRITY_CHECK(COND, MSG) ((void)0)
#elif LIBC_COPT_HARDENING_MODE == LIBC_HARDENING_MODE_FAST
#define LIBC_HEAP_INTEGRITY_CHECK(COND, MSG) ((void)0)
#elif LIBC_COPT_HARDENING_MODE == LIBC_HARDENING_MODE_EXTENSIVE
#define LIBC_HEAP_INTEGRITY_CHECK(COND, MSG) LIBC_REQUIRE(COND, MSG)
#elif LIBC_COPT_HARDENING_MODE == LIBC_HARDENING_MODE_DEBUG
#define LIBC_HEAP_INTEGRITY_CHECK(COND, MSG) LIBC_REQUIRE(COND, MSG)
#else
#error "Unsupported hardening mode"
#endif
#endif // LLVM_LIBC_SRC___SUPPORT_LIBC_ASSERT_H

//===-- Mimics llvm/Support/MathExtras.h ------------------------*- C++ -*-===//
// Provides useful math functions.
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXTRAS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXTRAS_H


namespace LIBC_NAMESPACE_DECL {

// Create a bitmask with the count right-most bits set to 1, and all other bits
// set to 0.  Only unsigned types are allowed.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
mask_trailing_ones() {
  constexpr unsigned T_BITS = CHAR_BIT * sizeof(T);
  static_assert(count <= T_BITS && "Invalid bit index");
  // MSVC complains about out of range shifts.
  if constexpr (count == 0)
    return 0;
  else if constexpr (count >= T_BITS)
    return T(-1);
  else
    return T(-1) >> (T_BITS - count);
}

// Create a bitmask with the count left-most bits set to 1, and all other bits
// set to 0.  Only unsigned types are allowed.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
mask_leading_ones() {
  return T(~mask_trailing_ones<T, CHAR_BIT * sizeof(T) - count>());
}

// Create a bitmask with the count right-most bits set to 0, and all other bits
// set to 1.  Only unsigned types are allowed.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
mask_trailing_zeros() {
  return mask_leading_ones<T, CHAR_BIT * sizeof(T) - count>();
}

// Create a bitmask with the count left-most bits set to 0, and all other bits
// set to 1.  Only unsigned types are allowed.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
mask_leading_zeros() {
  return mask_trailing_ones<T, CHAR_BIT * sizeof(T) - count>();
}

// Returns whether 'a + b' overflows, the result is stored in 'res'.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr bool add_overflow(T a, T b, T &res) {
#if __has_builtin(__builtin_add_overflow)
  return __builtin_add_overflow(a, b, &res);
#else
  res = a + b;
  return (res < a) || (res < b);
#endif // __builtin_add_overflow
}

// Returns whether 'a - b' overflows, the result is stored in 'res'.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr bool sub_overflow(T a, T b, T &res) {
#if __has_builtin(__builtin_sub_overflow)
  return __builtin_sub_overflow(a, b, &res);
#else
  res = a - b;
  return (res > a);
#endif // __builtin_sub_overflow
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr bool mul_overflow(T a, T b, T &res) {
#if __has_builtin(__builtin_mul_overflow)
  return __builtin_mul_overflow(a, b, &res);
#else
  T max = cpp::numeric_limits<T>::max();
  T min = cpp::numeric_limits<T>::min();
  bool overflow = (b > 0 && (a > max / b || a < min / b)) ||
                  (b < 0 && (a < max / b || a > min / b));
  if (!overflow)
    res = a * b;
  return overflow;
#endif
}

#define RETURN_IF(TYPE, BUILTIN)                                               \
  if constexpr (cpp::is_same_v<T, TYPE>)                                       \
    return BUILTIN(a, b, carry_in, &carry_out);

// Returns the result of 'a + b' taking into account 'carry_in'.
// The carry out is stored in 'carry_out' it not 'nullptr', dropped otherwise.
// We keep the pass by pointer interface for consistency with the intrinsic.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
add_with_carry(T a, T b, T carry_in, T &carry_out) {
  if (!cpp::is_constant_evaluated()) {
#if __has_builtin(__builtin_addcb)
    RETURN_IF(unsigned char, __builtin_addcb)
#endif
#if __has_builtin(__builtin_addcs)
    RETURN_IF(unsigned short, __builtin_addcs)
#endif
#if __has_builtin(__builtin_addc)
    RETURN_IF(unsigned int, __builtin_addc)
#endif
#if __has_builtin(__builtin_addcl)
    RETURN_IF(unsigned long, __builtin_addcl)
#endif
#if __has_builtin(__builtin_addcll)
    RETURN_IF(unsigned long long, __builtin_addcll)
#endif
  }
  T sum = {};
  T carry1 = add_overflow(a, b, sum);
  T carry2 = add_overflow(sum, carry_in, sum);
  carry_out = carry1 | carry2;
  return sum;
}

// Returns the result of 'a - b' taking into account 'carry_in'.
// The carry out is stored in 'carry_out' it not 'nullptr', dropped otherwise.
// We keep the pass by pointer interface for consistency with the intrinsic.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, T>
sub_with_borrow(T a, T b, T carry_in, T &carry_out) {
  if (!cpp::is_constant_evaluated()) {
#if __has_builtin(__builtin_subcb)
    RETURN_IF(unsigned char, __builtin_subcb)
#endif
#if __has_builtin(__builtin_subcs)
    RETURN_IF(unsigned short, __builtin_subcs)
#endif
#if __has_builtin(__builtin_subc)
    RETURN_IF(unsigned int, __builtin_subc)
#endif
#if __has_builtin(__builtin_subcl)
    RETURN_IF(unsigned long, __builtin_subcl)
#endif
#if __has_builtin(__builtin_subcll)
    RETURN_IF(unsigned long long, __builtin_subcll)
#endif
  }
  T sub = {};
  T carry1 = sub_overflow(a, b, sub);
  T carry2 = sub_overflow(sub, carry_in, sub);
  carry_out = carry1 | carry2;
  return sub;
}

#undef RETURN_IF

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
first_leading_zero(T value) {
  return value == cpp::numeric_limits<T>::max() ? 0
                                                : cpp::countl_one(value) + 1;
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
first_leading_one(T value) {
  return first_leading_zero(static_cast<T>(~value));
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
first_trailing_zero(T value) {
  return value == cpp::numeric_limits<T>::max()
             ? 0
             : cpp::countr_zero(static_cast<T>(~value)) + 1;
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
first_trailing_one(T value) {
  return value == 0 ? 0 : cpp::countr_zero(value) + 1;
}

template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_unsigned_v<T>, int>
count_zeros(T value) {
  return cpp::popcount<T>(static_cast<T>(~value));
}

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXTRAS_H

//===-- A simple sign type --------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_SIGN_H
#define LLVM_LIBC_SRC___SUPPORT_SIGN_H


namespace LIBC_NAMESPACE_DECL {

// A type to interact with signed arithmetic types.
struct Sign {
  LIBC_INLINE constexpr bool is_pos() const { return !is_negative; }
  LIBC_INLINE constexpr bool is_neg() const { return is_negative; }

  LIBC_INLINE friend constexpr bool operator==(Sign a, Sign b) {
    return a.is_negative == b.is_negative;
  }

  LIBC_INLINE friend constexpr bool operator!=(Sign a, Sign b) {
    return !(a == b);
  }

  static const Sign POS;
  static const Sign NEG;

  LIBC_INLINE constexpr Sign negate() const { return Sign(!is_negative); }

private:
  LIBC_INLINE constexpr explicit Sign(bool is_negative)
      : is_negative(is_negative) {}

  bool is_negative;
};

LIBC_INLINE_VAR constexpr Sign Sign::NEG = Sign(true);
LIBC_INLINE_VAR constexpr Sign Sign::POS = Sign(false);

} // namespace LIBC_NAMESPACE_DECL
#endif // LLVM_LIBC_SRC___SUPPORT_SIGN_H

//===-- 128-bit signed and unsigned int types -------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_UINT128_H
#define LLVM_LIBC_SRC___SUPPORT_UINT128_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Fixed-width multiword integer arithmetic (BigInt, UInt, Int).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_BIG_INT_H
#define LLVM_LIBC_SRC___SUPPORT_BIG_INT_H

//===-- A self contained equivalent of std::array ---------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_ARRAY_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_ARRAY_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Standalone implementation of iterator utilities.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_ITERATOR_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_ITERATOR_H

#include <stddef.h> // For ptrdiff_t

//===-- Proxy for size_t --------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_HDR_TYPES_SIZE_T_H
#define LLVM_LIBC_HDR_TYPES_SIZE_T_H

#ifdef LIBC_FULL_BUILD

#include "include/llvm-libc-types/size_t.h"

#else

#define __need_size_t
#include <stddef.h>
#undef __need_size_t

#endif // LIBC_FULL_BUILD

#endif // LLVM_LIBC_HDR_TYPES_SIZE_T_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

struct input_iterator_tag {};
struct random_access_iterator_tag : input_iterator_tag {};

template <typename T> struct iterator_traits;
template <typename T> struct iterator_traits<T *> {
  using difference_type = ptrdiff_t;
  using value_type = T;
  using pointer = T *;
  using reference = T &;
  using iterator_category = random_access_iterator_tag;
};

template <typename Iter> class LIBC_GSL_POINTER reverse_iterator {
  Iter current;

public:
  using iterator_type = Iter;
  using difference_type = typename iterator_traits<Iter>::difference_type;
  using value_type = typename iterator_traits<Iter>::value_type;
  using pointer = typename iterator_traits<Iter>::pointer;
  using reference = typename iterator_traits<Iter>::reference;

  LIBC_INLINE constexpr reverse_iterator() : current() {}
  LIBC_INLINE constexpr explicit reverse_iterator(Iter it LIBC_LIFETIMEBOUND)
      : current(it) {}

  template <typename Other,
            cpp::enable_if_t<!cpp::is_same_v<Iter, Other> &&
                                 cpp::is_convertible_v<const Other &, Iter>,
                             int> = 0>
  LIBC_INLINE constexpr reverse_iterator(const reverse_iterator<Other> &other)
      : current(other.base()) {}

  template <typename Other,
            cpp::enable_if_t<!cpp::is_same_v<Iter, Other> &&
                                 cpp::is_convertible_v<const Other &, Iter>,
                             int> = 0>
  LIBC_INLINE constexpr explicit reverse_iterator(const Other &it)
      : current(it) {}

  LIBC_INLINE friend constexpr bool operator==(const reverse_iterator &lhs,
                                               const reverse_iterator &rhs) {
    return lhs.base() == rhs.base();
  }

  LIBC_INLINE friend constexpr bool operator!=(const reverse_iterator &lhs,
                                               const reverse_iterator &rhs) {
    return lhs.base() != rhs.base();
  }

  LIBC_INLINE friend constexpr bool operator<(const reverse_iterator &lhs,
                                              const reverse_iterator &rhs) {
    return lhs.base() > rhs.base();
  }

  LIBC_INLINE friend constexpr bool operator<=(const reverse_iterator &lhs,
                                               const reverse_iterator &rhs) {
    return lhs.base() >= rhs.base();
  }

  LIBC_INLINE friend constexpr bool operator>(const reverse_iterator &lhs,
                                              const reverse_iterator &rhs) {
    return lhs.base() < rhs.base();
  }

  LIBC_INLINE friend constexpr bool operator>=(const reverse_iterator &lhs,
                                               const reverse_iterator &rhs) {
    return lhs.base() <= rhs.base();
  }

  LIBC_INLINE constexpr iterator_type base() const { return current; }

  LIBC_INLINE constexpr reference operator*() const {
    Iter tmp = current;
    return *--tmp;
  }

  LIBC_INLINE constexpr pointer operator->() const {
    Iter tmp = current;
    return --tmp;
  }

  LIBC_INLINE constexpr reference operator[](difference_type n) const {
    return *(*this + n);
  }

  LIBC_INLINE constexpr reverse_iterator &operator--() LIBC_LIFETIMEBOUND {
    ++current;
    return *this;
  }

  LIBC_INLINE constexpr reverse_iterator operator--(int) {
    reverse_iterator tmp(*this);
    ++current;
    return tmp;
  }

  LIBC_INLINE constexpr reverse_iterator &operator++() LIBC_LIFETIMEBOUND {
    --current;
    return *this;
  }

  LIBC_INLINE constexpr reverse_iterator operator++(int) {
    reverse_iterator tmp(*this);
    --current;
    return tmp;
  }

  LIBC_INLINE constexpr reverse_iterator operator+(difference_type n) const {
    return reverse_iterator(current - n);
  }

  LIBC_INLINE constexpr reverse_iterator &operator+=(difference_type n) {
    current -= n;
    return *this;
  }

  LIBC_INLINE constexpr reverse_iterator operator-(difference_type n) const {
    return reverse_iterator(current + n);
  }

  LIBC_INLINE constexpr reverse_iterator &operator-=(difference_type n) {
    current += n;
    return *this;
  }

  LIBC_INLINE friend constexpr difference_type
  operator-(const reverse_iterator &lhs, const reverse_iterator &rhs) {
    return rhs.base() - lhs.base();
  }
};

namespace cpp_internal {

template <typename It>
LIBC_INLINE constexpr size_t distance(It first, It last,
                                      random_access_iterator_tag) {
  return last - first;
}

template <typename It>
LIBC_INLINE constexpr auto distance(It first, It last, input_iterator_tag) {
  size_t n = 0;
  for (; first != last; ++first)
    ++n;
  return n;
}

} // namespace cpp_internal

template <typename It> LIBC_INLINE constexpr auto distance(It first, It last) {
  return cpp_internal::distance(
      first, last, typename iterator_traits<It>::iterator_category{});
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_ITERATOR_H

#include <stddef.h> // For size_t.

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

template <class T, size_t N> struct LIBC_GSL_OWNER array {
  static_assert(N != 0,
                "Cannot create a LIBC_NAMESPACE::cpp::array of size 0.");

  T Data[N];
  using value_type = T;
  using iterator = T *;
  using const_iterator = const T *;
  using reverse_iterator = cpp::reverse_iterator<iterator>;
  using const_reverse_iterator = cpp::reverse_iterator<const_iterator>;

  LIBC_INLINE constexpr T *data() LIBC_LIFETIMEBOUND { return Data; }
  LIBC_INLINE constexpr const T *data() const LIBC_LIFETIMEBOUND {
    return Data;
  }

  LIBC_INLINE constexpr T &front() LIBC_LIFETIMEBOUND { return Data[0]; }
  LIBC_INLINE constexpr const T &front() const LIBC_LIFETIMEBOUND {
    return Data[0];
  }

  LIBC_INLINE constexpr T &back() LIBC_LIFETIMEBOUND { return Data[N - 1]; }
  LIBC_INLINE constexpr const T &back() const LIBC_LIFETIMEBOUND {
    return Data[N - 1];
  }

  LIBC_INLINE constexpr T &operator[](size_t Index) LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(Index >= N))
      __builtin_trap();
#endif
    return Data[Index];
  }

  LIBC_INLINE constexpr const T &
  operator[](size_t Index) const LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(Index >= N))
      __builtin_trap();
#endif
    return Data[Index];
  }

  LIBC_INLINE constexpr size_t size() const { return N; }

  LIBC_INLINE constexpr bool empty() const { return N == 0; }

  LIBC_INLINE constexpr iterator begin() LIBC_LIFETIMEBOUND { return Data; }
  LIBC_INLINE constexpr const_iterator begin() const LIBC_LIFETIMEBOUND {
    return Data;
  }
  LIBC_INLINE constexpr const_iterator cbegin() const LIBC_LIFETIMEBOUND {
    return begin();
  }

  LIBC_INLINE constexpr iterator end() LIBC_LIFETIMEBOUND { return Data + N; }
  LIBC_INLINE constexpr const_iterator end() const LIBC_LIFETIMEBOUND {
    return Data + N;
  }
  LIBC_INLINE constexpr const_iterator cend() const LIBC_LIFETIMEBOUND {
    return end();
  }

  LIBC_INLINE constexpr reverse_iterator rbegin() LIBC_LIFETIMEBOUND {
    return reverse_iterator{end()};
  }
  LIBC_INLINE constexpr const_reverse_iterator
  rbegin() const LIBC_LIFETIMEBOUND {
    return const_reverse_iterator{end()};
  }
  LIBC_INLINE constexpr const_reverse_iterator
  crbegin() const LIBC_LIFETIMEBOUND {
    return rbegin();
  }

  LIBC_INLINE constexpr reverse_iterator rend() LIBC_LIFETIMEBOUND {
    return reverse_iterator{begin()};
  }
  LIBC_INLINE constexpr const_reverse_iterator rend() const LIBC_LIFETIMEBOUND {
    return const_reverse_iterator{begin()};
  }
  LIBC_INLINE constexpr const_reverse_iterator
  crend() const LIBC_LIFETIMEBOUND {
    return rend();
  }
};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_ARRAY_H

//===-- Standalone implementation of std::optional --------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_OPTIONAL_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_OPTIONAL_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Header for <utility> analogues.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_H

//===-- in_place utility ----------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_IN_PLACE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_IN_PLACE_H


#include <stddef.h> // size_t

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// in_place
struct in_place_t {
  LIBC_INLINE explicit in_place_t() = default;
};
LIBC_INLINE_VAR constexpr in_place_t in_place{};

template <class T> struct in_place_type_t {
  LIBC_INLINE explicit in_place_type_t() = default;
};
template <class T> LIBC_INLINE_VAR constexpr in_place_type_t<T> in_place_type{};

template <size_t IDX> struct in_place_index_t {
  LIBC_INLINE explicit in_place_index_t() = default;
};
template <size_t IDX>
LIBC_INLINE_VAR constexpr in_place_index_t<IDX> in_place_index{};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_IN_PLACE_H

//===-- integer_sequence utility --------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_INTEGER_SEQUENCE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_INTEGER_SEQUENCE_H


#include <stddef.h>

namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// integer_sequence
template <typename T, T... Ints> struct integer_sequence {
  static_assert(cpp::is_integral_v<T>);
  template <T Next> using append = integer_sequence<T, Ints..., Next>;
};

namespace detail {
template <typename T, int N> struct make_integer_sequence {
  using type =
      typename make_integer_sequence<T, N - 1>::type::template append<N>;
};
template <typename T> struct make_integer_sequence<T, -1> {
  using type = integer_sequence<T>;
};
} // namespace detail

template <typename T, int N>
using make_integer_sequence =
    typename detail::make_integer_sequence<T, N - 1>::type;

// index sequence
template <size_t... Ints>
using index_sequence = integer_sequence<size_t, Ints...>;
template <int N>
using make_index_sequence =
    typename detail::make_integer_sequence<size_t, N - 1>::type;

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_INTEGER_SEQUENCE_H

//===-- move utility --------------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_MOVE_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_MOVE_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// move
template <class T>
LIBC_INLINE constexpr cpp::remove_reference_t<T> &&
move(T &&t LIBC_LIFETIMEBOUND) {
  return static_cast<typename cpp::remove_reference_t<T> &&>(t);
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_MOVE_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation of the swap utility.
///
//===----------------------------------------------------------------------===//
#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_SWAP_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_SWAP_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

template <class T> LIBC_INLINE constexpr void swap(T &a, T &b) {
  T temp = cpp::move(a);
  a = cpp::move(b);
  b = cpp::move(temp);
}

template <class T, size_t N>
LIBC_INLINE constexpr void swap(T (&a)[N], T (&b)[N]) {
  for (size_t i = 0; i < N; ++i)
    swap(a[i], b[i]);
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_SWAP_H


#endif // LLVM_LIBC_SRC___SUPPORT_CPP_UTILITY_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

// Trivial nullopt_t struct.
struct nullopt_t {
  LIBC_INLINE constexpr explicit nullopt_t() = default;
};

// nullopt that can be used and returned.
LIBC_INLINE_VAR constexpr nullopt_t nullopt{};

// This is very simple implementation of the std::optional class. It makes
// several assumptions that the underlying type is trivially constructible,
// copyable, or movable.
template <typename T> class LIBC_GSL_OWNER optional {
  template <typename U, bool = !is_trivially_destructible<U>::value>
  struct OptionalStorage {
    union {
      char empty;
      U stored_value;
    };

    bool in_use = false;

    LIBC_INLINE ~OptionalStorage() { reset(); }

    LIBC_INLINE constexpr OptionalStorage() : empty() {}

    template <typename... Args>
    LIBC_INLINE constexpr explicit OptionalStorage(in_place_t, Args &&...args)
        : stored_value(forward<Args>(args)...) {}

    LIBC_INLINE constexpr void reset() {
      if (in_use)
        stored_value.~U();
      in_use = false;
    }
  };

  // The only difference is that this type U doesn't have a nontrivial
  // destructor.
  template <typename U> struct OptionalStorage<U, false> {
    union {
      char empty;
      U stored_value;
    };

    bool in_use = false;

    LIBC_INLINE constexpr OptionalStorage() : empty() {}

    template <typename... Args>
    LIBC_INLINE constexpr explicit OptionalStorage(in_place_t, Args &&...args)
        : stored_value(forward<Args>(args)...) {}

    LIBC_INLINE constexpr void reset() { in_use = false; }
  };

  OptionalStorage<T> storage;

public:
  LIBC_INLINE constexpr optional() = default;
  LIBC_INLINE constexpr optional(nullopt_t) {}

  LIBC_INLINE constexpr optional(const T &t) : storage(in_place, t) {
    storage.in_use = true;
  }
  LIBC_INLINE constexpr optional(const optional &) = default;

  LIBC_INLINE constexpr optional(T &&t) : storage(in_place, move(t)) {
    storage.in_use = true;
  }
  LIBC_INLINE constexpr optional(optional &&O) = default;

  template <typename... ArgTypes>
  LIBC_INLINE constexpr optional(in_place_t, ArgTypes &&...Args)
      : storage(in_place, forward<ArgTypes>(Args)...) {
    storage.in_use = true;
  }

  LIBC_INLINE constexpr optional &operator=(T &&t) {
    storage = move(t);
    return *this;
  }
  LIBC_INLINE constexpr optional &operator=(optional &&) = default;

  LIBC_INLINE constexpr optional &operator=(const T &t) {
    storage = t;
    return *this;
  }
  LIBC_INLINE constexpr optional &operator=(const optional &) = default;

  LIBC_INLINE constexpr void reset() { storage.reset(); }

  LIBC_INLINE constexpr const T &value() const &LIBC_LIFETIMEBOUND {
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
    return storage.stored_value;
  }

  LIBC_INLINE constexpr T &value() & LIBC_LIFETIMEBOUND {
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
    return storage.stored_value;
  }

  LIBC_INLINE constexpr explicit operator bool() const {
    return storage.in_use;
  }
  LIBC_INLINE constexpr bool has_value() const { return storage.in_use; }
  LIBC_INLINE constexpr const T *operator->() const LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
#endif
    return &storage.stored_value;
  }
  LIBC_INLINE constexpr T *operator->() LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
#endif
    return &storage.stored_value;
  }
  LIBC_INLINE constexpr const T &operator*() const &LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
#endif
    return storage.stored_value;
  }
  LIBC_INLINE constexpr T &operator*() & LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
#endif
    return storage.stored_value;
  }

  LIBC_INLINE constexpr T &&value() && LIBC_LIFETIMEBOUND {
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
    return move(storage.stored_value);
  }
  LIBC_INLINE constexpr T &&operator*() && LIBC_LIFETIMEBOUND {
#ifndef NDEBUG
    if (LIBC_UNLIKELY(!storage.in_use))
      __builtin_trap();
#endif
    return move(storage.stored_value);
  }

  template <typename U>
  LIBC_INLINE constexpr T value_or(U &&default_value) const & {
    return has_value() ? storage.stored_value
                       : static_cast<T>(forward<U>(default_value));
  }

  template <typename U> LIBC_INLINE constexpr T value_or(U &&default_value) && {
    return has_value() ? move(storage.stored_value)
                       : static_cast<T>(forward<U>(default_value));
  }
};

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_OPTIONAL_H

//===-- Utilities for pairs of numbers. -------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_NUMBER_PAIR_H
#define LLVM_LIBC_SRC___SUPPORT_NUMBER_PAIR_H


#include <stddef.h>

namespace LIBC_NAMESPACE_DECL {

template <typename T> struct NumberPair {
  T lo = T(0);
  T hi = T(0);
};

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_NUMBER_PAIR_H


#include <stddef.h> // For size_t

namespace LIBC_NAMESPACE_DECL {

namespace multiword {

// A type trait mapping unsigned integers to their half-width unsigned
// counterparts.
template <typename T> struct half_width;
template <> struct half_width<uint16_t> : cpp::type_identity<uint8_t> {};
template <> struct half_width<uint32_t> : cpp::type_identity<uint16_t> {};
#ifdef LIBC_TYPES_HAS_INT64
template <> struct half_width<uint64_t> : cpp::type_identity<uint32_t> {};
#ifdef LIBC_TYPES_HAS_INT128
template <> struct half_width<__uint128_t> : cpp::type_identity<uint64_t> {};
#endif // LIBC_TYPES_HAS_INT128
#endif // LIBC_TYPES_HAS_INT64
template <typename T> using half_width_t = typename half_width<T>::type;

// An array of two elements that can be used in multiword operations.
template <typename T> struct DoubleWide final : cpp::array<T, 2> {
  using UP = cpp::array<T, 2>;
  using UP::UP;
  LIBC_INLINE constexpr DoubleWide(T lo, T hi) : UP({lo, hi}) {}
};

// Converts an unsigned value into a DoubleWide<half_width_t<T>>.
template <typename T> LIBC_ALWAYS_INLINE constexpr auto split(T value) {
  static_assert(cpp::is_unsigned_v<T>);
  using half_type = half_width_t<T>;
  return DoubleWide<half_type>(
      half_type(value),
      half_type(value >> cpp::numeric_limits<half_type>::digits));
}

// The low part of a DoubleWide value.
template <typename T>
LIBC_ALWAYS_INLINE constexpr T lo(const DoubleWide<T> &value) {
  return value[0];
}
// The high part of a DoubleWide value.
template <typename T>
LIBC_ALWAYS_INLINE constexpr T hi(const DoubleWide<T> &value) {
  return value[1];
}
// The low part of an unsigned value.
template <typename T> LIBC_ALWAYS_INLINE constexpr half_width_t<T> lo(T value) {
  return lo(split(value));
}
// The high part of an unsigned value.
template <typename T> LIBC_ALWAYS_INLINE constexpr half_width_t<T> hi(T value) {
  return hi(split(value));
}

// Returns 'a' times 'b' in a DoubleWide<word>. Cannot overflow by construction.
template <typename word>
LIBC_INLINE constexpr DoubleWide<word> mul2(word a, word b) {
  if constexpr (cpp::is_same_v<word, uint8_t>) {
    return split<uint16_t>(uint16_t(a) * uint16_t(b));
  } else if constexpr (cpp::is_same_v<word, uint16_t>) {
    return split<uint32_t>(uint32_t(a) * uint32_t(b));
  }
#ifdef LIBC_TYPES_HAS_INT64
  else if constexpr (cpp::is_same_v<word, uint32_t>) {
    return split<uint64_t>(uint64_t(a) * uint64_t(b));
  }
#endif
#ifdef LIBC_TYPES_HAS_INT128
  else if constexpr (cpp::is_same_v<word, uint64_t>) {
    return split<__uint128_t>(__uint128_t(a) * __uint128_t(b));
  }
#endif
  else {
    using half_word = half_width_t<word>;
    constexpr auto shiftl = [](word value) -> word {
      return value << cpp::numeric_limits<half_word>::digits;
    };
    constexpr auto shiftr = [](word value) -> word {
      return value >> cpp::numeric_limits<half_word>::digits;
    };
    // Here we do a one digit multiplication where 'a' and 'b' are of type
    // word. We split 'a' and 'b' into half words and perform the classic long
    // multiplication with 'a' and 'b' being two-digit numbers.

    //    a      a_hi a_lo
    //  x b => x b_hi b_lo
    // ----    -----------
    //    c         result
    // We convert 'lo' and 'hi' from 'half_word' to 'word' so multiplication
    // doesn't overflow.
    word a_lo = lo(a);
    word b_lo = lo(b);
    word a_hi = hi(a);
    word b_hi = hi(b);
    word step1 = b_lo * a_lo; // no overflow;
    word step2 = b_lo * a_hi; // no overflow;
    word step3 = b_hi * a_lo; // no overflow;
    word step4 = b_hi * a_hi; // no overflow;
    word lo_digit = step1;
    word hi_digit = step4;
    word no_carry = 0;
    word carry = 0;
    [[maybe_unused]] word _ = 0; // unused carry variable.
    lo_digit = LIBC_NAMESPACE::add_with_carry<word>(lo_digit, shiftl(step2),
                                                    no_carry, carry);
    hi_digit =
        LIBC_NAMESPACE::add_with_carry<word>(hi_digit, shiftr(step2), carry, _);
    lo_digit = LIBC_NAMESPACE::add_with_carry<word>(lo_digit, shiftl(step3),
                                                    no_carry, carry);
    hi_digit =
        LIBC_NAMESPACE::add_with_carry<word>(hi_digit, shiftr(step3), carry, _);
    return DoubleWide<word>(lo_digit, hi_digit);
  }
}

// In-place 'dst op= rhs' with operation with carry propagation. Returns carry.
template <typename Function, typename word, size_t N, size_t M>
LIBC_INLINE constexpr word inplace_binop(Function op_with_carry,
                                         cpp::array<word, N> &dst,
                                         const cpp::array<word, M> &rhs) {
  static_assert(N >= M);
  word carry_out = 0;
  for (size_t i = 0; i < N; ++i) {
    const bool has_rhs_value = i < M;
    const word rhs_value = has_rhs_value ? rhs[i] : 0;
    const word carry_in = carry_out;
    dst[i] = op_with_carry(dst[i], rhs_value, carry_in, carry_out);
    // stop early when rhs is over and no carry is to be propagated.
    if (!has_rhs_value && carry_out == 0)
      break;
  }
  return carry_out;
}

// In-place addition. Returns carry.
template <typename word, size_t N, size_t M>
LIBC_INLINE constexpr word add_with_carry(cpp::array<word, N> &dst,
                                          const cpp::array<word, M> &rhs) {
  return inplace_binop(LIBC_NAMESPACE::add_with_carry<word>, dst, rhs);
}

// In-place subtraction. Returns borrow.
template <typename word, size_t N, size_t M>
LIBC_INLINE constexpr word sub_with_borrow(cpp::array<word, N> &dst,
                                           const cpp::array<word, M> &rhs) {
  return inplace_binop(LIBC_NAMESPACE::sub_with_borrow<word>, dst, rhs);
}

// In-place multiply-add. Returns carry.
// i.e., 'dst += b * c'
template <typename word, size_t N>
LIBC_INLINE constexpr word mul_add_with_carry(cpp::array<word, N> &dst, word b,
                                              word c) {
  return add_with_carry(dst, mul2(b, c));
}

// An array of two elements serving as an accumulator during multiword
// computations.
template <typename T> struct Accumulator final : cpp::array<T, 2> {
  using UP = cpp::array<T, 2>;
  LIBC_INLINE constexpr Accumulator() : UP({0, 0}) {}
  LIBC_INLINE constexpr T advance(T carry_in) {
    auto result = UP::front();
    UP::front() = UP::back();
    UP::back() = carry_in;
    return result;
  }
  LIBC_INLINE constexpr T sum() const { return UP::front(); }
  LIBC_INLINE constexpr T carry() const { return UP::back(); }
};

// In-place multiplication by a single word. Returns carry.
template <typename word, size_t N>
LIBC_INLINE constexpr word scalar_multiply_with_carry(cpp::array<word, N> &dst,
                                                      word x) {
  Accumulator<word> acc;
  for (auto &val : dst) {
    const word carry = mul_add_with_carry(acc, val, x);
    val = acc.advance(carry);
  }
  return acc.carry();
}

// Products of up to this many words are fully unrolled. 4 words is enough for
// UInt128, the most used large integer type; larger integers may bloat the code
// too much.
LIBC_INLINE_VAR constexpr size_t MUL_UNROLL_MAX_WORDS = 4;

// Multiplication of 'lhs' by 'rhs' into 'dst'. Returns carry.
// This function is safe to use for signed numbers.
// https://stackoverflow.com/a/20793834
// https://pages.cs.wisc.edu/%7Emarkhill/cs354/Fall2008/beyond354/int.mult.html
template <typename word, size_t O, size_t M, size_t N>
LIBC_INLINE constexpr word multiply_with_carry(cpp::array<word, O> &dst,
                                               const cpp::array<word, M> &lhs,
                                               const cpp::array<word, N> &rhs) {
  static_assert(O >= M + N);
  Accumulator<word> acc;
  auto step = [&](size_t i) {
    const size_t lower_idx = i < N ? 0 : i - N + 1;
    const size_t upper_idx = i < M ? i : M - 1;
    word carry = 0;
    for (size_t j = lower_idx; j <= upper_idx; ++j)
      carry += mul_add_with_carry(acc, lhs[j], rhs[i - j]);
    dst[i] = acc.advance(carry);
  };
  if constexpr (O <= MUL_UNROLL_MAX_WORDS) {
    LIBC_LOOP_UNROLL
    for (size_t i = 0; i < O; ++i)
      step(i);
  } else {
    for (size_t i = 0; i < O; ++i)
      step(i);
  }
  return acc.carry();
}

// Return the low N words of the product (lhs * rhs) mod 2^(N * word_bits)
// without computing the upper N words. Valid for both signed and unsigned
// two's complement operands.
template <typename word, size_t N>
LIBC_INLINE constexpr cpp::array<word, N>
multiply_lo(const cpp::array<word, N> &lhs, const cpp::array<word, N> &rhs) {
  // Avoid signed int promotion overflow when multiplying narrow unsigned words
  // such as uint16_t.
  using mul_t = cpp::conditional_t<(sizeof(word) < sizeof(unsigned int)),
                                   unsigned int, word>;
  if constexpr (N == 1) {
    // Single-word product: dst[0] = (lhs[0] * rhs[0]) mod 2^W.
    return {static_cast<word>(static_cast<mul_t>(lhs[0]) *
                              static_cast<mul_t>(rhs[0]))};
  } else if constexpr (N == 2) {
    // Two-word product mod 2^(2*W):
    //   p00 = lhs[0] * rhs[0]
    //   dst[0] = p00[0]
    //   dst[1] = (p00[1] + lhs[0] * rhs[1] + lhs[1] * rhs[0]) mod 2^W
    auto p00 = mul2(lhs[0], rhs[0]);
    mul_t hi = static_cast<mul_t>(p00[1]) +
               static_cast<mul_t>(lhs[0]) * static_cast<mul_t>(rhs[1]) +
               static_cast<mul_t>(lhs[1]) * static_cast<mul_t>(rhs[0]);
    return {p00[0], static_cast<word>(hi)};
  } else {
    // General N >= 3: accumulate the low N - 1 columns with full carry
    // propagation.
    cpp::array<word, N> dst{};
    Accumulator<word> acc;
    auto step = [&](size_t i) {
      word carry = 0;
      for (size_t j = 0; j <= i; ++j)
        carry += mul_add_with_carry(acc, lhs[j], rhs[i - j]);
      dst[i] = acc.advance(carry);
    };
    if constexpr (N <= MUL_UNROLL_MAX_WORDS) {
      LIBC_LOOP_UNROLL
      for (size_t i = 0; i < N - 1; ++i)
        step(i);
    } else {
      for (size_t i = 0; i < N - 1; ++i)
        step(i);
    }
    // Top word needs only the carry-in plus low word products mod 2^W:
    //   dst[N - 1] = (acc.sum() + sum_{j=0}^{N-1} lhs[j] * rhs[N - 1 - j])
    //                mod 2^W
    mul_t top = static_cast<mul_t>(acc.sum());
    for (size_t j = 0; j < N; ++j)
      top += static_cast<mul_t>(lhs[j]) * static_cast<mul_t>(rhs[N - 1 - j]);
    dst[N - 1] = static_cast<word>(top);
    return dst;
  }
}

template <typename word, size_t N>
LIBC_ALWAYS_INLINE constexpr void quick_mul_hi(cpp::array<word, N> &dst,
                                               const cpp::array<word, N> &lhs,
                                               const cpp::array<word, N> &rhs) {
  if constexpr (N == 1) {
    if constexpr (cpp::is_same_v<word, uint8_t>) {
      dst[0] = hi<uint16_t>(uint16_t(lhs[0]) * uint16_t(rhs[0]));
    } else if constexpr (cpp::is_same_v<word, uint16_t>) {
      dst[0] = hi<uint32_t>(uint32_t(lhs[0]) * uint32_t(rhs[0]));
    }
#ifdef LIBC_TYPES_HAS_INT64
    else if constexpr (cpp::is_same_v<word, uint32_t>) {
      dst[0] = hi<uint64_t>(uint64_t(lhs[0]) * uint64_t(rhs[0]));
    }
#endif // LIBC_TYPES_HAS_INT64
#ifdef LIBC_TYPES_HAS_INT128
    else if constexpr (cpp::is_same_v<word, uint64_t>) {
      dst[0] = hi<__uint128_t>(__uint128_t(lhs[0]) * __uint128_t(rhs[0]));
    }
#endif // LIBC_TYPES_HAS_INT128
    else {
      // Split the single word into half-words and perform 3 half-word
      // multiplications instead of 4.
      word a = lhs[0];
      word b = rhs[0];
      word a_lo = lo(a);
      word a_hi = hi(a);
      word b_lo = lo(b);
      word b_hi = hi(b);
      word t1 = a_hi * b_lo;
      word t2 = a_lo * b_hi + lo(t1);
      dst[0] = a_hi * b_hi + hi(t1) + hi(t2);
    }
    return;
  }
  Accumulator<word> acc;
  word carry = 0;
  // First round of accumulation for those at N - 1 in the full product.
  for (size_t i = 0; i < N; ++i)
    carry += mul_add_with_carry(acc, lhs[i], rhs[N - 1 - i]);
  for (size_t i = N; i < 2 * N - 1; ++i) {
    acc.advance(carry);
    carry = 0;
    for (size_t j = i - N + 1; j < N; ++j)
      carry += mul_add_with_carry(acc, lhs[j], rhs[i - j]);
    dst[i - N] = acc.sum();
  }
  dst.back() = acc.carry();
}

template <typename word, size_t N>
LIBC_INLINE constexpr bool is_negative(const cpp::array<word, N> &array) {
  constexpr size_t WORD_BITS = cpp::numeric_limits<word>::digits;
  return (array.back() >> (WORD_BITS - 1)) != 0;
}
// An enum for the shift function below.
enum Direction { LEFT, RIGHT };

// A bitwise shift on an array of elements.
// 'offset' must be less than TOTAL_BITS (i.e., sizeof(word) * CHAR_BIT * N)
// otherwise the behavior is undefined.
template <Direction direction, bool is_signed, typename word, size_t N>
LIBC_INLINE constexpr cpp::array<word, N> shift(cpp::array<word, N> array,
                                                size_t offset) {
  static_assert(direction == LEFT || direction == RIGHT);
  constexpr size_t WORD_BITS = cpp::numeric_limits<word>::digits;
#if LIBC_HAS_BUILTIN_BIT_CAST
#ifdef LIBC_TYPES_HAS_INT128
  constexpr size_t TOTAL_BITS = N * WORD_BITS;
  if constexpr (TOTAL_BITS == 128 &&
                __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__) {
    using type = cpp::conditional_t<is_signed, __int128_t, __uint128_t>;
    auto tmp = cpp::bit_cast<type>(array);
    if constexpr (direction == LEFT)
      tmp <<= offset;
    else
      tmp >>= offset;
    return cpp::bit_cast<cpp::array<word, N>>(tmp);
  }
#endif
#endif // LIBC_HAS_BUILTIN_BIT_CAST

  if (LIBC_UNLIKELY(offset == 0))
    return array;
  const bool is_neg = is_signed && is_negative(array);
  constexpr auto at = [](size_t index) -> int {
    // reverse iteration when direction == LEFT.
    if constexpr (direction == LEFT)
      return int(N) - int(index) - 1;
    return int(index);
  };
  const auto safe_get_at = [&](size_t index) -> word {
    // return appropriate value when accessing out of bound elements.
    const int i = at(index);
    if (i < 0)
      return 0;
    if (i >= int(N))
      return is_neg ? cpp::numeric_limits<word>::max() : 0;
    return array[static_cast<unsigned>(i)];
  };
  const size_t index_offset = offset / WORD_BITS;
  const size_t bit_offset = offset % WORD_BITS;
#ifdef LIBC_COMPILER_IS_CLANG
  __builtin_assume(index_offset < N);
#endif
  cpp::array<word, N> out = {};
  for (size_t index = 0; index < N; ++index) {
    const word part1 = safe_get_at(index + index_offset);
    const word part2 = safe_get_at(index + index_offset + 1);
    word &dst = out[static_cast<unsigned>(at(index))];
    if (bit_offset == 0)
      dst = part1; // no crosstalk between parts.
    else if constexpr (direction == LEFT)
      dst = static_cast<word>((part1 << bit_offset) |
                              (part2 >> (WORD_BITS - bit_offset)));
    else
      dst = static_cast<word>((part1 >> bit_offset) |
                              (part2 << (WORD_BITS - bit_offset)));
  }
  return out;
}

#define DECLARE_COUNTBIT(NAME, INDEX_EXPR)                                     \
  template <typename word, size_t N>                                           \
  LIBC_INLINE constexpr int NAME(const cpp::array<word, N> &val) {             \
    int bit_count = 0;                                                         \
    for (size_t i = 0; i < N; ++i) {                                           \
      const int word_count = cpp::NAME<word>(val[INDEX_EXPR]);                 \
      bit_count += word_count;                                                 \
      if (word_count != cpp::numeric_limits<word>::digits)                     \
        break;                                                                 \
    }                                                                          \
    return bit_count;                                                          \
  }

DECLARE_COUNTBIT(countr_zero, i)         // iterating forward
DECLARE_COUNTBIT(countr_one, i)          // iterating forward
DECLARE_COUNTBIT(countl_zero, N - i - 1) // iterating backward
DECLARE_COUNTBIT(countl_one, N - i - 1)  // iterating backward

} // namespace multiword

template <size_t Bits, bool Signed, typename WordType = uint64_t>
struct BigInt {
private:
  static_assert(cpp::is_integral_v<WordType> && cpp::is_unsigned_v<WordType>,
                "WordType must be unsigned integer.");

  struct Division {
    BigInt quotient{};
    BigInt remainder{};
  };

public:
  using word_type = WordType;
  using unsigned_type = BigInt<Bits, false, word_type>;
  using signed_type = BigInt<Bits, true, word_type>;

  LIBC_INLINE_VAR static constexpr bool SIGNED = Signed;
  LIBC_INLINE_VAR static constexpr size_t BITS = Bits;
  LIBC_INLINE_VAR
  static constexpr size_t WORD_SIZE = sizeof(WordType) * CHAR_BIT;

  static_assert(Bits > 0 && Bits % WORD_SIZE == 0,
                "Number of bits in BigInt should be a multiple of WORD_SIZE.");

  LIBC_INLINE_VAR static constexpr size_t WORD_COUNT = Bits / WORD_SIZE;

  cpp::array<WordType, WORD_COUNT> val;

  LIBC_INLINE constexpr BigInt() = default;

  LIBC_INLINE constexpr BigInt(const BigInt &other) = default;

  template <size_t OtherBits, bool OtherSigned, typename OtherWordType>
  LIBC_INLINE constexpr BigInt(
      const BigInt<OtherBits, OtherSigned, OtherWordType> &other)
      : val{} {
    using BigIntOther = BigInt<OtherBits, OtherSigned, OtherWordType>;
    [[maybe_unused]] const bool should_sign_extend = Signed && other.is_neg();

    static_assert(!(Bits == OtherBits && WORD_SIZE != BigIntOther::WORD_SIZE) &&
                  "This is currently untested for casting between bigints with "
                  "the same bit width but different word sizes.");

    if constexpr (BigIntOther::WORD_SIZE < WORD_SIZE) {
      // OtherWordType is smaller
      constexpr size_t WORD_SIZE_RATIO = WORD_SIZE / BigIntOther::WORD_SIZE;
      static_assert(
          (WORD_SIZE % BigIntOther::WORD_SIZE) == 0 &&
          "Word types must be multiples of each other for correct conversion.");
      if constexpr (OtherBits >= Bits) { // truncate
        // for each big word
        for (size_t i = 0; i < WORD_COUNT; ++i) {
          WordType cur_word = 0;
          // combine WORD_SIZE_RATIO small words into a big word
          for (size_t j = 0; j < WORD_SIZE_RATIO; ++j)
            cur_word |= static_cast<WordType>(other[(i * WORD_SIZE_RATIO) + j])
                        << (BigIntOther::WORD_SIZE * j);

          val[i] = cur_word;
        }
      } else { // zero or sign extend
        size_t i = 0;
        WordType cur_word = 0;
        // for each small word
        for (; i < BigIntOther::WORD_COUNT; ++i) {
          // combine WORD_SIZE_RATIO small words into a big word
          cur_word |= static_cast<WordType>(other[i])
                      << (BigIntOther::WORD_SIZE * (i % WORD_SIZE_RATIO));
          // if we've completed a big word, copy it into place and reset
          if ((i % WORD_SIZE_RATIO) == WORD_SIZE_RATIO - 1) {
            val[i / WORD_SIZE_RATIO] = cur_word;
            cur_word = 0;
          }
        }
        // Pretend there are extra words of the correct sign extension as needed

        const WordType extension_bits =
            should_sign_extend ? cpp::numeric_limits<WordType>::max()
                               : cpp::numeric_limits<WordType>::min();
        if ((i % WORD_SIZE_RATIO) != 0) {
          cur_word |= static_cast<WordType>(extension_bits)
                      << (BigIntOther::WORD_SIZE * (i % WORD_SIZE_RATIO));
        }
        // Copy the last word into place.
        val[(i / WORD_SIZE_RATIO)] = cur_word;
        extend((i / WORD_SIZE_RATIO) + 1, should_sign_extend);
      }
    } else if constexpr (BigIntOther::WORD_SIZE == WORD_SIZE) {
      if constexpr (OtherBits >= Bits) { // truncate
        for (size_t i = 0; i < WORD_COUNT; ++i)
          val[i] = other[i];
      } else { // zero or sign extend
        size_t i = 0;
        for (; i < BigIntOther::WORD_COUNT; ++i)
          val[i] = other[i];
        extend(i, should_sign_extend);
      }
    } else {
      // OtherWordType is bigger.
      constexpr size_t WORD_SIZE_RATIO = BigIntOther::WORD_SIZE / WORD_SIZE;
      static_assert(
          (BigIntOther::WORD_SIZE % WORD_SIZE) == 0 &&
          "Word types must be multiples of each other for correct conversion.");
      if constexpr (OtherBits >= Bits) { // truncate
        // for each small word
        for (size_t i = 0; i < WORD_COUNT; ++i) {
          // split each big word into WORD_SIZE_RATIO small words
          val[i] = static_cast<WordType>(other[i / WORD_SIZE_RATIO] >>
                                         ((i % WORD_SIZE_RATIO) * WORD_SIZE));
        }
      } else { // zero or sign extend
        size_t i = 0;
        // for each big word
        for (; i < BigIntOther::WORD_COUNT; ++i) {
          // split each big word into WORD_SIZE_RATIO small words
          for (size_t j = 0; j < WORD_SIZE_RATIO; ++j)
            val[(i * WORD_SIZE_RATIO) + j] =
                static_cast<WordType>(other[i] >> (j * WORD_SIZE));
        }
        extend(i * WORD_SIZE_RATIO, should_sign_extend);
      }
    }
  }

  // Construct a BigInt from a C array.
  template <size_t N>
  LIBC_INLINE constexpr BigInt(const WordType (&nums)[N]) : val{} {
    static_assert(N == WORD_COUNT);
    for (size_t i = 0; i < WORD_COUNT; ++i)
      val[i] = nums[i];
  }

  LIBC_INLINE constexpr explicit BigInt(
      const cpp::array<WordType, WORD_COUNT> &words)
      : val{} {
    val = words;
  }

  // Initialize the low words from |v| and zero- or sign-extend the upper words
  // without early-exit branches so the compiler can fold known upper words in
  // widening operations.
  template <typename T, typename = cpp::enable_if_t<cpp::is_integral_v<T>>>
  LIBC_INLINE constexpr BigInt(T v) : val{} {
    constexpr size_t T_SIZE = sizeof(T) * CHAR_BIT;
    WordType ext = 0;
    if constexpr (cpp::is_signed_v<T>)
      ext = (v < 0) ? cpp::numeric_limits<WordType>::max() : WordType(0);
    if constexpr (T_SIZE <= WORD_SIZE) {
      // Value fits in one word; static_cast sign-extends negative T to
      // WordType.
      val[0] = static_cast<WordType>(v);
      for (size_t i = 1; i < WORD_COUNT; ++i)
        val[i] = ext;
    } else {
      // Split |v| across min(WORD_COUNT, ceil(T_SIZE / WORD_SIZE)) low words,
      // then fill any remaining upper words with the extension word.
      constexpr size_t T_WORDS = (T_SIZE + WORD_SIZE - 1) / WORD_SIZE;
      constexpr size_t COPY_WORDS = WORD_COUNT < T_WORDS ? WORD_COUNT : T_WORDS;
      for (size_t i = 0; i < COPY_WORDS; ++i) {
        val[i] = static_cast<WordType>(v);
        if (i + 1 < COPY_WORDS)
          v >>= WORD_SIZE;
      }
      for (size_t i = COPY_WORDS; i < WORD_COUNT; ++i)
        val[i] = ext;
    }
  }
  LIBC_INLINE constexpr BigInt &operator=(const BigInt &other) = default;

  // constants
  LIBC_INLINE static constexpr BigInt zero() { return BigInt(); }
  LIBC_INLINE static constexpr BigInt one() { return BigInt(1); }
  LIBC_INLINE static constexpr BigInt all_ones() { return ~zero(); }
  LIBC_INLINE static constexpr BigInt min() {
    BigInt out{};
    if constexpr (SIGNED)
      out.set_msb();
    return out;
  }
  LIBC_INLINE static constexpr BigInt max() {
    BigInt out = all_ones();
    if constexpr (SIGNED)
      out.clear_msb();
    return out;
  }

  // TODO: Reuse the Sign type.
  LIBC_INLINE constexpr bool is_neg() const { return SIGNED && get_msb(); }

  template <size_t OtherBits, bool OtherSigned, typename OtherWordType>
  LIBC_INLINE constexpr explicit
  operator BigInt<OtherBits, OtherSigned, OtherWordType>() const {
    return BigInt<OtherBits, OtherSigned, OtherWordType>(this);
  }

  template <typename T> LIBC_INLINE constexpr explicit operator T() const {
    return to<T>();
  }

  template <typename T>
  LIBC_INLINE constexpr cpp::enable_if_t<
      cpp::is_integral_v<T> && !cpp::is_same_v<T, bool>, T>
  to() const {
    constexpr size_t T_SIZE = sizeof(T) * CHAR_BIT;
    T lo = static_cast<T>(val[0]);
    if constexpr (T_SIZE <= WORD_SIZE)
      return lo;
    constexpr size_t MAX_COUNT =
        T_SIZE > Bits ? WORD_COUNT : T_SIZE / WORD_SIZE;
    for (size_t i = 1; i < MAX_COUNT; ++i)
      lo += static_cast<T>(static_cast<T>(val[i]) << (WORD_SIZE * i));
    if constexpr (Signed && (T_SIZE > Bits)) {
      // Extend sign for negative numbers.
      constexpr T MASK = (~T(0) << Bits);
      if (is_neg())
        lo |= MASK;
    }
    return lo;
  }

  LIBC_INLINE constexpr explicit operator bool() const { return !is_zero(); }

  LIBC_INLINE constexpr bool is_zero() const {
    for (auto part : val)
      if (part != 0)
        return false;
    return true;
  }

  // Add 'rhs' to this number and store the result in this number.
  // Returns the carry value produced by the addition operation.
  LIBC_INLINE constexpr WordType add_overflow(const BigInt &rhs) {
    return multiword::add_with_carry(val, rhs.val);
  }

  LIBC_INLINE constexpr BigInt operator+(const BigInt &other) const {
    BigInt result = *this;
    result.add_overflow(other);
    return result;
  }

  // This will only apply when initializing a variable from constant values, so
  // it will always use the constexpr version of add_with_carry.
  LIBC_INLINE constexpr BigInt operator+(BigInt &&other) const {
    // We use addition commutativity to reuse 'other' and prevent allocation.
    other.add_overflow(*this); // Returned carry value is ignored.
    return other;
  }

  LIBC_INLINE constexpr BigInt &operator+=(const BigInt &other) {
    add_overflow(other); // Returned carry value is ignored.
    return *this;
  }

  // Subtract 'rhs' to this number and store the result in this number.
  // Returns the carry value produced by the subtraction operation.
  LIBC_INLINE constexpr WordType sub_overflow(const BigInt &rhs) {
    return multiword::sub_with_borrow(val, rhs.val);
  }

  LIBC_INLINE constexpr BigInt operator-(const BigInt &other) const {
    BigInt result = *this;
    result.sub_overflow(other); // Returned carry value is ignored.
    return result;
  }

  LIBC_INLINE constexpr BigInt operator-(BigInt &&other) const {
    BigInt result = *this;
    result.sub_overflow(other); // Returned carry value is ignored.
    return result;
  }

  LIBC_INLINE constexpr BigInt &operator-=(const BigInt &other) {
    // TODO(lntue): Set overflow flag / errno when carry is true.
    sub_overflow(other); // Returned carry value is ignored.
    return *this;
  }

  // Multiply this number with x and store the result in this number.
  LIBC_INLINE constexpr WordType mul(WordType x) {
    return multiword::scalar_multiply_with_carry(val, x);
  }

  // Return the full product.
  template <size_t OtherBits>
  LIBC_INLINE constexpr auto
  ful_mul(const BigInt<OtherBits, Signed, WordType> &other) const {
    BigInt<Bits + OtherBits, Signed, WordType> result{};
    multiword::multiply_with_carry(result.val, val, other.val);
    return result;
  }

  LIBC_INLINE constexpr BigInt operator*(const BigInt &other) const {
    return BigInt(multiword::multiply_lo(val, other.val));
  }

  // Fast hi part of the full product.  The normal product `operator*` returns
  // `Bits` least significant bits of the full product, while this function will
  // approximate `Bits` most significant bits of the full product with errors
  // bounded by:
  //   0 <= (a.full_mul(b) >> Bits) - a.quick_mul_hi(b)) <= max(WORD_COUNT - 1,
  //   1)
  // (when WORD_COUNT == 1 and WordType is natively supported by a double-width
  // integer type, the error is 0; otherwise when split into half-words, the
  // error is bounded by 1).
  //
  // An example usage of this is to quickly (but less accurately) compute the
  // product of (normalized) mantissas of floating point numbers:
  //   (mant_1, mant_2) -> quick_mul_hi -> normalize leading bit
  // is much more efficient than:
  //   (mant_1, mant_2) -> ful_mul -> normalize leading bit
  //                    -> convert back to same Bits width by shifting/rounding,
  // especially for higher precisions.
  //
  // Performance summary:
  //   Number of 64-bit x 64-bit -> 128-bit multiplications performed.
  //   Bits  WORD_COUNT  ful_mul  quick_mul_hi  Error bound
  //     64      1         1           1            0 (1 without int128)
  //    128      2         4           3            1
  //    196      3         9           6            2
  //    256      4        16          10            3
  //    512      8        64          36            7
  LIBC_ALWAYS_INLINE constexpr BigInt quick_mul_hi(const BigInt &other) const {
    BigInt result{};
    multiword::quick_mul_hi(result.val, val, other.val);
    return result;
  }

  // BigInt(x).pow_n(n) computes x ^ n.
  // Note 0 ^ 0 == 1.
  LIBC_INLINE constexpr void pow_n(uint64_t power) {
    static_assert(!Signed);
    BigInt result = one();
    BigInt cur_power = *this;
    while (power > 0) {
      if ((power % 2) > 0)
        result *= cur_power;
      power >>= 1;
      cur_power *= cur_power;
    }
    *this = result;
  }

  // Performs inplace signed / unsigned division. Returns remainder if not
  // dividing by zero.
  // For signed numbers it behaves like C++ signed integer division.
  // That is by truncating the fractionnal part
  // https://stackoverflow.com/a/3602857
  LIBC_INLINE constexpr cpp::optional<BigInt> div(const BigInt &divider) {
    if (LIBC_UNLIKELY(divider.is_zero()))
      return cpp::nullopt;
    if (LIBC_UNLIKELY(divider == BigInt::one()))
      return BigInt::zero();
    Division result;
    if constexpr (SIGNED)
      result = divide_signed(*this, divider);
    else
      result = divide_unsigned(*this, divider);
    *this = result.quotient;
    return result.remainder;
  }

  // Efficiently perform BigInt / (x * 2^e), where x is a half-word-size
  // unsigned integer, and return the remainder. The main idea is as follow:
  //   Let q = y / (x * 2^e) be the quotient, and
  //       r = y % (x * 2^e) be the remainder.
  //   First, notice that:
  //     r % (2^e) = y % (2^e),
  // so we just need to focus on all the bits of y that is >= 2^e.
  //   To speed up the shift-and-add steps, we only use x as the divisor, and
  // performing 32-bit shiftings instead of bit-by-bit shiftings.
  //   Since the remainder of each division step < x < 2^(WORD_SIZE / 2), the
  // computation of each step is now properly contained within WordType.
  //   And finally we perform some extra alignment steps for the remaining bits.
  LIBC_INLINE constexpr cpp::optional<BigInt>
  div_uint_half_times_pow_2(multiword::half_width_t<WordType> x, size_t e) {
    BigInt remainder{};
    if (x == 0)
      return cpp::nullopt;
    if (e >= Bits) {
      remainder = *this;
      *this = BigInt<Bits, false, WordType>();
      return remainder;
    }
    BigInt quotient{};
    WordType x_word = static_cast<WordType>(x);
    constexpr size_t LOG2_WORD_SIZE =
        static_cast<size_t>(cpp::bit_width(WORD_SIZE) - 1);
    constexpr size_t HALF_WORD_SIZE = WORD_SIZE >> 1;
    constexpr WordType HALF_MASK = ((WordType(1) << HALF_WORD_SIZE) - 1);
    // lower = smallest multiple of WORD_SIZE that is >= e.
    size_t lower = ((e >> LOG2_WORD_SIZE) + ((e & (WORD_SIZE - 1)) != 0))
                   << LOG2_WORD_SIZE;
    // lower_pos is the index of the closest WORD_SIZE-bit chunk >= 2^e.
    size_t lower_pos = lower / WORD_SIZE;
    // Keep track of current remainder mod x * 2^(32*i)
    WordType rem = 0;
    // pos is the index of the current 64-bit chunk that we are processing.
    size_t pos = WORD_COUNT;

    // TODO: look into if constexpr(Bits > 256) skip leading zeroes.

    for (size_t q_pos = WORD_COUNT - lower_pos; q_pos > 0; --q_pos) {
      // q_pos is 1 + the index of the current WORD_SIZE-bit chunk of the
      // quotient being processed. Performing the division / modulus with
      // divisor:
      //   x * 2^(WORD_SIZE*q_pos - WORD_SIZE/2),
      // i.e. using the upper (WORD_SIZE/2)-bit of the current WORD_SIZE-bit
      // chunk.
      rem <<= HALF_WORD_SIZE;
      rem += val[--pos] >> HALF_WORD_SIZE;
      WordType q_tmp = rem / x_word;
      rem %= x_word;

      // Performing the division / modulus with divisor:
      //   x * 2^(WORD_SIZE*(q_pos - 1)),
      // i.e. using the lower (WORD_SIZE/2)-bit of the current WORD_SIZE-bit
      // chunk.
      rem <<= HALF_WORD_SIZE;
      rem += val[pos] & HALF_MASK;
      quotient.val[q_pos - 1] = (q_tmp << HALF_WORD_SIZE) + rem / x_word;
      rem %= x_word;
    }

    // So far, what we have is:
    //   quotient = y / (x * 2^lower), and
    //        rem = (y % (x * 2^lower)) / 2^lower.
    // If (lower > e), we will need to perform an extra adjustment of the
    // quotient and remainder, namely:
    //   y / (x * 2^e) = [ y / (x * 2^lower) ] * 2^(lower - e) +
    //                   + (rem * 2^(lower - e)) / x
    //   (y % (x * 2^e)) / 2^e = (rem * 2^(lower - e)) % x
    size_t last_shift = lower - e;

    if (last_shift > 0) {
      // quotient * 2^(lower - e)
      quotient <<= last_shift;
      WordType q_tmp = 0;
      WordType d = val[--pos];
      if (last_shift >= HALF_WORD_SIZE) {
        // The shifting (rem * 2^(lower - e)) might overflow WordTyoe, so we
        // perform a HALF_WORD_SIZE-bit shift first.
        rem <<= HALF_WORD_SIZE;
        rem += d >> HALF_WORD_SIZE;
        d &= HALF_MASK;
        q_tmp = rem / x_word;
        rem %= x_word;
        last_shift -= HALF_WORD_SIZE;
      } else {
        // Only use the upper HALF_WORD_SIZE-bit of the current WORD_SIZE-bit
        // chunk.
        d >>= HALF_WORD_SIZE;
      }

      if (last_shift > 0) {
        rem <<= HALF_WORD_SIZE;
        rem += d;
        q_tmp <<= last_shift;
        x_word <<= HALF_WORD_SIZE - last_shift;
        q_tmp += rem / x_word;
        rem %= x_word;
      }

      quotient.val[0] += q_tmp;

      if (lower - e <= HALF_WORD_SIZE) {
        // The remainder rem * 2^(lower - e) might overflow to the higher
        // WORD_SIZE-bit chunk.
        if (pos < WORD_COUNT - 1) {
          remainder[pos + 1] = rem >> HALF_WORD_SIZE;
        }
        remainder[pos] = (rem << HALF_WORD_SIZE) + (val[pos] & HALF_MASK);
      } else {
        remainder[pos] = rem;
      }

    } else {
      remainder[pos] = rem;
    }

    // Set the remaining lower bits of the remainder.
    for (; pos > 0; --pos) {
      remainder[pos - 1] = val[pos - 1];
    }

    *this = quotient;
    return remainder;
  }

  LIBC_INLINE constexpr BigInt operator/(const BigInt &other) const {
    BigInt result(*this);
    result.div(other);
    return result;
  }

  LIBC_INLINE constexpr BigInt &operator/=(const BigInt &other) {
    div(other);
    return *this;
  }

  LIBC_INLINE constexpr BigInt operator%(const BigInt &other) const {
    BigInt result(*this);
    return *result.div(other);
  }

  LIBC_INLINE constexpr BigInt operator%=(const BigInt &other) {
    *this = *this % other;
    return *this;
  }

  LIBC_INLINE constexpr BigInt &operator*=(const BigInt &other) {
    *this = *this * other;
    return *this;
  }

  LIBC_INLINE constexpr BigInt &operator<<=(size_t s) {
    val = multiword::shift<multiword::LEFT, SIGNED>(val, s);
    return *this;
  }

  LIBC_INLINE constexpr BigInt operator<<(size_t s) const {
    return BigInt(multiword::shift<multiword::LEFT, SIGNED>(val, s));
  }

  LIBC_INLINE constexpr BigInt &operator>>=(size_t s) {
    val = multiword::shift<multiword::RIGHT, SIGNED>(val, s);
    return *this;
  }

  LIBC_INLINE constexpr BigInt operator>>(size_t s) const {
    return BigInt(multiword::shift<multiword::RIGHT, SIGNED>(val, s));
  }

#define DEFINE_BINOP(OP)                                                       \
  LIBC_INLINE friend constexpr BigInt operator OP(const BigInt &lhs,           \
                                                  const BigInt &rhs) {         \
    BigInt result{};                                                           \
    for (size_t i = 0; i < WORD_COUNT; ++i)                                    \
      result[i] = lhs[i] OP rhs[i];                                            \
    return result;                                                             \
  }                                                                            \
  LIBC_INLINE friend constexpr BigInt operator OP## =                          \
      (BigInt & lhs, const BigInt &rhs) {                                      \
    for (size_t i = 0; i < WORD_COUNT; ++i)                                    \
      lhs[i] OP## = rhs[i];                                                    \
    return lhs;                                                                \
  }

  DEFINE_BINOP(&) // & and &=
  DEFINE_BINOP(|) // | and |=
  DEFINE_BINOP(^) // ^ and ^=
#undef DEFINE_BINOP

  LIBC_INLINE constexpr BigInt operator~() const {
    BigInt result{};
    for (size_t i = 0; i < WORD_COUNT; ++i)
      result[i] = static_cast<WordType>(~val[i]);
    return result;
  }

  LIBC_INLINE constexpr BigInt operator-() const {
    BigInt result(*this);
    result.negate();
    return result;
  }

  LIBC_INLINE friend constexpr bool operator==(const BigInt &lhs,
                                               const BigInt &rhs) {
    for (size_t i = 0; i < WORD_COUNT; ++i)
      if (lhs.val[i] != rhs.val[i])
        return false;
    return true;
  }

  LIBC_INLINE friend constexpr bool operator!=(const BigInt &lhs,
                                               const BigInt &rhs) {
    return !(lhs == rhs);
  }

  LIBC_INLINE friend constexpr bool operator>(const BigInt &lhs,
                                              const BigInt &rhs) {
    return cmp(lhs, rhs) > 0;
  }
  LIBC_INLINE friend constexpr bool operator>=(const BigInt &lhs,
                                               const BigInt &rhs) {
    return cmp(lhs, rhs) >= 0;
  }
  LIBC_INLINE friend constexpr bool operator<(const BigInt &lhs,
                                              const BigInt &rhs) {
    return cmp(lhs, rhs) < 0;
  }
  LIBC_INLINE friend constexpr bool operator<=(const BigInt &lhs,
                                               const BigInt &rhs) {
    return cmp(lhs, rhs) <= 0;
  }

  LIBC_INLINE constexpr BigInt &operator++() {
    increment();
    return *this;
  }

  LIBC_INLINE constexpr BigInt operator++(int) {
    BigInt oldval(*this);
    increment();
    return oldval;
  }

  LIBC_INLINE constexpr BigInt &operator--() {
    decrement();
    return *this;
  }

  LIBC_INLINE constexpr BigInt operator--(int) {
    BigInt oldval(*this);
    decrement();
    return oldval;
  }

  // Return the i-th word of the number.
  LIBC_INLINE constexpr const WordType &operator[](size_t i) const {
    return val[i];
  }

  // Return the i-th word of the number.
  LIBC_INLINE constexpr WordType &operator[](size_t i) { return val[i]; }

  // Return the i-th bit of the number.
  LIBC_INLINE constexpr bool get_bit(size_t i) const {
    const size_t word_index = i / WORD_SIZE;
    return 1 & (val[word_index] >> (i % WORD_SIZE));
  }

  // Set the i-th bit of the number.
  LIBC_INLINE constexpr void set_bit(size_t i) {
    const size_t word_index = i / WORD_SIZE;
    val[word_index] |= WordType(1) << (i % WORD_SIZE);
  }

private:
  LIBC_INLINE friend constexpr int cmp(const BigInt &lhs, const BigInt &rhs) {
    constexpr auto compare = [](WordType a, WordType b) {
      return a == b ? 0 : a > b ? 1 : -1;
    };
    if constexpr (Signed) {
      const bool lhs_is_neg = lhs.is_neg();
      const bool rhs_is_neg = rhs.is_neg();
      if (lhs_is_neg != rhs_is_neg)
        return rhs_is_neg ? 1 : -1;
    }
    for (size_t i = WORD_COUNT; i-- > 0;)
      if (auto cmp = compare(lhs[i], rhs[i]); cmp != 0)
        return cmp;
    return 0;
  }

  LIBC_INLINE constexpr void bitwise_not() {
    for (auto &part : val)
      part = static_cast<WordType>(~part);
  }

  LIBC_INLINE constexpr void negate() {
    bitwise_not();
    increment();
  }

  LIBC_INLINE constexpr void increment() {
    multiword::add_with_carry(val, cpp::array<WordType, 1>{1});
  }

  LIBC_INLINE constexpr void decrement() {
    multiword::sub_with_borrow(val, cpp::array<WordType, 1>{1});
  }

  LIBC_INLINE constexpr void extend(size_t index, bool is_neg) {
    const WordType value = is_neg ? cpp::numeric_limits<WordType>::max()
                                  : cpp::numeric_limits<WordType>::min();
    for (size_t i = index; i < WORD_COUNT; ++i)
      val[i] = value;
  }

  LIBC_INLINE constexpr bool get_msb() const {
    return val.back() >> (WORD_SIZE - 1);
  }

  LIBC_INLINE constexpr void set_msb() {
    val.back() |= mask_leading_ones<WordType, 1>();
  }

  LIBC_INLINE constexpr void clear_msb() {
    val.back() &= mask_trailing_ones<WordType, WORD_SIZE - 1>();
  }
  LIBC_INLINE constexpr static Division divide_unsigned(const BigInt &dividend,
                                                        const BigInt &divider) {
    BigInt remainder = dividend;
    BigInt quotient{};
    if (remainder >= divider) {
      BigInt subtractor = divider;
      int cur_bit = multiword::countl_zero(subtractor.val) -
                    multiword::countl_zero(remainder.val);
      subtractor <<= static_cast<size_t>(cur_bit);
      for (; cur_bit >= 0 && remainder > 0; --cur_bit, subtractor >>= 1) {
        if (remainder < subtractor)
          continue;
        remainder -= subtractor;
        quotient.set_bit(static_cast<size_t>(cur_bit));
      }
    }
    return Division{quotient, remainder};
  }

  LIBC_INLINE constexpr static Division divide_signed(const BigInt &dividend,
                                                      const BigInt &divider) {
    // Special case because it is not possible to negate the min value of a
    // signed integer.
    if (dividend == min() && divider == min())
      return Division{one(), zero()};
    // 1. Convert the dividend and divisor to unsigned representation.
    unsigned_type udividend(dividend);
    unsigned_type udivider(divider);
    // 2. Negate the dividend if it's negative, and similarly for the divisor.
    const bool dividend_is_neg = dividend.is_neg();
    const bool divider_is_neg = divider.is_neg();
    if (dividend_is_neg)
      udividend.negate();
    if (divider_is_neg)
      udivider.negate();
    // 3. Use unsigned multiword division algorithm.
    const auto unsigned_result = divide_unsigned(udividend, udivider);
    // 4. Convert the quotient and remainder to signed representation.
    Division result;
    result.quotient = signed_type(unsigned_result.quotient);
    result.remainder = signed_type(unsigned_result.remainder);
    // 5. Negate the quotient if the dividend and divisor had opposite signs.
    if (dividend_is_neg != divider_is_neg)
      result.quotient.negate();
    // 6. Negate the remainder if the dividend was negative.
    if (dividend_is_neg)
      result.remainder.negate();
    return result;
  }

  friend signed_type;
  friend unsigned_type;
};

namespace internal {
// We default BigInt's WordType to 'uint64_t' or 'uint32_t' depending on type
// availability.
template <size_t Bits>
struct WordTypeSelector : cpp::type_identity<
#ifdef LIBC_TYPES_HAS_INT64
                              uint64_t
#else
                              uint32_t
#endif // LIBC_TYPES_HAS_INT64
                              > {
};
// Except if we request 16 or 32 bits explicitly.
template <> struct WordTypeSelector<16> : cpp::type_identity<uint16_t> {};
template <> struct WordTypeSelector<32> : cpp::type_identity<uint32_t> {};
template <> struct WordTypeSelector<96> : cpp::type_identity<uint32_t> {};

template <size_t Bits>
using WordTypeSelectorT = typename WordTypeSelector<Bits>::type;
} // namespace internal

template <size_t Bits>
using UInt = BigInt<Bits, false, internal::WordTypeSelectorT<Bits>>;

template <size_t Bits>
using Int = BigInt<Bits, true, internal::WordTypeSelectorT<Bits>>;

// Provides limits of BigInt.
template <size_t Bits, bool Signed, typename T>
struct cpp::numeric_limits<BigInt<Bits, Signed, T>> {
  LIBC_INLINE static constexpr BigInt<Bits, Signed, T> max() {
    return BigInt<Bits, Signed, T>::max();
  }
  LIBC_INLINE static constexpr BigInt<Bits, Signed, T> min() {
    return BigInt<Bits, Signed, T>::min();
  }
  // Meant to match std::numeric_limits interface.
  // NOLINTNEXTLINE(readability-identifier-naming)
  LIBC_INLINE_VAR static constexpr int digits = Bits - Signed;
};

// type traits to determine whether a T is a BigInt.
template <typename T> struct is_big_int : cpp::false_type {};

template <size_t Bits, bool Signed, typename T>
struct is_big_int<BigInt<Bits, Signed, T>> : cpp::true_type {};

template <class T>
LIBC_INLINE_VAR constexpr bool is_big_int_v = is_big_int<T>::value;

// extensions of type traits to include BigInt

// is_integral_or_big_int
template <typename T>
struct is_integral_or_big_int
    : cpp::bool_constant<(cpp::is_integral_v<T> || is_big_int_v<T>)> {};

template <typename T>
LIBC_INLINE_VAR constexpr bool is_integral_or_big_int_v =
    is_integral_or_big_int<T>::value;

// make_big_int_unsigned
template <typename T> struct make_big_int_unsigned;

template <size_t Bits, bool Signed, typename T>
struct make_big_int_unsigned<BigInt<Bits, Signed, T>>
    : cpp::type_identity<BigInt<Bits, false, T>> {};

template <typename T>
using make_big_int_unsigned_t = typename make_big_int_unsigned<T>::type;

// make_big_int_signed
template <typename T> struct make_big_int_signed;

template <size_t Bits, bool Signed, typename T>
struct make_big_int_signed<BigInt<Bits, Signed, T>>
    : cpp::type_identity<BigInt<Bits, true, T>> {};

template <typename T>
using make_big_int_signed_t = typename make_big_int_signed<T>::type;

// make_integral_or_big_int_unsigned
template <typename T, class = void> struct make_integral_or_big_int_unsigned;

template <typename T>
struct make_integral_or_big_int_unsigned<
    T, cpp::enable_if_t<cpp::is_integral_v<T>>> : cpp::make_unsigned<T> {};

template <typename T>
struct make_integral_or_big_int_unsigned<T, cpp::enable_if_t<is_big_int_v<T>>>
    : make_big_int_unsigned<T> {};

template <typename T>
using make_integral_or_big_int_unsigned_t =
    typename make_integral_or_big_int_unsigned<T>::type;

// make_integral_or_big_int_signed
template <typename T, class = void> struct make_integral_or_big_int_signed;

template <typename T>
struct make_integral_or_big_int_signed<T,
                                       cpp::enable_if_t<cpp::is_integral_v<T>>>
    : cpp::make_signed<T> {};

template <typename T>
struct make_integral_or_big_int_signed<T, cpp::enable_if_t<is_big_int_v<T>>>
    : make_big_int_signed<T> {};

template <typename T>
using make_integral_or_big_int_signed_t =
    typename make_integral_or_big_int_signed<T>::type;

// is_unsigned_integral_or_big_int
template <typename T>
struct is_unsigned_integral_or_big_int
    : cpp::bool_constant<
          cpp::is_same_v<T, make_integral_or_big_int_unsigned_t<T>>> {};

template <typename T>
// Meant to look like <type_traits> helper variable templates.
// NOLINTNEXTLINE(readability-identifier-naming)
LIBC_INLINE_VAR constexpr bool is_unsigned_integral_or_big_int_v =
    is_unsigned_integral_or_big_int<T>::value;

namespace cpp {

// Specialization of cpp::popcount ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
popcount(T value) {
  int bits = 0;
  for (auto word : value.val)
    if (word)
      bits += popcount(word);
  return bits;
}

// Specialization of cpp::has_single_bit ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, bool>
has_single_bit(T value) {
  int bits = 0;
  for (auto word : value.val) {
    if (word == 0)
      continue;
    bits += popcount(word);
    if (bits > 1)
      return false;
  }
  return bits == 1;
}

// Specialization of cpp::countr_zero ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
countr_zero(const T &value) {
  return multiword::countr_zero(value.val);
}

// Specialization of cpp::countl_zero ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
countl_zero(const T &value) {
  return multiword::countl_zero(value.val);
}

// Specialization of cpp::countl_one ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
countl_one(T value) {
  return multiword::countl_one(value.val);
}

// Specialization of cpp::countr_one ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
countr_one(T value) {
  return multiword::countr_one(value.val);
}

// Specialization of cpp::bit_width ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
bit_width(T value) {
  return cpp::numeric_limits<T>::digits - cpp::countl_zero(value);
}

// Forward-declare rotr so that rotl can use it.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T>
rotr(T value, int rotate);

// Specialization of cpp::rotl ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T>
rotl(T value, int rotate) {
  constexpr int N = cpp::numeric_limits<T>::digits;
  rotate = rotate % N;
  if (!rotate)
    return value;
  if (rotate < 0)
    return cpp::rotr<T>(value, -rotate);
  return (value << static_cast<size_t>(rotate)) |
         (value >> (N - static_cast<size_t>(rotate)));
}

// Specialization of cpp::rotr ('bit.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T>
rotr(T value, int rotate) {
  constexpr int N = cpp::numeric_limits<T>::digits;
  rotate = rotate % N;
  if (!rotate)
    return value;
  if (rotate < 0)
    return cpp::rotl<T>(value, -rotate);
  return (value >> static_cast<size_t>(rotate)) |
         (value << (N - static_cast<size_t>(rotate)));
}

} // namespace cpp

// Specialization of mask_trailing_ones ('math_extras.h') for BigInt.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T>
mask_trailing_ones() {
  static_assert(!T::SIGNED && count <= T::BITS);
  if (count == T::BITS)
    return T::all_ones();
  constexpr size_t QUOTIENT = count / T::WORD_SIZE;
  constexpr size_t REMAINDER = count % T::WORD_SIZE;
  T out{};
  for (size_t i = 0; i <= QUOTIENT; ++i)
    out[i] = i < QUOTIENT
                 ? cpp::numeric_limits<typename T::word_type>::max()
                 : mask_trailing_ones<typename T::word_type, REMAINDER>();
  return out;
}

// Specialization of mask_leading_ones ('math_extras.h') for BigInt.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T> mask_leading_ones() {
  static_assert(!T::SIGNED && count <= T::BITS);
  if (count == T::BITS)
    return T::all_ones();
  constexpr size_t QUOTIENT = (T::BITS - count - 1U) / T::WORD_SIZE;
  constexpr size_t REMAINDER = count % T::WORD_SIZE;
  T out{};
  for (size_t i = QUOTIENT; i < T::WORD_COUNT; ++i)
    out[i] = i > QUOTIENT
                 ? cpp::numeric_limits<typename T::word_type>::max()
                 : mask_leading_ones<typename T::word_type, REMAINDER>();
  return out;
}

// Specialization of mask_trailing_zeros ('math_extras.h') for BigInt.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T>
mask_trailing_zeros() {
  return mask_leading_ones<T, T::BITS - count>();
}

// Specialization of mask_leading_zeros ('math_extras.h') for BigInt.
template <typename T, size_t count>
LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, T>
mask_leading_zeros() {
  return mask_trailing_ones<T, T::BITS - count>();
}

// Specialization of count_zeros ('math_extras.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
count_zeros(T value) {
  return cpp::popcount(~value);
}

// Specialization of first_leading_zero ('math_extras.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
first_leading_zero(T value) {
  return value == cpp::numeric_limits<T>::max() ? 0
                                                : cpp::countl_one(value) + 1;
}

// Specialization of first_leading_one ('math_extras.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
first_leading_one(T value) {
  return first_leading_zero(~value);
}

// Specialization of first_trailing_zero ('math_extras.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
first_trailing_zero(T value) {
  return value == cpp::numeric_limits<T>::max() ? 0
                                                : cpp::countr_zero(~value) + 1;
}

// Specialization of first_trailing_one ('math_extras.h') for BigInt.
template <typename T>
[[nodiscard]] LIBC_INLINE constexpr cpp::enable_if_t<is_big_int_v<T>, int>
first_trailing_one(T value) {
  return value == 0 ? 0 : cpp::countr_zero(value) + 1;
}

static_assert(LIBC_NAMESPACE::cpp::is_trivially_constructible<
              LIBC_NAMESPACE::BigInt<128, false>>::value);
static_assert(LIBC_NAMESPACE::cpp::is_trivially_copyable<
              LIBC_NAMESPACE::BigInt<128, false>>::value);

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_BIG_INT_H


#ifdef LIBC_TYPES_HAS_INT128
using UInt128 = __uint128_t;
using Int128 = __int128_t;
#else
using UInt128 = LIBC_NAMESPACE::UInt<128>;
using Int128 = LIBC_NAMESPACE::Int<128>;
#endif // LIBC_TYPES_HAS_INT128

#endif // LLVM_LIBC_SRC___SUPPORT_UINT128_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

// The supported floating point types.
enum class FPType {
  IEEE754_Binary16,
  IEEE754_Binary32,
  IEEE754_Binary64,
  IEEE754_Binary128,
  X86_Binary80,
  BFloat16
};

// The classes hierarchy is as follows:
//
//             ┌───────────────────┐
//             │ FPLayout<FPType>  │
//             └─────────▲─────────┘
//                       │
//             ┌─────────┴─────────┐
//             │ FPStorage<FPType> │
//             └─────────▲─────────┘
//                       │
//          ┌────────────┴─────────────┐
//          │                          │
// ┌────────┴─────────┐ ┌──────────────┴──────────────────┐
// │ FPRepSem<FPType> │ │  FPRepSem<FPType::X86_Binary80  │
// └────────▲─────────┘ └──────────────▲──────────────────┘
//          │                          │
//          └────────────┬─────────────┘
//                       │
//               ┌───────┴───────┐
//               │  FPRepImpl<T> │
//               └───────▲───────┘
//                       │
//              ┌────────┴────────┐
//        ┌─────┴─────┐     ┌─────┴─────┐
//        │  FPRep<T> │     │ FPBits<T> │
//        └───────────┘     └───────────┘
//
// - 'FPLayout' defines only a few constants, namely the 'StorageType' and
//   length of the sign, the exponent, fraction and significand parts.
// - 'FPStorage' builds more constants on top of those from 'FPLayout' like
//   exponent bias and masks. It also holds the bit representation of the
//   floating point as a 'StorageType' type and defines tools to assemble or
//   test these parts.
// - 'FPRepSem' defines functions to interact semantically with the floating
//   point representation. The default implementation is the one for 'IEEE754',
//   a specialization is provided for X86 Extended Precision.
// - 'FPRepImpl' derives from 'FPRepSem' and adds functions that are common to
//   all implementations or build on the ones in 'FPRepSem'.
// - 'FPRep' exposes all functions from 'FPRepImpl' and returns 'FPRep'
//   instances when using Builders (static functions to create values).
// - 'FPBits' exposes all the functions from 'FPRepImpl' but operates on the
//   native C++ floating point type instead of 'FPType'. An additional 'get_val'
//   function allows getting the C++ floating point type value back. Builders
//   called from 'FPBits' return 'FPBits' instances.

namespace internal {

// Defines the layout (sign, exponent, significand) of a floating point type in
// memory. It also defines its associated StorageType, i.e., the unsigned
// integer type used to manipulate its representation.
// Additionally we provide the fractional part length, i.e., the number of bits
// after the decimal dot when the number is in normal form.
template <FPType> struct FPLayout {};

template <> struct FPLayout<FPType::IEEE754_Binary16> {
  using StorageType = uint16_t;
  LIBC_INLINE_VAR static constexpr int SIGN_LEN = 1;
  LIBC_INLINE_VAR static constexpr int EXP_LEN = 5;
  LIBC_INLINE_VAR static constexpr int SIG_LEN = 10;
  LIBC_INLINE_VAR static constexpr int FRACTION_LEN = SIG_LEN;
};

template <> struct FPLayout<FPType::IEEE754_Binary32> {
  using StorageType = uint32_t;
  LIBC_INLINE_VAR static constexpr int SIGN_LEN = 1;
  LIBC_INLINE_VAR static constexpr int EXP_LEN = 8;
  LIBC_INLINE_VAR static constexpr int SIG_LEN = 23;
  LIBC_INLINE_VAR static constexpr int FRACTION_LEN = SIG_LEN;
};

template <> struct FPLayout<FPType::IEEE754_Binary64> {
  using StorageType = uint64_t;
  LIBC_INLINE_VAR static constexpr int SIGN_LEN = 1;
  LIBC_INLINE_VAR static constexpr int EXP_LEN = 11;
  LIBC_INLINE_VAR static constexpr int SIG_LEN = 52;
  LIBC_INLINE_VAR static constexpr int FRACTION_LEN = SIG_LEN;
};

template <> struct FPLayout<FPType::IEEE754_Binary128> {
  using StorageType = UInt128;
  LIBC_INLINE_VAR static constexpr int SIGN_LEN = 1;
  LIBC_INLINE_VAR static constexpr int EXP_LEN = 15;
  LIBC_INLINE_VAR static constexpr int SIG_LEN = 112;
  LIBC_INLINE_VAR static constexpr int FRACTION_LEN = SIG_LEN;
};

template <> struct FPLayout<FPType::X86_Binary80> {
#if defined(__SIZEOF_LONG_DOUBLE__) && (__SIZEOF_LONG_DOUBLE__ == 12)
  using StorageType = UInt<__SIZEOF_LONG_DOUBLE__ * CHAR_BIT>;
#else
  using StorageType = UInt128;
#endif
  LIBC_INLINE_VAR static constexpr int SIGN_LEN = 1;
  LIBC_INLINE_VAR static constexpr int EXP_LEN = 15;
  LIBC_INLINE_VAR static constexpr int SIG_LEN = 64;
  LIBC_INLINE_VAR static constexpr int FRACTION_LEN = SIG_LEN - 1;
};

template <> struct FPLayout<FPType::BFloat16> {
  using StorageType = uint16_t;
  LIBC_INLINE_VAR static constexpr int SIGN_LEN = 1;
  LIBC_INLINE_VAR static constexpr int EXP_LEN = 8;
  LIBC_INLINE_VAR static constexpr int SIG_LEN = 7;
  LIBC_INLINE_VAR static constexpr int FRACTION_LEN = SIG_LEN;
};

// FPStorage derives useful constants from the FPLayout above.
template <FPType fp_type> struct FPStorage : public FPLayout<fp_type> {
  using UP = FPLayout<fp_type>;

  using UP::EXP_LEN;  // The number of bits for the *exponent* part
  using UP::SIG_LEN;  // The number of bits for the *significand* part
  using UP::SIGN_LEN; // The number of bits for the *sign* part
  // For convenience, the sum of `SIG_LEN`, `EXP_LEN`, and `SIGN_LEN`.
  LIBC_INLINE_VAR static constexpr int TOTAL_LEN = SIGN_LEN + EXP_LEN + SIG_LEN;

  // The number of bits after the decimal dot when the number is in normal form.
  using UP::FRACTION_LEN;

  // An unsigned integer that is wide enough to contain all of the floating
  // point bits.
  using StorageType = typename UP::StorageType;

  // The number of bits in StorageType.
  LIBC_INLINE_VAR static constexpr int STORAGE_LEN =
      sizeof(StorageType) * CHAR_BIT;
  static_assert(STORAGE_LEN >= TOTAL_LEN);

  // The exponent bias. Always positive.
  LIBC_INLINE_VAR static constexpr int32_t EXP_BIAS =
      (1U << (EXP_LEN - 1U)) - 1U;
  static_assert(EXP_BIAS > 0);

  // The bit pattern that keeps only the *significand* part.
  LIBC_INLINE_VAR static constexpr StorageType SIG_MASK =
      mask_trailing_ones<StorageType, SIG_LEN>();
  // The bit pattern that keeps only the *exponent* part.
  LIBC_INLINE_VAR static constexpr StorageType EXP_MASK =
      mask_trailing_ones<StorageType, EXP_LEN>() << SIG_LEN;
  // The bit pattern that keeps only the *sign* part.
  LIBC_INLINE_VAR static constexpr StorageType SIGN_MASK =
      mask_trailing_ones<StorageType, SIGN_LEN>() << (EXP_LEN + SIG_LEN);
  // The bit pattern that keeps only the *exponent + significand* part.
  LIBC_INLINE_VAR static constexpr StorageType EXP_SIG_MASK =
      mask_trailing_ones<StorageType, EXP_LEN + SIG_LEN>();
  // The bit pattern that keeps only the *sign + exponent + significand* part.
  LIBC_INLINE_VAR static constexpr StorageType FP_MASK =
      mask_trailing_ones<StorageType, TOTAL_LEN>();
  // The bit pattern that keeps only the *fraction* part.
  // i.e., the *significand* without the leading one.
  LIBC_INLINE_VAR static constexpr StorageType FRACTION_MASK =
      mask_trailing_ones<StorageType, FRACTION_LEN>();

  static_assert((SIG_MASK & EXP_MASK & SIGN_MASK) == 0, "masks disjoint");
  static_assert((SIG_MASK | EXP_MASK | SIGN_MASK) == FP_MASK, "masks cover");

protected:
  // Merge bits from 'a' and 'b' values according to 'mask'.
  // Use 'a' bits when corresponding 'mask' bits are zeroes and 'b' bits when
  // corresponding bits are ones.
  LIBC_INLINE static constexpr StorageType merge(StorageType a, StorageType b,
                                                 StorageType mask) {
    // https://graphics.stanford.edu/~seander/bithacks.html#MaskedMerge
    return a ^ ((a ^ b) & mask);
  }

  // A stongly typed integer that prevents mixing and matching integers with
  // different semantics.
  template <typename T> struct TypedInt {
    using value_type = T;
    LIBC_INLINE constexpr explicit TypedInt(T value) : value(value) {}
    LIBC_INLINE constexpr TypedInt(const TypedInt &value) = default;
    LIBC_INLINE constexpr TypedInt &operator=(const TypedInt &value) = default;

    LIBC_INLINE constexpr explicit operator T() const { return value; }

    LIBC_INLINE constexpr StorageType to_storage_type() const {
      return StorageType(value);
    }

    LIBC_INLINE friend constexpr bool operator==(TypedInt a, TypedInt b) {
      return a.value == b.value;
    }
    LIBC_INLINE friend constexpr bool operator!=(TypedInt a, TypedInt b) {
      return a.value != b.value;
    }

  protected:
    T value;
  };

  // An opaque type to store a floating point exponent.
  // We define special values but it is valid to create arbitrary values as long
  // as they are in the range [min, max].
  struct Exponent : public TypedInt<int32_t> {
    using UP = TypedInt<int32_t>;
    using UP::UP;
    LIBC_INLINE static constexpr auto subnormal() {
      return Exponent(-EXP_BIAS);
    }
    LIBC_INLINE static constexpr auto min() { return Exponent(1 - EXP_BIAS); }
    LIBC_INLINE static constexpr auto zero() { return Exponent(0); }
    LIBC_INLINE static constexpr auto max() { return Exponent(EXP_BIAS); }
    LIBC_INLINE static constexpr auto inf() { return Exponent(EXP_BIAS + 1); }
  };

  // An opaque type to store a floating point biased exponent.
  // We define special values but it is valid to create arbitrary values as long
  // as they are in the range [zero, bits_all_ones].
  // Values greater than bits_all_ones are truncated.
  struct BiasedExponent : public TypedInt<uint32_t> {
    using UP = TypedInt<uint32_t>;
    using UP::UP;

    LIBC_INLINE constexpr BiasedExponent(Exponent exp)
        : UP(static_cast<uint32_t>(static_cast<int32_t>(exp) + EXP_BIAS)) {}

    // Cast operator to get convert from BiasedExponent to Exponent.
    LIBC_INLINE constexpr operator Exponent() const {
      return Exponent(static_cast<int32_t>(UP::value - EXP_BIAS));
    }

    LIBC_INLINE constexpr BiasedExponent &operator++() {
      LIBC_ASSERT(*this != BiasedExponent(Exponent::inf()));
      ++UP::value;
      return *this;
    }

    LIBC_INLINE constexpr BiasedExponent &operator--() {
      LIBC_ASSERT(*this != BiasedExponent(Exponent::subnormal()));
      --UP::value;
      return *this;
    }
  };

  // An opaque type to store a floating point significand.
  // We define special values but it is valid to create arbitrary values as long
  // as they are in the range [zero, bits_all_ones].
  // Note that the semantics of the Significand are implementation dependent.
  // Values greater than bits_all_ones are truncated.
  struct Significand : public TypedInt<StorageType> {
    using UP = TypedInt<StorageType>;
    using UP::UP;

    LIBC_INLINE friend constexpr Significand operator|(const Significand a,
                                                       const Significand b) {
      return Significand(
          StorageType(a.to_storage_type() | b.to_storage_type()));
    }
    LIBC_INLINE friend constexpr Significand operator^(const Significand a,
                                                       const Significand b) {
      return Significand(
          StorageType(a.to_storage_type() ^ b.to_storage_type()));
    }
    LIBC_INLINE friend constexpr Significand operator>>(const Significand a,
                                                        int shift) {
      return Significand(StorageType(a.to_storage_type() >> shift));
    }

    LIBC_INLINE static constexpr auto zero() {
      return Significand(StorageType(0));
    }
    LIBC_INLINE static constexpr auto lsb() {
      return Significand(StorageType(1));
    }
    LIBC_INLINE static constexpr auto msb() {
      return Significand(StorageType(1) << (SIG_LEN - 1));
    }
    LIBC_INLINE static constexpr auto bits_all_ones() {
      return Significand(SIG_MASK);
    }
  };

  LIBC_INLINE static constexpr StorageType encode(BiasedExponent exp) {
    return (exp.to_storage_type() << SIG_LEN) & EXP_MASK;
  }

  LIBC_INLINE static constexpr StorageType encode(Significand value) {
    return value.to_storage_type() & SIG_MASK;
  }

  LIBC_INLINE static constexpr StorageType encode(BiasedExponent exp,
                                                  Significand sig) {
    return encode(exp) | encode(sig);
  }

  LIBC_INLINE static constexpr StorageType encode(Sign sign, BiasedExponent exp,
                                                  Significand sig) {
    if (sign.is_neg())
      return SIGN_MASK | encode(exp, sig);
    return encode(exp, sig);
  }

  // The floating point number representation as an unsigned integer.
  StorageType bits{};

  LIBC_INLINE constexpr FPStorage() : bits(0) {}
  LIBC_INLINE constexpr FPStorage(StorageType value) : bits(value) {}

  // Observers
  LIBC_INLINE constexpr StorageType exp_bits() const { return bits & EXP_MASK; }
  LIBC_INLINE constexpr StorageType sig_bits() const { return bits & SIG_MASK; }
  LIBC_INLINE constexpr StorageType exp_sig_bits() const {
    return bits & EXP_SIG_MASK;
  }

  // Parts
  LIBC_INLINE constexpr BiasedExponent biased_exponent() const {
    return BiasedExponent(static_cast<uint32_t>(exp_bits() >> SIG_LEN));
  }
  LIBC_INLINE constexpr void set_biased_exponent(BiasedExponent biased) {
    bits = merge(bits, encode(biased), EXP_MASK);
  }

public:
  LIBC_INLINE constexpr Sign sign() const {
    return (bits & SIGN_MASK) ? Sign::NEG : Sign::POS;
  }
  LIBC_INLINE constexpr void set_sign(Sign signVal) {
    if (sign() != signVal)
      bits ^= SIGN_MASK;
  }
};

// This layer defines all functions that are specific to how the the floating
// point type is encoded. It enables constructions, modification and observation
// of values manipulated as 'StorageType'.
template <FPType fp_type, typename RetT>
struct FPRepSem : public FPStorage<fp_type> {
  using UP = FPStorage<fp_type>;
  using typename UP::StorageType;
  using UP::FRACTION_LEN;
  using UP::FRACTION_MASK;

protected:
  using typename UP::Exponent;
  using typename UP::Significand;
  using UP::bits;
  using UP::encode;
  using UP::exp_bits;
  using UP::exp_sig_bits;
  using UP::sig_bits;
  using UP::UP;

public:
  // Builders
  LIBC_INLINE static constexpr RetT zero(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::subnormal(), Significand::zero()));
  }
  LIBC_INLINE static constexpr RetT one(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::zero(), Significand::zero()));
  }
  LIBC_INLINE static constexpr RetT min_subnormal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::subnormal(), Significand::lsb()));
  }
  LIBC_INLINE static constexpr RetT max_subnormal(Sign sign = Sign::POS) {
    return RetT(
        encode(sign, Exponent::subnormal(), Significand::bits_all_ones()));
  }
  LIBC_INLINE static constexpr RetT min_normal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::min(), Significand::zero()));
  }
  LIBC_INLINE static constexpr RetT max_normal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::max(), Significand::bits_all_ones()));
  }
  LIBC_INLINE static constexpr RetT inf(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::inf(), Significand::zero()));
  }
  LIBC_INLINE static constexpr RetT signaling_nan(Sign sign = Sign::POS,
                                                  StorageType v = 0) {
    return RetT(encode(sign, Exponent::inf(),
                       (v ? Significand(v) : (Significand::msb() >> 1))));
  }
  LIBC_INLINE static constexpr RetT quiet_nan(Sign sign = Sign::POS,
                                              StorageType v = 0) {
    return RetT(
        encode(sign, Exponent::inf(), Significand::msb() | Significand(v)));
  }

  // Observers
  LIBC_INLINE constexpr bool is_zero() const { return exp_sig_bits() == 0; }
  LIBC_INLINE constexpr bool is_nan() const {
    return exp_sig_bits() > encode(Exponent::inf(), Significand::zero());
  }
  LIBC_INLINE constexpr bool is_quiet_nan() const {
    return exp_sig_bits() >= encode(Exponent::inf(), Significand::msb());
  }
  LIBC_INLINE constexpr bool is_signaling_nan() const {
    return is_nan() && !is_quiet_nan();
  }
  LIBC_INLINE constexpr bool is_inf() const {
    return exp_sig_bits() == encode(Exponent::inf(), Significand::zero());
  }
  LIBC_INLINE constexpr bool is_finite() const {
    return exp_bits() != encode(Exponent::inf());
  }
  LIBC_INLINE
  constexpr bool is_subnormal() const {
    return exp_bits() == encode(Exponent::subnormal());
  }
  LIBC_INLINE constexpr bool is_normal() const {
    return is_finite() && !is_subnormal();
  }
  LIBC_INLINE constexpr RetT next_toward_inf() const {
    if (is_finite())
      return RetT(bits + StorageType(1));
    return RetT(bits);
  }

  // Returns the mantissa with the implicit bit set iff the current
  // value is a valid normal number.
  LIBC_INLINE constexpr StorageType get_explicit_mantissa() const {
    if (is_subnormal())
      return sig_bits();
    return (StorageType(1) << UP::SIG_LEN) | sig_bits();
  }
};

// Specialization for the X86 Extended Precision type.
template <typename RetT>
struct FPRepSem<FPType::X86_Binary80, RetT>
    : public FPStorage<FPType::X86_Binary80> {
  using UP = FPStorage<FPType::X86_Binary80>;
  using typename UP::StorageType;
  using UP::FRACTION_LEN;
  using UP::FRACTION_MASK;

  // The x86 80 bit float represents the leading digit of the mantissa
  // explicitly. This is the mask for that bit.
  static constexpr StorageType EXPLICIT_BIT_MASK = StorageType(1)
                                                   << FRACTION_LEN;
  // The X80 significand is made of an explicit bit and the fractional part.
  static_assert((EXPLICIT_BIT_MASK & FRACTION_MASK) == 0,
                "the explicit bit and the fractional part should not overlap");
  static_assert((EXPLICIT_BIT_MASK | FRACTION_MASK) == SIG_MASK,
                "the explicit bit and the fractional part should cover the "
                "whole significand");

protected:
  using typename UP::Exponent;
  using typename UP::Significand;
  using UP::encode;
  using UP::UP;

public:
  // Builders
  LIBC_INLINE static constexpr RetT zero(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::subnormal(), Significand::zero()));
  }
  LIBC_INLINE static constexpr RetT one(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::zero(), Significand::msb()));
  }
  LIBC_INLINE static constexpr RetT min_subnormal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::subnormal(), Significand::lsb()));
  }
  LIBC_INLINE static constexpr RetT max_subnormal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::subnormal(),
                       Significand::bits_all_ones() ^ Significand::msb()));
  }
  LIBC_INLINE static constexpr RetT min_normal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::min(), Significand::msb()));
  }
  LIBC_INLINE static constexpr RetT max_normal(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::max(), Significand::bits_all_ones()));
  }
  LIBC_INLINE static constexpr RetT inf(Sign sign = Sign::POS) {
    return RetT(encode(sign, Exponent::inf(), Significand::msb()));
  }
  LIBC_INLINE static constexpr RetT signaling_nan(Sign sign = Sign::POS,
                                                  StorageType v = 0) {
    return RetT(encode(sign, Exponent::inf(),
                       Significand::msb() |
                           (v ? Significand(v) : (Significand::msb() >> 2))));
  }
  LIBC_INLINE static constexpr RetT quiet_nan(Sign sign = Sign::POS,
                                              StorageType v = 0) {
    return RetT(encode(sign, Exponent::inf(),
                       Significand::msb() | (Significand::msb() >> 1) |
                           Significand(v)));
  }

  // Observers
  LIBC_INLINE constexpr bool is_zero() const { return exp_sig_bits() == 0; }
  LIBC_INLINE constexpr bool is_nan() const {
    // Most encoding forms from the table found in
    // https://en.wikipedia.org/wiki/Extended_precision#x86_extended_precision_format
    // are interpreted as NaN.
    // More precisely :
    // - Pseudo-Infinity
    // - Pseudo Not a Number
    // - Signalling Not a Number
    // - Floating-point Indefinite
    // - Quiet Not a Number
    // - Unnormal
    // This can be reduced to the following logic:
    if (exp_bits() == encode(Exponent::inf()))
      return !is_inf();
    if (exp_bits() != encode(Exponent::subnormal()))
      return (sig_bits() & encode(Significand::msb())) == 0;
    return false;
  }
  LIBC_INLINE constexpr bool is_quiet_nan() const {
    return exp_sig_bits() >=
           encode(Exponent::inf(),
                  Significand::msb() | (Significand::msb() >> 1));
  }
  LIBC_INLINE constexpr bool is_signaling_nan() const {
    return is_nan() && !is_quiet_nan();
  }
  LIBC_INLINE constexpr bool is_inf() const {
    return exp_sig_bits() == encode(Exponent::inf(), Significand::msb());
  }
  LIBC_INLINE constexpr bool is_finite() const {
    return !is_inf() && !is_nan();
  }
  LIBC_INLINE
  constexpr bool is_subnormal() const {
    return exp_bits() == encode(Exponent::subnormal());
  }
  LIBC_INLINE constexpr bool is_normal() const {
    const auto exp = exp_bits();
    if (exp == encode(Exponent::subnormal()) || exp == encode(Exponent::inf()))
      return false;
    return get_implicit_bit();
  }
  LIBC_INLINE constexpr RetT next_toward_inf() const {
    if (is_finite()) {
      if (exp_sig_bits() == max_normal().uintval()) {
        return inf(sign());
      } else if (exp_sig_bits() == max_subnormal().uintval()) {
        return min_normal(sign());
      } else if (sig_bits() == SIG_MASK) {
        return RetT(encode(sign(), ++biased_exponent(), Significand::zero()));
      } else {
        return RetT(bits + StorageType(1));
      }
    }
    return RetT(bits);
  }

  LIBC_INLINE constexpr StorageType get_explicit_mantissa() const {
    return sig_bits();
  }

  // This functions is specific to FPRepSem<FPType::X86_Binary80>.
  // TODO: Remove if possible.
  LIBC_INLINE constexpr bool get_implicit_bit() const {
    return static_cast<bool>(bits & EXPLICIT_BIT_MASK);
  }

  // This functions is specific to FPRepSem<FPType::X86_Binary80>.
  // TODO: Remove if possible.
  LIBC_INLINE constexpr void set_implicit_bit(bool implicitVal) {
    if (get_implicit_bit() != implicitVal)
      bits ^= EXPLICIT_BIT_MASK;
  }
};

// 'FPRepImpl' is the bottom of the class hierarchy that only deals with
// 'FPType'. The operations dealing with specific float semantics are
// implemented by 'FPRepSem' above and specialized when needed.
//
// The 'RetT' type is being propagated up to 'FPRepSem' so that the functions
// creating new values (Builders) can return the appropriate type. That is, when
// creating a value through 'FPBits' below the builder will return an 'FPBits'
// value.
// FPBits<float>::zero(); // returns an FPBits<>
//
// When we don't care about specific C++ floating point type we can use
// 'FPRep' and specify the 'FPType' directly.
// FPRep<FPType::IEEE754_Binary32:>::zero() // returns an FPRep<>
template <FPType fp_type, typename RetT>
struct FPRepImpl : public FPRepSem<fp_type, RetT> {
  using UP = FPRepSem<fp_type, RetT>;
  using StorageType = typename UP::StorageType;

protected:
  using UP::bits;
  using UP::encode;
  using UP::exp_bits;
  using UP::exp_sig_bits;

  using typename UP::BiasedExponent;
  using typename UP::Exponent;
  using typename UP::Significand;

  using UP::FP_MASK;

public:
  // Constants.
  using UP::EXP_BIAS;
  using UP::EXP_MASK;
  using UP::FRACTION_MASK;
  using UP::SIG_LEN;
  using UP::SIG_MASK;
  using UP::SIGN_MASK;
  LIBC_INLINE_VAR static constexpr int MAX_BIASED_EXPONENT =
      (1 << UP::EXP_LEN) - 1;

  // CTors
  LIBC_INLINE constexpr FPRepImpl() = default;
  LIBC_INLINE constexpr explicit FPRepImpl(StorageType x) : UP(x) {}

  // Comparison
  LIBC_INLINE constexpr friend bool operator==(FPRepImpl a, FPRepImpl b) {
    return a.uintval() == b.uintval();
  }
  LIBC_INLINE constexpr friend bool operator!=(FPRepImpl a, FPRepImpl b) {
    return a.uintval() != b.uintval();
  }

  // Representation
  LIBC_INLINE constexpr StorageType uintval() const { return bits & FP_MASK; }
  LIBC_INLINE constexpr void set_uintval(StorageType value) {
    bits = (value & FP_MASK);
  }

  // Builders
  using UP::inf;
  using UP::max_normal;
  using UP::max_subnormal;
  using UP::min_normal;
  using UP::min_subnormal;
  using UP::one;
  using UP::quiet_nan;
  using UP::signaling_nan;
  using UP::zero;

  // Modifiers
  LIBC_INLINE constexpr RetT abs() const {
    return RetT(static_cast<StorageType>(bits & UP::EXP_SIG_MASK));
  }

  // Observers
  using UP::get_explicit_mantissa;
  using UP::is_finite;
  using UP::is_inf;
  using UP::is_nan;
  using UP::is_normal;
  using UP::is_quiet_nan;
  using UP::is_signaling_nan;
  using UP::is_subnormal;
  using UP::is_zero;
  using UP::next_toward_inf;
  using UP::sign;
  LIBC_INLINE constexpr bool is_inf_or_nan() const { return !is_finite(); }
  LIBC_INLINE constexpr bool is_neg() const { return sign().is_neg(); }
  LIBC_INLINE constexpr bool is_pos() const { return sign().is_pos(); }

  LIBC_INLINE constexpr uint16_t get_biased_exponent() const {
    return static_cast<uint16_t>(static_cast<uint32_t>(UP::biased_exponent()));
  }

  LIBC_INLINE constexpr void set_biased_exponent(StorageType biased) {
    UP::set_biased_exponent(BiasedExponent(static_cast<uint32_t>(biased)));
  }

  LIBC_INLINE constexpr int get_exponent() const {
    return static_cast<int32_t>(Exponent(UP::biased_exponent()));
  }

  // If the number is subnormal, the exponent is treated as if it were the
  // minimum exponent for a normal number. This is to keep continuity between
  // the normal and subnormal ranges, but it causes problems for functions where
  // values are calculated from the exponent, since just subtracting the bias
  // will give a slightly incorrect result. Additionally, zero has an exponent
  // of zero, and that should actually be treated as zero.
  LIBC_INLINE constexpr int get_explicit_exponent() const {
    Exponent exponent(UP::biased_exponent());
    if (is_zero())
      exponent = Exponent::zero();
    if (exponent == Exponent::subnormal())
      exponent = Exponent::min();
    return static_cast<int32_t>(exponent);
  }

  LIBC_INLINE constexpr StorageType get_mantissa() const {
    return bits & FRACTION_MASK;
  }

  LIBC_INLINE constexpr void set_mantissa(StorageType mantVal) {
    bits = UP::merge(bits, mantVal, FRACTION_MASK);
  }

  LIBC_INLINE constexpr void set_significand(StorageType sigVal) {
    bits = UP::merge(bits, sigVal, SIG_MASK);
  }
  // Unsafe function to create a floating point representation.
  // It simply packs the sign, biased exponent and mantissa values without
  // checking bound nor normalization.
  //
  // WARNING: For X86 Extended Precision, implicit bit needs to be set correctly
  // in the 'mantissa' by the caller.  This function will not check for its
  // validity.
  //
  // FIXME: Use an uint32_t for 'biased_exp'.
  LIBC_INLINE static constexpr RetT
  create_value(Sign sign, StorageType biased_exp, StorageType mantissa) {
    return RetT(encode(sign, BiasedExponent(static_cast<uint32_t>(biased_exp)),
                       Significand(mantissa)));
  }

  // The function converts integer number and unbiased exponent to proper
  // float T type:
  //   Result = number * 2^(ep+1 - exponent_bias)
  // Be careful!
  //   1) "ep" is the raw exponent value.
  //   2) The function adds +1 to ep for seamless normalized to denormalized
  //      transition.
  //   3) The function does not check exponent high limit.
  //   4) "number" zero value is not processed correctly.
  //   5) Number is unsigned, so the result can be only positive.
  LIBC_INLINE static constexpr RetT make_value(StorageType number, int ep) {
    FPRepImpl result(0);
    int lz =
        UP::FRACTION_LEN + 1 - (UP::STORAGE_LEN - cpp::countl_zero(number));

    number <<= lz;
    ep -= lz;

    if (LIBC_LIKELY(ep >= 0)) {
      // Implicit number bit will be removed by mask
      result.set_significand(number);
      result.set_biased_exponent(static_cast<StorageType>(ep + 1));
    } else {
      result.set_significand(number >> static_cast<unsigned>(-ep));
    }
    return RetT(result.uintval());
  }
};

// A generic class to manipulate floating point formats.
// It derives its functionality to FPRepImpl above.
template <FPType fp_type>
struct FPRep : public FPRepImpl<fp_type, FPRep<fp_type>> {
  using UP = FPRepImpl<fp_type, FPRep<fp_type>>;
  using StorageType = typename UP::StorageType;
  using UP::UP;

  LIBC_INLINE constexpr explicit operator StorageType() const {
    return UP::uintval();
  }
};

} // namespace internal

// Like 'FPBits' but named by 'FPType', so no native C++ type need exist.
template <FPType fp_type> using FPRep = internal::FPRep<fp_type>;

// Returns the FPType corresponding to C++ type T on the host.
template <typename T> LIBC_INLINE static constexpr FPType get_fp_type() {
  using UnqualT = cpp::remove_cv_t<T>;
  if constexpr (cpp::is_same_v<UnqualT, float> && FLT_MANT_DIG == 24)
    return FPType::IEEE754_Binary32;
  else if constexpr (cpp::is_same_v<UnqualT, double> && DBL_MANT_DIG == 53)
    return FPType::IEEE754_Binary64;
  else if constexpr (cpp::is_same_v<UnqualT, long double>) {
#if defined(LIBC_TYPES_LONG_DOUBLE_IS_FLOAT64)
    return FPType::IEEE754_Binary64;
#elif defined(LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80)
    return FPType::X86_Binary80;
#else
    // TODO: properly treat double-double type.
    // #elif defined(LIBC_TYPES_LONG_DOUBLE_IS_FLOAT128)
    return FPType::IEEE754_Binary128;
#endif
  }
#if defined(LIBC_TYPES_HAS_FLOAT16)
  else if constexpr (cpp::is_same_v<UnqualT, float16>)
    return FPType::IEEE754_Binary16;
#endif
#if defined(LIBC_TYPES_HAS_NATIVE_FLOAT128)
  else if constexpr (cpp::is_same_v<UnqualT, float128>)
    return FPType::IEEE754_Binary128;
#endif
  else if constexpr (cpp::is_same_v<UnqualT, bfloat16>)
    return FPType::BFloat16;
  else if constexpr (cpp::is_same_v<UnqualT, Float128>)
    return FPType::IEEE754_Binary128;
  else if constexpr (cpp::is_same_v<UnqualT, Float80>)
    return FPType::X86_Binary80;
  else if constexpr (cpp::is_same_v<UnqualT, Float16>)
    return FPType::IEEE754_Binary16;
  else
    static_assert(cpp::always_false<UnqualT>, "Unsupported type");
}

// -----------------------------------------------------------------------------
//                               **** WARNING ****
// This interface is shared with libc++, if you change this interface you need
// to update it in both libc and libc++. You should also be careful when adding
// dependencies to this file, since it needs to build for all libc++ targets.
// -----------------------------------------------------------------------------
// A generic class to manipulate C++ floating point formats.
// It derives its functionality to FPRepImpl above.
template <typename T>
struct FPBits final : public internal::FPRepImpl<get_fp_type<T>(), FPBits<T>> {
  static_assert(cpp::is_floating_point_v<T>,
                "FPBits instantiated with invalid type.");
  using UP = internal::FPRepImpl<get_fp_type<T>(), FPBits<T>>;
  using StorageType = typename UP::StorageType;

  // Constructors.
  LIBC_INLINE constexpr FPBits() = default;

  template <
      typename XType,
      cpp::enable_if_t<cpp::is_same_v<cpp::remove_cv_t<XType>, T>, int> = 0>
  LIBC_INLINE LIBC_BIT_CAST_CONSTEXPR explicit FPBits(XType x) {
    UP::bits = cpp::bit_cast<StorageType>(x);
  }

  template <typename XType,
            cpp::enable_if_t<
                cpp::is_same_v<cpp::remove_cv_t<XType>, StorageType>, int> = 0>
  LIBC_INLINE constexpr explicit FPBits(XType x) : UP(x) {}

  // Floating-point conversions.
  LIBC_INLINE LIBC_BIT_CAST_CONSTEXPR T get_val() const {
    return cpp::bit_cast<T>(UP::bits);
  }
};

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_FPBITS_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Utilities for double-double data type.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_DOUBLE_DOUBLE_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_DOUBLE_DOUBLE_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Bitwise operations on floating-point numbers.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_FP_BITWISE_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_FP_BITWISE_H


#ifdef LIBC_TARGET_CPU_HAS_SSE2
#include <immintrin.h>
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                  \
    defined(LIBC_TARGET_CPU_HAS_ARM_NEON)
#ifdef LIBC_COMPILER_IS_MSVC
#include <arm64_neon.h>
#else
#include <arm_neon.h>
#endif
#endif // LIBC_TARGET_CPU_HAS_SSE2

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

// Bitwise AND of two floating-point values (a & b), performed directly in
// FP/SIMD registers when SSE2 or AArch64 NEON is available to avoid GPR
// round-trips.
template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<T>, T>
fp_and(T a, T b) {
  if (!cpp::is_constant_evaluated()) {
#ifdef LIBC_TARGET_CPU_HAS_SSE2
    if constexpr (cpp::is_same_v<T, float>)
      return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(a), _mm_set_ss(b)));
    if constexpr (cpp::is_same_v<T, double>)
      return _mm_cvtsd_f64(_mm_and_pd(_mm_set_sd(a), _mm_set_sd(b)));
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                  \
    defined(LIBC_TARGET_CPU_HAS_ARM_NEON)
    if constexpr (cpp::is_same_v<T, float>)
      return vget_lane_f32(
          vreinterpret_f32_u32(vand_u32(vreinterpret_u32_f32(vdup_n_f32(a)),
                                        vreinterpret_u32_f32(vdup_n_f32(b)))),
          0);
    if constexpr (cpp::is_same_v<T, double>)
      return vget_lane_f64(
          vreinterpret_f64_u64(vand_u64(vreinterpret_u64_f64(vdup_n_f64(a)),
                                        vreinterpret_u64_f64(vdup_n_f64(b)))),
          0);
#endif
  }
  using StorageType = typename FPBits<T>::StorageType;
  return FPBits<T>(static_cast<StorageType>(FPBits<T>(a).uintval() &
                                            FPBits<T>(b).uintval()))
      .get_val();
}

// Bitwise OR of two floating-point values (a | b), performed directly in
// FP/SIMD registers when SSE2 or AArch64 NEON is available to avoid GPR
// round-trips.
template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<T>, T>
fp_or(T a, T b) {
  if (!cpp::is_constant_evaluated()) {
#ifdef LIBC_TARGET_CPU_HAS_SSE2
    if constexpr (cpp::is_same_v<T, float>)
      return _mm_cvtss_f32(_mm_or_ps(_mm_set_ss(a), _mm_set_ss(b)));
    if constexpr (cpp::is_same_v<T, double>)
      return _mm_cvtsd_f64(_mm_or_pd(_mm_set_sd(a), _mm_set_sd(b)));
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                  \
    defined(LIBC_TARGET_CPU_HAS_ARM_NEON)
    if constexpr (cpp::is_same_v<T, float>)
      return vget_lane_f32(
          vreinterpret_f32_u32(vorr_u32(vreinterpret_u32_f32(vdup_n_f32(a)),
                                        vreinterpret_u32_f32(vdup_n_f32(b)))),
          0);
    if constexpr (cpp::is_same_v<T, double>)
      return vget_lane_f64(
          vreinterpret_f64_u64(vorr_u64(vreinterpret_u64_f64(vdup_n_f64(a)),
                                        vreinterpret_u64_f64(vdup_n_f64(b)))),
          0);
#endif
  }
  using StorageType = typename FPBits<T>::StorageType;
  return FPBits<T>(static_cast<StorageType>(FPBits<T>(a).uintval() |
                                            FPBits<T>(b).uintval()))
      .get_val();
}

// Bitwise XOR of two floating-point values (a ^ b), performed directly in
// FP/SIMD registers when SSE2 or AArch64 NEON is available to avoid GPR
// round-trips.
template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<T>, T>
fp_xor(T a, T b) {
  if (!cpp::is_constant_evaluated()) {
#ifdef LIBC_TARGET_CPU_HAS_SSE2
    if constexpr (cpp::is_same_v<T, float>)
      return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(a), _mm_set_ss(b)));
    if constexpr (cpp::is_same_v<T, double>)
      return _mm_cvtsd_f64(_mm_xor_pd(_mm_set_sd(a), _mm_set_sd(b)));
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                  \
    defined(LIBC_TARGET_CPU_HAS_ARM_NEON)
    if constexpr (cpp::is_same_v<T, float>)
      return vget_lane_f32(
          vreinterpret_f32_u32(veor_u32(vreinterpret_u32_f32(vdup_n_f32(a)),
                                        vreinterpret_u32_f32(vdup_n_f32(b)))),
          0);
    if constexpr (cpp::is_same_v<T, double>)
      return vget_lane_f64(
          vreinterpret_f64_u64(veor_u64(vreinterpret_u64_f64(vdup_n_f64(a)),
                                        vreinterpret_u64_f64(vdup_n_f64(b)))),
          0);
#endif
  }
  using StorageType = typename FPBits<T>::StorageType;
  return FPBits<T>(static_cast<StorageType>(FPBits<T>(a).uintval() ^
                                            FPBits<T>(b).uintval()))
      .get_val();
}

// Bitwise AND-NOT of two floating-point values (a & ~b), clearing the bits set
// in b from a. Performed directly in FP/SIMD registers when SSE2 or AArch64
// NEON is available to avoid GPR round-trips.
template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<T>, T>
fp_andnot(T a, T b) {
  if (!cpp::is_constant_evaluated()) {
#ifdef LIBC_TARGET_CPU_HAS_SSE2
    if constexpr (cpp::is_same_v<T, float>)
      return _mm_cvtss_f32(_mm_andnot_ps(_mm_set_ss(b), _mm_set_ss(a)));
    if constexpr (cpp::is_same_v<T, double>)
      return _mm_cvtsd_f64(_mm_andnot_pd(_mm_set_sd(b), _mm_set_sd(a)));
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                  \
    defined(LIBC_TARGET_CPU_HAS_ARM_NEON)
    if constexpr (cpp::is_same_v<T, float>)
      return vget_lane_f32(
          vreinterpret_f32_u32(vbic_u32(vreinterpret_u32_f32(vdup_n_f32(a)),
                                        vreinterpret_u32_f32(vdup_n_f32(b)))),
          0);
    if constexpr (cpp::is_same_v<T, double>)
      return vget_lane_f64(
          vreinterpret_f64_u64(vbic_u64(vreinterpret_u64_f64(vdup_n_f64(a)),
                                        vreinterpret_u64_f64(vdup_n_f64(b)))),
          0);
#endif
  }
  using StorageType = typename FPBits<T>::StorageType;
  return FPBits<T>(static_cast<StorageType>(FPBits<T>(a).uintval() &
                                            ~FPBits<T>(b).uintval()))
      .get_val();
}

// Bitwise NOT of a floating-point value (~a), performed directly in FP/SIMD
// registers when SSE2 or AArch64 NEON is available to avoid GPR round-trips.
template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<T>, T>
fp_not(T a) {
  if (!cpp::is_constant_evaluated()) {
#ifdef LIBC_TARGET_CPU_HAS_SSE2
    if constexpr (cpp::is_same_v<T, float>)
      return _mm_cvtss_f32(
          _mm_xor_ps(_mm_set_ss(a), _mm_castsi128_ps(_mm_set1_epi32(-1))));
    if constexpr (cpp::is_same_v<T, double>)
      return _mm_cvtsd_f64(
          _mm_xor_pd(_mm_set_sd(a), _mm_castsi128_pd(_mm_set1_epi64x(-1))));
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                  \
    defined(LIBC_TARGET_CPU_HAS_ARM_NEON)
    if constexpr (cpp::is_same_v<T, float>)
      return vget_lane_f32(
          vreinterpret_f32_u32(vmvn_u32(vreinterpret_u32_f32(vdup_n_f32(a)))),
          0);
    if constexpr (cpp::is_same_v<T, double>)
      return vget_lane_f64(
          vreinterpret_f64_u32(vmvn_u32(vreinterpret_u32_f64(vdup_n_f64(a)))),
          0);
#endif
  }
  using StorageType = typename FPBits<T>::StorageType;
  FPBits<T> res(a);
  res.set_uintval(static_cast<StorageType>(~res.uintval()));
  return res.get_val();
}

// Directly add an integer `hi` to the exponent field of a floating-point value
// `r`. It is equivalent to scaling `r` by 2^hi when both `r` and the resulting
// bits are normal.
// The default implementation bit-casts `r` to its unsigned storage type, shifts
// `hi` to the exponent field, adds the shifted `hi` to `r`'s bits, and
// bit-casts the result back to `T`.
// When SSE2 or AArch64 NEON is available, `float` and `double` use SIMD
// intrinsics to keep `r` in the FP/SIMD register and perform the shift and
// integer addition directly in the FP/SIMD registers, avoiding a GPR
// round-trip.
template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<T>, T>
scale_exp2(T r, int hi) {
  if (!cpp::is_constant_evaluated()) {
#ifdef LIBC_TARGET_CPU_HAS_SSE2
    if constexpr (cpp::is_same_v<T, float>) {
      __m128i v_exp =
          _mm_slli_epi32(_mm_cvtsi32_si128(hi), FPBits<T>::FRACTION_LEN);
      __m128i v_r = _mm_castps_si128(_mm_set_ss(r));
      return _mm_cvtss_f32(_mm_castsi128_ps(_mm_add_epi32(v_exp, v_r)));
    }
    if constexpr (cpp::is_same_v<T, double>) {
      __m128i v_exp =
          _mm_slli_epi64(_mm_cvtsi32_si128(hi), FPBits<T>::FRACTION_LEN);
      __m128i v_r = _mm_castpd_si128(_mm_set_sd(r));
      return _mm_cvtsd_f64(_mm_castsi128_pd(_mm_add_epi64(v_exp, v_r)));
    }
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64) && defined(__ARM_NEON)
    if constexpr (cpp::is_same_v<T, float>) {
      uint32x2_t v_exp = vshl_n_u32(vdup_n_u32(static_cast<uint32_t>(hi)),
                                    FPBits<T>::FRACTION_LEN);
      uint32x2_t v_r = vreinterpret_u32_f32(vdup_n_f32(r));
      return vget_lane_f32(vreinterpret_f32_u32(vadd_u32(v_exp, v_r)), 0);
    }
    if constexpr (cpp::is_same_v<T, double>) {
      uint64x1_t v_exp = vshl_n_u64(vdup_n_u64(static_cast<uint64_t>(hi)),
                                    FPBits<T>::FRACTION_LEN);
      uint64x1_t v_r = vreinterpret_u64_f64(vdup_n_f64(r));
      return vget_lane_f64(vreinterpret_f64_u64(vadd_u64(v_exp, v_r)), 0);
    }
#endif
  }
  using StorageType = typename FPBits<T>::StorageType;
  StorageType exp_hi = static_cast<StorageType>(static_cast<StorageType>(hi)
                                                << FPBits<T>::FRACTION_LEN);
  return FPBits<T>(static_cast<StorageType>(exp_hi + FPBits<T>(r).uintval()))
      .get_val();
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_FP_BITWISE_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Common header for multiply-add and multiply-sub implementations.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_MULTIPLY_ADD_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_MULTIPLY_ADD_H


#if defined(LIBC_TARGET_CPU_HAS_FMA)
#if !__has_builtin(__builtin_elementwise_fma) && defined(LIBC_COMPILER_IS_MSVC)
#if defined(LIBC_TARGET_ARCH_IS_X86)
#include <immintrin.h>
#elif defined(LIBC_TARGET_ARCH_IS_AARCH64)
#include <arm64_neon.h>
#endif
#endif
#endif // LIBC_TARGET_CPU_HAS_FMA

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

namespace internal {

template <typename T> struct HasHardwareFma : cpp::false_type {};

template <typename T> T fma_impl(T, T, T) = delete;
template <typename T> T fms_impl(T, T, T) = delete;
template <typename T> T fnma_impl(T, T, T) = delete;

// Hardware FMA helpers use builtins directly instead of including fma.h to
// avoid a circular dependency:
//   multiply_add.h -> fma.h -> generic/fma.h -> dyadic_float.h.
#if defined(LIBC_TARGET_CPU_HAS_FMA)

#ifdef LIBC_TARGET_CPU_HAS_FMA_FLOAT
template <> struct HasHardwareFma<float> : cpp::true_type {};

LIBC_ALWAYS_INLINE float fma_impl(float x, float y, float z) {
#if __has_builtin(__builtin_elementwise_fma)
  return __builtin_elementwise_fma(x, y, z);
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_X86)
  return _mm_cvtss_f32(
      _mm_fmadd_ss(_mm_set_ss(x), _mm_set_ss(y), _mm_set_ss(z)));
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_AARCH64)
  return vget_lane_f32(vfma_f32(vdup_n_f32(z), vdup_n_f32(x), vdup_n_f32(y)),
                       0);
#else
  return __builtin_fmaf(x, y, z);
#endif
}

LIBC_ALWAYS_INLINE float fms_impl(float x, float y, float z) {
#if __has_builtin(__builtin_elementwise_fma)
  return __builtin_elementwise_fma(x, y, -z);
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_X86)
  return _mm_cvtss_f32(
      _mm_fmsub_ss(_mm_set_ss(x), _mm_set_ss(y), _mm_set_ss(z)));
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_AARCH64)
  return vget_lane_f32(vfma_f32(vdup_n_f32(-z), vdup_n_f32(x), vdup_n_f32(y)),
                       0);
#else
  return __builtin_fmaf(x, y, -z);
#endif
}

LIBC_ALWAYS_INLINE float fnma_impl(float x, float y, float z) {
#if __has_builtin(__builtin_elementwise_fma)
  return __builtin_elementwise_fma(-x, y, z);
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_X86)
  return _mm_cvtss_f32(
      _mm_fnmadd_ss(_mm_set_ss(x), _mm_set_ss(y), _mm_set_ss(z)));
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_AARCH64)
  return vget_lane_f32(vfms_f32(vdup_n_f32(z), vdup_n_f32(x), vdup_n_f32(y)),
                       0);
#else
  return __builtin_fmaf(-x, y, z);
#endif
}
#endif // LIBC_TARGET_CPU_HAS_FMA_FLOAT

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
template <> struct HasHardwareFma<double> : cpp::true_type {};

LIBC_ALWAYS_INLINE double fma_impl(double x, double y, double z) {
#if __has_builtin(__builtin_elementwise_fma)
  return __builtin_elementwise_fma(x, y, z);
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_X86)
  return _mm_cvtsd_f64(
      _mm_fmadd_sd(_mm_set_sd(x), _mm_set_sd(y), _mm_set_sd(z)));
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_AARCH64)
  return vget_lane_f64(vfma_f64(vdup_n_f64(z), vdup_n_f64(x), vdup_n_f64(y)),
                       0);
#else
  return __builtin_fma(x, y, z);
#endif
}

LIBC_ALWAYS_INLINE double fms_impl(double x, double y, double z) {
#if __has_builtin(__builtin_elementwise_fma)
  return __builtin_elementwise_fma(x, y, -z);
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_X86)
  return _mm_cvtsd_f64(
      _mm_fmsub_sd(_mm_set_sd(x), _mm_set_sd(y), _mm_set_sd(z)));
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_AARCH64)
  return vget_lane_f64(vfma_f64(vdup_n_f64(-z), vdup_n_f64(x), vdup_n_f64(y)),
                       0);
#else
  return __builtin_fma(x, y, -z);
#endif
}

LIBC_ALWAYS_INLINE double fnma_impl(double x, double y, double z) {
#if __has_builtin(__builtin_elementwise_fma)
  return __builtin_elementwise_fma(-x, y, z);
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_X86)
  return _mm_cvtsd_f64(
      _mm_fnmadd_sd(_mm_set_sd(x), _mm_set_sd(y), _mm_set_sd(z)));
#elif defined(LIBC_COMPILER_IS_MSVC) && defined(LIBC_TARGET_ARCH_IS_AARCH64)
  return vget_lane_f64(vfms_f64(vdup_n_f64(z), vdup_n_f64(x), vdup_n_f64(y)),
                       0);
#else
  return __builtin_fma(-x, y, z);
#endif
}
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

#endif // LIBC_TARGET_CPU_HAS_FMA

} // namespace internal

// Compute x * y + z, using hardware FMA when available.
template <typename T>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
multiply_add(const T &x, const T &y, const T &z) {
  T prod = x * y;
  return prod + z;
}

template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
multiply_add(T x, T y, T z) {
  if constexpr (internal::HasHardwareFma<T>::value) {
    if (!cpp::is_constant_evaluated())
      return internal::fma_impl(x, y, z);
  }
  T prod = x * y;
  return prod + z;
}

// Compute x * y - z, using hardware FMA when available.
template <typename T>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
multiply_sub(const T &x, const T &y, const T &z) {
  T prod = x * y;
  return prod - z;
}

template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
multiply_sub(T x, T y, T z) {
  if constexpr (internal::HasHardwareFma<T>::value) {
    if (!cpp::is_constant_evaluated())
      return internal::fms_impl(x, y, z);
  }
  T prod = x * y;
  return prod - z;
}

// Compute x - y * z, using hardware FMA when available.
// Without FMA, when directed rounding modes (FE_UPWARD / FE_DOWNWARD) may be
// active, evaluate x + ((-y) * z) instead of x - (y * z) for floating-point
// types so that (-y) * z is rounded in the same direction as the outer sum
// when y or z is constant (e.g., for x = min_denormal and 0 < z < 1 in
// FE_UPWARD, RU(x + RU((-x) * z)) = x, whereas RU(x - RU(x * z)) = 0).
template <typename T>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
sub_multiply(const T &x, const T &y, const T &z) {
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  if constexpr (cpp::is_floating_point_v<T>) {
    T prod = (-y) * z;
    return x + prod;
  }
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  T prod = y * z;
  return x - prod;
}

template <typename T>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
sub_multiply(T x, T y, T z) {
  if constexpr (internal::HasHardwareFma<T>::value) {
    if (!cpp::is_constant_evaluated())
      return internal::fnma_impl(y, z, x);
  }
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  if constexpr (cpp::is_floating_point_v<T>) {
    T prod = (-y) * z;
    return x + prod;
  }
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  T prod = y * z;
  return x - prod;
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_MULTIPLY_ADD_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

template <typename T> struct DefaultSplit;
template <> struct DefaultSplit<float> {
  static constexpr size_t VALUE = 12;
};
template <> struct DefaultSplit<double> {
  static constexpr size_t VALUE = 27;
};

using DoubleDouble = NumberPair<double>;
using FloatFloat = NumberPair<float>;

// Dekker's FastTwoSum:
//   r_hi + r_lo ~ a + b
// In precision `p`, it's exact if `lsb(a) >= ulp(b)` and one of the following
// conditions satisfies:
//   (i)   rounding mode = RN
//   (ii)  e_a - e_b <= p
//   (iii) rounding mode = RD and b >= 0
//   (iv)  rounding mode = RU and b <= 0
//   (v)   rounding mode = RZ and ab >= 0
// Otherwise, the errors err = (a + b) - (r_hi + r_lo) is bounded by:
//   |err| <= 2^(-2p + 1) * ufp(a + b) <= 2^(-2p + 1) * ufp(r_hi)
// when `lsb(a) >= ulp(b)`.
// In particular,
//   |err| <=  2^-47 * ufp(r_hi) for single precision,
//         <= 2^-105 * ufp(r_hi) for double precision.
// If the condition `lsb(a) >= ulp(b)` does NOT satisfy, then:
//   |err| < 3 * 2^(-p) * |r_hi|.
// Reference:
//   Jeannerod, C.-P. and Zimmermann, P., "FastTwoSum revisited", ARITH 2025,
//     <https://www.arith2025.org/proceedings/215900a141.pdf>.
template <bool FAST2SUM = true, typename T = double>
LIBC_INLINE constexpr NumberPair<T> exact_add(T a, T b) {
  NumberPair<T> r;
  if constexpr (FAST2SUM) {
    r.hi = a + b;
    T t = r.hi - a;
    r.lo = b - t;
  } else {
    r.hi = a + b;
    T t1 = r.hi - a;
    T t2 = r.hi - t1;
    T t3 = b - t1;
    T t4 = a - t2;
    r.lo = t3 + t4;
  }
  return r;
}

template <bool FAST2SUM = true, typename T = double>
LIBC_INLINE constexpr NumberPair<T> exact_sub(T a, T b) {
  NumberPair<T> r;
  if constexpr (FAST2SUM) {
    r.hi = a - b;
    T t = a - r.hi;
    r.lo = t - b;
  } else {
    r.hi = a - b;
    T t1 = r.hi - a;
    T t2 = r.hi - t1;
    T t3 = a - t2;
    T t4 = b + t1;
    r.lo = t3 - t4;
  }
  return r;
}

// Following the above analysis of FastTwoSum,
// If `lsb(a.hi) >= ulp(b.hi)`, then the errors:
//   err = (a.hi + a.lo + b.hi + b.lo) - (r.hi - r.lo) is bounded by:
//   |err| < 2^(-2p) * ufp(r.hi) + 2^(-p + 2) * ufp(a.lo + b.lo).
template <bool FAST2SUM = true, typename T>
LIBC_INLINE constexpr NumberPair<T> add(const NumberPair<T> &a,
                                        const NumberPair<T> &b) {
  NumberPair<T> r = exact_add<FAST2SUM>(a.hi, b.hi);
  T lo = a.lo + b.lo;
  T r_lo = r.lo + lo;
  return exact_add<FAST2SUM>(r.hi, r_lo);
}

// Assumption: when FAST2SUM = true, |a.hi| >= |b|
template <bool FAST2SUM = true, typename T>
LIBC_INLINE constexpr NumberPair<T> add(const NumberPair<T> &a, T b) {
  NumberPair<T> r = exact_add<FAST2SUM>(a.hi, b);
  T r_lo = r.lo + a.lo;
  return exact_add<FAST2SUM>(r.hi, r_lo);
}

// Assumption: when FAST2SUM = true, |a| >= |b.hi|.
template <bool FAST2SUM = true, typename T>
LIBC_INLINE constexpr NumberPair<T> add(T a, const NumberPair<T> &b) {
  NumberPair<T> r = exact_add<FAST2SUM>(a, b.hi);
  T r_lo = r.lo + b.lo;
  return exact_add<FAST2SUM>(r.hi, r_lo);
}

// Assumption: when FAST2SUM = true, |a.hi| >= |b.hi|.
template <bool FAST2SUM = true, typename T>
LIBC_INLINE constexpr NumberPair<T> sub(const NumberPair<T> &a,
                                        const NumberPair<T> &b) {
  NumberPair<T> r = exact_sub<FAST2SUM>(a.hi, b.hi);
  T lo = a.lo - b.lo;
  T r_lo = r.lo + lo;
  return exact_add<FAST2SUM>(r.hi, r_lo);
}

// Assumption: when FAST2SUM = true, |a.hi| >= |b|.
template <bool FAST2SUM = true, typename T>
LIBC_INLINE constexpr NumberPair<T> sub(const NumberPair<T> &a, T b) {
  NumberPair<T> r = exact_sub<FAST2SUM>(a.hi, b);
  T r_lo = r.lo + a.lo;
  return exact_add<FAST2SUM>(r.hi, r_lo);
}

// Assumption: when FAST2SUM = true, |a| >= |b.hi|.
template <bool FAST2SUM = true, typename T>
LIBC_INLINE constexpr NumberPair<T> sub(T a, const NumberPair<T> &b) {
  NumberPair<T> r = exact_sub<FAST2SUM>(a, b.hi);
  T r_lo = r.lo - b.lo;
  return exact_add<FAST2SUM>(r.hi, r_lo);
}

// Veltkamp's Splitting for double precision.
// Note: This is proved to be correct for all rounding modes:
//   Zimmermann, P., "Note on the Veltkamp/Dekker Algorithms with Directed
//   Roundings," https://inria.hal.science/hal-04480440.
// Default splitting constant = 2^ceil(prec(double)/2) + 1 = 2^27 + 1.
template <typename T = double, size_t N = DefaultSplit<T>::VALUE>
LIBC_INLINE constexpr NumberPair<T> split(T a) {
  NumberPair<T> r;
  // CN = 2^N.
  constexpr T CN = static_cast<T>(1 << N);
  constexpr T C = CN + T(1);
  T t1 = C * a;
  T t2 = a - t1;
  r.hi = t1 + t2;
  r.lo = a - r.hi;
  return r;
}

// Helper for non-fma exact mult where the first number is already split.
template <typename T = double, size_t SPLIT_B = DefaultSplit<T>::VALUE>
LIBC_INLINE constexpr NumberPair<T> exact_mult(const NumberPair<T> &as, T a,
                                               T b) {
  NumberPair<T> bs = split<T, SPLIT_B>(b);
  NumberPair<T> r;

  r.hi = a * b;
  T t1 = as.hi * bs.hi - r.hi;
  T t2 = as.hi * bs.lo + t1;
  T t3 = as.lo * bs.hi + t2;
  r.lo = as.lo * bs.lo + t3;

  return r;
}

// Note: When FMA instruction is not available, the `exact_mult` function is
// only correct for round-to-nearest mode.  See:
//   Zimmermann, P., "Note on the Veltkamp/Dekker Algorithms with Directed
//   Roundings," https://inria.hal.science/hal-04480440.
// Using Theorem 1 in the paper above, without FMA instruction, if we restrict
// the generated constants to precision <= 51, and splitting it by 2^28 + 1,
// then a * b = r.hi + r.lo is exact for all rounding modes.
template <typename T = double, size_t SPLIT_B = DefaultSplit<T>::VALUE>
LIBC_INLINE constexpr NumberPair<T> exact_mult(T a, T b) {
  NumberPair<T> r;

  if constexpr (TargetCpuHasFma<T>::VALUE) {
    r.hi = a * b;
    // Prevent `-r.hi` inside `multiply_sub` from being rewritten into
    // `a * (-b)` when `a * b` is duplicated (e.g. by SLP vectorization), which
    // breaks directed rounding modes (`RU(a * (-b)) != -RU(a * b)`).
    LIBC_DO_NOT_OPTIMIZE_ROUNDING(r.hi);
    r.lo = fputil::multiply_sub(a, b, r.hi);
  } else {
    // Dekker's Product.
    NumberPair<T> as = split(a);

    r = exact_mult<T, SPLIT_B>(as, a, b);
  }

  return r;
}

template <typename T = double>
LIBC_INLINE constexpr NumberPair<T> quick_mult(T a, const NumberPair<T> &b) {
  NumberPair<T> r = exact_mult(a, b.hi);
  r.lo = multiply_add(a, b.lo, r.lo);
  return r;
}

template <size_t SPLIT_B = 27>
LIBC_INLINE constexpr DoubleDouble quick_mult(const DoubleDouble &a,
                                              const DoubleDouble &b) {
  DoubleDouble r = exact_mult<double, SPLIT_B>(a.hi, b.hi);
  double t1 = multiply_add(a.hi, b.lo, r.lo);
  double t2 = multiply_add(a.lo, b.hi, t1);
  r.lo = t2;
  return r;
}

// Assuming |c| >= |a * b|.
template <>
LIBC_INLINE constexpr DoubleDouble
multiply_add<DoubleDouble>(const DoubleDouble &a, const DoubleDouble &b,
                           const DoubleDouble &c) {
  return add(c, quick_mult(a, b));
}

// Assuming |a * b| >= |c|.
template <>
LIBC_INLINE DoubleDouble multiply_sub<DoubleDouble>(const DoubleDouble &a,
                                                    const DoubleDouble &b,
                                                    const DoubleDouble &c) {
  return sub(quick_mult(a, b), c);
}

// Assuming |a| >= |b * c|.
template <>
LIBC_INLINE DoubleDouble sub_multiply<DoubleDouble>(const DoubleDouble &a,
                                                    const DoubleDouble &b,
                                                    const DoubleDouble &c) {
  return sub(a, quick_mult(b, c));
}

// Compute a * b ~ r.hi + r.lo using bitmask splitting when FMA is not
// available. Assuming no overflow or underflow, without FMA:
// - When ACCURATE is true (default):
//   - float: a * b = r.hi + r.lo is exact for all rounding modes.
//   - double: |(a * b) - (r.hi + r.lo)| <= 2^-104 * |a * b| for all rounding
//     modes, and a * b = r.hi + r.lo is exact for all rounding modes if either
//     input has precision <= 52 (or prec(a) + prec(b) <= 105).
// - When ACCURATE is false:
//   - float:  |(a * b) - (r.hi + r.lo)| <= 2^-33 * |a * b| for all rounding
//     modes.
//   - double: |(a * b) - (r.hi + r.lo)| <= 2^-75 * |a * b| for all rounding
//     modes.
template <bool ACCURATE = true, typename T = double,
          cpp::enable_if_t<cpp::is_floating_point_v<T>, int> = 0>
LIBC_ALWAYS_INLINE LIBC_CONSTEXPR NumberPair<T> mul_dd(T a, T b) {
  if constexpr (TargetCpuHasFma<T>::VALUE) {
    return exact_mult(a, b);
  } else {
    using StorageType = typename FPBits<T>::StorageType;
    constexpr StorageType HI_MASK_U =
        ~((StorageType(1) << DefaultSplit<T>::VALUE) - 1);
    LIBC_BIT_CAST_CONSTEXPR_VAR T HI_MASK = cpp::bit_cast<T>(HI_MASK_U);
    // Split a = a_hi + a_lo and b = b_hi + b_lo so a_hi * b_hi is exact:
    T a_hi = fp_and(a, HI_MASK);
    T a_lo = a - a_hi;
    T b_hi = fp_and(b, HI_MASK);
    T b_lo = b - b_hi;
    T p_hh = a_hi * b_hi;
    T p_hl = a_hi * b_lo;
    if constexpr (ACCURATE) {
      // Accurate path: r.hi = a * b, r.lo ~ (a_hi * b_hi - r.hi) +
      // a_hi * b_lo + a_lo * b_hi + a_lo * b_lo.
      T r_hi = a * b;
      T t1 = (p_hh - r_hi) + p_hl;
      T p_lh = a_lo * b_hi;
      T t2 = p_lh + t1;
      T p_ll = a_lo * b_lo;
      T r_lo = p_ll + t2;
      return {r_lo, r_hi};
    } else {
      // Fast path: r.hi = a_hi * b_hi, r.lo ~ a_hi * b_lo + a_lo * b.
      T p_l = a_lo * b;
      return {p_hl + p_l, p_hh};
    }
  }
}

// Accurate double-double division, following Karp-Markstein's trick for
// division, implemented in the CORE-MATH project at:
// https://gitlab.inria.fr/core-math/core-math/-/blob/master/src/binary64/tan/tan.c#L1855
//
// Error bounds:
// Let a = ah + al, b = bh + bl.
// Let r = rh + rl be the approximation of (ah + al) / (bh + bl).
// Then:
//   (ah + al) / (bh + bl) - rh =
// = ((ah - bh * rh) + (al - bl * rh)) / (bh + bl)
// = (1 + O(bl/bh)) * ((ah - bh * rh) + (al - bl * rh)) / bh
// Let q = round(1/bh), then the above expressions are approximately:
// = (1 + O(bl / bh)) * (1 + O(2^-52)) * q * ((ah - bh * rh) + (al - bl * rh))
// So we can compute:
//   rl = q * (ah - bh * rh) + q * (al - bl * rh)
// as accurate as possible, then the error is bounded by:
//   |(ah + al) / (bh + bl) - (rh + rl)| < O(bl/bh) * (2^-52 + al/ah + bl/bh)
template <typename T>
LIBC_INLINE constexpr NumberPair<T> div(const NumberPair<T> &a,
                                        const NumberPair<T> &b) {
  NumberPair<T> r;
  T q = T(1) / b.hi;
  r.hi = a.hi * q;
  LIBC_DO_NOT_OPTIMIZE_ROUNDING(r.hi);

#ifdef LIBC_TARGET_CPU_HAS_FMA
  T e_hi = fputil::sub_multiply(a.hi, b.hi, r.hi);
  T e_lo = fputil::sub_multiply(a.lo, b.lo, r.hi);
#else
  NumberPair<T> b_hi_r_hi = fputil::exact_mult(b.hi, -r.hi);
  NumberPair<T> b_lo_r_hi = fputil::exact_mult(b.lo, -r.hi);
  T e_hi = (a.hi + b_hi_r_hi.hi) + b_hi_r_hi.lo;
  T e_lo = (a.lo + b_lo_r_hi.hi) + b_lo_r_hi.lo;
#endif // LIBC_TARGET_CPU_HAS_FMA

  r.lo = q * (e_hi + e_lo);
  return r;
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_DOUBLE_DOUBLE_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Arbitrary-precision binary floating-point type DyadicFloat<Bits>.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_DYADIC_FLOAT_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_DYADIC_FLOAT_H

//===---- Free-standing function to detect rounding mode --------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_ROUNDING_MODE_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_ROUNDING_MODE_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

namespace generic {

// Quick free-standing test whether fegetround() == FE_UPWARD.
// Using the following observation:
//   1.0f + 2^-25 = 1.0f        for FE_TONEAREST, FE_DOWNWARD, FE_TOWARDZERO
//                = 0x1.000002f for FE_UPWARD.
LIBC_INLINE bool fenv_is_round_up() {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  return false;
#else
  static volatile float x = 0x1.0p-25f;
  return (1.0f + x != 1.0f);
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Quick free-standing test whether fegetround() == FE_DOWNWARD.
// Using the following observation:
//   -1.0f - 2^-25 = -1.0f        for FE_TONEAREST, FE_UPWARD, FE_TOWARDZERO
//                 = -0x1.000002f for FE_DOWNWARD.
LIBC_INLINE bool fenv_is_round_down() {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  return false;
#else
  static volatile float x = 0x1.0p-25f;
  return (-1.0f - x != -1.0f);
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Quick free-standing test whether fegetround() == FE_TONEAREST.
// Using the following observation:
//   1.5f + 2^-24 = 1.5f           for FE_TONEAREST, FE_DOWNWARD, FE_TOWARDZERO
//                = 0x1.100002p0f  for FE_UPWARD,
//   1.5f - 2^-24 = 1.5f           for FE_TONEAREST, FE_UPWARD
//                = 0x1.0ffffep-1f for FE_DOWNWARD, FE_TOWARDZERO
LIBC_INLINE bool fenv_is_round_to_nearest() {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  return true;
#else
  static volatile float x = 0x1.0p-24f;
  float y = 1.5f + x;
  return (y == 1.5f - x);
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Quick free-standing test whether fegetround() == FE_TOWARDZERO.
// Using the following observation:
//   1.0f + 2^-23 + 2^-24 = 0x1.000002p0f for FE_DOWNWARD, FE_TOWARDZERO
//                        = 0x1.000004p0f for FE_TONEAREST, FE_UPWARD,
//  -1.0f - 2^-24 = -1.0f          for FE_TONEAREST, FE_UPWARD, FE_TOWARDZERO
//                = -0x1.000002p0f for FE_DOWNWARD
// So:
// (0x1.000002p0f + 2^-24) + (-1.0f - 2^-24) = 2^-23 for FE_TOWARDZERO
//                                           = 2^-22 for FE_TONEAREST, FE_UPWARD
//                                           = 0 for FE_DOWNWARD
LIBC_INLINE bool fenv_is_round_to_zero() {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  return false;
#else
  static volatile float x = 0x1.0p-24f;
  float y = x;
  return ((0x1.000002p0f + y) + (-1.0f - y) == 0x1.0p-23f);
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Quick free standing get rounding mode based on the above observations.
LIBC_INLINE int quick_get_round() {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  return FE_TONEAREST;
#else
  static volatile float x = 0x1.0p-24f;
  float y = x;
  float z = (0x1.000002p0f + y) + (-1.0f - y);

  if (z == 0.0f)
    return FE_DOWNWARD;
  if (z == 0x1.0p-23f)
    return FE_TOWARDZERO;
  return (2.0f + y == 2.0f) ? FE_TONEAREST : FE_UPWARD;
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

} // namespace generic

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT bool fenv_is_round_up() {
  if (cpp::is_constant_evaluated()) {
    return false;
  } else {
    return generic::fenv_is_round_up();
  }
}

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT bool fenv_is_round_down() {
  if (cpp::is_constant_evaluated()) {
    return false;
  } else {
    return generic::fenv_is_round_down();
  }
}

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT bool fenv_is_round_to_nearest() {
  if (cpp::is_constant_evaluated()) {
    return true;
  } else {
    return generic::fenv_is_round_to_nearest();
  }
}

LIBC_INLINE LIBC_CONSTEXPR_DEFAULT bool fenv_is_round_to_zero() {
  if (cpp::is_constant_evaluated()) {
    return false;
  } else {
    return generic::fenv_is_round_to_zero();
  }
}

// Quick free standing get rounding mode based on the above observations.
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT int quick_get_round() {
  if (cpp::is_constant_evaluated()) {
    return FE_TONEAREST;
  } else {
    return generic::quick_get_round();
  }
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_ROUNDING_MODE_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

// Decide whether to round a UInt up, down or not at all at a given bit
// position, based on the current rounding mode. The assumption is that the
// caller is going to make the integer `value >> rshift`, and then might need
// to round it up by 1 depending on the value of the bits shifted off the
// bottom.
//
// `logical_sign` causes the behavior of FE_DOWNWARD and FE_UPWARD to
// be reversed, which is what you'd want if this is the mantissa of a
// negative floating-point number.
//
// Return value is +1 if the value should be rounded up; -1 if it should be
// rounded down; 0 if it's exact and needs no rounding.
template <size_t Bits>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT int
rounding_direction(const LIBC_NAMESPACE::UInt<Bits> &value, size_t rshift,
                   [[maybe_unused]] Sign logical_sign) {
  // logical_sign only affects FE_DOWNWARD and FE_UPWARD rounding modes. In the
  // case of LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY being enabled, this option
  // is no-op

  if (rshift == 0 || (rshift < Bits && (value << (Bits - rshift)) == 0) ||
      (rshift >= Bits && value == 0))
    return 0; // exact

#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  if (rshift > 0 && rshift <= Bits && value.get_bit(rshift - 1)) {
    // We round up, unless the value is an exact halfway case and
    // the bit that will end up in the units place is 0, in which
    // case tie-break-to-even says round down.
    bool round_bit = rshift < Bits ? value.get_bit(rshift) : 0;
    return round_bit != 0 || (value << (Bits - rshift + 1)) != 0 ? +1 : -1;
  } else {
    return -1;
  }
#else  // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  switch (quick_get_round()) {
  case FE_TONEAREST:
    if (rshift > 0 && rshift <= Bits && value.get_bit(rshift - 1)) {
      // We round up, unless the value is an exact halfway case and
      // the bit that will end up in the units place is 0, in which
      // case tie-break-to-even says round down.
      bool round_bit = rshift < Bits ? value.get_bit(rshift) : 0;
      return round_bit != 0 || (value << (Bits - rshift + 1)) != 0 ? +1 : -1;
    } else {
      return -1;
    }
  case FE_TOWARDZERO:
    return -1;
  case FE_DOWNWARD:
    return logical_sign.is_neg() ? +1 : -1;
  case FE_UPWARD:
    return logical_sign.is_pos() ? +1 : -1;
  default:
    __builtin_unreachable();
  }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// A generic class to perform computations of high precision floating points.
// We store the value in dyadic format, including 3 fields:
//   sign    : boolean value - false means positive, true means negative
//   exponent: the exponent value of the least significant bit of the mantissa.
//   mantissa: unsigned integer of length `Bits`.
// So the real value that is stored is:
//   real value = (-1)^sign * 2^exponent * (mantissa as unsigned integer)
// The stored data is normal if for non-zero mantissa, the leading bit is 1.
// The outputs of the constructors and most functions will be normalized.
// To simplify and improve the efficiency, many functions will assume that the
// inputs are normal.
template <size_t Bits> struct DyadicFloat {
  using MantissaType = LIBC_NAMESPACE::UInt<Bits>;

  Sign sign = Sign::POS;
  int exponent = 0;
  MantissaType mantissa = MantissaType(0);

  LIBC_INLINE constexpr DyadicFloat() = default;

  template <typename T, cpp::enable_if_t<cpp::is_floating_point_v<T>, int> = 0>
  LIBC_INLINE LIBC_BIT_CAST_CONSTEXPR DyadicFloat(T x) {
    static_assert(FPBits<T>::FRACTION_LEN < Bits);
    FPBits<T> x_bits(x);
    sign = x_bits.sign();
    exponent = x_bits.get_explicit_exponent() - FPBits<T>::FRACTION_LEN;
    mantissa = MantissaType(x_bits.get_explicit_mantissa());
    normalize();
  }

  LIBC_INLINE constexpr DyadicFloat(Sign s, int e, const MantissaType &m)
      : sign(s), exponent(e), mantissa(m) {
    normalize();
  }

  // Normalizing the mantissa, bringing the leading 1 bit to the most
  // significant bit.
  LIBC_INLINE constexpr DyadicFloat &normalize() {
    if (!mantissa.is_zero()) {
      int shift_length = cpp::countl_zero(mantissa);
      exponent -= shift_length;
      mantissa <<= static_cast<size_t>(shift_length);
    }
    return *this;
  }

  // Used for aligning exponents.  Output might not be normalized.
  LIBC_INLINE constexpr DyadicFloat &shift_left(unsigned shift_length) {
    exponent -= static_cast<int>(shift_length);
    if (shift_length < Bits)
      mantissa <<= shift_length;
    else
      mantissa = MantissaType(0);
    return *this;
  }

  // Used for aligning exponents.  Output might not be normalized.
  LIBC_INLINE constexpr DyadicFloat &shift_right(unsigned shift_length) {
    exponent += static_cast<int>(shift_length);
    if (shift_length < Bits)
      mantissa >>= shift_length;
    else
      mantissa = MantissaType(0);
    return *this;
  }

  // Assume that it is already normalized.  Output the unbiased exponent.
  LIBC_INLINE constexpr int get_unbiased_exponent() const {
    return exponent + (Bits - 1);
  }

  // Produce a correctly rounded DyadicFloat from a too-large mantissa,
  // by shifting it down and rounding if necessary.
  template <size_t MantissaBits>
  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT static DyadicFloat<Bits>
  round(Sign result_sign, int result_exponent,
        const LIBC_NAMESPACE::UInt<MantissaBits> &input_mantissa,
        size_t rshift) {
    MantissaType result_mantissa(input_mantissa >> rshift);
    if (rounding_direction(input_mantissa, rshift, result_sign) > 0) {
      ++result_mantissa;
      if (result_mantissa == 0) {
        // Rounding up made the mantissa integer wrap round to 0,
        // carrying a bit off the top. So we've rounded up to the next
        // exponent.
        result_mantissa.set_bit(Bits - 1);
        ++result_exponent;
      }
    }
    return DyadicFloat(result_sign, result_exponent, result_mantissa);
  }

  // The integer core of generic_as().  The destination is named by FPType, so
  // it also covers formats with no usable native type (float16 without
  // _Float16).
  template <FPType DstType, bool ShouldSignalExceptions,
            bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING>
  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT typename FPRep<DstType>::StorageType
  generic_as_bits() const {
    using DstRep = FPRep<DstType>;
    using StorageType = typename DstRep::StorageType;
    // Native type used to pick the exception-raising specialization; formats
    // without one fall back to the generic version.
    using ExceptT = cpp::conditional_t<
        DstType == FPType::IEEE754_Binary32, float,
        cpp::conditional_t<DstType == FPType::IEEE754_Binary64, double, void>>;
    static_assert(DstRep::FRACTION_LEN < Bits);

    constexpr int EXTRA_FRACTION_LEN = Bits - 1 - DstRep::FRACTION_LEN;

    if (mantissa == 0)
      return DstRep::zero(sign).uintval();

    int unbiased_exp = get_unbiased_exponent();

    if (unbiased_exp + DstRep::EXP_BIAS >= DstRep::MAX_BIASED_EXPONENT) {
      if (!cpp::is_constant_evaluated()) {
#if !(defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                      \
      defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY))
        if constexpr (ShouldSignalExceptions && internal::HAS_HW_FPU<ExceptT>) {
          set_errno_if_required(ERANGE);
          ExceptT r = internal::OVERFLOW_FACTOR<ExceptT> *
                      internal::OVERFLOW_VAL<ExceptT>[sign.is_neg()];
          return FPBits<ExceptT>(r).uintval();
        }
#endif
      }
      if constexpr (ShouldSignalExceptions) {
        set_errno_if_required(ERANGE);
        raise_overflow_except_if_required<ExceptT>();
      }

#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
      return DstRep::inf(sign).uintval();
#else  // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
      switch (quick_get_round()) {
      case FE_TONEAREST:
        return DstRep::inf(sign).uintval();
      case FE_TOWARDZERO:
        return DstRep::max_normal(sign).uintval();
      case FE_DOWNWARD:
        if (sign.is_pos())
          return DstRep::max_normal(Sign::POS).uintval();
        return DstRep::inf(Sign::NEG).uintval();
      case FE_UPWARD:
        if (sign.is_neg())
          return DstRep::max_normal(Sign::NEG).uintval();
        return DstRep::inf(Sign::POS).uintval();
      default:
        __builtin_unreachable();
      }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    }

    StorageType out_biased_exp = 0;
    StorageType out_mantissa = 0;
    bool round = false;
    bool half_round = false;
    bool sticky = false;
    bool underflow = false;

    if (unbiased_exp < -DstRep::EXP_BIAS - DstRep::FRACTION_LEN) {
      sticky = true;
      underflow = true;
    } else if (unbiased_exp == -DstRep::EXP_BIAS - DstRep::FRACTION_LEN) {
      round = true;
      underflow = true;
      MantissaType sticky_mask = (MantissaType(1) << (Bits - 1)) - 1;
      sticky = (mantissa & sticky_mask) != 0;
    } else {
      int extra_fraction_len = EXTRA_FRACTION_LEN;

      if (unbiased_exp < 1 - DstRep::EXP_BIAS) {
        underflow = true;
        extra_fraction_len += 1 - DstRep::EXP_BIAS - unbiased_exp;
      } else {
        out_biased_exp =
            static_cast<StorageType>(unbiased_exp + DstRep::EXP_BIAS);
      }

      if (extra_fraction_len > 0) {
        MantissaType round_mask = MantissaType(1) << (extra_fraction_len - 1);
        round = (mantissa & round_mask) != 0;
        half_round = (mantissa & (round_mask >> 1)) != 0;
        MantissaType sticky_mask = round_mask - 1;
        sticky = (mantissa & sticky_mask) != 0;
      }

      out_mantissa = static_cast<StorageType>(mantissa >> extra_fraction_len);
    }

    bool lsb = (out_mantissa & 1) != 0;

    DstRep result = DstRep::create_value(sign, out_biased_exp, out_mantissa);

    // Skip rounding-mode detection on exact conversions: quick_get_round()
    // performs inexact float arithmetic and would spuriously raise FE_INEXACT.
    if (round || sticky) {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
      if (round && (lsb || sticky))
        result = result.next_toward_inf();
#else
      int rounding = quick_get_round();
      if ((rounding == FE_TONEAREST && round && (lsb || sticky)) ||
          (rounding == FE_DOWNWARD && sign.is_neg()) ||
          (rounding == FE_UPWARD && sign.is_pos()))
        result = result.next_toward_inf();
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY

      if constexpr (ShouldSignalExceptions) {
        if (result.is_inf()) {
          set_errno_if_required(ERANGE);
          raise_overflow_except_if_required<ExceptT>();
        } else {
          // When subnormal rounding carries up to min_normal, p-bit unbounded
          // rounding also reaches min_normal iff round == 1 and either
          // half_round == 1 (FE_TONEAREST) or sticky != 0 (away from zero).
          if constexpr (UnderflowAfterRounding) {
            if (underflow && result.is_normal()) {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
              underflow = !(round && half_round);
#else
              bool next_bit = (rounding == FE_TONEAREST) ? half_round : sticky;
              underflow = !(round && next_bit);
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
            }
          }
          if (underflow) {
            set_errno_if_required(ERANGE);
            raise_underflow_except_if_required<ExceptT>();
          } else {
            raise_except_if_required(FE_INEXACT);
          }
        }
      }
    }

    return result.uintval();
  }

  template <typename T, bool ShouldSignalExceptions,
            bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING>
  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT cpp::enable_if_t<
      cpp::is_floating_point_v<T> && (FPBits<T>::FRACTION_LEN < Bits), T>
  generic_as() const {
    return FPBits<T>(generic_as_bits<get_fp_type<T>(), ShouldSignalExceptions,
                                     UnderflowAfterRounding>())
        .get_val();
  }

  template <typename T, bool ShouldSignalExceptions = true,
            bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING,
            typename = cpp::enable_if_t<cpp::is_floating_point_v<T> &&
                                            (FPBits<T>::FRACTION_LEN < Bits),
                                        void>>
  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T fast_as() const {
    if (LIBC_UNLIKELY(mantissa.is_zero()))
      return FPBits<T>::zero(sign).get_val();

    // Assume that it is normalized, and output is also normal.
    constexpr uint32_t PRECISION = FPBits<T>::FRACTION_LEN + 1;
    using output_bits_t = typename FPBits<T>::StorageType;
    constexpr output_bits_t IMPLICIT_MASK =
        FPBits<T>::SIG_MASK - FPBits<T>::FRACTION_MASK;

    int exp_hi = exponent + static_cast<int>((Bits - 1) + FPBits<T>::EXP_BIAS);

    if (LIBC_UNLIKELY(exp_hi > 2 * FPBits<T>::EXP_BIAS)) {
      // Results overflow.
      if (cpp::is_constant_evaluated())
        return FPBits<T>::inf(sign).get_val();

      if constexpr (ShouldSignalExceptions)
        set_errno_if_required(ERANGE);

#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
      return FPBits<T>::inf(sign).get_val();
#else
      if constexpr (ShouldSignalExceptions && internal::HAS_HW_FPU<T>) {
        return internal::OVERFLOW_FACTOR<T> *
               internal::OVERFLOW_VAL<T>[sign.is_neg()];
      } else {
        if constexpr (ShouldSignalExceptions)
          raise_overflow_except_if_required<T>();
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
        int rounding = quick_get_round();
        if (rounding == FE_TOWARDZERO ||
            (rounding == FE_DOWNWARD && sign.is_pos()) ||
            (rounding == FE_UPWARD && sign.is_neg()))
          return FPBits<T>::max_normal(sign).get_val();
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
        return FPBits<T>::inf(sign).get_val();
      }
#endif
    }

    bool denorm = false;
    uint32_t shift = Bits - PRECISION;
    if (LIBC_UNLIKELY(exp_hi <= 0)) {
      // Output is denormal.
      denorm = true;
      shift = (Bits - PRECISION) + static_cast<uint32_t>(1 - exp_hi);

      exp_hi = FPBits<T>::EXP_BIAS;
    }

    int exp_lo = exp_hi - static_cast<int>(PRECISION) - 1;

    MantissaType m_hi =
        shift >= MantissaType::BITS ? MantissaType(0) : mantissa >> shift;

    T d_hi = FPBits<T>::create_value(
                 sign, static_cast<output_bits_t>(exp_hi),
                 (static_cast<output_bits_t>(m_hi) & FPBits<T>::SIG_MASK) |
                     IMPLICIT_MASK)
                 .get_val();

    MantissaType round_mask =
        shift - 1 >= MantissaType::BITS ? 0 : MantissaType(1) << (shift - 1);
    MantissaType sticky_mask = round_mask - MantissaType(1);

    bool round_bit = !(mantissa & round_mask).is_zero();
    bool sticky_bit = !(mantissa & sticky_mask).is_zero();
    int round_and_sticky = int(round_bit) * 2 + int(sticky_bit);

    T d_lo{};

    if (LIBC_UNLIKELY(exp_lo <= 0)) {
      // d_lo is denormal, but the output is normal.
      int scale_up_exponent = 1 - exp_lo;
      T scale_up_factor =
          FPBits<T>::create_value(Sign::POS,
                                  static_cast<output_bits_t>(
                                      FPBits<T>::EXP_BIAS + scale_up_exponent),
                                  IMPLICIT_MASK)
              .get_val();
      T scale_down_factor =
          FPBits<T>::create_value(Sign::POS,
                                  static_cast<output_bits_t>(
                                      FPBits<T>::EXP_BIAS - scale_up_exponent),
                                  IMPLICIT_MASK)
              .get_val();

      d_lo = FPBits<T>::create_value(
                 sign, static_cast<output_bits_t>(exp_lo + scale_up_exponent),
                 IMPLICIT_MASK)
                 .get_val();

      return multiply_add(d_lo, T(round_and_sticky), d_hi * scale_up_factor) *
             scale_down_factor;
    }

    d_lo = FPBits<T>::create_value(sign, static_cast<output_bits_t>(exp_lo),
                                   IMPLICIT_MASK)
               .get_val();

    // Still correct without FMA instructions if `d_lo` is not underflow.
    T r = multiply_add(d_lo, T(round_and_sticky), d_hi);

    if (LIBC_UNLIKELY(denorm)) {
      // Exponent before rounding is in denormal range, simply clear the
      // exponent field.
      output_bits_t clear_exp = static_cast<output_bits_t>(
          output_bits_t(exp_hi) << FPBits<T>::SIG_LEN);
      output_bits_t r_bits = FPBits<T>(r).uintval() - clear_exp;

      if (!(r_bits & FPBits<T>::EXP_MASK)) {
        // Output is denormal after rounding, clear the implicit bit for
        // 80-bit long double.
        r_bits -= IMPLICIT_MASK;
      }

      if (ShouldSignalExceptions && round_and_sticky) {
        bool underflow = true;
        if constexpr (UnderflowAfterRounding) {
          if (r_bits & FPBits<T>::EXP_MASK) {
            bool half_round_bit = !(mantissa & (round_mask >> 1)).is_zero();
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
            underflow = !(round_bit && half_round_bit);
#else
            bool next_bit = (quick_get_round() == FE_TONEAREST) ? half_round_bit
                                                                : sticky_bit;
            underflow = !(round_bit && next_bit);
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
          }
        }
        if (underflow) {
          set_errno_if_required(ERANGE);
          raise_underflow_except_if_required<T>();
        } else {
          raise_except_if_required(FE_INEXACT);
        }
      }

      return FPBits<T>(r_bits).get_val();
    }

    return r;
  }

  // Assume that it is already normalized.
  // Output is rounded correctly with respect to the current rounding mode.
  template <typename T, bool ShouldSignalExceptions = true,
            bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING,
            typename = cpp::enable_if_t<cpp::is_floating_point_v<T> &&
                                            (FPBits<T>::FRACTION_LEN < Bits),
                                        void>>
  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T as() const {
    if constexpr (cpp::is_same_v<T, bfloat16> || cpp::is_same_v<T, Float128> ||
                  cpp::is_same_v<T, Float80> || cpp::is_same_v<T, Float16>
#if defined(LIBC_TYPES_HAS_FLOAT16) && !defined(__LIBC_USE_FLOAT16_CONVERSION)
                  || cpp::is_same_v<T, float16>
#endif
#if defined(LIBC_TYPES_HAS_NATIVE_FLOAT128)
                  || cpp::is_same_v<T, float128>
#endif
    )
      return generic_as<T, ShouldSignalExceptions, UnderflowAfterRounding>();
    else
      return fast_as<T, ShouldSignalExceptions, UnderflowAfterRounding>();
  }

  template <typename T,
            typename = cpp::enable_if_t<cpp::is_floating_point_v<T> &&
                                            (FPBits<T>::FRACTION_LEN < Bits),
                                        void>>
  LIBC_INLINE explicit constexpr operator T() const {
    return as<T, /*ShouldSignalExceptions=*/true>();
  }

  LIBC_INLINE constexpr MantissaType as_mantissa_type() const {
    if (mantissa.is_zero())
      return 0;

    MantissaType new_mant = mantissa;
    if (exponent > 0) {
      new_mant <<= exponent;
    } else {
      // Cast the exponent to size_t before negating it, rather than after,
      // to avoid undefined behavior negating INT_MIN as an integer (although
      // exponents coming in to this function _shouldn't_ be that large). The
      // result should always end up as a positive size_t.
      size_t shift = -static_cast<size_t>(exponent);
      size_t limit = cpp::numeric_limits<MantissaType>::digits;
      if (shift >= limit)
        new_mant = 0;
      else
        new_mant >>= shift;
    }

    if (sign.is_neg()) {
      new_mant = (~new_mant) + 1;
    }

    return new_mant;
  }

  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT MantissaType
  as_mantissa_type_rounded(int *round_dir_out = nullptr) const {
    int round_dir = 0;
    MantissaType new_mant;
    if (mantissa.is_zero()) {
      new_mant = 0;
    } else {
      new_mant = mantissa;
      if (exponent > 0) {
        new_mant <<= exponent;
      } else if (exponent < 0) {
        // Cast the exponent to size_t before negating it, rather than after,
        // to avoid undefined behavior negating INT_MIN as an integer
        // (although exponents coming in to this function _shouldn't_ be that
        // large). The result should always end up as a positive size_t.
        size_t shift = -static_cast<size_t>(exponent);
        if (shift >= Bits)
          new_mant = 0;
        else
          new_mant >>= shift;
        round_dir = rounding_direction(mantissa, shift, sign);
        if (round_dir > 0)
          ++new_mant;
      }

      if (sign.is_neg()) {
        new_mant = (~new_mant) + 1;
      }
    }

    if (round_dir_out)
      *round_dir_out = round_dir;

    return new_mant;
  }

  LIBC_INLINE constexpr DyadicFloat operator-() const {
    return DyadicFloat(sign.negate(), exponent, mantissa);
  }
};

// Quick add - Add 2 dyadic floats with rounding toward 0 and then normalize
// the output:
//   - Align the exponents so that:
//     new a.exponent = new b.exponent = max(a.exponent, b.exponent)
//   - Add or subtract the mantissas depending on the signs.
//   - Normalize the result.
// The absolute errors compared to the mathematical sum is bounded by:
//   | quick_add(a, b) - (a + b) | < MSB(a + b) * 2^(-Bits + 2),
// i.e., errors are up to 2 ULPs.
// Assume inputs are normalized (by constructors or other functions) so that
// we don't need to normalize the inputs again in this function.  If the
// inputs are not normalized, the results might lose precision significantly.
template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits> quick_add(DyadicFloat<Bits> a,
                                                  DyadicFloat<Bits> b) {
  if (LIBC_UNLIKELY(a.mantissa.is_zero()))
    return b;
  if (LIBC_UNLIKELY(b.mantissa.is_zero()))
    return a;

  // Align exponents
  if (a.exponent > b.exponent)
    b.shift_right(static_cast<unsigned>(a.exponent - b.exponent));
  else if (b.exponent > a.exponent)
    a.shift_right(static_cast<unsigned>(b.exponent - a.exponent));

  DyadicFloat<Bits> result;

  if (a.sign == b.sign) {
    // Addition
    result.sign = a.sign;
    result.exponent = a.exponent;
    result.mantissa = a.mantissa;
    if (result.mantissa.add_overflow(b.mantissa)) {
      // Mantissa addition overflow.
      result.shift_right(1);
      result.mantissa.val[DyadicFloat<Bits>::MantissaType::WORD_COUNT - 1] |=
          (uint64_t(1) << 63);
    }
    // Result is already normalized.
    return result;
  }

  // Subtraction
  if (a.mantissa >= b.mantissa) {
    result.sign = a.sign;
    result.exponent = a.exponent;
    result.mantissa = a.mantissa - b.mantissa;
  } else {
    result.sign = b.sign;
    result.exponent = b.exponent;
    result.mantissa = b.mantissa - a.mantissa;
  }

  return result.normalize();
}

template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits> quick_sub(DyadicFloat<Bits> a,
                                                  DyadicFloat<Bits> b) {
  return quick_add(a, -b);
}

// Quick Mul - Slightly less accurate but efficient multiplication of 2 dyadic
// floats with rounding toward 0 and then normalize the output:
//   result.exponent = a.exponent + b.exponent + Bits,
//   result.mantissa = quick_mul_hi(a.mantissa + b.mantissa)
//                   ~ (full product a.mantissa * b.mantissa) >> Bits.
// The errors compared to the mathematical product is bounded by:
//   2 * errors of quick_mul_hi = 2 * (UInt<Bits>::WORD_COUNT - 1) in ULPs.
// Assume inputs are normalized (by constructors or other functions) so that
// we don't need to normalize the inputs again in this function.  If the
// inputs are not normalized, the results might lose precision significantly.
template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits> quick_mul(const DyadicFloat<Bits> &a,
                                                  const DyadicFloat<Bits> &b) {
  DyadicFloat<Bits> result;
  result.sign = (a.sign != b.sign) ? Sign::NEG : Sign::POS;
  result.exponent = a.exponent + b.exponent + static_cast<int>(Bits);

  if (!(a.mantissa.is_zero() || b.mantissa.is_zero())) {
    result.mantissa = a.mantissa.quick_mul_hi(b.mantissa);
    // Check the leading bit directly, should be faster than using clz in
    // normalize().
    if (result.mantissa.val[DyadicFloat<Bits>::MantissaType::WORD_COUNT - 1] >>
            (DyadicFloat<Bits>::MantissaType::WORD_SIZE - 1) ==
        0)
      result.shift_left(1);
  } else {
    result.mantissa = (typename DyadicFloat<Bits>::MantissaType)(0);
  }
  return result;
}

// Correctly rounded multiplication of 2 dyadic floats, assuming the
// exponent remains within range.
template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits>
rounded_mul(const DyadicFloat<Bits> &a, const DyadicFloat<Bits> &b) {
  using DblMant = LIBC_NAMESPACE::UInt<(2 * Bits)>;
  Sign result_sign = (a.sign != b.sign) ? Sign::NEG : Sign::POS;
  int result_exponent = a.exponent + b.exponent + static_cast<int>(Bits);
  auto product = DblMant(a.mantissa) * DblMant(b.mantissa);
  // As in quick_mul(), renormalize by 1 bit manually rather than countl_zero
  if (product.get_bit(2 * Bits - 1) == 0) {
    product <<= 1;
    result_exponent -= 1;
  }

  return DyadicFloat<Bits>::round(result_sign, result_exponent, product, Bits);
}

// Approximate reciprocal - given a nonzero a, make a good approximation to
// 1/a. The method is Newton-Raphson iteration, based on quick_mul.
template <size_t Bits, typename = cpp::enable_if_t<(Bits >= 32)>>
LIBC_INLINE constexpr DyadicFloat<Bits>
approx_reciprocal(const DyadicFloat<Bits> &a) {
  // Given an approximation x to 1/a, a better one is x' = x(2-ax).
  //
  // You can derive this by using the Newton-Raphson formula with the function
  // f(x) = 1/x - a. But another way to see that it works is to say: suppose
  // that ax = 1-e for some small error e. Then ax' = ax(2-ax) = (1-e)(1+e) =
  // 1-e^2. So the error in x' is the square of the error in x, i.e. the
  // number of correct bits in x' is double the number in x.

  // An initial approximation to the reciprocal
  DyadicFloat<Bits> x(Sign::POS, -32 - a.exponent - int(Bits),
                      uint64_t(0xFFFFFFFFFFFFFFFF) /
                          static_cast<uint64_t>(a.mantissa >> (Bits - 32)));

  // The constant 2, which we'll need in every iteration
  DyadicFloat<Bits> two(Sign::POS, 1, 1);

  // We expect at least 31 correct bits from our 32-bit starting approximation
  size_t ok_bits = 31;

  // The number of good bits doubles in each iteration, except that rounding
  // errors introduce a little extra each time. Subtract a bit from our
  // accuracy assessment to account for that.
  while (ok_bits < Bits) {
    x = quick_mul(x, quick_sub(two, quick_mul(a, x)));
    ok_bits = 2 * ok_bits - 1;
  }

  return x;
}

// Correctly rounded division of 2 dyadic floats, assuming the
// exponent remains within range.
template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits>
rounded_div(const DyadicFloat<Bits> &af, const DyadicFloat<Bits> &bf) {
  using DblMant = LIBC_NAMESPACE::UInt<(Bits * 2 + 64)>;

  // Make an approximation to the quotient as a * (1/b). Both the
  // multiplication and the reciprocal are a bit sloppy, which doesn't
  // matter, because we're going to correct for that below.
  auto qf = fputil::quick_mul(af, fputil::approx_reciprocal(bf));

  // Switch to BigInt and stop using quick_add and quick_mul: now
  // we're working in exact integers so as to get the true remainder.
  DblMant a = af.mantissa, b = bf.mantissa, q = qf.mantissa;
  q <<= 2; // leave room for a round bit, even if exponent decreases
  a <<= af.exponent - bf.exponent - qf.exponent + 2;
  DblMant qb = q * b;
  if (qb < a) {
    DblMant too_small = a - b;
    while (qb <= too_small) {
      qb += b;
      ++q;
    }
  } else {
    while (qb > a) {
      qb -= b;
      --q;
    }
  }

  DyadicFloat<(Bits * 2)> qbig(qf.sign, qf.exponent - 2, q);
  return DyadicFloat<Bits>::round(qbig.sign, qbig.exponent + Bits,
                                  qbig.mantissa, Bits);
}

// Simple polynomial approximation.
template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits>
multiply_add(const DyadicFloat<Bits> &a, const DyadicFloat<Bits> &b,
             const DyadicFloat<Bits> &c) {
  return quick_add(c, quick_mul(a, b));
}

template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits>
multiply_sub(const DyadicFloat<Bits> &a, const DyadicFloat<Bits> &b,
             const DyadicFloat<Bits> &c) {
  return quick_sub(quick_mul(a, b), c);
}

template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits>
sub_multiply(const DyadicFloat<Bits> &a, const DyadicFloat<Bits> &b,
             const DyadicFloat<Bits> &c) {
  return quick_sub(a, quick_mul(b, c));
}

// Simple exponentiation implementation for printf. Only handles positive
// exponents, since division isn't implemented.
template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits> pow_n(const DyadicFloat<Bits> &a,
                                              uint32_t power) {
  DyadicFloat<Bits> result = 1.0;
  DyadicFloat<Bits> cur_power = a;

  while (power > 0) {
    if ((power % 2) > 0) {
      result = quick_mul(result, cur_power);
    }
    power = power >> 1;
    cur_power = quick_mul(cur_power, cur_power);
  }
  return result;
}

template <size_t Bits>
LIBC_INLINE constexpr DyadicFloat<Bits> mul_pow_2(const DyadicFloat<Bits> &a,
                                                  int32_t pow_2) {
  DyadicFloat<Bits> result = a;
  result.exponent += pow_2;
  return result;
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_DYADIC_FLOAT_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Common header for polynomial evaluation implementations.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_POLYEVAL_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_POLYEVAL_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

// Evaluate polynomial using Horner's scheme:
//   polyeval(x, a_0, a_1, ..., a_n) = a_0 + x * (a_1 + ... + x * a_n).
template <typename T, typename... Ts>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
polyeval([[maybe_unused]] T x, T a0, Ts... a) {
  static_assert((cpp::is_same_v<T, Ts> && ...),
                "All coefficients must have the same type T.");
  if constexpr (sizeof...(Ts) == 0) {
    return a0;
  } else {
    T r = polyeval(x, a...);
    return multiply_add(x, r, a0);
  }
}

template <typename T, typename... Ts>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
polyeval([[maybe_unused]] const T &x, const T &a0, const Ts &...a) {
  static_assert((cpp::is_same_v<T, Ts> && ...),
                "All coefficients must have the same type T.");
  if constexpr (sizeof...(Ts) == 0) {
    return a0;
  } else {
    T r = polyeval(x, a...);
    return multiply_add(x, r, a0);
  }
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
polyeval([[maybe_unused]] T x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  if constexpr (OFFSET + 1 == N) {
    return a[OFFSET];
  } else {
    T r = polyeval<OFFSET + 1>(x, a);
    return multiply_add(x, r, a[OFFSET]);
  }
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
polyeval([[maybe_unused]] const T &x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  if constexpr (OFFSET + 1 == N) {
    return a[OFFSET];
  } else {
    T r = polyeval<OFFSET + 1>(x, a);
    return multiply_add(x, r, a[OFFSET]);
  }
}

// Evaluate alternating polynomial:
//   altpolyeval(x, a_0, a_1, ..., a_n) = a_0 - x * a_1 + x^2 * a_2 - ...
//                                        + (-1)^n * x^n * a_n.
template <typename T, typename... Ts>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
altpolyeval([[maybe_unused]] T x, T a0, Ts... a) {
  static_assert((cpp::is_same_v<T, Ts> && ...),
                "All coefficients must have the same type T.");
  if constexpr (sizeof...(Ts) == 0) {
    return a0;
  } else {
    T r = altpolyeval(x, a...);
    return sub_multiply(a0, x, r);
  }
}

template <typename T, typename... Ts>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
altpolyeval([[maybe_unused]] const T &x, const T &a0, const Ts &...a) {
  static_assert((cpp::is_same_v<T, Ts> && ...),
                "All coefficients must have the same type T.");
  if constexpr (sizeof...(Ts) == 0) {
    return a0;
  } else {
    T r = altpolyeval(x, a...);
    return sub_multiply(a0, x, r);
  }
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
altpolyeval([[maybe_unused]] T x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  if constexpr (OFFSET + 1 == N) {
    return a[OFFSET];
  } else {
    T r = altpolyeval<OFFSET + 1>(x, a);
    return sub_multiply(a[OFFSET], x, r);
  }
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
altpolyeval([[maybe_unused]] const T &x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  if constexpr (OFFSET + 1 == N) {
    return a[OFFSET];
  } else {
    T r = altpolyeval<OFFSET + 1>(x, a);
    return sub_multiply(a[OFFSET], x, r);
  }
}

// Evaluate polynomial using a non-unrolled Horner loop:
//   loop_polyeval<OFFSET>(x, a) = a[OFFSET] + x * (a[OFFSET + 1] + ...
//                                 + x * a[N - 1]).
template <size_t OFFSET = 0, typename T, size_t N>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
loop_polyeval([[maybe_unused]] T x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  T r = a[N - 1];
  if constexpr (OFFSET + 1 < N) {
    LIBC_LOOP_NOUNROLL
    for (size_t i = N - 1; i > OFFSET; --i)
      r = multiply_add(x, r, a[i - 1]);
  }
  return r;
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
loop_polyeval([[maybe_unused]] const T &x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  T r = a[N - 1];
  if constexpr (OFFSET + 1 < N) {
    LIBC_LOOP_NOUNROLL
    for (size_t i = N - 1; i > OFFSET; --i)
      r = multiply_add(x, r, a[i - 1]);
  }
  return r;
}

// Evaluate alternating polynomial using a non-unrolled Horner loop:
//   loop_altpolyeval<OFFSET>(x, a) = a[OFFSET] - x * a[OFFSET + 1] + ...
//       + (-1)^(N - 1 - OFFSET) * x^(N - 1 - OFFSET) * a[N - 1].
template <size_t OFFSET = 0, typename T, size_t N>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
loop_altpolyeval([[maybe_unused]] T x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  T r = a[N - 1];
  if constexpr (OFFSET + 1 < N) {
    LIBC_LOOP_NOUNROLL
    for (size_t i = N - 1; i > OFFSET; --i)
      r = sub_multiply(a[i - 1], x, r);
  }
  return r;
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
loop_altpolyeval([[maybe_unused]] const T &x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  T r = a[N - 1];
  if constexpr (OFFSET + 1 < N) {
    LIBC_LOOP_NOUNROLL
    for (size_t i = N - 1; i > OFFSET; --i)
      r = sub_multiply(a[i - 1], x, r);
  }
  return r;
}

namespace internal {

template <typename T>
using ValOrConstRef =
    cpp::conditional_t<(sizeof(T) > sizeof(double)), const T &, T>;

// For len >= 2, let 2^h < len <= 2^(h + 1), so tree depth is h + 1 and each
// subtree has capacity at most 2^h. Return the smallest k such that
// 2^k >= len - 2^h, giving a right-heavy split:
//   LOW = 2^k <= 2^h,  1 <= HI = len - 2^k <= 2^h.
// Examples:
//   len = 2, 3    -> k = 0 (1 + 1, 1 + 2)
//   len = 4       -> k = 1 (2 + 2)
//   len = 5       -> k = 0 (1 + 4)
//   len = 6       -> k = 1 (2 + 4)
//   len = 7, 8    -> k = 2 (4 + 3, 4 + 4)
//   len = 9       -> k = 0 (1 + 8)
//   len = 10      -> k = 1 (2 + 8)
//   len = 11, 12  -> k = 2 (4 + 7, 4 + 8)
LIBC_INLINE constexpr size_t estrin_split_log2(size_t len) {
  size_t h = 0;
  while ((size_t(1) << (h + 1)) < len)
    ++h;
  size_t rem = len - (size_t(1) << h);
  size_t k = 0;
  while ((size_t(1) << k) < rem)
    ++k;
  return k;
}

// Return the largest dyadic power index K needed across the entire right-heavy
// Estrin tree of length len (for len >= 2). Powers up to x^(2^K) can form a
// full high subtree of length 2^(K + 1) plus a low subtree of length 2^K,
// covering len <= 3 * 2^K:
//   len = 2, 3    -> K = 0 (x)
//   len = 4..6    -> K = 1 (x, x^2)
//   len = 7..12   -> K = 2 (x, x^2, x^4)
//   len = 13..24  -> K = 3 (x, x^2, x^4, x^8)
LIBC_INLINE constexpr size_t estrin_max_power_log2(size_t len) {
  size_t k = 0;
  while ((size_t(3) << k) < len)
    ++k;
  return k;
}

// Precompute dyadic powers x^(2^0), x^(2^1), ..., x^(2^K) once by repeated
// squaring so that all subtrees share x^2, x^4, ..., x^(2^K). Members are
// initialized in declaration order (`prev` before `x_pow`), computing:
//   EstrinPows<T, 0>: x_pow = x
//   EstrinPows<T, K>: prev = EstrinPows<T, K - 1>(x),
//                     x_pow = prev.x_pow * prev.x_pow = x^(2^K)
//   pows.get<I>() returns x^(2^I) for 0 <= I <= K.
template <typename T, size_t K> struct EstrinPows {
  EstrinPows<T, K - 1> prev;
  T x_pow;

  LIBC_ALWAYS_INLINE constexpr explicit EstrinPows(ValOrConstRef<T> x)
      : prev(x), x_pow(prev.x_pow * prev.x_pow) {}

  template <size_t I>
  LIBC_ALWAYS_INLINE constexpr ValOrConstRef<T> get() const {
    if constexpr (I == K)
      return x_pow;
    else
      return prev.template get<I>();
  }
};

template <typename T> struct EstrinPows<T, 0> {
  T x_pow;

  LIBC_ALWAYS_INLINE constexpr explicit EstrinPows(ValOrConstRef<T> x)
      : x_pow(x) {}

  template <size_t I>
  LIBC_ALWAYS_INLINE constexpr ValOrConstRef<T> get() const {
    static_assert(I == 0, "Invalid Estrin power index.");
    return x_pow;
  }
};

// Recursively evaluate P(x) = sum_{i = 0}^{LEN - 1} a[OFFSET + i] * x^i using
// a right-heavy Estrin binary tree of minimum depth ceil(log2(LEN)):
//   - LEN == 1: a[OFFSET]
//   - LEN == 2: multiply_add(x, a[OFFSET + 1], a[OFFSET])
//             = a[OFFSET] + x * a[OFFSET + 1]
//   - LEN >= 3: let K = estrin_split_log2(LEN) and LOW = 2^K. Split into:
//       lo = estrin_eval_tree<OFFSET, LOW>(pows, a)
//          = sum_{i = 0}^{LOW - 1} a[OFFSET + i] * x^i
//       hi = estrin_eval_tree<OFFSET + LOW, LEN - LOW>(pows, a)
//          = sum_{i = 0}^{LEN - LOW - 1} a[OFFSET + LOW + i] * x^i
//     and combine via multiply_add(x^(2^K), hi, lo) = lo + x^(2^K) * hi.
//
// Placing the larger subtree in `hi` minimizes both the highest required power
// of x and the number of roundings on a[OFFSET] when |x| << 1, while keeping
// tree depth ceil(log2(LEN)). With x2 = x^2 and x4 = x^4, each (u + p * v)
// below is evaluated as multiply_add(p, v, u):
//   LEN = 3: a0 + x * (a1 + x * a2)
//   LEN = 4: (a0 + x * a1) + x2 * (a2 + x * a3)
//   LEN = 5: a0 + x * ((a1 + x * a2) + x2 * (a3 + x * a4))
//   LEN = 6: (a0 + x * a1) + x2 * ((a2 + x * a3) + x2 * (a4 + x * a5))
//   LEN = 7: ((a0 + x * a1) + x2 * (a2 + x * a3))
//            + x4 * (a4 + x * (a5 + x * a6))
//   LEN = 8: ((a0 + x * a1) + x2 * (a2 + x * a3))
//            + x4 * ((a4 + x * a5) + x2 * (a6 + x * a7))
template <size_t OFFSET, size_t LEN, typename T, size_t N, size_t MAX_K>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
estrin_eval_tree(const EstrinPows<T, MAX_K> &pows, const T (&a)[N]) {
  if constexpr (LEN == 1) {
    return a[OFFSET];
  } else if constexpr (LEN == 2) {
    return multiply_add(pows.template get<0>(), a[OFFSET + 1], a[OFFSET]);
  } else {
    constexpr size_t K = estrin_split_log2(LEN);
    constexpr size_t LOW = size_t(1) << K;
    if constexpr (LOW == 1) {
      T hi = estrin_eval_tree<OFFSET + 1, LEN - 1>(pows, a);
      return multiply_add(pows.template get<0>(), hi, a[OFFSET]);
    } else {
      T lo = estrin_eval_tree<OFFSET, LOW>(pows, a);
      T hi = estrin_eval_tree<OFFSET + LOW, LEN - LOW>(pows, a);
      return multiply_add(pows.template get<K>(), hi, lo);
    }
  }
}

template <size_t OFFSET, size_t LEN, typename T, size_t N, size_t MAX_K>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
estrin_eval_tree(const EstrinPows<T, MAX_K> &pows, const T (&a)[N]) {
  if constexpr (LEN == 1) {
    return a[OFFSET];
  } else if constexpr (LEN == 2) {
    return multiply_add(pows.template get<0>(), a[OFFSET + 1], a[OFFSET]);
  } else {
    constexpr size_t K = estrin_split_log2(LEN);
    constexpr size_t LOW = size_t(1) << K;
    if constexpr (LOW == 1) {
      T hi = estrin_eval_tree<OFFSET + 1, LEN - 1>(pows, a);
      return multiply_add(pows.template get<0>(), hi, a[OFFSET]);
    } else {
      T lo = estrin_eval_tree<OFFSET, LOW>(pows, a);
      T hi = estrin_eval_tree<OFFSET + LOW, LEN - LOW>(pows, a);
      return multiply_add(pows.template get<K>(), hi, lo);
    }
  }
}

} // namespace internal

// Evaluate polynomial using Estrin's scheme:
//   estrin_polyeval(x, a_0, a_1, ..., a_n) = a_0 + a_1 * x + ... + a_n * x^n.
template <size_t OFFSET = 0, typename T, size_t N>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
estrin_polyeval([[maybe_unused]] T x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  constexpr size_t LEN = N - OFFSET;
  if constexpr (LEN == 1) {
    return a[OFFSET];
  } else {
    constexpr size_t MAX_K = internal::estrin_max_power_log2(LEN);
    internal::EstrinPows<T, MAX_K> pows(x);
    return internal::estrin_eval_tree<OFFSET, LEN>(pows, a);
  }
}

template <size_t OFFSET = 0, typename T, size_t N>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
estrin_polyeval([[maybe_unused]] const T &x, const T (&a)[N]) {
  static_assert(OFFSET < N, "OFFSET must be less than array size N.");
  constexpr size_t LEN = N - OFFSET;
  if constexpr (LEN == 1) {
    return a[OFFSET];
  } else {
    constexpr size_t MAX_K = internal::estrin_max_power_log2(LEN);
    internal::EstrinPows<T, MAX_K> pows(x);
    return internal::estrin_eval_tree<OFFSET, LEN>(pows, a);
  }
}

template <typename T, typename... Ts>
LIBC_ALWAYS_INLINE constexpr cpp::enable_if_t<(sizeof(T) <= sizeof(double)), T>
estrin_polyeval([[maybe_unused]] T x, T a0, Ts... a) {
  static_assert((cpp::is_same_v<T, Ts> && ...),
                "All coefficients must have the same type T.");
  if constexpr (sizeof...(Ts) == 0) {
    return a0;
  } else {
    const T coeffs[] = {a0, a...};
    return estrin_polyeval(x, coeffs);
  }
}

template <typename T, typename... Ts>
LIBC_INLINE constexpr cpp::enable_if_t<(sizeof(T) > sizeof(double)), T>
estrin_polyeval([[maybe_unused]] const T &x, const T &a0, const Ts &...a) {
  static_assert((cpp::is_same_v<T, Ts> && ...),
                "All coefficients must have the same type T.");
  if constexpr (sizeof...(Ts) == 0) {
    return a0;
  } else {
    const T coeffs[] = {a0, a...};
    return estrin_polyeval(x, coeffs);
  }
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_POLYEVAL_H

//===-- User literal for unsigned integers ----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
// This set of user defined literals allows uniform constructions of constants
// up to 256 bits and also help with unit tests (EXPECT_EQ requires the same
// type for LHS and RHS).
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_INTEGER_LITERALS_H
#define LLVM_LIBC_SRC___SUPPORT_INTEGER_LITERALS_H

//===-- Collection of utils for implementing ctype functions-------*-C++-*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CTYPE_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_CTYPE_UTILS_H


namespace LIBC_NAMESPACE_DECL {
namespace internal {

// -----------------------------------------------------------------------------
// ******************                 WARNING                 ******************
// ****************** DO NOT TRY TO OPTIMIZE THESE FUNCTIONS! ******************
// -----------------------------------------------------------------------------
// This switch/case form is easier for the compiler to understand, and is
// optimized into a form that is almost always the same as or better than
// versions written by hand (see https://godbolt.org/z/qvrebqvvr). Also this
// form makes these functions encoding independent. If you want to rewrite these
// functions, make sure you have benchmarks to show your new solution is faster,
// as well as a way to support non-ASCII character encodings.

// Similarly, do not change these functions to use case ranges. e.g.
//  bool islower(char ch) {
//    switch(ch) {
//    case 'a'...'z':
//      return true;
//    }
//  }
// This assumes the character ranges are contiguous, which they aren't in
// EBCDIC. Technically we could use some smaller ranges, but that's even harder
// to read.

LIBC_INLINE constexpr bool islower(char ch) {
  switch (ch) {
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
    return true;
  default:
    return false;
  }
}

LIBC_INLINE constexpr bool isupper(char ch) {
  switch (ch) {
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
    return true;
  default:
    return false;
  }
}

LIBC_INLINE constexpr bool isdigit(char ch) {
  switch (ch) {
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
    return true;
  default:
    return false;
  }
}

LIBC_INLINE constexpr char tolower(char ch) {
  switch (ch) {
  case 'A':
    return 'a';
  case 'B':
    return 'b';
  case 'C':
    return 'c';
  case 'D':
    return 'd';
  case 'E':
    return 'e';
  case 'F':
    return 'f';
  case 'G':
    return 'g';
  case 'H':
    return 'h';
  case 'I':
    return 'i';
  case 'J':
    return 'j';
  case 'K':
    return 'k';
  case 'L':
    return 'l';
  case 'M':
    return 'm';
  case 'N':
    return 'n';
  case 'O':
    return 'o';
  case 'P':
    return 'p';
  case 'Q':
    return 'q';
  case 'R':
    return 'r';
  case 'S':
    return 's';
  case 'T':
    return 't';
  case 'U':
    return 'u';
  case 'V':
    return 'v';
  case 'W':
    return 'w';
  case 'X':
    return 'x';
  case 'Y':
    return 'y';
  case 'Z':
    return 'z';
  default:
    return ch;
  }
}

LIBC_INLINE constexpr char toupper(char ch) {
  switch (ch) {
  case 'a':
    return 'A';
  case 'b':
    return 'B';
  case 'c':
    return 'C';
  case 'd':
    return 'D';
  case 'e':
    return 'E';
  case 'f':
    return 'F';
  case 'g':
    return 'G';
  case 'h':
    return 'H';
  case 'i':
    return 'I';
  case 'j':
    return 'J';
  case 'k':
    return 'K';
  case 'l':
    return 'L';
  case 'm':
    return 'M';
  case 'n':
    return 'N';
  case 'o':
    return 'O';
  case 'p':
    return 'P';
  case 'q':
    return 'Q';
  case 'r':
    return 'R';
  case 's':
    return 'S';
  case 't':
    return 'T';
  case 'u':
    return 'U';
  case 'v':
    return 'V';
  case 'w':
    return 'W';
  case 'x':
    return 'X';
  case 'y':
    return 'Y';
  case 'z':
    return 'Z';
  default:
    return ch;
  }
}

LIBC_INLINE constexpr bool isalpha(char ch) {
  switch (ch) {
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
    return true;
  default:
    return false;
  }
}

LIBC_INLINE constexpr bool isalnum(char ch) {
  switch (ch) {
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
    return true;
  default:
    return false;
  }
}

#ifndef LIBC_COPT_CTYPE_SMALLER_ASCII
LIBC_INLINE constexpr int b36_char_to_int(char ch) {
  switch (ch) {
  case '0':
    return 0;
  case '1':
    return 1;
  case '2':
    return 2;
  case '3':
    return 3;
  case '4':
    return 4;
  case '5':
    return 5;
  case '6':
    return 6;
  case '7':
    return 7;
  case '8':
    return 8;
  case '9':
    return 9;
  case 'a':
  case 'A':
    return 10;
  case 'b':
  case 'B':
    return 11;
  case 'c':
  case 'C':
    return 12;
  case 'd':
  case 'D':
    return 13;
  case 'e':
  case 'E':
    return 14;
  case 'f':
  case 'F':
    return 15;
  case 'g':
  case 'G':
    return 16;
  case 'h':
  case 'H':
    return 17;
  case 'i':
  case 'I':
    return 18;
  case 'j':
  case 'J':
    return 19;
  case 'k':
  case 'K':
    return 20;
  case 'l':
  case 'L':
    return 21;
  case 'm':
  case 'M':
    return 22;
  case 'n':
  case 'N':
    return 23;
  case 'o':
  case 'O':
    return 24;
  case 'p':
  case 'P':
    return 25;
  case 'q':
  case 'Q':
    return 26;
  case 'r':
  case 'R':
    return 27;
  case 's':
  case 'S':
    return 28;
  case 't':
  case 'T':
    return 29;
  case 'u':
  case 'U':
    return 30;
  case 'v':
  case 'V':
    return 31;
  case 'w':
  case 'W':
    return 32;
  case 'x':
  case 'X':
    return 33;
  case 'y':
  case 'Y':
    return 34;
  case 'z':
  case 'Z':
    return 35;
  default:
    return 0;
  }
}
#else  // LIBC_COPT_SMALL_ASCII_CTYPE
// This version assumes ASCII for the tolower, but generates smaller code since
// the switch version of this function ends up with a table. This should only be
// used when the target is known to be ASCII.
LIBC_INLINE constexpr int b36_char_to_int(char ch) {
  if (ch >= '0' && ch <= '9')
    return ch - '0';
  char ch_unsafe_lower = ch | 32;
  if (ch_unsafe_lower >= 'a' && ch_unsafe_lower <= 'z')
    return ch_unsafe_lower - 'a' + 10;
  return 0;
}
#endif // LIBC_COPT_SMALL_ASCII_CTYPE

LIBC_INLINE constexpr char int_to_b36_char(int num) {
  // Can't actually use LIBC_ASSERT here because it depends on integer_to_string
  // which depends on this.

  // LIBC_ASSERT(num < 36);
  switch (num) {
  case 0:
    return '0';
  case 1:
    return '1';
  case 2:
    return '2';
  case 3:
    return '3';
  case 4:
    return '4';
  case 5:
    return '5';
  case 6:
    return '6';
  case 7:
    return '7';
  case 8:
    return '8';
  case 9:
    return '9';
  case 10:
    return 'a';
  case 11:
    return 'b';
  case 12:
    return 'c';
  case 13:
    return 'd';
  case 14:
    return 'e';
  case 15:
    return 'f';
  case 16:
    return 'g';
  case 17:
    return 'h';
  case 18:
    return 'i';
  case 19:
    return 'j';
  case 20:
    return 'k';
  case 21:
    return 'l';
  case 22:
    return 'm';
  case 23:
    return 'n';
  case 24:
    return 'o';
  case 25:
    return 'p';
  case 26:
    return 'q';
  case 27:
    return 'r';
  case 28:
    return 's';
  case 29:
    return 't';
  case 30:
    return 'u';
  case 31:
    return 'v';
  case 32:
    return 'w';
  case 33:
    return 'x';
  case 34:
    return 'y';
  case 35:
    return 'z';
  default:
    return '!';
  }
}

LIBC_INLINE constexpr bool isspace(char ch) {
  switch (ch) {
  case ' ':
  case '\t':
  case '\n':
  case '\v':
  case '\f':
  case '\r':
    return true;
  default:
    return false;
  }
}

// not yet encoding independent.
LIBC_INLINE constexpr bool isgraph(char ch) { return 0x20 < ch && ch < 0x7f; }

// An overload which provides a way to compare input with specific character
// values, when input can be of a regular or a wide character type.
LIBC_INLINE constexpr bool is_char_or_wchar(char ch, char c_value,
                                            [[maybe_unused]] wchar_t) {
  return (ch == c_value);
}

} // namespace internal
} // namespace LIBC_NAMESPACE_DECL

#endif //  LLVM_LIBC_SRC___SUPPORT_CTYPE_UTILS_H

#include <stddef.h>                // size_t

namespace LIBC_NAMESPACE_DECL {

LIBC_INLINE constexpr uint8_t operator""_u8(unsigned long long value) {
  return static_cast<uint8_t>(value);
}

LIBC_INLINE constexpr uint16_t operator""_u16(unsigned long long value) {
  return static_cast<uint16_t>(value);
}

LIBC_INLINE constexpr uint32_t operator""_u32(unsigned long long value) {
  return static_cast<uint32_t>(value);
}

LIBC_INLINE constexpr uint64_t operator""_u64(unsigned long long value) {
  return static_cast<uint64_t>(value);
}

namespace internal {

// Creates a T by reading digits from an array.
template <typename T>
LIBC_INLINE constexpr T accumulate(int base, const uint8_t *digits,
                                   size_t size) {
  T value{};
  for (; size; ++digits, --size) {
    value *= static_cast<unsigned int>(base);
    value += *digits;
  }
  return value;
}

// A static buffer to hold the digits for a T.
template <typename T, int base> struct DigitBuffer {
  static_assert(base == 2 || base == 10 || base == 16);
  // One character provides log2(base) bits.
  // Base 2 and 16 provide exactly one and four bits per character respectively.
  // For base 10, a character provides log2(10) ≈ 3.32... which we round to 3
  // for the purpose of buffer allocation.
  LIBC_INLINE_VAR static constexpr size_t BITS_PER_DIGIT = base == 2    ? 1
                                                           : base == 10 ? 3
                                                           : base == 16 ? 4
                                                                        : 0;
  LIBC_INLINE_VAR static constexpr size_t MAX_DIGITS =
      sizeof(T) * CHAR_BIT / BITS_PER_DIGIT;
  LIBC_INLINE_VAR static constexpr uint8_t INVALID_DIGIT = 255;

  uint8_t digits[MAX_DIGITS] = {};
  size_t size = 0;

  constexpr DigitBuffer(const char *str) {
    for (; *str != '\0'; ++str)
      push(*str);
  }

  // Adds a single character to this buffer.
  LIBC_INLINE constexpr void push(char c) {
    if (c == '\'')
      return; // ' is valid but not taken into account.
    const int b36_val = internal::b36_char_to_int(c);
    const uint8_t value = static_cast<uint8_t>(
        b36_val < base && (b36_val != 0 || c == '0') ? b36_val : INVALID_DIGIT);
    if (value == INVALID_DIGIT || size >= MAX_DIGITS) {
      // During constant evaluation `__builtin_unreachable` will halt the
      // compiler as it is not executable. This is preferable over `assert` that
      // will only trigger in debug mode. Also we can't use `static_assert`
      // because `value` and `size` are not constant.
      __builtin_unreachable(); // invalid or too many characters.
    }
    digits[size] = value;
    ++size;
  }
};

// Generic implementation for native types (including __uint128_t or ExtInt
// where available).
template <typename T> struct Parser {
  template <int base> LIBC_INLINE static constexpr T parse(const char *str) {
    const DigitBuffer<T, base> buffer(str);
    return accumulate<T>(base, buffer.digits, buffer.size);
  }
};

// Specialization for UInt<N>.
// Because this code runs at compile time we try to make it efficient. For
// binary and hexadecimal formats we read digits by chunks of 64 bits and
// produce the BigInt internal representation direcly. For decimal numbers we
// go the slow path and use slower BigInt arithmetic.
template <size_t N> struct Parser<LIBC_NAMESPACE::UInt<N>> {
  using UIntT = UInt<N>;
  template <int base> static constexpr UIntT parse(const char *str) {
    const DigitBuffer<UIntT, base> buffer(str);
    if constexpr (base == 10) {
      // Slow path, we sum and multiply BigInt for each digit.
      return accumulate<UIntT>(base, buffer.digits, buffer.size);
    } else {
      // Fast path, we consume blocks of WordType and creates the BigInt's
      // internal representation directly.
      using WordArrayT = decltype(UIntT::val);
      using WordType = typename WordArrayT::value_type;
      WordArrayT array = {};
      size_t size = buffer.size;
      const uint8_t *digit_ptr = buffer.digits + size;
      for (size_t i = 0; i < array.size(); ++i) {
        constexpr size_t DIGITS = DigitBuffer<WordType, base>::MAX_DIGITS;
        const size_t chunk = size > DIGITS ? DIGITS : size;
        digit_ptr -= chunk;
        size -= chunk;
        array[i] = accumulate<WordType>(base, digit_ptr, chunk);
      }
      return UIntT(array);
    }
  }
};

// Detects the base of the number and dispatches to the right implementation.
template <typename T>
LIBC_INLINE constexpr T parse_with_prefix(const char *ptr) {
  using P = Parser<T>;
  if (ptr == nullptr)
    return T();
  if (ptr[0] == '0') {
    if (ptr[1] == 'b')
      return P::template parse<2>(ptr + 2);
    if (ptr[1] == 'x')
      return P::template parse<16>(ptr + 2);
  }
  return P::template parse<10>(ptr);
}

} // namespace internal

LIBC_INLINE constexpr UInt<96> operator""_u96(const char *x) {
  return internal::parse_with_prefix<UInt<96>>(x);
}

LIBC_INLINE constexpr UInt128 operator""_u128(const char *x) {
  return internal::parse_with_prefix<UInt128>(x);
}

LIBC_INLINE constexpr auto operator""_u256(const char *x) {
  return internal::parse_with_prefix<UInt<256>>(x);
}

template <typename T> LIBC_INLINE constexpr T parse_bigint(const char *ptr) {
  if (ptr == nullptr)
    return T();
  if (ptr[0] == '-' || ptr[0] == '+') {
    auto positive = internal::parse_with_prefix<T>(ptr + 1);
    return ptr[0] == '-' ? -positive : positive;
  }
  return internal::parse_with_prefix<T>(ptr);
}

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_INTEGER_LITERALS_H

//===-- Common constants for math functions ---------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_COMMON_CONSTANTS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_COMMON_CONSTANTS_H


namespace LIBC_NAMESPACE_DECL {

namespace common_constants_internal {

// log(2) generated by Sollya with:
// > a = 2^-43 * nearestint(2^43*log(2));
// LSB = 2^-43 is chosen so that e_x * LOG_2_HI is exact for -1075 < e_x < 1024.
LIBC_INLINE_VAR constexpr double LOG_2_HI = 0x1.62e42fefa38p-1; // LSB = 2^-43
// > b = round(log10(2) - a, D, RN);
LIBC_INLINE_VAR constexpr double LOG_2_LO = 0x1.ef35793c7673p-45; // LSB = 2^-97

// Minimax polynomial for (log(1 + x) - x)/x^2, generated by sollya with:
// > P = fpminimax((log(1 + x) - x)/x^2, 5, [|D...|], [-2^-8, 2^-7]);
LIBC_INLINE_VAR constexpr double LOG_COEFFS[6] = {
    -0x1.fffffffffffffp-2, 0x1.5555555554a9bp-2,  -0x1.0000000094567p-2,
    0x1.99999dcc9823cp-3,  -0x1.55550ac2e537ap-3, 0x1.21a02c4e624d7p-3};

// Range reduction constants for logarithms.
// r(0) = 1, r(127) = 0.5
// r(k) = 2^-8 * ceil(2^8 * (1 - 2^-8) / (1 + k*2^-7))
// The constants are chosen so that v = fma(r, m_x, -1) is exact in single
// precision, and -2^-8 <= v < 2^-7.
// TODO(lntue): Add reference to how the constants are derived after the
// resulting paper is ready.
alignas(8) LIBC_INLINE_VAR constexpr float R[128] = {
    0x1p0,     0x1.fcp-1, 0x1.f8p-1, 0x1.f4p-1, 0x1.fp-1,  0x1.ecp-1, 0x1.e8p-1,
    0x1.e4p-1, 0x1.ep-1,  0x1.dep-1, 0x1.dap-1, 0x1.d6p-1, 0x1.d4p-1, 0x1.dp-1,
    0x1.ccp-1, 0x1.cap-1, 0x1.c6p-1, 0x1.c4p-1, 0x1.cp-1,  0x1.bep-1, 0x1.bap-1,
    0x1.b8p-1, 0x1.b4p-1, 0x1.b2p-1, 0x1.aep-1, 0x1.acp-1, 0x1.a8p-1, 0x1.a6p-1,
    0x1.a4p-1, 0x1.ap-1,  0x1.9ep-1, 0x1.9cp-1, 0x1.98p-1, 0x1.96p-1, 0x1.94p-1,
    0x1.92p-1, 0x1.9p-1,  0x1.8cp-1, 0x1.8ap-1, 0x1.88p-1, 0x1.86p-1, 0x1.84p-1,
    0x1.8p-1,  0x1.7ep-1, 0x1.7cp-1, 0x1.7ap-1, 0x1.78p-1, 0x1.76p-1, 0x1.74p-1,
    0x1.72p-1, 0x1.7p-1,  0x1.6ep-1, 0x1.6cp-1, 0x1.6ap-1, 0x1.68p-1, 0x1.66p-1,
    0x1.64p-1, 0x1.62p-1, 0x1.6p-1,  0x1.5ep-1, 0x1.5cp-1, 0x1.5ap-1, 0x1.58p-1,
    0x1.56p-1, 0x1.54p-1, 0x1.54p-1, 0x1.52p-1, 0x1.5p-1,  0x1.4ep-1, 0x1.4cp-1,
    0x1.4ap-1, 0x1.4ap-1, 0x1.48p-1, 0x1.46p-1, 0x1.44p-1, 0x1.42p-1, 0x1.4p-1,
    0x1.4p-1,  0x1.3ep-1, 0x1.3cp-1, 0x1.3ap-1, 0x1.3ap-1, 0x1.38p-1, 0x1.36p-1,
    0x1.34p-1, 0x1.34p-1, 0x1.32p-1, 0x1.3p-1,  0x1.3p-1,  0x1.2ep-1, 0x1.2cp-1,
    0x1.2cp-1, 0x1.2ap-1, 0x1.28p-1, 0x1.28p-1, 0x1.26p-1, 0x1.24p-1, 0x1.24p-1,
    0x1.22p-1, 0x1.2p-1,  0x1.2p-1,  0x1.1ep-1, 0x1.1cp-1, 0x1.1cp-1, 0x1.1ap-1,
    0x1.1ap-1, 0x1.18p-1, 0x1.16p-1, 0x1.16p-1, 0x1.14p-1, 0x1.14p-1, 0x1.12p-1,
    0x1.1p-1,  0x1.1p-1,  0x1.0ep-1, 0x1.0ep-1, 0x1.0cp-1, 0x1.0cp-1, 0x1.0ap-1,
    0x1.0ap-1, 0x1.08p-1, 0x1.08p-1, 0x1.06p-1, 0x1.06p-1, 0x1.04p-1, 0x1.04p-1,
    0x1.02p-1, 0x1.0p-1};

LIBC_INLINE_VAR constexpr double RD[128] = {
    0x1p0,     0x1.fcp-1, 0x1.f8p-1, 0x1.f4p-1, 0x1.fp-1,  0x1.ecp-1, 0x1.e8p-1,
    0x1.e4p-1, 0x1.ep-1,  0x1.dep-1, 0x1.dap-1, 0x1.d6p-1, 0x1.d4p-1, 0x1.dp-1,
    0x1.ccp-1, 0x1.cap-1, 0x1.c6p-1, 0x1.c4p-1, 0x1.cp-1,  0x1.bep-1, 0x1.bap-1,
    0x1.b8p-1, 0x1.b4p-1, 0x1.b2p-1, 0x1.aep-1, 0x1.acp-1, 0x1.a8p-1, 0x1.a6p-1,
    0x1.a4p-1, 0x1.ap-1,  0x1.9ep-1, 0x1.9cp-1, 0x1.98p-1, 0x1.96p-1, 0x1.94p-1,
    0x1.92p-1, 0x1.9p-1,  0x1.8cp-1, 0x1.8ap-1, 0x1.88p-1, 0x1.86p-1, 0x1.84p-1,
    0x1.8p-1,  0x1.7ep-1, 0x1.7cp-1, 0x1.7ap-1, 0x1.78p-1, 0x1.76p-1, 0x1.74p-1,
    0x1.72p-1, 0x1.7p-1,  0x1.6ep-1, 0x1.6cp-1, 0x1.6ap-1, 0x1.68p-1, 0x1.66p-1,
    0x1.64p-1, 0x1.62p-1, 0x1.6p-1,  0x1.5ep-1, 0x1.5cp-1, 0x1.5ap-1, 0x1.58p-1,
    0x1.56p-1, 0x1.54p-1, 0x1.54p-1, 0x1.52p-1, 0x1.5p-1,  0x1.4ep-1, 0x1.4cp-1,
    0x1.4ap-1, 0x1.4ap-1, 0x1.48p-1, 0x1.46p-1, 0x1.44p-1, 0x1.42p-1, 0x1.4p-1,
    0x1.4p-1,  0x1.3ep-1, 0x1.3cp-1, 0x1.3ap-1, 0x1.3ap-1, 0x1.38p-1, 0x1.36p-1,
    0x1.34p-1, 0x1.34p-1, 0x1.32p-1, 0x1.3p-1,  0x1.3p-1,  0x1.2ep-1, 0x1.2cp-1,
    0x1.2cp-1, 0x1.2ap-1, 0x1.28p-1, 0x1.28p-1, 0x1.26p-1, 0x1.24p-1, 0x1.24p-1,
    0x1.22p-1, 0x1.2p-1,  0x1.2p-1,  0x1.1ep-1, 0x1.1cp-1, 0x1.1cp-1, 0x1.1ap-1,
    0x1.1ap-1, 0x1.18p-1, 0x1.16p-1, 0x1.16p-1, 0x1.14p-1, 0x1.14p-1, 0x1.12p-1,
    0x1.1p-1,  0x1.1p-1,  0x1.0ep-1, 0x1.0ep-1, 0x1.0cp-1, 0x1.0cp-1, 0x1.0ap-1,
    0x1.0ap-1, 0x1.08p-1, 0x1.08p-1, 0x1.06p-1, 0x1.06p-1, 0x1.04p-1, 0x1.04p-1,
    0x1.02p-1, 0x1.0p-1};

// Compensated constants for exact logarithm range reduction when FMA is not
// available.
// Generated by Sollya with the formula: CD[i] = RD[i]*(1 + i*2^-7) - 1
// for RD[i] defined on the table above.
LIBC_INLINE_VAR constexpr double CD[128] = {
    0.0,        -0x1p-14,   -0x1p-12,   -0x1.2p-11,  -0x1p-10,   -0x1.9p-10,
    -0x1.2p-9,  -0x1.88p-9, -0x1p-8,    -0x1.9p-11,  -0x1.fp-10, -0x1.9cp-9,
    -0x1p-12,   -0x1.cp-10, -0x1.bp-9,  -0x1.5p-11,  -0x1.4p-9,  0x1p-14,
    -0x1p-9,    0x1.ap-12,  -0x1.ep-10, 0x1.8p-12,   -0x1.1p-9,  -0x1p-15,
    -0x1.6p-9,  -0x1.ap-11, -0x1.ep-9,  -0x1.f8p-10, -0x1p-12,   -0x1.cp-9,
    -0x1.fp-10, -0x1.cp-12, -0x1p-8,    -0x1.54p-9,  -0x1.6p-10, -0x1.4p-13,
    0x1p-10,    -0x1.88p-9, -0x1.08p-9, -0x1.2p-10,  -0x1p-12,   0x1.2p-11,
    -0x1p-8,    -0x1.acp-9, -0x1.6p-9,  -0x1.1cp-9,  -0x1.cp-10, -0x1.58p-10,
    -0x1p-10,   -0x1.7p-11, -0x1p-11,   -0x1.6p-12,  -0x1p-12,   -0x1.cp-13,
    -0x1p-12,   -0x1.6p-12, -0x1p-11,   -0x1.7p-11,  -0x1p-10,   -0x1.58p-10,
    -0x1.cp-10, -0x1.1cp-9, -0x1.6p-9,  -0x1.acp-9,  -0x1p-8,    0x1.5p-10,
    0x1.2p-11,  -0x1p-12,   -0x1.2p-10, -0x1.08p-9,  -0x1.88p-9, 0x1.0cp-9,
    0x1p-10,    -0x1.4p-13, -0x1.6p-10, -0x1.54p-9,  -0x1p-8,    0x1p-10,
    -0x1.cp-12, -0x1.fp-10, -0x1.cp-9,  0x1.68p-10,  -0x1p-12,   -0x1.f8p-10,
    -0x1.ep-9,  0x1.1p-10,  -0x1.ap-11, -0x1.6p-9,   0x1p-9,     -0x1p-15,
    -0x1.1p-9,  0x1.48p-9,  0x1.8p-12,  -0x1.ep-10,  0x1.6p-9,   0x1.ap-12,
    -0x1p-9,    0x1.48p-9,  0x1p-14,    -0x1.4p-9,   0x1p-9,     -0x1.5p-11,
    -0x1.bp-9,  0x1.1p-10,  -0x1.cp-10, 0x1.54p-9,   -0x1p-12,   -0x1.9cp-9,
    0x1.2p-10,  -0x1.fp-10, 0x1.3p-9,   -0x1.9p-11,  -0x1p-8,    0x1p-12,
    -0x1.88p-9, 0x1.28p-10, -0x1.2p-9,  0x1.fp-10,   -0x1.9p-10, 0x1.4cp-9,
    -0x1p-10,   0x1.9p-9,   -0x1.2p-11, 0x1.c4p-9,   -0x1p-12,   0x1.e8p-9,
    -0x1p-14,   -0x1p-8,
};

LIBC_INLINE_VAR constexpr double LOG_R[128] = {
    0x0.0000000000000p0,  0x1.010157588de71p-7, 0x1.0205658935847p-6,
    0x1.8492528c8cabfp-6, 0x1.0415d89e74444p-5, 0x1.466aed42de3eap-5,
    0x1.894aa149fb343p-5, 0x1.ccb73cdddb2ccp-5, 0x1.08598b59e3a07p-4,
    0x1.1973bd1465567p-4, 0x1.3bdf5a7d1ee64p-4, 0x1.5e95a4d9791cbp-4,
    0x1.700d30aeac0e1p-4, 0x1.9335e5d594989p-4, 0x1.b6ac88dad5b1cp-4,
    0x1.c885801bc4b23p-4, 0x1.ec739830a112p-4,  0x1.fe89139dbd566p-4,
    0x1.1178e8227e47cp-3, 0x1.1aa2b7e23f72ap-3, 0x1.2d1610c86813ap-3,
    0x1.365fcb0159016p-3, 0x1.4913d8333b561p-3, 0x1.527e5e4a1b58dp-3,
    0x1.6574ebe8c133ap-3, 0x1.6f0128b756abcp-3, 0x1.823c16551a3c2p-3,
    0x1.8beafeb38fe8cp-3, 0x1.95a5adcf7017fp-3, 0x1.a93ed3c8ad9e3p-3,
    0x1.b31d8575bce3dp-3, 0x1.bd087383bd8adp-3, 0x1.d1037f2655e7bp-3,
    0x1.db13db0d4894p-3,  0x1.e530effe71012p-3, 0x1.ef5ade4dcffe6p-3,
    0x1.f991c6cb3b379p-3, 0x1.07138604d5862p-2, 0x1.0c42d676162e3p-2,
    0x1.1178e8227e47cp-2, 0x1.16b5ccbacfb73p-2, 0x1.1bf99635a6b95p-2,
    0x1.269621134db92p-2, 0x1.2bef07cdc9354p-2, 0x1.314f1e1d35ce4p-2,
    0x1.36b6776be1117p-2, 0x1.3c25277333184p-2, 0x1.419b423d5e8c7p-2,
    0x1.4718dc271c41bp-2, 0x1.4c9e09e172c3cp-2, 0x1.522ae0738a3d8p-2,
    0x1.57bf753c8d1fbp-2, 0x1.5d5bddf595f3p-2,  0x1.630030b3aac49p-2,
    0x1.68ac83e9c6a14p-2, 0x1.6e60ee6af1972p-2, 0x1.741d876c67bb1p-2,
    0x1.79e26687cfb3ep-2, 0x1.7fafa3bd8151cp-2, 0x1.85855776dcbfbp-2,
    0x1.8b639a88b2df5p-2, 0x1.914a8635bf68ap-2, 0x1.973a3431356aep-2,
    0x1.9d32bea15ed3bp-2, 0x1.a33440224fa79p-2, 0x1.a33440224fa79p-2,
    0x1.a93ed3c8ad9e3p-2, 0x1.af5295248cddp-2,  0x1.b56fa04462909p-2,
    0x1.bb9611b80e2fbp-2, 0x1.c1c60693fa39ep-2, 0x1.c1c60693fa39ep-2,
    0x1.c7ff9c74554c9p-2, 0x1.ce42f18064743p-2, 0x1.d490246defa6bp-2,
    0x1.dae75484c9616p-2, 0x1.e148a1a2726cep-2, 0x1.e148a1a2726cep-2,
    0x1.e7b42c3ddad73p-2, 0x1.ee2a156b413e5p-2, 0x1.f4aa7ee03192dp-2,
    0x1.f4aa7ee03192dp-2, 0x1.fb358af7a4884p-2, 0x1.00e5ae5b207abp-1,
    0x1.04360be7603adp-1, 0x1.04360be7603adp-1, 0x1.078bf0533c568p-1,
    0x1.0ae76e2d054fap-1, 0x1.0ae76e2d054fap-1, 0x1.0e4898611cce1p-1,
    0x1.11af823c75aa8p-1, 0x1.11af823c75aa8p-1, 0x1.151c3f6f29612p-1,
    0x1.188ee40f23ca6p-1, 0x1.188ee40f23ca6p-1, 0x1.1c07849ae6007p-1,
    0x1.1f8635fc61659p-1, 0x1.1f8635fc61659p-1, 0x1.230b0d8bebc98p-1,
    0x1.269621134db92p-1, 0x1.269621134db92p-1, 0x1.2a2786d0ec107p-1,
    0x1.2dbf557b0df43p-1, 0x1.2dbf557b0df43p-1, 0x1.315da4434068bp-1,
    0x1.315da4434068bp-1, 0x1.35028ad9d8c86p-1, 0x1.38ae2171976e7p-1,
    0x1.38ae2171976e7p-1, 0x1.3c6080c36bfb5p-1, 0x1.3c6080c36bfb5p-1,
    0x1.4019c2125ca93p-1, 0x1.43d9ff2f923c5p-1, 0x1.43d9ff2f923c5p-1,
    0x1.47a1527e8a2d3p-1, 0x1.47a1527e8a2d3p-1, 0x1.4b6fd6f970c1fp-1,
    0x1.4b6fd6f970c1fp-1, 0x1.4f45a835a4e19p-1, 0x1.4f45a835a4e19p-1,
    0x1.5322e26867857p-1, 0x1.5322e26867857p-1, 0x1.5707a26bb8c66p-1,
    0x1.5707a26bb8c66p-1, 0x1.5af405c3649ep-1,  0x1.5af405c3649ep-1,
    0x1.5ee82aa24192p-1,  0x0.000000000000p0};

LIBC_INLINE_VAR constexpr double LOG2_R[128] = {
    0x0.0000000000000p+0, 0x1.72c7ba20f7327p-7, 0x1.743ee861f3556p-6,
    0x1.184b8e4c56af8p-5, 0x1.77394c9d958d5p-5, 0x1.d6ebd1f1febfep-5,
    0x1.1bb32a600549dp-4, 0x1.4c560fe68af88p-4, 0x1.7d60496cfbb4cp-4,
    0x1.960caf9abb7cap-4, 0x1.c7b528b70f1c5p-4, 0x1.f9c95dc1d1165p-4,
    0x1.097e38ce60649p-3, 0x1.22dadc2ab3497p-3, 0x1.3c6fb650cde51p-3,
    0x1.494f863b8df35p-3, 0x1.633a8bf437ce1p-3, 0x1.7046031c79f85p-3,
    0x1.8a8980abfbd32p-3, 0x1.97c1cb13c7ec1p-3, 0x1.b2602497d5346p-3,
    0x1.bfc67a7fff4ccp-3, 0x1.dac22d3e441d3p-3, 0x1.e857d3d361368p-3,
    0x1.01d9bbcfa61d4p-2, 0x1.08bce0d95fa38p-2, 0x1.169c05363f158p-2,
    0x1.1d982c9d52708p-2, 0x1.249cd2b13cd6cp-2, 0x1.32bfee370ee68p-2,
    0x1.39de8e1559f6fp-2, 0x1.4106017c3eca3p-2, 0x1.4f6fbb2cec598p-2,
    0x1.56b22e6b578e5p-2, 0x1.5dfdcf1eeae0ep-2, 0x1.6552b49986277p-2,
    0x1.6cb0f6865c8eap-2, 0x1.7b89f02cf2aadp-2, 0x1.8304d90c11fd3p-2,
    0x1.8a8980abfbd32p-2, 0x1.921800924dd3bp-2, 0x1.99b072a96c6b2p-2,
    0x1.a8ff971810a5ep-2, 0x1.b0b67f4f4681p-2,  0x1.b877c57b1b07p-2,
    0x1.c043859e2fdb3p-2, 0x1.c819dc2d45fe4p-2, 0x1.cffae611ad12bp-2,
    0x1.d7e6c0abc3579p-2, 0x1.dfdd89d586e2bp-2, 0x1.e7df5fe538ab3p-2,
    0x1.efec61b011f85p-2, 0x1.f804ae8d0cd02p-2, 0x1.0014332be0033p-1,
    0x1.042bd4b9a7c99p-1, 0x1.08494c66b8efp-1,  0x1.0c6caaf0c5597p-1,
    0x1.1096015dee4dap-1, 0x1.14c560fe68af9p-1, 0x1.18fadb6e2d3c2p-1,
    0x1.1d368296b5255p-1, 0x1.217868b0c37e8p-1, 0x1.25c0a0463bebp-1,
    0x1.2a0f3c340705cp-1, 0x1.2e644fac04fd8p-1, 0x1.2e644fac04fd8p-1,
    0x1.32bfee370ee68p-1, 0x1.37222bb70747cp-1, 0x1.3b8b1c68fa6edp-1,
    0x1.3ffad4e74f1d6p-1, 0x1.44716a2c08262p-1, 0x1.44716a2c08262p-1,
    0x1.48eef19317991p-1, 0x1.4d7380dcc422dp-1, 0x1.51ff2e30214bcp-1,
    0x1.5692101d9b4a6p-1, 0x1.5b2c3da19723bp-1, 0x1.5b2c3da19723bp-1,
    0x1.5fcdce2727ddbp-1, 0x1.6476d98ad990ap-1, 0x1.6927781d932a8p-1,
    0x1.6927781d932a8p-1, 0x1.6ddfc2a78fc63p-1, 0x1.729fd26b707c8p-1,
    0x1.7767c12967a45p-1, 0x1.7767c12967a45p-1, 0x1.7c37a9227e7fbp-1,
    0x1.810fa51bf65fdp-1, 0x1.810fa51bf65fdp-1, 0x1.85efd062c656dp-1,
    0x1.8ad846cf369a4p-1, 0x1.8ad846cf369a4p-1, 0x1.8fc924c89ac84p-1,
    0x1.94c287492c4dbp-1, 0x1.94c287492c4dbp-1, 0x1.99c48be2063c8p-1,
    0x1.9ecf50bf43f13p-1, 0x1.9ecf50bf43f13p-1, 0x1.a3e2f4ac43f6p-1,
    0x1.a8ff971810a5ep-1, 0x1.a8ff971810a5ep-1, 0x1.ae255819f022dp-1,
    0x1.b35458761d479p-1, 0x1.b35458761d479p-1, 0x1.b88cb9a2ab521p-1,
    0x1.b88cb9a2ab521p-1, 0x1.bdce9dcc96187p-1, 0x1.c31a27dd00b4ap-1,
    0x1.c31a27dd00b4ap-1, 0x1.c86f7b7ea4a89p-1, 0x1.c86f7b7ea4a89p-1,
    0x1.cdcebd2373995p-1, 0x1.d338120a6dd9dp-1, 0x1.d338120a6dd9dp-1,
    0x1.d8aba045b01c8p-1, 0x1.d8aba045b01c8p-1, 0x1.de298ec0bac0dp-1,
    0x1.de298ec0bac0dp-1, 0x1.e3b20546f554ap-1, 0x1.e3b20546f554ap-1,
    0x1.e9452c8a71028p-1, 0x1.e9452c8a71028p-1, 0x1.eee32e2aeccbfp-1,
    0x1.eee32e2aeccbfp-1, 0x1.f48c34bd1e96fp-1, 0x1.f48c34bd1e96fp-1,
    0x1.fa406bd2443dfp-1, 0x1.0000000000000p0};

// Generated by Sollya with:
// for i from 0 to 127 do {
//     r = 2^-8 * ceil( 2^8 * (1 - 2^(-8)) / (1 + i*2^-7) );
//     b = nearestint(log(r)*2^43) * 2^-43;
//     c = round(log(r) - b, D, RN);
//     print("{", -c, ",", -b, "},");
//   };
// We replace LOG_R[0] with log10(1.0) == 0.0
alignas(16) LIBC_INLINE_VAR constexpr NumberPair<double> LOG_R_DD[128] = {
    {0.0, 0.0},
    {-0x1.0c76b999d2be8p-46, 0x1.010157589p-7},
    {-0x1.3dc5b06e2f7d2p-45, 0x1.0205658938p-6},
    {-0x1.aa0ba325a0c34p-45, 0x1.8492528c9p-6},
    {0x1.111c05cf1d753p-47, 0x1.0415d89e74p-5},
    {-0x1.c167375bdfd28p-45, 0x1.466aed42ep-5},
    {-0x1.97995d05a267dp-46, 0x1.894aa149fcp-5},
    {-0x1.a68f247d82807p-46, 0x1.ccb73cdddcp-5},
    {-0x1.7e5dd7009902cp-46, 0x1.08598b59e4p-4},
    {-0x1.5325d560d9e9bp-45, 0x1.1973bd1466p-4},
    {0x1.cc85ea5db4ed7p-45, 0x1.3bdf5a7d1ep-4},
    {-0x1.c69063c5d1d1ep-45, 0x1.5e95a4d97ap-4},
    {0x1.c1e8da99ded32p-49, 0x1.700d30aeacp-4},
    {0x1.3115c3abd47dap-45, 0x1.9335e5d594p-4},
    {-0x1.390802bf768e5p-46, 0x1.b6ac88dad6p-4},
    {0x1.646d1c65aacd3p-45, 0x1.c885801bc4p-4},
    {-0x1.dc068afe645ep-45, 0x1.ec739830a2p-4},
    {-0x1.534d64fa10afdp-45, 0x1.fe89139dbep-4},
    {0x1.1ef78ce2d07f2p-45, 0x1.1178e8227ep-3},
    {0x1.ca78e44389934p-45, 0x1.1aa2b7e23fp-3},
    {0x1.39d6ccb81b4a1p-47, 0x1.2d1610c868p-3},
    {0x1.62fa8234b7289p-51, 0x1.365fcb0159p-3},
    {0x1.5837954fdb678p-45, 0x1.4913d8333bp-3},
    {0x1.633e8e5697dc7p-45, 0x1.527e5e4a1bp-3},
    {0x1.9cf8b2c3c2e78p-46, 0x1.6574ebe8c1p-3},
    {-0x1.5118de59c21e1p-45, 0x1.6f0128b757p-3},
    {0x1.e0ddb9a631e83p-46, 0x1.823c16551ap-3},
    {-0x1.73d54aae92cd1p-47, 0x1.8beafeb39p-3},
    {0x1.7f22858a0ff6fp-47, 0x1.95a5adcf7p-3},
    {-0x1.8724350562169p-45, 0x1.a93ed3c8aep-3},
    {-0x1.c358d4eace1aap-47, 0x1.b31d8575bdp-3},
    {-0x1.d4bc4595412b6p-45, 0x1.bd087383bep-3},
    {-0x1.84a7e75b6f6e4p-47, 0x1.d1037f2656p-3},
    {-0x1.aff2af715b035p-45, 0x1.db13db0d49p-3},
    {0x1.212276041f43p-51, 0x1.e530effe71p-3},
    {-0x1.a211565bb8e11p-51, 0x1.ef5ade4ddp-3},
    {0x1.bcbecca0cdf3p-46, 0x1.f991c6cb3bp-3},
    {0x1.89cdb16ed4e91p-48, 0x1.07138604d58p-2},
    {0x1.7188b163ceae9p-45, 0x1.0c42d67616p-2},
    {-0x1.c210e63a5f01cp-45, 0x1.1178e8227e8p-2},
    {0x1.b9acdf7a51681p-45, 0x1.16b5ccbacf8p-2},
    {0x1.ca6ed5147bdb7p-45, 0x1.1bf99635a68p-2},
    {0x1.c93c1df5bb3b6p-45, 0x1.269621134d8p-2},
    {0x1.a9cfa4a5004f4p-45, 0x1.2bef07cdc9p-2},
    {-0x1.8e27ad3213cb8p-45, 0x1.314f1e1d36p-2},
    {0x1.16ecdb0f177c8p-46, 0x1.36b6776be1p-2},
    {0x1.83b54b606bd5cp-46, 0x1.3c25277333p-2},
    {0x1.8e436ec90e09dp-47, 0x1.419b423d5e8p-2},
    {-0x1.f27ce0967d675p-45, 0x1.4718dc271c8p-2},
    {-0x1.e20891b0ad8a4p-45, 0x1.4c9e09e173p-2},
    {0x1.ebe708164c759p-45, 0x1.522ae0738ap-2},
    {0x1.fadedee5d40efp-46, 0x1.57bf753c8dp-2},
    {-0x1.a0b2a08a465dcp-47, 0x1.5d5bddf596p-2},
    {-0x1.db623e731aep-45, 0x1.630030b3abp-2},
    {0x1.0a0d32756ebap-45, 0x1.68ac83e9c68p-2},
    {0x1.721657c222d87p-46, 0x1.6e60ee6af18p-2},
    {0x1.d8b0949dc60b3p-45, 0x1.741d876c678p-2},
    {0x1.9ec7d2efd1778p-45, 0x1.79e26687cf8p-2},
    {-0x1.72090c812566ap-45, 0x1.7fafa3bd818p-2},
    {0x1.fd56f3333778ap-45, 0x1.85855776dc8p-2},
    {-0x1.05ae1e5e7047p-45, 0x1.8b639a88b3p-2},
    {-0x1.766b52ee6307dp-46, 0x1.914a8635bf8p-2},
    {-0x1.52313a502d9fp-46, 0x1.973a3431358p-2},
    {-0x1.6279e10d0c0bp-45, 0x1.9d32bea15fp-2},
    {0x1.3c6457f9d79f5p-45, 0x1.a33440224f8p-2},
    {0x1.3c6457f9d79f5p-45, 0x1.a33440224f8p-2},
    {0x1.e36f2bea77a5dp-46, 0x1.a93ed3c8ad8p-2},
    {-0x1.17cc552774458p-45, 0x1.af5295248dp-2},
    {0x1.095252d841995p-46, 0x1.b56fa044628p-2},
    {0x1.7d85bf40a666dp-45, 0x1.bb9611b80ep-2},
    {0x1.cec807fe8e18p-45, 0x1.c1c60693fap-2},
    {0x1.cec807fe8e18p-45, 0x1.c1c60693fap-2},
    {-0x1.9b6ddc15249aep-45, 0x1.c7ff9c74558p-2},
    {-0x1.797c33ec7a6bp-47, 0x1.ce42f180648p-2},
    {0x1.35bafe9a767a8p-45, 0x1.d490246def8p-2},
    {-0x1.ea42d60dc616ap-46, 0x1.dae75484c98p-2},
    {-0x1.326b207322938p-46, 0x1.e148a1a2728p-2},
    {-0x1.326b207322938p-46, 0x1.e148a1a2728p-2},
    {-0x1.465505372bd08p-45, 0x1.e7b42c3ddbp-2},
    {0x1.f27f45a470251p-45, 0x1.ee2a156b41p-2},
    {0x1.2cde56f014a8bp-46, 0x1.f4aa7ee0318p-2},
    {0x1.2cde56f014a8bp-46, 0x1.f4aa7ee0318p-2},
    {0x1.085fa3c164935p-47, 0x1.fb358af7a48p-2},
    {-0x1.53ba3b1727b1cp-47, 0x1.00e5ae5b208p-1},
    {-0x1.4c45fe79539ep-47, 0x1.04360be7604p-1},
    {-0x1.4c45fe79539ep-47, 0x1.04360be7604p-1},
    {0x1.6812241edf5fdp-45, 0x1.078bf0533c4p-1},
    {0x1.f486b887e7e27p-46, 0x1.0ae76e2d054p-1},
    {0x1.f486b887e7e27p-46, 0x1.0ae76e2d054p-1},
    {0x1.c299807801742p-46, 0x1.0e4898611ccp-1},
    {-0x1.58647bb9ddcb2p-45, 0x1.11af823c75cp-1},
    {-0x1.58647bb9ddcb2p-45, 0x1.11af823c75cp-1},
    {-0x1.edd97a293ae49p-45, 0x1.151c3f6f298p-1},
    {0x1.4cc4ef8ab465p-46, 0x1.188ee40f23cp-1},
    {0x1.4cc4ef8ab465p-46, 0x1.188ee40f23cp-1},
    {0x1.cacdeed70e667p-51, 0x1.1c07849ae6p-1},
    {-0x1.a7242c9fe81d3p-45, 0x1.1f8635fc618p-1},
    {-0x1.a7242c9fe81d3p-45, 0x1.1f8635fc618p-1},
    {0x1.2fc066e48667bp-46, 0x1.230b0d8bebcp-1},
    {-0x1.b61f10522625p-47, 0x1.269621134dcp-1},
    {-0x1.b61f10522625p-47, 0x1.269621134dcp-1},
    {0x1.06d2be797882dp-45, 0x1.2a2786d0ecp-1},
    {-0x1.7a6e507b9dc11p-46, 0x1.2dbf557b0ep-1},
    {-0x1.7a6e507b9dc11p-46, 0x1.2dbf557b0ep-1},
    {-0x1.74e93c5a0ed9cp-45, 0x1.315da443408p-1},
    {-0x1.74e93c5a0ed9cp-45, 0x1.315da443408p-1},
    {0x1.0b83f9527e6acp-46, 0x1.35028ad9d8cp-1},
    {-0x1.18b7abb5569a4p-45, 0x1.38ae2171978p-1},
    {-0x1.18b7abb5569a4p-45, 0x1.38ae2171978p-1},
    {-0x1.2b7367cfe13c2p-47, 0x1.3c6080c36cp-1},
    {-0x1.2b7367cfe13c2p-47, 0x1.3c6080c36cp-1},
    {-0x1.6ce7930f0c74cp-45, 0x1.4019c2125ccp-1},
    {-0x1.d984f481051f7p-48, 0x1.43d9ff2f924p-1},
    {-0x1.d984f481051f7p-48, 0x1.43d9ff2f924p-1},
    {-0x1.2cb6af94d60aap-45, 0x1.47a1527e8a4p-1},
    {-0x1.2cb6af94d60aap-45, 0x1.47a1527e8a4p-1},
    {0x1.f7115ed4c541cp-49, 0x1.4b6fd6f970cp-1},
    {0x1.f7115ed4c541cp-49, 0x1.4b6fd6f970cp-1},
    {-0x1.e6c516d93b8fbp-45, 0x1.4f45a835a5p-1},
    {-0x1.e6c516d93b8fbp-45, 0x1.4f45a835a5p-1},
    {0x1.5ccc45d257531p-47, 0x1.5322e268678p-1},
    {0x1.5ccc45d257531p-47, 0x1.5322e268678p-1},
    {0x1.9980bff3303ddp-47, 0x1.5707a26bb8cp-1},
    {0x1.9980bff3303ddp-47, 0x1.5707a26bb8cp-1},
    {0x1.dfa63ac10c9fbp-45, 0x1.5af405c3648p-1},
    {0x1.dfa63ac10c9fbp-45, 0x1.5af405c3648p-1},
    {0x1.202380cda46bep-45, 0x1.5ee82aa2418p-1},
    {0.0, 0.0},
};

// Logarithm range reduction - Step 2:
//   r(k) = 2^-16 round(2^16 / (1 + k*2^-14)) for k = -2^6 .. 2^7.
// Output range:
//   [-0x1.3ffcp-15, 0x1.3e3dp-15]
// We store S2[i] = 2^16 (r(i - 2^6) - 1).
alignas(8) LIBC_INLINE_VAR constexpr int S2[193] = {
    0x101,  0xfd,   0xf9,   0xf5,   0xf1,   0xed,   0xe9,   0xe5,   0xe1,
    0xdd,   0xd9,   0xd5,   0xd1,   0xcd,   0xc9,   0xc5,   0xc1,   0xbd,
    0xb9,   0xb4,   0xb0,   0xac,   0xa8,   0xa4,   0xa0,   0x9c,   0x98,
    0x94,   0x90,   0x8c,   0x88,   0x84,   0x80,   0x7c,   0x78,   0x74,
    0x70,   0x6c,   0x68,   0x64,   0x60,   0x5c,   0x58,   0x54,   0x50,
    0x4c,   0x48,   0x44,   0x40,   0x3c,   0x38,   0x34,   0x30,   0x2c,
    0x28,   0x24,   0x20,   0x1c,   0x18,   0x14,   0x10,   0xc,    0x8,
    0x4,    0x0,    -0x4,   -0x8,   -0xc,   -0x10,  -0x14,  -0x18,  -0x1c,
    -0x20,  -0x24,  -0x28,  -0x2c,  -0x30,  -0x34,  -0x38,  -0x3c,  -0x40,
    -0x44,  -0x48,  -0x4c,  -0x50,  -0x54,  -0x58,  -0x5c,  -0x60,  -0x64,
    -0x68,  -0x6c,  -0x70,  -0x74,  -0x78,  -0x7c,  -0x80,  -0x84,  -0x88,
    -0x8c,  -0x90,  -0x94,  -0x98,  -0x9c,  -0xa0,  -0xa4,  -0xa8,  -0xac,
    -0xb0,  -0xb4,  -0xb7,  -0xbb,  -0xbf,  -0xc3,  -0xc7,  -0xcb,  -0xcf,
    -0xd3,  -0xd7,  -0xdb,  -0xdf,  -0xe3,  -0xe7,  -0xeb,  -0xef,  -0xf3,
    -0xf7,  -0xfb,  -0xff,  -0x103, -0x107, -0x10b, -0x10f, -0x113, -0x117,
    -0x11b, -0x11f, -0x123, -0x127, -0x12b, -0x12f, -0x133, -0x137, -0x13a,
    -0x13e, -0x142, -0x146, -0x14a, -0x14e, -0x152, -0x156, -0x15a, -0x15e,
    -0x162, -0x166, -0x16a, -0x16e, -0x172, -0x176, -0x17a, -0x17e, -0x182,
    -0x186, -0x18a, -0x18e, -0x192, -0x195, -0x199, -0x19d, -0x1a1, -0x1a5,
    -0x1a9, -0x1ad, -0x1b1, -0x1b5, -0x1b9, -0x1bd, -0x1c1, -0x1c5, -0x1c9,
    -0x1cd, -0x1d1, -0x1d5, -0x1d9, -0x1dd, -0x1e0, -0x1e4, -0x1e8, -0x1ec,
    -0x1f0, -0x1f4, -0x1f8, -0x1fc};

LIBC_INLINE_VAR constexpr double R2[193] = {
    0x1.0101p0,  0x1.00fdp0,  0x1.00f9p0,  0x1.00f5p0,  0x1.00f1p0,
    0x1.00edp0,  0x1.00e9p0,  0x1.00e5p0,  0x1.00e1p0,  0x1.00ddp0,
    0x1.00d9p0,  0x1.00d5p0,  0x1.00d1p0,  0x1.00cdp0,  0x1.00c9p0,
    0x1.00c5p0,  0x1.00c1p0,  0x1.00bdp0,  0x1.00b9p0,  0x1.00b4p0,
    0x1.00bp0,   0x1.00acp0,  0x1.00a8p0,  0x1.00a4p0,  0x1.00ap0,
    0x1.009cp0,  0x1.0098p0,  0x1.0094p0,  0x1.009p0,   0x1.008cp0,
    0x1.0088p0,  0x1.0084p0,  0x1.008p0,   0x1.007cp0,  0x1.0078p0,
    0x1.0074p0,  0x1.007p0,   0x1.006cp0,  0x1.0068p0,  0x1.0064p0,
    0x1.006p0,   0x1.005cp0,  0x1.0058p0,  0x1.0054p0,  0x1.005p0,
    0x1.004cp0,  0x1.0048p0,  0x1.0044p0,  0x1.004p0,   0x1.003cp0,
    0x1.0038p0,  0x1.0034p0,  0x1.003p0,   0x1.002cp0,  0x1.0028p0,
    0x1.0024p0,  0x1.002p0,   0x1.001cp0,  0x1.0018p0,  0x1.0014p0,
    0x1.001p0,   0x1.000cp0,  0x1.0008p0,  0x1.0004p0,  0x1p0,
    0x1.fff8p-1, 0x1.fffp-1,  0x1.ffe8p-1, 0x1.ffep-1,  0x1.ffd8p-1,
    0x1.ffdp-1,  0x1.ffc8p-1, 0x1.ffcp-1,  0x1.ffb8p-1, 0x1.ffbp-1,
    0x1.ffa8p-1, 0x1.ffap-1,  0x1.ff98p-1, 0x1.ff9p-1,  0x1.ff88p-1,
    0x1.ff8p-1,  0x1.ff78p-1, 0x1.ff7p-1,  0x1.ff68p-1, 0x1.ff6p-1,
    0x1.ff58p-1, 0x1.ff5p-1,  0x1.ff48p-1, 0x1.ff4p-1,  0x1.ff38p-1,
    0x1.ff3p-1,  0x1.ff28p-1, 0x1.ff2p-1,  0x1.ff18p-1, 0x1.ff1p-1,
    0x1.ff08p-1, 0x1.ffp-1,   0x1.fef8p-1, 0x1.fefp-1,  0x1.fee8p-1,
    0x1.feep-1,  0x1.fed8p-1, 0x1.fedp-1,  0x1.fec8p-1, 0x1.fecp-1,
    0x1.feb8p-1, 0x1.febp-1,  0x1.fea8p-1, 0x1.feap-1,  0x1.fe98p-1,
    0x1.fe92p-1, 0x1.fe8ap-1, 0x1.fe82p-1, 0x1.fe7ap-1, 0x1.fe72p-1,
    0x1.fe6ap-1, 0x1.fe62p-1, 0x1.fe5ap-1, 0x1.fe52p-1, 0x1.fe4ap-1,
    0x1.fe42p-1, 0x1.fe3ap-1, 0x1.fe32p-1, 0x1.fe2ap-1, 0x1.fe22p-1,
    0x1.fe1ap-1, 0x1.fe12p-1, 0x1.fe0ap-1, 0x1.fe02p-1, 0x1.fdfap-1,
    0x1.fdf2p-1, 0x1.fdeap-1, 0x1.fde2p-1, 0x1.fddap-1, 0x1.fdd2p-1,
    0x1.fdcap-1, 0x1.fdc2p-1, 0x1.fdbap-1, 0x1.fdb2p-1, 0x1.fdaap-1,
    0x1.fda2p-1, 0x1.fd9ap-1, 0x1.fd92p-1, 0x1.fd8cp-1, 0x1.fd84p-1,
    0x1.fd7cp-1, 0x1.fd74p-1, 0x1.fd6cp-1, 0x1.fd64p-1, 0x1.fd5cp-1,
    0x1.fd54p-1, 0x1.fd4cp-1, 0x1.fd44p-1, 0x1.fd3cp-1, 0x1.fd34p-1,
    0x1.fd2cp-1, 0x1.fd24p-1, 0x1.fd1cp-1, 0x1.fd14p-1, 0x1.fd0cp-1,
    0x1.fd04p-1, 0x1.fcfcp-1, 0x1.fcf4p-1, 0x1.fcecp-1, 0x1.fce4p-1,
    0x1.fcdcp-1, 0x1.fcd6p-1, 0x1.fccep-1, 0x1.fcc6p-1, 0x1.fcbep-1,
    0x1.fcb6p-1, 0x1.fcaep-1, 0x1.fca6p-1, 0x1.fc9ep-1, 0x1.fc96p-1,
    0x1.fc8ep-1, 0x1.fc86p-1, 0x1.fc7ep-1, 0x1.fc76p-1, 0x1.fc6ep-1,
    0x1.fc66p-1, 0x1.fc5ep-1, 0x1.fc56p-1, 0x1.fc4ep-1, 0x1.fc46p-1,
    0x1.fc4p-1,  0x1.fc38p-1, 0x1.fc3p-1,  0x1.fc28p-1, 0x1.fc2p-1,
    0x1.fc18p-1, 0x1.fc1p-1,  0x1.fc08p-1,
};

// Logarithm range reduction - Step 3:
//   r(k) = 2^-21 round(2^21 / (1 + k*2^-21)) for k = -80 .. 80.
// Output range:
//   [-0x1.01928p-22 , 0x1p-22]
// We store S[i] = 2^21 (r(i - 80) - 1).
alignas(8) LIBC_INLINE_VAR constexpr int S3[161] = {
    0x50,  0x4f,  0x4e,  0x4d,  0x4c,  0x4b,  0x4a,  0x49,  0x48,  0x47,  0x46,
    0x45,  0x44,  0x43,  0x42,  0x41,  0x40,  0x3f,  0x3e,  0x3d,  0x3c,  0x3b,
    0x3a,  0x39,  0x38,  0x37,  0x36,  0x35,  0x34,  0x33,  0x32,  0x31,  0x30,
    0x2f,  0x2e,  0x2d,  0x2c,  0x2b,  0x2a,  0x29,  0x28,  0x27,  0x26,  0x25,
    0x24,  0x23,  0x22,  0x21,  0x20,  0x1f,  0x1e,  0x1d,  0x1c,  0x1b,  0x1a,
    0x19,  0x18,  0x17,  0x16,  0x15,  0x14,  0x13,  0x12,  0x11,  0x10,  0xf,
    0xe,   0xd,   0xc,   0xb,   0xa,   0x9,   0x8,   0x7,   0x6,   0x5,   0x4,
    0x3,   0x2,   0x1,   0x0,   -0x1,  -0x2,  -0x3,  -0x4,  -0x5,  -0x6,  -0x7,
    -0x8,  -0x9,  -0xa,  -0xb,  -0xc,  -0xd,  -0xe,  -0xf,  -0x10, -0x11, -0x12,
    -0x13, -0x14, -0x15, -0x16, -0x17, -0x18, -0x19, -0x1a, -0x1b, -0x1c, -0x1d,
    -0x1e, -0x1f, -0x20, -0x21, -0x22, -0x23, -0x24, -0x25, -0x26, -0x27, -0x28,
    -0x29, -0x2a, -0x2b, -0x2c, -0x2d, -0x2e, -0x2f, -0x30, -0x31, -0x32, -0x33,
    -0x34, -0x35, -0x36, -0x37, -0x38, -0x39, -0x3a, -0x3b, -0x3c, -0x3d, -0x3e,
    -0x3f, -0x40, -0x41, -0x42, -0x43, -0x44, -0x45, -0x46, -0x47, -0x48, -0x49,
    -0x4a, -0x4b, -0x4c, -0x4d, -0x4e, -0x4f, -0x50,
};

// Logarithm range reduction - Step 4
//   r(k) = 2^-28 round(2^28 / (1 + k*2^-28)) for k = -65 .. 64.
// Output range:
//   [-0x1.0002143p-29 , 0x1p-29]
// We store S[i] = 2^28 (r(i - 65) - 1).
alignas(8) LIBC_INLINE_VAR constexpr int S4[130] = {
    0x41,  0x40,  0x3f,  0x3e,  0x3d,  0x3c,  0x3b,  0x3a,  0x39,  0x38,  0x37,
    0x36,  0x35,  0x34,  0x33,  0x32,  0x31,  0x30,  0x2f,  0x2e,  0x2d,  0x2c,
    0x2b,  0x2a,  0x29,  0x28,  0x27,  0x26,  0x25,  0x24,  0x23,  0x22,  0x21,
    0x20,  0x1f,  0x1e,  0x1d,  0x1c,  0x1b,  0x1a,  0x19,  0x18,  0x17,  0x16,
    0x15,  0x14,  0x13,  0x12,  0x11,  0x10,  0xf,   0xe,   0xd,   0xc,   0xb,
    0xa,   0x9,   0x8,   0x7,   0x6,   0x5,   0x4,   0x3,   0x2,   0x1,   0x0,
    -0x1,  -0x2,  -0x3,  -0x4,  -0x5,  -0x6,  -0x7,  -0x8,  -0x9,  -0xa,  -0xb,
    -0xc,  -0xd,  -0xe,  -0xf,  -0x10, -0x11, -0x12, -0x13, -0x14, -0x15, -0x16,
    -0x17, -0x18, -0x19, -0x1a, -0x1b, -0x1c, -0x1d, -0x1e, -0x1f, -0x20, -0x21,
    -0x22, -0x23, -0x24, -0x25, -0x26, -0x27, -0x28, -0x29, -0x2a, -0x2b, -0x2c,
    -0x2d, -0x2e, -0x2f, -0x30, -0x31, -0x32, -0x33, -0x34, -0x35, -0x36, -0x37,
    -0x38, -0x39, -0x3a, -0x3b, -0x3c, -0x3d, -0x3e, -0x3f, -0x40,
};

// Lookup table for exp(m) with m = -104, ..., 89.
//   -104 = floor(log(single precision's min denormal))
//     89 = ceil(log(single precision's max normal))
// Table is generated with Sollya as follow:
// > display = hexadecimal;
// > for i from -104 to 89 do { D(exp(i)); };
LIBC_INLINE_VAR constexpr double EXP_M1[195] = {
    0x1.f1e6b68529e33p-151, 0x1.525be4e4e601dp-149, 0x1.cbe0a45f75eb1p-148,
    0x1.3884e838aea68p-146, 0x1.a8c1f14e2af5dp-145, 0x1.20a717e64a9bdp-143,
    0x1.8851d84118908p-142, 0x1.0a9bdfb02d240p-140, 0x1.6a5bea046b42ep-139,
    0x1.ec7f3b269efa8p-138, 0x1.4eafb87eab0f2p-136, 0x1.c6e2d05bbc000p-135,
    0x1.35208867c2683p-133, 0x1.a425b317eeacdp-132, 0x1.1d8508fa8246ap-130,
    0x1.840fbc08fdc8ap-129, 0x1.07b7112bc1ffep-127, 0x1.666d0dad2961dp-126,
    0x1.e726c3f64d0fep-125, 0x1.4b0dc07cabf98p-123, 0x1.c1f2daf3b6a46p-122,
    0x1.31c5957a47de2p-120, 0x1.9f96445648b9fp-119, 0x1.1a6baeadb4fd1p-117,
    0x1.7fd974d372e45p-116, 0x1.04da4d1452919p-114, 0x1.62891f06b3450p-113,
    0x1.e1dd273aa8a4ap-112, 0x1.4775e0840bfddp-110, 0x1.bd109d9d94bdap-109,
    0x1.2e73f53fba844p-107, 0x1.9b138170d6bfep-106, 0x1.175af0cf60ec5p-104,
    0x1.7baee1bffa80bp-103, 0x1.02057d1245cebp-101, 0x1.5eafffb34ba31p-100,
    0x1.dca23bae16424p-99,  0x1.43e7fc88b8056p-97,  0x1.b83bf23a9a9ebp-96,
    0x1.2b2b8dd05b318p-94,  0x1.969d47321e4ccp-93,  0x1.1452b7723aed2p-91,
    0x1.778fe2497184cp-90,  0x1.fe7116182e9ccp-89,  0x1.5ae191a99585ap-87,
    0x1.d775d87da854dp-86,  0x1.4063f8cc8bb98p-84,  0x1.b374b315f87c1p-83,
    0x1.27ec458c65e3cp-81,  0x1.923372c67a074p-80,  0x1.1152eaeb73c08p-78,
    0x1.737c5645114b5p-77,  0x1.f8e6c24b5592ep-76,  0x1.571db733a9d61p-74,
    0x1.d257d547e083fp-73,  0x1.3ce9b9de78f85p-71,  0x1.aebabae3a41b5p-70,
    0x1.24b6031b49bdap-68,  0x1.8dd5e1bb09d7ep-67,  0x1.0e5b73d1ff53dp-65,
    0x1.6f741de1748ecp-64,  0x1.f36bd37f42f3ep-63,  0x1.536452ee2f75cp-61,
    0x1.cd480a1b74820p-60,  0x1.39792499b1a24p-58,  0x1.aa0de4bf35b38p-57,
    0x1.2188ad6ae3303p-55,  0x1.898471fca6055p-54,  0x1.0b6c3afdde064p-52,
    0x1.6b7719a59f0e0p-51,  0x1.ee001eed62aa0p-50,  0x1.4fb547c775da8p-48,
    0x1.c8464f7616468p-47,  0x1.36121e24d3bbap-45,  0x1.a56e0c2ac7f75p-44,
    0x1.1e642baeb84a0p-42,  0x1.853f01d6d53bap-41,  0x1.0885298767e9ap-39,
    0x1.67852a7007e42p-38,  0x1.e8a37a45fc32ep-37,  0x1.4c1078fe9228ap-35,
    0x1.c3527e433fab1p-34,  0x1.32b48bf117da2p-32,  0x1.a0db0d0ddb3ecp-31,
    0x1.1b48655f37267p-29,  0x1.81056ff2c5772p-28,  0x1.05a628c699fa1p-26,
    0x1.639e3175a689dp-25,  0x1.e355bbaee85cbp-24,  0x1.4875ca227ec38p-22,
    0x1.be6c6fdb01612p-21,  0x1.2f6053b981d98p-19,  0x1.9c54c3b43bc8bp-18,
    0x1.18354238f6764p-16,  0x1.7cd79b5647c9bp-15,  0x1.02cf22526545ap-13,
    0x1.5fc21041027adp-12,  0x1.de16b9c24a98fp-11,  0x1.44e51f113d4d6p-9,
    0x1.b993fe00d5376p-8,   0x1.2c155b8213cf4p-6,   0x1.97db0ccceb0afp-5,
    0x1.152aaa3bf81ccp-3,   0x1.78b56362cef38p-2,   0x1.0000000000000p+0,
    0x1.5bf0a8b145769p+1,   0x1.d8e64b8d4ddaep+2,   0x1.415e5bf6fb106p+4,
    0x1.b4c902e273a58p+5,   0x1.28d389970338fp+7,   0x1.936dc5690c08fp+8,
    0x1.122885aaeddaap+10,  0x1.749ea7d470c6ep+11,  0x1.fa7157c470f82p+12,
    0x1.5829dcf950560p+14,  0x1.d3c4488ee4f7fp+15,  0x1.3de1654d37c9ap+17,
    0x1.b00b5916ac955p+18,  0x1.259ac48bf05d7p+20,  0x1.8f0ccafad2a87p+21,
    0x1.0f2ebd0a80020p+23,  0x1.709348c0ea4f9p+24,  0x1.f4f22091940bdp+25,
    0x1.546d8f9ed26e1p+27,  0x1.ceb088b68e804p+28,  0x1.3a6e1fd9eecfdp+30,
    0x1.ab5adb9c43600p+31,  0x1.226af33b1fdc1p+33,  0x1.8ab7fb5475fb7p+34,
    0x1.0c3d3920962c9p+36,  0x1.6c932696a6b5dp+37,  0x1.ef822f7f6731dp+38,
    0x1.50bba3796379ap+40,  0x1.c9aae4631c056p+41,  0x1.370470aec28edp+43,
    0x1.a6b765d8cdf6dp+44,  0x1.1f43fcc4b662cp+46,  0x1.866f34a725782p+47,
    0x1.0953e2f3a1ef7p+49,  0x1.689e221bc8d5bp+50,  0x1.ea215a1d20d76p+51,
    0x1.4d13fbb1a001ap+53,  0x1.c4b334617cc67p+54,  0x1.33a43d282a519p+56,
    0x1.a220d397972ebp+57,  0x1.1c25c88df6862p+59,  0x1.8232558201159p+60,
    0x1.0672a3c9eb871p+62,  0x1.64b41c6d37832p+63,  0x1.e4cf766fe49bep+64,
    0x1.49767bc0483e3p+66,  0x1.bfc951eb8bb76p+67,  0x1.304d6aeca254bp+69,
    0x1.9d97010884251p+70,  0x1.19103e4080b45p+72,  0x1.7e013cd114461p+73,
    0x1.03996528e074cp+75,  0x1.60d4f6fdac731p+76,  0x1.df8c5af17ba3bp+77,
    0x1.45e3076d61699p+79,  0x1.baed16a6e0da7p+80,  0x1.2cffdfebde1a1p+82,
    0x1.9919cabefcb69p+83,  0x1.160345c9953e3p+85,  0x1.79dbc9dc53c66p+86,
    0x1.00c810d464097p+88,  0x1.5d009394c5c27p+89,  0x1.da57de8f107a8p+90,
    0x1.425982cf597cdp+92,  0x1.b61e5ca3a5e31p+93,  0x1.29bb825dfcf87p+95,
    0x1.94a90db0d6fe2p+96,  0x1.12fec759586fdp+98,  0x1.75c1dc469e3afp+99,
    0x1.fbfd219c43b04p+100, 0x1.5936d44e1a146p+102, 0x1.d531d8a7ee79cp+103,
    0x1.3ed9d24a2d51bp+105, 0x1.b15cfe5b6e17bp+106, 0x1.268038c2c0e00p+108,
    0x1.9044a73545d48p+109, 0x1.1002ab6218b38p+111, 0x1.71b3540cbf921p+112,
    0x1.f6799ea9c414ap+113, 0x1.55779b984f3ebp+115, 0x1.d01a210c44aa4p+116,
    0x1.3b63da8e91210p+118, 0x1.aca8d6b0116b8p+119, 0x1.234de9e0c74e9p+121,
    0x1.8bec7503ca477p+122, 0x1.0d0eda9796b90p+124, 0x1.6db0118477245p+125,
    0x1.f1056dc7bf22dp+126, 0x1.51c2cc3433801p+128, 0x1.cb108ffbec164p+129,
};

// Lookup table for exp(m * 2^(-7)) with m = 0, ..., 127.
// Table is generated with Sollya as follow:
// > display = hexadecimal;
// > for i from 0 to 127 do { D(exp(i / 128)); };
LIBC_INLINE_VAR constexpr double EXP_M2[128] = {
    0x1.0000000000000p0, 0x1.0202015600446p0, 0x1.04080ab55de39p0,
    0x1.06122436410ddp0, 0x1.08205601127edp0, 0x1.0a32a84e9c1f6p0,
    0x1.0c49236829e8cp0, 0x1.0e63cfa7ab09dp0, 0x1.1082b577d34edp0,
    0x1.12a5dd543ccc5p0, 0x1.14cd4fc989cd6p0, 0x1.16f9157587069p0,
    0x1.192937074e0cdp0, 0x1.1b5dbd3f68122p0, 0x1.1d96b0eff0e79p0,
    0x1.1fd41afcba45ep0, 0x1.2216045b6f5cdp0, 0x1.245c7613b8a9bp0,
    0x1.26a7793f60164p0, 0x1.28f7170a755fdp0, 0x1.2b4b58b372c79p0,
    0x1.2da4478b620c7p0, 0x1.3001ecf601af7p0, 0x1.32645269ea829p0,
    0x1.34cb8170b5835p0, 0x1.373783a722012p0, 0x1.39a862bd3c106p0,
    0x1.3c1e2876834aap0, 0x1.3e98deaa11dccp0, 0x1.41188f42c3e32p0,
    0x1.439d443f5f159p0, 0x1.462707b2bac21p0, 0x1.48b5e3c3e8186p0,
    0x1.4b49e2ae5ac67p0, 0x1.4de30ec211e60p0, 0x1.50817263c13cdp0,
    0x1.5325180cfacf7p0, 0x1.55ce0a4c58c7cp0, 0x1.587c53c5a7af0p0,
    0x1.5b2fff3210fd9p0, 0x1.5de9176045ff5p0, 0x1.60a7a734ab0e8p0,
    0x1.636bb9a983258p0, 0x1.663559cf1bc7cp0, 0x1.690492cbf9433p0,
    0x1.6bd96fdd034a2p0, 0x1.6eb3fc55b1e76p0, 0x1.719443a03acb9p0,
    0x1.747a513dbef6ap0, 0x1.776630c678bc1p0, 0x1.7a57ede9ea23ep0,
    0x1.7d4f946f0ba8dp0, 0x1.804d30347b546p0, 0x1.8350cd30ac390p0,
    0x1.865a7772164c5p0, 0x1.896a3b1f66a0ep0, 0x1.8c802477b0010p0,
    0x1.8f9c3fd29beafp0, 0x1.92be99a09bf00p0, 0x1.95e73e6b1b75ep0,
    0x1.99163ad4b1dccp0, 0x1.9c4b9b995509bp0, 0x1.9f876d8e8c566p0,
    0x1.a2c9bda3a3e78p0, 0x1.a61298e1e069cp0, 0x1.a9620c6cb3374p0,
    0x1.acb82581eee54p0, 0x1.b014f179fc3b8p0, 0x1.b3787dc80f95fp0,
    0x1.b6e2d7fa5eb18p0, 0x1.ba540dba56e56p0, 0x1.bdcc2cccd3c85p0,
    0x1.c14b431256446p0, 0x1.c4d15e873c193p0, 0x1.c85e8d43f7cd0p0,
    0x1.cbf2dd7d490f2p0, 0x1.cf8e5d84758a9p0, 0x1.d3311bc7822b4p0,
    0x1.d6db26d16cd67p0, 0x1.da8c8d4a66969p0, 0x1.de455df80e3c0p0,
    0x1.e205a7bdab73ep0, 0x1.e5cd799c6a54ep0, 0x1.e99ce2b397649p0,
    0x1.ed73f240dc142p0, 0x1.f152b7a07bb76p0, 0x1.f539424d90f5ep0,
    0x1.f927a1e24bb76p0, 0x1.fd1de6182f8c9p0, 0x1.008e0f64294abp1,
    0x1.02912df5ce72ap1, 0x1.049856cd84339p1, 0x1.06a39207f0a09p1,
    0x1.08b2e7d2035cfp1, 0x1.0ac6606916501p1, 0x1.0cde041b0e9aep1,
    0x1.0ef9db467dcf8p1, 0x1.1119ee5ac36b6p1, 0x1.133e45d82e952p1,
    0x1.1566ea50201d7p1, 0x1.1793e4652cc50p1, 0x1.19c53ccb3fc6bp1,
    0x1.1bfafc47bda73p1, 0x1.1e352bb1a74adp1, 0x1.2073d3f1bd518p1,
    0x1.22b6fe02a3b9cp1, 0x1.24feb2f105cb8p1, 0x1.274afbdbba4a6p1,
    0x1.299be1f3e7f1cp1, 0x1.2bf16e7d2a38cp1, 0x1.2e4baacdb6614p1,
    0x1.30aaa04e80d05p1, 0x1.330e587b62b28p1, 0x1.3576dce33feadp1,
    0x1.37e437282d4eep1, 0x1.3a5670ff972edp1, 0x1.3ccd9432682b4p1,
    0x1.3f49aa9d30590p1, 0x1.41cabe304cb34p1, 0x1.4450d8f00edd4p1,
    0x1.46dc04f4e5338p1, 0x1.496c4c6b832dap1, 0x1.4c01b9950a111p1,
    0x1.4e9c56c731f5dp1, 0x1.513c2e6c731d7p1, 0x1.53e14b042f9cap1,
    0x1.568bb722dd593p1, 0x1.593b7d72305bbp1,
};

} // namespace common_constants_internal

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_COMMON_CONSTANTS_H

//===-- Extra range reduction steps for accurate pass of logarithms -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_LOG_RANGE_REDUCTION_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_LOG_RANGE_REDUCTION_H


namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace log_range_reduction_internal {

// Struct to store -log*(r) for 4 range reduction steps.
struct LogRR {
  fputil::DyadicFloat<128> step_1[128];
  fputil::DyadicFloat<128> step_2[193];
  fputil::DyadicFloat<128> step_3[161];
  fputil::DyadicFloat<128> step_4[130];
};

// Perform logarithm range reduction steps 2-4.
// Inputs from the first step of range reduction:
//   m_x : the reduced argument after the first step of range reduction
//         satisfying  -2^-8 <= m_x < 2^-7  and  ulp(m_x) >= 2^-60.
//   idx1: index of the -log(r1) table from the first step.
// Outputs of the extra range reduction steps:
//   sum: adding -log(r1) - log(r2) - log(r3) - log(r4) to the resulted sum.
//   return value: the reduced argument v satisfying:
//                 -0x1.0002143p-29 <= v < 0x1p-29,  and  ulp(v) >= 2^(-125).
LIBC_INLINE constexpr fputil::DyadicFloat<128>
log_range_reduction(double m_x, const LogRR &log_table,
                    fputil::DyadicFloat<128> &sum) {
  using namespace common_constants_internal;
  using DFloat128 = typename fputil::DyadicFloat<128>;
  using MType = typename DFloat128::MantissaType;

  int64_t v = static_cast<int64_t>(m_x * 0x1.0p60); // ulp = 2^-60

  // Range reduction - Step 2
  // Output range: vv2 in [-0x1.3ffcp-15, 0x1.3e3dp-15].
  // idx2 = trunc(2^14 * (v + 2^-8 + 2^-15))
  size_t idx2 = static_cast<size_t>((v + 0x10'2000'0000'0000) >> 46);
  sum = fputil::quick_add(sum, log_table.step_2[idx2]);

  int64_t s2 = static_cast<int64_t>(S2[idx2]); // |s| <= 2^-7, ulp = 2^-16
  int64_t sv2 = s2 * v;             // |s*v| < 2^-14, ulp = 2^(-60-16) = 2^-76
  int64_t spv2 = (s2 << 44) + v;    // |s + v| < 2^-14, ulp = 2^-60
  int64_t vv2 = (spv2 << 16) + sv2; // |vv2| < 2^-14, ulp = 2^-76

  // Range reduction - Step 3
  // Output range: vv3 in [-0x1.01928p-22 , 0x1p-22]
  // idx3 = trunc(2^21 * (v + 80*2^-21 + 2^-22))
  size_t idx3 = static_cast<size_t>((vv2 + 0x2840'0000'0000'0000) >> 55);
  sum = fputil::quick_add(sum, log_table.step_3[idx3]);

  int64_t s3 = static_cast<int64_t>(S3[idx3]); // |s| < 2^-13, ulp = 2^-21
  int64_t spv3 = (s3 << 55) + vv2;             // |s + v| < 2^-21, ulp = 2^-76
  // |s*v| < 2^-27, ulp = 2^(-76-21) = 2^-97
  Int128 sv3 = static_cast<Int128>(s3) * static_cast<Int128>(vv2);
  // |vv3| < 2^-21, ulp = 2^-97
  Int128 vv3 = (static_cast<Int128>(spv3) << 21) + sv3;

  // Range reduction - Step 4
  // Output range: vv4 in [-0x1.0002143p-29 , 0x1p-29]
  // idx4 = trunc(2^21 * (v + 65*2^-28 + 2^-29))
  size_t idx4 = static_cast<size_t>((static_cast<int>(vv3 >> 68) + 131) >> 1);

  sum = fputil::quick_add(sum, log_table.step_4[idx4]);

  Int128 s4 = static_cast<Int128>(S4[idx4]); // |s| < 2^-21, ulp = 2^-28
  // |s + v| < 2^-28, ulp = 2^-97
  Int128 spv4 = (s4 << 69) + vv3;
  // |s*v| < 2^-42, ulp = 2^(-97-28) = 2^-125
  Int128 sv4 = s4 * vv3;
  // |vv4| < 2^-28, ulp = 2^-125
  Int128 vv4 = (spv4 << 28) + sv4;

  return (vv4 < 0) ? DFloat128(Sign::NEG, -125,
                               MType({static_cast<uint64_t>(-vv4),
                                      static_cast<uint64_t>((-vv4) >> 64)}))
                   : DFloat128(Sign::POS, -125,
                               MType({static_cast<uint64_t>(vv4),
                                      static_cast<uint64_t>(vv4 >> 64)}));
}

} // namespace log_range_reduction_internal
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_LOG_RANGE_REDUCTION_H


namespace LIBC_NAMESPACE_DECL {

namespace math {
namespace log_internal {
// 128-bit precision dyadic floating point numbers.
using DFloat128 = typename fputil::DyadicFloat<128>;

using LIBC_NAMESPACE::operator""_u128;

using namespace common_constants_internal;
using namespace log_range_reduction_internal;

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
// A simple upper bound for the error of e_x * log(2) - log(r).
LIBC_INLINE_VAR constexpr double HI_ERR = 0x1.0p-85;

// Extra errors from P is from using x^2 to reduce evaluation latency.
LIBC_INLINE_VAR constexpr double P_ERR = 0x1.0p-50;

// log(2) with 128-bit precision generated by SageMath with:
// def format_hex(value):
//     l = hex(value)[2:]
//     n = 8
//     x = [l[i:i + n] for i in range(0, len(l), n)]
//     return "0x" + "'".join(x) + "_u128"
//  (s, m, e) = RealField(128)(2).log().sign_mantissa_exponent();
//  print(format_hex(m));
LIBC_INLINE_VAR constexpr DFloat128
    LOG_2(Sign::POS, /*exponent=*/-128, /*mantissa=*/
          0xb17217f7'd1cf79ab'c9e3b398'03f2f6af_u128);

alignas(16) LIBC_INLINE_VAR constexpr LogRR LOG_TABLE = {
    // -log(r) with 128-bit precision generated by SageMath with:
    // for i in range(128):
    //   r = 2^-8 * ceil( 2^8 * (1 - 2^(-8)) / (1 + i*2^(-7)) );
    //   s, m, e = RealField(128)(r).log().sign_mantissa_exponent();
    //   print("{Sign::POS,", e, ", format_hex(m), "},");
    /* .step_1= */ {
        {Sign::POS, 0, 0_u128},
        {Sign::POS, -134, 0x8080abac'46f38946'662d417c'ed007a46_u128},
        {Sign::POS, -133, 0x8102b2c4'9ac23a4f'91d082dc'e3ddcd38_u128},
        {Sign::POS, -133, 0xc2492946'4655f45c'da5f3cc0'b3251dbd_u128},
        {Sign::POS, -132, 0x820aec4f'3a222380'b9e3aea6'c444ef07_u128},
        {Sign::POS, -132, 0xa33576a1'6f1f4c64'521016bd'904dc968_u128},
        {Sign::POS, -132, 0xc4a550a4'fd9a19a8'be97660a'23cc540d_u128},
        {Sign::POS, -132, 0xe65b9e6e'ed965c36'e09f5fe2'058d6006_u128},
        {Sign::POS, -131, 0x842cc5ac'f1d03445'1fecdfa8'19b96098_u128},
        {Sign::POS, -131, 0x8cb9de8a'32ab368a'a7c98595'30a45153_u128},
        {Sign::POS, -131, 0x9defad3e'8f73217a'976d3b5b'45f6ca0b_u128},
        {Sign::POS, -131, 0xaf4ad26c'bc8e5be7'0e8b8b88'a14ff0ce_u128},
        {Sign::POS, -131, 0xb8069857'560707a3'6a677b4c'8bec22e1_u128},
        {Sign::POS, -131, 0xc99af2ea'ca4c4570'eaf51f66'692844ba_u128},
        {Sign::POS, -131, 0xdb56446d'6ad8deff'a8112e35'a60e6375_u128},
        {Sign::POS, -131, 0xe442c00d'e2591b47'196ab34c'e0bccd12_u128},
        {Sign::POS, -131, 0xf639cc18'5088fe5d'4066e87f'2c0f7340_u128},
        {Sign::POS, -131, 0xff4489ce'deab2ca6'c17bd40d'8d9291ec_u128},
        {Sign::POS, -130, 0x88bc7411'3f23def1'9c5a0fe3'96f40f1e_u128},
        {Sign::POS, -130, 0x8d515bf1'1fb94f1c'88713268'840cbcc0_u128},
        {Sign::POS, -130, 0x968b0864'3409ceb6'65c0da50'6a088484_u128},
        {Sign::POS, -130, 0x9b2fe580'ac80b17d'411a5b94'4aca8708_u128},
        {Sign::POS, -130, 0xa489ec19'9dab06f2'a9fb6cf0'ecb411b7_u128},
        {Sign::POS, -130, 0xa93f2f25'0dac67d1'cad2fb8d'48054ae0_u128},
        {Sign::POS, -130, 0xb2ba75f4'6099cf8b'2c3c2e77'904afa78_u128},
        {Sign::POS, -130, 0xb780945b'ab55dce4'34c7bc3d'32750fde_u128},
        {Sign::POS, -130, 0xc11e0b2a'8d1e0ddb'9a631e83'0fd30904_u128},
        {Sign::POS, -130, 0xc5f57f59'c7f46155'aa8b6997'a402bf30_u128},
        {Sign::POS, -130, 0xcad2d6e7'b80bf914'2c507fb7'a3d0bf6a_u128},
        {Sign::POS, -130, 0xd49f69e4'56cf1b79'5f53bd2e'406e66e7_u128},
        {Sign::POS, -130, 0xd98ec2ba'de71e539'58a98f2a'd65bee9b_u128},
        {Sign::POS, -130, 0xde8439c1'dec56877'4d57da94'5b5d0aaa_u128},
        {Sign::POS, -130, 0xe881bf93'2af3dac0'c524848e'3443e040_u128},
        {Sign::POS, -130, 0xed89ed86'a44a01aa'11d49f96'cb88317b_u128},
        {Sign::POS, -130, 0xf29877ff'38809091'3b020fa1'820c9492_u128},
        {Sign::POS, -130, 0xf7ad6f26'e7ff2ef7'54d2238f'75f969b1_u128},
        {Sign::POS, -130, 0xfcc8e365'9d9bcbec'ca0cdf30'1431b60f_u128},
        {Sign::POS, -129, 0x8389c302'6ac3139b'62dda9d2'270fa1f4_u128},
        {Sign::POS, -129, 0x86216b3b'0b17188b'163ceae8'8f720f1e_u128},
        {Sign::POS, -129, 0x88bc7411'3f23def1'9c5a0fe3'96f40f1e_u128},
        {Sign::POS, -129, 0x8b5ae65d'67db9acd'f7a51681'26a58b9a_u128},
        {Sign::POS, -129, 0x8dfccb1a'd35ca6ed'5147bdb6'ddcaf59c_u128},
        {Sign::POS, -129, 0x934b1089'a6dc93c1'df5bb3b6'0554e152_u128},
        {Sign::POS, -129, 0x95f783e6'e49a9cfa'4a5004f3'ef063313_u128},
        {Sign::POS, -129, 0x98a78f0e'9ae71d85'2cdec347'84707839_u128},
        {Sign::POS, -129, 0x9b5b3bb5'f088b766'd878bbe3'd392be25_u128},
        {Sign::POS, -129, 0x9e1293b9'998c1daa'5b035eae'273a855f_u128},
        {Sign::POS, -129, 0xa0cda11e'af46390d'bb243827'3918db7e_u128},
        {Sign::POS, -129, 0xa38c6e13'8e20d831'f698298a'dddd7f32_u128},
        {Sign::POS, -129, 0xa64f04f0'b961df76'e4f5275c'2d15c21f_u128},
        {Sign::POS, -129, 0xa9157039'c51ebe70'8164c759'686a2209_u128},
        {Sign::POS, -129, 0xabdfba9e'468fd6f6'f72ea077'49ce6bd3_u128},
        {Sign::POS, -129, 0xaeadeefa'caf97d35'7dd6e688'ebb13b03_u128},
        {Sign::POS, -129, 0xb1801859'd56249dc'18ce51ff'f99479cd_u128},
        {Sign::POS, -129, 0xb45641f4'e350a0d3'2756eba0'0bc33978_u128},
        {Sign::POS, -129, 0xb7307735'78cb90b2'be1116c3'466beb6d_u128},
        {Sign::POS, -129, 0xba0ec3b6'33dd8b09'49dc60b2'b059a60b_u128},
        {Sign::POS, -129, 0xbcf13343'e7d9ec7d'2efd1778'1bb3afec_u128},
        {Sign::POS, -129, 0xbfd7d1de'c0a8df6f'37eda996'244bccb0_u128},
        {Sign::POS, -129, 0xc2c2abbb'6e5fd56f'33337789'd592e296_u128},
        {Sign::POS, -129, 0xc5b1cd44'596fa51e'1a18fb8f'9f9ef280_u128},
        {Sign::POS, -129, 0xc8a5431a'dfb44ca5'688ce7c1'a75e341a_u128},
        {Sign::POS, -129, 0xcb9d1a18'9ab56e76'2d7e9307'c70c0668_u128},
        {Sign::POS, -129, 0xce995f50'af69d861'ef2f3f4f'861ad6a9_u128},
        {Sign::POS, -129, 0xd19a2011'27d3c645'7f9d79f5'1dcc7301_u128},
        {Sign::POS, -129, 0xd19a2011'27d3c645'7f9d79f5'1dcc7301_u128},
        {Sign::POS, -129, 0xd49f69e4'56cf1b79'5f53bd2e'406e66e7_u128},
        {Sign::POS, -129, 0xd7a94a92'466e833a'ad88bba7'd0cee8e0_u128},
        {Sign::POS, -129, 0xdab7d022'31484a92'96c20cca'6efe2ac5_u128},
        {Sign::POS, -129, 0xddcb08dc'0717d85b'f40a666c'87842843_u128},
        {Sign::POS, -129, 0xe0e30349'fd1cec80'7fe8e180'2aba24d6_u128},
        {Sign::POS, -129, 0xe0e30349'fd1cec80'7fe8e180'2aba24d6_u128},
        {Sign::POS, -129, 0xe3ffce3a'2aa64922'3eadb651'b49ac53a_u128},
        {Sign::POS, -129, 0xe72178c0'323a1a0f'304e1653'e71d9973_u128},
        {Sign::POS, -129, 0xea481236'f7d35baf'e9a767a8'0d6d97e8_u128},
        {Sign::POS, -129, 0xed73aa42'64b0ade9'4f91cf4b'33e42998_u128},
        {Sign::POS, -129, 0xf0a450d1'39366ca6'fc66eb64'08ff6433_u128},
        {Sign::POS, -129, 0xf0a450d1'39366ca6'fc66eb64'08ff6433_u128},
        {Sign::POS, -129, 0xf3da161e'ed6b9aaf'ac8d42f7'8d3e65d3_u128},
        {Sign::POS, -129, 0xf7150ab5'a09f27f4'5a470250'd40ebe90_u128},
        {Sign::POS, -129, 0xfa553f70'18c966f2'b780a545'a1b54dcf_u128},
        {Sign::POS, -129, 0xfa553f70'18c966f2'b780a545'a1b54dcf_u128},
        {Sign::POS, -129, 0xfd9ac57b'd244217e'8f05924d'258c14c5_u128},
        {Sign::POS, -128, 0x8072d72d'903d588b'89d1b09c'70c4010a_u128},
        {Sign::POS, -128, 0x821b05f3'b01d6774'030d58c3'f7e2ea1f_u128},
        {Sign::POS, -128, 0x821b05f3'b01d6774'030d58c3'f7e2ea1f_u128},
        {Sign::POS, -128, 0x83c5f829'9e2b4091'20f6fafe'8fbb68b9_u128},
        {Sign::POS, -128, 0x8573b716'82a7d21a'e21f9f89'c1ab80b2_u128},
        {Sign::POS, -128, 0x8573b716'82a7d21a'e21f9f89'c1ab80b2_u128},
        {Sign::POS, -128, 0x87244c30'8e670a66'01e005d0'6dbfa8f8_u128},
        {Sign::POS, -128, 0x88d7c11e'3ad53cdc'223111a7'07b6de2c_u128},
        {Sign::POS, -128, 0x88d7c11e'3ad53cdc'223111a7'07b6de2c_u128},
        {Sign::POS, -128, 0x8a8e1fb7'94b09134'2eb628db'a173c82d_u128},
        {Sign::POS, -128, 0x8c477207'91e53313'be2ad194'15fe25a5_u128},
        {Sign::POS, -128, 0x8c477207'91e53313'be2ad194'15fe25a5_u128},
        {Sign::POS, -128, 0x8e03c24d'73003959'bddae1cc'ce247838_u128},
        {Sign::POS, -128, 0x8fc31afe'30b2c6de'9b00bf16'7e95da67_u128},
        {Sign::POS, -128, 0x8fc31afe'30b2c6de'9b00bf16'7e95da67_u128},
        {Sign::POS, -128, 0x918586c5'f5e4bf01'9b92199e'd1a4bab1_u128},
        {Sign::POS, -128, 0x934b1089'a6dc93c1'df5bb3b6'0554e152_u128},
        {Sign::POS, -128, 0x934b1089'a6dc93c1'df5bb3b6'0554e152_u128},
        {Sign::POS, -128, 0x9513c368'76083695'f3cbc416'a2418012_u128},
        {Sign::POS, -128, 0x96dfaabd'86fa1646'be1188fb'c94e2f15_u128},
        {Sign::POS, -128, 0x96dfaabd'86fa1646'be1188fb'c94e2f15_u128},
        {Sign::POS, -128, 0x98aed221'a03458b6'1d2f8932'1647b358_u128},
        {Sign::POS, -128, 0x98aed221'a03458b6'1d2f8932'1647b358_u128},
        {Sign::POS, -128, 0x9a81456c'ec642e0f'e549f9aa'ea3cb5e1_u128},
        {Sign::POS, -128, 0x9c5710b8'cbb73a42'a2554b2d'd4619e63_u128},
        {Sign::POS, -128, 0x9c5710b8'cbb73a42'a2554b2d'd4619e63_u128},
        {Sign::POS, -128, 0x9e304061'b5fda919'30603d87'b6df81ad_u128},
        {Sign::POS, -128, 0x9e304061'b5fda919'30603d87'b6df81ad_u128},
        {Sign::POS, -128, 0xa00ce109'2e5498c3'67879c5a'30cd1242_u128},
        {Sign::POS, -128, 0xa1ecff97'c91e267b'0b7efae0'8e597e16_u128},
        {Sign::POS, -128, 0xa1ecff97'c91e267b'0b7efae0'8e597e16_u128},
        {Sign::POS, -128, 0xa3d0a93f'45169a4a'83594fab'088c0d65_u128},
        {Sign::POS, -128, 0xa3d0a93f'45169a4a'83594fab'088c0d65_u128},
        {Sign::POS, -128, 0xa5b7eb7c'b860fb88'af6a62a0'dec6e073_u128},
        {Sign::POS, -128, 0xa5b7eb7c'b860fb88'af6a62a0'dec6e073_u128},
        {Sign::POS, -128, 0xa7a2d41a'd270c9d7'49362382'a768847a_u128},
        {Sign::POS, -128, 0xa7a2d41a'd270c9d7'49362382'a768847a_u128},
        {Sign::POS, -128, 0xa9917134'33c2b998'8ba4aea6'14d05701_u128},
        {Sign::POS, -128, 0xa9917134'33c2b998'8ba4aea6'14d05701_u128},
        {Sign::POS, -128, 0xab83d135'dc633301'7fe6607b'a902ef3c_u128},
        {Sign::POS, -128, 0xab83d135'dc633301'7fe6607b'a902ef3c_u128},
        {Sign::POS, -128, 0xad7a02e1'b24efd31'd60864fd'949b4bd3_u128},
        {Sign::POS, -128, 0xad7a02e1'b24efd31'd60864fd'949b4bd3_u128},
        {Sign::POS, -128, 0xaf741551'20c9011c'066d235e'e63073dd_u128},
        {Sign::POS, 0, 0_u128},
    },
    // -log(r) for the second step, generated by SageMath with:
    //
    // for i in range(-2^6, 2^7 + 1):
    //   r = 2^-16 * round( 2^16 / (1 + i*2^(-14)) );
    //   s, m, e = RealField(128)(r).log().sign_mantissa_exponent();
    //   print("{Sign::POS," if s == -1 else "{Sign::NEG,", e, ",
    //         format_hex(m), "},");
    /* .step_2 = */
    {
        {Sign::NEG, -135, 0x803faaca'c419abf2'a1c6f3fc'242ef8d0_u128},
        {Sign::NEG, -136, 0xfc834da1'6f0d9f57'a225ebc0'2e6d9dd4_u128},
        {Sign::NEG, -136, 0xf88735cc'c7433381'c33f6ad3'40ae18a9_u128},
        {Sign::NEG, -136, 0xf48b0e17'1249b6bc'70b2a4d3'8a242244_u128},
        {Sign::NEG, -136, 0xf08ed67f'd190e280'1d548190'48b811b0_u128},
        {Sign::NEG, -136, 0xec928f06'86828706'aee59837'01d2a02b_u128},
        {Sign::NEG, -136, 0xe89637aa'b2828aed'40abb8ab'72afa2d2_u128},
        {Sign::NEG, -136, 0xe499d06b'd6eeead5'deb547a0'd4a26ef9_u128},
        {Sign::NEG, -136, 0xe09d5949'751fb909'39c5bdfb'cf6087a0_u128},
        {Sign::NEG, -136, 0xdca0d243'0e671d18'53ea9bf1'52de635f_u128},
        {Sign::NEG, -136, 0xd8a43b58'2411537e'25b82043'6f5f4352_u128},
        {Sign::NEG, -136, 0xd4a79488'3764ad41'3c2d13ea'1d0be058_u128},
        {Sign::NEG, -136, 0xd0aaddd2'c9a18f95'4f3cfa62'bcb3ce3a_u128},
        {Sign::NEG, -136, 0xccae1737'5c02737c'd0fff6cd'f14a86c7_u128},
        {Sign::NEG, -136, 0xc8b140b5'6fbbe56a'7587b5f0'453ac3d2_u128},
        {Sign::NEG, -136, 0xc4b45a4c'85fc84e2'b358ad16'dfd0d085_u128},
        {Sign::NEG, -136, 0xc0b763fc'1fed041d'3c86fdce'5dbe7314_u128},
        {Sign::NEG, -136, 0xbcba5dc3'beb027a6'70764e46'ac18a96d_u128},
        {Sign::NEG, -136, 0xb8bd47a2'e362c600'c63be62b'8f285882_u128},
        {Sign::NEG, -136, 0xb3c0d59a'244325a4'72e7b5a3'86e5e31b_u128},
        {Sign::NEG, -136, 0xafc39bac'66434f27'c3ea2cd9'3f316b34_u128},
        {Sign::NEG, -136, 0xabc651d4'91a7b438'1dfb11a7'cc892843_u128},
        {Sign::NEG, -136, 0xa7c8f812'2773f38d'fc679a28'e9d9f212_u128},
        {Sign::NEG, -136, 0xa3cb8e64'a8a5bbe6'e7bc977e'eec42254_u128},
        {Sign::NEG, -136, 0x9fce14cb'9634cba6'b20f215b'd3b58c61_u128},
        {Sign::NEG, -136, 0x9bd08b46'7112f078'abe28625'08d67a98_u128},
        {Sign::NEG, -136, 0x97d2f1d4'ba2c06f0'd1aacedc'efe9d377_u128},
        {Sign::NEG, -136, 0x93d54875'f265fa2c'f1eb25e7'7d05f58d_u128},
        {Sign::NEG, -136, 0x8fd78f29'9aa0c375'cbef6fac'33691e95_u128},
        {Sign::NEG, -136, 0x8bd9c5ef'33b669e0'27206404'62a0f8ad_u128},
        {Sign::NEG, -136, 0x87dbecc6'3e7b01ed'e2f17751'34c8da75_u128},
        {Sign::NEG, -136, 0x83de03ae'3bbcad2e'ff67e201'c8c50d67_u128},
        {Sign::NEG, -137, 0xffc0154d'588733c5'3c742a7c'76356396_u128},
        {Sign::NEG, -137, 0xf7c4035e'21a4052f'f90dd6b2'4aa686ec_u128},
        {Sign::NEG, -137, 0xefc7d18d'd4485b9e'ca47c52b'7d7ffce2_u128},
        {Sign::NEG, -137, 0xe7cb7fdb'71e0db36'3703617a'd3d8311f_u128},
        {Sign::NEG, -137, 0xdfcf0e45'fbce3e80'7e4cfbd8'30393b88_u128},
        {Sign::NEG, -137, 0xd7d27ccc'736555af'4f7a29cf'0fc2c38e_u128},
        {Sign::NEG, -137, 0xcfd5cb6d'd9ef05dd'7370ae83'f9e72748_u128},
        {Sign::NEG, -137, 0xc7d8fa29'30a84850'671486eb'4cd76f65_u128},
        {Sign::NEG, -137, 0xbfdc08fd'78c229b9'e6dbb624'f9739782_u128},
        {Sign::NEG, -137, 0xb7def7e9'b361c979'6b866e09'e57d9079_u128},
        {Sign::NEG, -137, 0xafe1c6ec'e1a058dd'97fa2fd0'c9dc723e_u128},
        {Sign::NEG, -137, 0xa7e47606'048b1a65'983e8089'7cf1e60f_u128},
        {Sign::NEG, -137, 0x9fe70534'1d236102'7199cd06'ae5d39b3_u128},
        {Sign::NEG, -137, 0x97e97476'2c5e8f58'43cd18a7'2a051a96_u128},
        {Sign::NEG, -137, 0x8febc3cb'332616ff'7b6d1248'c3e1fd40_u128},
        {Sign::NEG, -137, 0x87edf332'325777c5'f5572a88'14c703af_u128},
        {Sign::NEG, -138, 0xffe00554'55887de0'26828c92'649a3a39_u128},
        {Sign::NEG, -138, 0xefe3e464'3a640cf3'82c550bd'1216d82a_u128},
        {Sign::NEG, -138, 0xdfe78392'14b4e8ae'da6959f7'f0e01bf0_u128},
        {Sign::NEG, -138, 0xcfeae2db'e5d6736d'da93e2fa'85a8f214_u128},
        {Sign::NEG, -138, 0xbfee023f'af0c2480'b47505bf'a5a03b06_u128},
        {Sign::NEG, -138, 0xaff0e1bb'718186ad'b1475a51'80a43520_u128},
        {Sign::NEG, -138, 0x9ff3814d'2e4a36b2'a8740b91'c95df537_u128},
        {Sign::NEG, -138, 0x8ff5e0f2'e661e1c6'57d895d3'5921b59c_u128},
        {Sign::NEG, -139, 0xfff00155'35588833'3c56c598'c659c2a3_u128},
        {Sign::NEG, -139, 0xdff3c0e4'97ea4eb1'2ef8ec33'ed9d782a_u128},
        {Sign::NEG, -139, 0xbff7008f'f5e0c257'379eba7e'6465ff63_u128},
        {Sign::NEG, -139, 0x9ff9c053'5073a370'3f972b78'3fcab757_u128},
        {Sign::NEG, -140, 0xfff80055'51558885'de026e27'1ee0549d_u128},
        {Sign::NEG, -140, 0xbffb8023'febc0c25'eceb47ea'01f6c632_u128},
        {Sign::NEG, -141, 0xfffc0015'54d55888'7333c578'57e1ed52_u128},
        {Sign::NEG, -142, 0xfffe0005'55455588'87dde026'fa704374_u128},
        {Sign::NEG, 0, 0_u128},
        {Sign::POS, -141, 0x80010002'aab2aac4'44999abe'2fe2cc65_u128},
        {Sign::POS, -140, 0x8002000a'aaeaac44'4eef3815'81464ccb_u128},
        {Sign::POS, -140, 0xc0048024'01440c26'dfeb4850'85f6f454_u128},
        {Sign::POS, -139, 0x8004002a'acaac445'99abe3be'3a1c6e93_u128},
        {Sign::POS, -139, 0xa0064053'5a37a37a'6bc1e20e'ac8448b4_u128},
        {Sign::POS, -139, 0xc0090090'0a20c275'979eedc0'64c242fd_u128},
        {Sign::POS, -139, 0xe00c40e4'bd6e4efd'c72446cc'1bf728bd_u128},
        {Sign::POS, -138, 0x800800aa'baac446e'f381b821'bbb569e5_u128},
        {Sign::POS, -138, 0x900a20f3'19a3e273'569b26aa'a485ea5c_u128},
        {Sign::POS, -138, 0xa00c814d'7c6a37f8'2dcf56c8'3c80b028_u128},
        {Sign::POS, -138, 0xb00f21bb'e3e388ee'5f697682'84463b9b_u128},
        {Sign::POS, -138, 0xc0120240'510c284c'b48ea6c0'5e2773a1_u128},
        {Sign::POS, -138, 0xd01522dc'c4f87991'14d9d761'96d8043a_u128},
        {Sign::POS, -138, 0xe0188393'40d4f241'e016a611'a4415d72_u128},
        {Sign::POS, -138, 0xf01c2465'c5e61b6f'661e135f'49a47c40_u128},
        {Sign::POS, -137, 0x801002ab'2ac4499a'be6bf0fa'435e8383_u128},
        {Sign::POS, -137, 0x88121333'7898871e'9a31ba0c'bc030353_u128},
        {Sign::POS, -137, 0x901443cc'cd362c9f'54b57dfe'0c4c840f_u128},
        {Sign::POS, -137, 0x98169478'296fad41'7ad1e9c3'15328f7e_u128},
        {Sign::POS, -137, 0xa0190536'8e2389b3'1f3f686c'f3d6be22_u128},
        {Sign::POS, -137, 0xa81b9608'fc3c50ec'f105b66e'c4703ede_u128},
        {Sign::POS, -137, 0xb01e46f0'74b0a0f3'610848c6'8df4d233_u128},
        {Sign::POS, -137, 0xb82117ed'f8832797'd6aef30c'd312169a_u128},
        {Sign::POS, -137, 0xc0240902'88c2a339'f3ac3796'08053d9d_u128},
        {Sign::POS, -137, 0xc8271a2f'2689e388'e6e2acf8'f4d4c24a_u128},
        {Sign::POS, -137, 0xd02a4b74'd2ffca44'ce6ae474'd860359f_u128},
        {Sign::POS, -137, 0xd82d9cd4'8f574c00'28bb3cd9'f2a65fb5_u128},
        {Sign::POS, -137, 0xe0310e4f'5ccf70e1'54f30dbe'f38a8066_u128},
        {Sign::POS, -137, 0xe8349fe6'3cb35564'224a96f5'a7471c46_u128},
        {Sign::POS, -137, 0xf038519a'305a2b1b'6ea92059'1aa02e1b_u128},
        {Sign::POS, -137, 0xf83c236c'39273972'd462b637'56c87e80_u128},
        {Sign::POS, -136, 0x80200aae'ac44ef38'338f7760'5fe77f2a_u128},
        {Sign::POS, -136, 0x842213b7'47fec7bb'3ff51287'882500ed_u128},
        {Sign::POS, -136, 0x88242cd0'7084ed02'cc394b3e'f0ebeb12_u128},
        {Sign::POS, -136, 0x8c2655fa'a6a1323f'1ab9679b'55f78a6b_u128},
        {Sign::POS, -136, 0x90288f36'6b237771'7025697d'10af0436_u128},
        {Sign::POS, -136, 0x942ad884'3ee1a9cd'17e4b7ac'6c600cb4_u128},
        {Sign::POS, -136, 0x982d31e4'a2b7c418'7013925a'9a8da7f3_u128},
        {Sign::POS, -136, 0x9c2f9b58'1787cf0d'fd1a09c8'48e3950e_u128},
        {Sign::POS, -136, 0xa03214df'1e39e1bd'84dd2de6'e3d90a37_u128},
        {Sign::POS, -136, 0xa4349e7a'37bc21ed'318b2ddd'9d0a33b4_u128},
        {Sign::POS, -136, 0xa8373829'e502c47a'bc031e6f'5acfd4a8_u128},
        {Sign::POS, -136, 0xac39e1ee'a7080dbc'9dd91e52'c79fd070_u128},
        {Sign::POS, -136, 0xb03c9bc8'fecc51e3'4af78fa1'cb48a12d_u128},
        {Sign::POS, -136, 0xb43f65b9'6d55f55a'72de1d99'ce252efd_u128},
        {Sign::POS, -136, 0xb74187bc'8ccffa84'efb1dbe7'21934877_u128},
        {Sign::POS, -136, 0xbb446dd4'd9bca499'b4b080f2'30c87598_u128},
        {Sign::POS, -136, 0xbf476404'a05f88f2'da6a7cd1'9c7fa4f2_u128},
        {Sign::POS, -136, 0xc34a6a4c'61d5cc3c'df00e378'3b50ecfb_u128},
        {Sign::POS, -136, 0xc74d80ac'9f42a52d'da2e5e02'ab4e183c_u128},
        {Sign::POS, -136, 0xcb50a725'd9cf5ce6'ea5f6ee9'9d30c626_u128},
        {Sign::POS, -136, 0xcf53ddb8'92ab4f55'a96d5956'531d7d8b_u128},
        {Sign::POS, -136, 0xd3572465'4b0beb95'a8fc636e'b36afa75_u128},
        {Sign::POS, -136, 0xd75a7b2c'842cb451'f67e2b82'7bfc4421_u128},
        {Sign::POS, -136, 0xdb5de20e'bf4f4026'a6d8c817'516303e6_u128},
        {Sign::POS, -136, 0xdf61590c'7dbb3a02'69b36ae5'962e85f4_u128},
        {Sign::POS, -136, 0xe364e026'40be6188'24693eec'2a831cc3_u128},
        {Sign::POS, -136, 0xe768775c'89ac8b70'94a339d5'6a55ab4a_u128},
        {Sign::POS, -136, 0xeb6c1eaf'd9dfa1eb'fa9998fb'f9703bf4_u128},
        {Sign::POS, -136, 0xef6fd620'b2b7a503'cafdc272'27b71eaa_u128},
        {Sign::POS, -136, 0xf3739daf'959aaafc'688d4282'f6026aa3_u128},
        {Sign::POS, -136, 0xf777755d'03f4e0b6'e54e9e38'04464cdd_u128},
        {Sign::POS, -136, 0xfb7b5d29'7f388a12'cb78b383'f4b59dce_u128},
        {Sign::POS, -136, 0xff7f5515'88de024f'ee055fc5'15062c04_u128},
        {Sign::POS, -135, 0x81c1ae90'd131de38'207812b4'3382acdd_u128},
        {Sign::POS, -135, 0x83c3baa7'26a721cc'dc90c4c4'b61f3a87_u128},
        {Sign::POS, -135, 0x85c5cece'05941dbc'1a03f13f'b2c978b1_u128},
        {Sign::POS, -135, 0x87c7eb05'aec1304f'b36f282e'83a7dc36_u128},
        {Sign::POS, -135, 0x89ca0f4e'62f9c476'6ad14c3d'fa414391_u128},
        {Sign::POS, -135, 0x8bcc3ba8'630c51f4'e8dd4ea0'd48b88e5_u128},
        {Sign::POS, -135, 0x8dce7013'efca5d96'c02515af'e8caeb90_u128},
        {Sign::POS, -135, 0x8fd0ac91'4a08795f'741ceaf3'349f3cf1_u128},
        {Sign::POS, -135, 0x91d2f120'b29e44bb'83f7cd49'29d2c28c_u128},
        {Sign::POS, -135, 0x93d53dc2'6a666cb1'795d03eb'c2fd03fa_u128},
        {Sign::POS, -135, 0x95d79276'b23eac12'faf74f1d'1ad16acc_u128},
        {Sign::POS, -135, 0x97d9ef3d'cb07cbad'e2de134f'72fee429_u128},
        {Sign::POS, -135, 0x99dc5417'f5a5a27d'58d8dba6'cadac5d5_u128},
        {Sign::POS, -135, 0x9bdec105'72ff15da'f07d90bc'5aae40a4_u128},
        {Sign::POS, -135, 0x9d609804'6659ea6b'1deaf79d'9fc40374_u128},
        {Sign::POS, -135, 0x9f631314'50b07988'7ba63e67'69b81999_u128},
        {Sign::POS, -135, 0xa1659638'404d5f92'59ebfc93'35094e59_u128},
        {Sign::POS, -135, 0xa3682170'7622f97a'16aae012'b5026f71_u128},
        {Sign::POS, -135, 0xa56ab4bd'3326b378'ff5d4f2c'0e4b9cae_u128},
        {Sign::POS, -135, 0xa76d501e'b8510941'855838b5'119dcb28_u128},
        {Sign::POS, -135, 0xa96ff395'469d8630'75f70cbb'e9cf1603_u128},
        {Sign::POS, -135, 0xab729f21'1f0ac57e'36a53ad4'd5541cc9_u128},
        {Sign::POS, -135, 0xad7552c2'829a7270'04c5934e'c32d20d9_u128},
        {Sign::POS, -135, 0xaf780e79'b2514889'3977e89a'ec59bfa2_u128},
        {Sign::POS, -135, 0xb17ad246'ef3713bc'913d4e3d'c55c3e6e_u128},
        {Sign::POS, -135, 0xb37d9e2a'7a56b09d'777b52a9'e70d8bcc_u128},
        {Sign::POS, -135, 0xb5807224'94be0c91'55de916f'd30591de_u128},
        {Sign::POS, -135, 0xb7834e35'7f7e2600'e79cfb37'be2861e4_u128},
        {Sign::POS, -135, 0xb986325d'7bab0c89'90983104'd3805389_u128},
        {Sign::POS, -135, 0xbb891e9c'ca5be12e'b860504b'aa6f984d_u128},
        {Sign::POS, -135, 0xbd8c12f3'acaad68b'29178d6f'f5712b96_u128},
        {Sign::POS, -135, 0xbf8f0f62'63b53102'7236fa47'ba19a198_u128},
        {Sign::POS, -135, 0xc19213e9'309b46f2'4f34d64c'afcc50e3_u128},
        {Sign::POS, -135, 0xc3952088'548080e4'120cc62e'b0a8db3e_u128},
        {Sign::POS, -135, 0xc5983540'108b59be'11aa5084'779060e3_u128},
        {Sign::POS, -135, 0xc79b5210'a5e55ef5'1c35fd62'36c8dcf1_u128},
        {Sign::POS, -135, 0xc99e76fa'55bb30bd'ed4576a7'e4b878fe_u128},
        {Sign::POS, -135, 0xcb20d7fa'3a336081'6caf4bb8'fd2c1131_u128},
        {Sign::POS, -135, 0xcd240b10'753e78de'3f24a6cb'b09c654f_u128},
        {Sign::POS, -135, 0xcf274640'7e0ff09f'78bc003b'b81e40f3_u128},
        {Sign::POS, -135, 0xd12a898a'95dff002'56647301'edfd8e8b_u128},
        {Sign::POS, -135, 0xd32dd4ee'fde9b2ef'28fe1c4d'04ca4ed9_u128},
        {Sign::POS, -135, 0xd531286d'f76b892a'e1ea9ea6'cbf57379_u128},
        {Sign::POS, -135, 0xd7348407'c3a6d688'a3832028'141a5cc2_u128},
        {Sign::POS, -135, 0xd937e7bc'a3e0131b'557421dd'379d3ead_u128},
        {Sign::POS, -135, 0xdb3b538c'd95ecb67'3cff8e87'a99bcaf0_u128},
        {Sign::POS, -135, 0xdd3ec778'a56da093'99255ef3'4bd0801f_u128},
        {Sign::POS, -135, 0xdf424380'495a489c'42b33220'abfa15cd_u128},
        {Sign::POS, -135, 0xe145c7a4'06758e83'503b378f'aa97dbc0_u128},
        {Sign::POS, -135, 0xe34953e4'1e135282'bdf2ca00'6f59b544_u128},
        {Sign::POS, -135, 0xe54ce840'd18a8a3e'1979190a'f37ed16f_u128},
        {Sign::POS, -135, 0xe75084ba'623540f4'31863ff7'cf898c9c_u128},
        {Sign::POS, -135, 0xe9542951'117097b0'c983284f'60293647_u128},
        {Sign::POS, -135, 0xeb57d605'209cc57e'510a969e'be03f804_u128},
        {Sign::POS, -135, 0xed5b8ad6'd11d1797'9f53bffc'6d23fe30_u128},
        {Sign::POS, -135, 0xef5f47c6'6457f199'b286c6e1'13337886_u128},
        {Sign::POS, -135, 0xf0e21acd'd6e7d412'b6ed8085'2ae6fd63_u128},
        {Sign::POS, -135, 0xf2e5e5f2'5450c5a2'df437fb0'f616082d_u128},
        {Sign::POS, -135, 0xf4e9b935'685dbe0b'f237cff1'acb306b3_u128},
        {Sign::POS, -135, 0xf6ed9497'5480b696'52dbfafb'4121a092_u128},
        {Sign::POS, -135, 0xf8f17818'5a2ebfd9'0d816482'49cece4c_u128},
        {Sign::POS, -135, 0xfaf563b8'bae001eb'ad95e6b0'b96903d3_u128},
        {Sign::POS, -135, 0xfcf95778'b80fbc98'176cd568'87ac7fe9_u128},
        {Sign::POS, -135, 0xfefd5358'933c478c'65f4c739'7f1f478d_u128},
    },
    // -log(r) for the third step, generated by SageMath with:
    //
    // for i in range(-80, 81):
    //   r = 2^-21 * round( 2^21 / (1 + i*2^(-21)) );
    //   s, m, e = RealField(128)(r).log().sign_mantissa_exponent();
    //   print("{Sign::POS," if (s == -1) else "{Sign::NEG,", e, ",
    //         format_hex(m), "},");
    /* .step_3 = */
    {
        {Sign::NEG, -142, 0x9fff3801'4d52e45a'374b2940'76d669c3_u128},
        {Sign::NEG, -142, 0x9dff3cf9'40fad85a'7f6f05dc'dbeb776e_u128},
        {Sign::NEG, -142, 0x9bff41e1'34f1cb36'3d55e21d'41bbadf9_u128},
        {Sign::NEG, -142, 0x99ff46b9'2936bcf4'ccdba2d5'4aadbc5c_u128},
        {Sign::NEG, -142, 0x97ff4b81'1dc8ad9d'71dd16d3'073f79b2_u128},
        {Sign::NEG, -142, 0x95ff5039'12a69d37'5837f3df'1a58dd48_u128},
        {Sign::NEG, -142, 0x93ff54e1'07cf8bc9'93cad3bc'dd26fd6d_u128},
        {Sign::NEG, -142, 0x91ff5978'fd42795b'2075312a'827f14fa_u128},
        {Sign::NEG, -142, 0x8fff5e00'f2fe65f2'e21764e1'39c98f60_u128},
        {Sign::NEG, -142, 0x8dff6278'e9025197'a492a295'51751b4c_u128},
        {Sign::NEG, -142, 0x8bff66e0'df4d3c50'1bc8f5f6'58f1c3a2_u128},
        {Sign::NEG, -142, 0x89ff6b38'd5de2622'e39d3faf'42340ed7_u128},
        {Sign::NEG, -142, 0x87ff6f80'ccb40f16'7ff33266'82c02485_u128},
        {Sign::NEG, -142, 0x85ff73b8'c3cdf731'5caf4fbe'343cf928_u128},
        {Sign::NEG, -142, 0x83ff77e0'bb2ade79'cdb6e554'348f7fe8_u128},
        {Sign::NEG, -142, 0x81ff7bf8'b2c9c4f6'0ef009c2'457de25d_u128},
        {Sign::NEG, -143, 0xffff0001'55535558'8883333c'57b57c74_u128},
        {Sign::NEG, -143, 0xfbff07f1'45931f44'f32668f3'9c70d183_u128},
        {Sign::NEG, -143, 0xf7ff0fc1'3650e7bd'459a73c6'a6486fe3_u128},
        {Sign::NEG, -143, 0xf3ff1771'278aaecd'37b18cca'7dd3a29f_u128},
        {Sign::NEG, -143, 0xefff1f01'193e7480'513f610d'21bcfc78_u128},
        {Sign::NEG, -143, 0xebff2671'0b6a38e1'ea190b95'c0690b7b_u128},
        {Sign::NEG, -143, 0xe7ff2dc0'fe0bfbfd'2a150f64'f0ad1743_u128},
        {Sign::NEG, -143, 0xe3ff34f0'f121bddd'090b5174'e995e9d1_u128},
        {Sign::NEG, -143, 0xdfff3c00'e4a97e8c'4ed512b9'b93ea2bf_u128},
        {Sign::NEG, -143, 0xdbff42f0'd8a13e15'934cea21'7ab794a2_u128},
        {Sign::NEG, -143, 0xd7ff49c0'cd06fc83'3e4ebe94'8afd2c76_u128},
        {Sign::NEG, -143, 0xd3ff5070'c1d8b9df'87b7c0f5'bcfee2e1_u128},
        {Sign::NEG, -143, 0xcfff5700'b7147634'77666622'8cb6371b_u128},
        {Sign::NEG, -143, 0xcbff5d70'acb8318b'e53a60f3'514db358_u128},
        {Sign::NEG, -143, 0xc7ff63c0'a2c1ebef'79149c3b'6e57fa86_u128},
        {Sign::NEG, -143, 0xc3ff69f0'992fa568'aad734c9'8416df2a_u128},
        {Sign::NEG, -143, 0xbfff7000'8fff5e00'c2657367'9ed28334_u128},
        {Sign::NEG, -143, 0xbbff75f0'872f15c0'd7a3c6db'6540809f_u128},
        {Sign::NEG, -143, 0xb7ff7bc0'7ebcccb1'd277bde6'45fb1aad_u128},
        {Sign::NEG, -143, 0xb3ff8170'76a682dc'6ac80145'a4087793_u128},
        {Sign::NEG, -143, 0xafff8700'6eea3849'287c4db3'0271e265_u128},
        {Sign::NEG, -143, 0xabff8c70'6785ed00'637d6de4'2eeb151e_u128},
        {Sign::NEG, -143, 0xa7ff91c0'6077a10a'43b5348b'6b898a8c_u128},
        {Sign::NEG, -143, 0xa3ff96f0'59bd546e'c10e7657'978bd7f6_u128},
        {Sign::NEG, -143, 0x9fff9c00'53550735'a37503f4'57310e59_u128},
        {Sign::NEG, -143, 0x9bffa0f0'4d3cb966'82d5a40a'3aa022ff_u128},
        {Sign::NEG, -143, 0x97ffa5c0'47726b08'c71e0d3e'e3df5f4d_u128},
        {Sign::NEG, -143, 0x93ffaa70'41f41c23'a83ce035'2bdbd79b_u128},
        {Sign::NEG, -143, 0x8fffaf00'3cbfccbe'2e21a18d'4680e8e4_u128},
        {Sign::NEG, -143, 0x8bffb370'37d37cdf'30bcb3e4'e5dfbd28_u128},
        {Sign::NEG, -143, 0x87ffb7c0'332d2c8d'57ff51d7'5c66d64a_u128},
        {Sign::NEG, -143, 0x83ffbbf0'2ecadbcf'1bdb87fd'be299f43_u128},
        {Sign::NEG, -144, 0xffff8000'55551555'88885dde'02700703_u128},
        {Sign::NEG, -144, 0xf7ff87e0'4d94724c'd259ca80'3a0c1870_u128},
        {Sign::NEG, -144, 0xefff8f80'464fce8f'e5141308'51c7070a_u128},
        {Sign::NEG, -144, 0xe7ff96e0'3f832a2a'30a16898'f3073a64_u128},
        {Sign::NEG, -144, 0xdfff9e00'392a8526'c4ed6451'7b2949ce_u128},
        {Sign::NEG, -144, 0xd7ffa4e0'3341df90'51e4fb4e'32cf6350_u128},
        {Sign::NEG, -144, 0xcfffab80'2dc53971'277672a8'8350bcce_u128},
        {Sign::NEG, -144, 0xc7ffb1e0'28b092d3'35915377'2a490f06_u128},
        {Sign::NEG, -144, 0xbfffb800'23ffebc0'0c265ece'6b481a0e_u128},
        {Sign::NEG, -144, 0xb7ffbde0'1faf4440'db2781c0'3fa132f6_u128},
        {Sign::NEG, -144, 0xafffc380'1bba9c5e'7287c95c'845ada33_u128},
        {Sign::NEG, -144, 0xa7ffc8e0'181df421'423b56b1'263e5a77_u128},
        {Sign::NEG, -144, 0x9fffce00'14d54b91'5a3752ca'4c076fa3_u128},
        {Sign::NEG, -144, 0x97ffd2e0'11dca2b6'6a71e2b2'7eb3f573_u128},
        {Sign::NEG, -144, 0x8fffd780'0f2ff997'c2e21b72'cff39d8f_u128},
        {Sign::NEG, -144, 0x87ffdbe0'0ccb503c'537ff612'feb7ac9e_u128},
        {Sign::NEG, -145, 0xffffc000'15554d55'58888733'33c57c18_u128},
        {Sign::NEG, -145, 0xefffc7c0'1193f9d1'fa514218'42311c42_u128},
        {Sign::NEG, -145, 0xdfffcf00'0e4aa5fa'2c4ed6de'475b942c_u128},
        {Sign::NEG, -145, 0xcfffd5c0'0b7151d8'ce77678c'bb6fcb88_u128},
        {Sign::NEG, -145, 0xbfffdc00'08fffd78'00c26629'a679ed3b_u128},
        {Sign::NEG, -145, 0xafffe1c0'06eea8e1'23287cb9'd3072728_u128},
        {Sign::NEG, -145, 0x9fffe700'0535541c'd5a37540'fd057315_u128},
        {Sign::NEG, -145, 0x8fffebc0'03cbff32'f82e21c1'fce36810_u128},
        {Sign::NEG, -146, 0xffffe000'05555455'5588887d'dde02702_u128},
        {Sign::NEG, -146, 0xdfffe780'0392aa14'9ac4ed72'adf5b295_u128},
        {Sign::NEG, -146, 0xbfffee00'023fffaf'000c2664'8066b482_u128},
        {Sign::NEG, -146, 0x9ffff380'014d552e'455a3754'b292c077_u128},
        {Sign::NEG, -147, 0xfffff000'01555535'55588888'33333c58_u128},
        {Sign::NEG, -147, 0xbffff700'008ffff5'e000c266'5736679f_u128},
        {Sign::NEG, -148, 0xfffff800'00555551'55558888'85ddde02_u128},
        {Sign::NEG, -149, 0xfffffc00'00155554'd5555888'88733334_u128},
        {Sign::POS, 0, 0_u128},
        {Sign::POS, -148, 0x80000200'000aaaaa'eaaaac44'444eeeef_u128},
        {Sign::POS, -147, 0x80000400'002aaaac'aaaac444'459999ac_u128},
        {Sign::POS, -147, 0xc0000900'0090000a'2000c266'7596679f_u128},
        {Sign::POS, -146, 0x80000800'00aaaaba'aaac4444'6eeef381_u128},
        {Sign::POS, -146, 0xa0000c80'014d557c'655a3755'f81815cc_u128},
        {Sign::POS, -146, 0xc0001200'02400051'000c2668'4c66b482_u128},
        {Sign::POS, -146, 0xe0001880'0392ab40'bac4ed7c'40fb07eb_u128},
        {Sign::POS, -145, 0x80001000'02aaab2a'aac44449'999abe2c_u128},
        {Sign::POS, -145, 0x90001440'03cc00cd'082e21d7'9cbb6812_u128},
        {Sign::POS, -145, 0xa0001900'0535568d'd5a37569'adb01dc3_u128},
        {Sign::POS, -145, 0xb0001e40'06eeac74'33287d01'e8c9d1d9_u128},
        {Sign::POS, -145, 0xc0002400'09000288'00c266a3'2679ed48_u128},
        {Sign::POS, -145, 0xd0002a40'0b7158d1'de776851'22b2764b_u128},
        {Sign::POS, -145, 0xe0003100'0e4aaf5b'2c4ed810'a8063f03_u128},
        {Sign::POS, -145, 0xf0003840'1194062e'0a5143e7'be891c8f_u128},
        {Sign::POS, -144, 0x80002000'0aaaaeaa'ac4444ee'ef3813a1_u128},
        {Sign::POS, -144, 0x88002420'0ccb5a6e'5b7ff7fe'1339025b_u128},
        {Sign::POS, -144, 0x90002880'0f300668'42e21e26'caf39e33_u128},
        {Sign::POS, -144, 0x98002d20'11dcb29e'f271e66f'a5554bc6_u128},
        {Sign::POS, -144, 0xa0003200'14d55f19'5a3757e0'615cc676_u128},
        {Sign::POS, -144, 0xa8003720'181e0bde'ca3b5d82'10ca5cab_u128},
        {Sign::POS, -144, 0xb0003c80'1bbab8f6'f287d25f'3cb032bb_u128},
        {Sign::POS, -144, 0xb8004220'1faf6669'e3278d84'0be28cdb_u128},
        {Sign::POS, -144, 0xc0004800'24001440'0c266dfe'6b482076_u128},
        {Sign::POS, -144, 0xc8004e20'28b0c282'3d9166de'380a6d3d_u128},
        {Sign::POS, -144, 0xd0005480'2dc57139'a7768b35'6ba61e4b_u128},
        {Sign::POS, -144, 0xd8005b20'3342206f'd9e51a18'49db73c1_u128},
        {Sign::POS, -144, 0xe0006200'392ad02e'c4ed8a9d'907eb521_u128},
        {Sign::POS, -144, 0xe8006920'3f838080'b8a197de'a928acd7_u128},
        {Sign::POS, -144, 0xf0007080'46503170'65144cf7'dcc72d3b_u128},
        {Sign::POS, -144, 0xf8007820'4d94e308'da5a1108'890d9f6a_u128},
        {Sign::POS, -143, 0x80004000'2aaacaaa'c4445999'abe2ce2c_u128},
        {Sign::POS, -143, 0x84004410'2ecb2431'1fdbbb4f'3bffc832_u128},
        {Sign::POS, -143, 0x88004840'332d7e1d'97ff8f39'ec91b4ee_u128},
        {Sign::POS, -143, 0x8c004c90'37d3d876'74bcfcf0'b3f0a95d_u128},
        {Sign::POS, -143, 0x90005100'3cc03342'2e21f80c'a6813aff_u128},
        {Sign::POS, -143, 0x94005590'41f48e87'6c3d4629'170ce87f_u128},
        {Sign::POS, -143, 0x98005a40'4772ea4d'071e84e3'b80a8881_u128},
        {Sign::POS, -143, 0x9c005f10'4d3d469a'06d62fdc'bdd6bec3_u128},
        {Sign::POS, -143, 0xa0006400'5355a375'a375a6b7'01dc77c0_u128},
        {Sign::POS, -143, 0xa4006910'59be00e7'450f3318'26ad6b05_u128},
        {Sign::POS, -143, 0xa8006e40'60785ef6'83b60ea8'bd0aa459_u128},
        {Sign::POS, -143, 0xac007390'6786bdab'277e6914'69dd13f5_u128},
        {Sign::POS, -143, 0xb0007900'6eeb1d0d'287d6e0a'0d1e25eb_u128},
        {Sign::POS, -143, 0xb4007e90'76a77d24'aec94b3b'e9b060f5_u128},
        {Sign::POS, -143, 0xb8008440'7ebdddfa'1279365f'ce280cce_u128},
        {Sign::POS, -143, 0xbc008a10'87303f95'dba5732f'3e83e04a_u128},
        {Sign::POS, -143, 0xc0009000'9000a200'c2675967'9ed5b754_u128},
        {Sign::POS, -143, 0xc4009610'99310543'aed95aca'5edb5109_u128},
        {Sign::POS, -143, 0xc8009c40'a2c36967'b917091d'2687160f_u128},
        {Sign::POS, -143, 0xcc00a290'acb9ce76'293d1c2a'0378e75d_u128},
        {Sign::POS, -143, 0xd000a900'b7163478'776977bf'9766f5a7_u128},
        {Sign::POS, -143, 0xd400af90'c1da9b78'4bbb31b1'4776a18b_u128},
        {Sign::POS, -143, 0xd800b640'cd09037f'7e5297d7'6c8564ba_u128},
        {Sign::POS, -143, 0xdc00bd10'd8a36c98'1751360f'8461c447_u128},
        {Sign::POS, -143, 0xe000c400'e4abd6cc'4ed9dc3c'63f44c41_u128},
        {Sign::POS, -143, 0xe400cb10'f1244226'8d10a446'6a5894d5_u128},
        {Sign::POS, -143, 0xe800d240'fe0eaeb1'6a1af81b'b4e6510e_u128},
        {Sign::POS, -143, 0xec00d991'0b6d1c77'ae1f97b0'542a677a_u128},
        {Sign::POS, -143, 0xf000e101'19418b84'51469efe'81d014cc_u128},
        {Sign::POS, -143, 0xf400e891'278dfbe2'7bb98c06'd77a18b4_u128},
        {Sign::POS, -143, 0xf800f041'36546d9d'85a344d0'868bed17_u128},
        {Sign::POS, -143, 0xfc00f811'4596e0c0'f7301d69'90e307cc_u128},
        {Sign::POS, -142, 0x80008000'aaabaaac'4446eef3'8140138f_u128},
        {Sign::POS, -142, 0x82008408'b2cbe5b8'10f5e432'96105497_u128},
        {Sign::POS, -142, 0x84008820'bb2d2189'edbd4f83'ef63f730_u128},
        {Sign::POS, -142, 0x86008c48'c3d05e27'feb654fd'541c638e_u128},
        {Sign::POS, -142, 0x88009080'ccb69b98'7ffadeb8'882f7674_u128},
        {Sign::POS, -142, 0x8a0094c8'd5e0d9e1'c5a59fd3'6bd44397_u128},
        {Sign::POS, -142, 0x8c009920'df50190a'3bd21770'1b27dddb_u128},
        {Sign::POS, -142, 0x8e009d88'e9055918'669c93b5'0e4a2595_u128},
        {Sign::POS, -142, 0x9000a200'f3019a12'e22234cd'39f29cd4_u128},
        {Sign::POS, -142, 0x9200a688'fd45dc00'6280efe8'307d41d9_u128},
        {Sign::POS, -142, 0x9400ab21'07d31ee7'b3d7923a'436f6fc4_u128},
        {Sign::POS, -142, 0x9600afc9'12aa62cf'ba45c3fc'a574c5a0_u128},
        {Sign::POS, -142, 0x9800b481'1dcca7bf'71ec0b6d'8cd413d1_u128},
        {Sign::POS, -142, 0x9a00b949'293aedbd'eeebcfd0'565c5006_u128},
        {Sign::POS, -142, 0x9c00be21'34f634d2'5d675c6d'a8c98fc3_u128},
        {Sign::POS, -142, 0x9e00c309'40ff7d04'0181e393'98a2099a_u128},
        {Sign::POS, -142, 0xa000c801'4d57c65a'375f8195'cc8b1d29_u128},

    },
    // -log(r) for the fourth step, generated by SageMath with:
    //
    // for i in range(-65, 65):
    //   r = 2^-28 * round( 2^28 / (1 + i*2^(-28)) );
    //   s, m, e = RealField(128)(r).log().sign_mantissa_exponent();
    //   print("{Sign::POS," if (s == -1) else "{Sign::NEG,", e, ",
    //         format_hex(m), "},");
    /* .step_4 = */
    {
        {Sign::NEG, -149, 0x81fffef7'f002cb2b'4cd24d68'ff2f11ae_u128},
        {Sign::NEG, -150, 0xfffffe00'00055555'45555588'8887ddde_u128},
        {Sign::NEG, -150, 0xfbfffe0f'e0051653'f0fa101f'52b3971f_u128},
        {Sign::NEG, -150, 0xf7fffe1f'8004d94a'9c9329d6'59ed3734_u128},
        {Sign::NEG, -150, 0xf3fffe2e'e0049e31'4821006d'9b58462e_u128},
        {Sign::NEG, -150, 0xeffffe3e'000464ff'f3a3f025'142f8c21_u128},
        {Sign::NEG, -150, 0xebfffe4c'e0042dae'9f1c53bc'c1c4b11c_u128},
        {Sign::NEG, -150, 0xe7fffe5b'8003f835'4a8a8474'a17fdd30_u128},
        {Sign::NEG, -150, 0xe3fffe69'e003c48b'f5eeda0c'b0df586d_u128},
        {Sign::NEG, -150, 0xdffffe78'000392aa'a149aac4'ed772adf_u128},
        {Sign::NEG, -150, 0xdbfffe85'e0036289'4c9b4b5d'54f0bc96_u128},
        {Sign::NEG, -150, 0xd7fffe93'8003341f'f7e40f15'e50a759f_u128},
        {Sign::NEG, -150, 0xd3fffea0'e0030766'a32447ae'9b975e05_u128},
        {Sign::NEG, -150, 0xcffffeae'0002dc55'4e5c4567'767ebdd5_u128},
        {Sign::NEG, -150, 0xcbfffeba'e002b2e3'f98c5700'73bbbd19_u128},
        {Sign::NEG, -150, 0xc7fffec7'80028b0a'a4b4c9b9'915d03dd_u128},
        {Sign::NEG, -150, 0xc3fffed3'e00264c1'4fd5e952'cd845a28_u128},
        {Sign::NEG, -150, 0xbffffee0'00023fff'faf0000c'26664806_u128},
        {Sign::NEG, -150, 0xbbfffeeb'e0021cbe'a60356a5'9a49b57f_u128},
        {Sign::NEG, -150, 0xb7fffef7'8001faf5'5110345f'27878a9b_u128},
        {Sign::NEG, -150, 0xb3ffff02'e001da9b'fc16def8'cc8a4f61_u128},
        {Sign::NEG, -150, 0xafffff0e'0001bbaa'a7179ab2'87cdcbd8_u128},
        {Sign::NEG, -150, 0xabffff18'e0019e19'5212aa4c'57dea809_u128},
        {Sign::NEG, -150, 0xa7ffff23'800181df'fd084f06'3b5a0bf8_u128},
        {Sign::NEG, -150, 0xa3ffff2d'e00166f6'a7f8c8a0'30ed3fab_u128},
        {Sign::NEG, -150, 0x9fffff38'00014d55'52e4555a'37554b29_u128},
        {Sign::NEG, -150, 0x9bffff41'e00134f3'fdcb31f4'4d5e9676_u128},
        {Sign::NEG, -150, 0x97ffff4b'80011dca'a8ad99ae'71e48997_u128},
        {Sign::NEG, -150, 0x93ffff54'e00107d1'538bc648'a3d12c90_u128},
        {Sign::NEG, -150, 0x8fffff5e'0000f2ff'fe65f002'e21cc765_u128},
        {Sign::NEG, -150, 0x8bffff66'e000df4e'a93c4d9d'2bcd821a_u128},
        {Sign::NEG, -150, 0x87ffff6f'8000ccb5'540f1457'7ff704b2_u128},
        {Sign::NEG, -150, 0x83ffff77'e000bb2b'fede77f1'ddba1731_u128},
        {Sign::NEG, -151, 0xffffff00'00015555'53555558'88888333_u128},
        {Sign::NEG, -151, 0xf7ffff0f'c0013652'a8e7ba8d'659ed7dc_u128},
        {Sign::NEG, -151, 0xefffff1f'0001193f'fe747e02'5142fc61_u128},
        {Sign::NEG, -151, 0xe7ffff2d'c000fe0d'53fbfb37'4a1800c7_u128},
        {Sign::NEG, -151, 0xdfffff3c'0000e4aa'a97e8aac'4ed77513_u128},
        {Sign::NEG, -151, 0xd7ffff49'c000cd07'fefc81e1'5e50a947_u128},
        {Sign::NEG, -151, 0xcfffff57'0000b715'54763356'7767ed66_u128},
        {Sign::NEG, -151, 0xc7ffff63'c000a2c2'a9ebee8b'9915d174_u128},
        {Sign::NEG, -151, 0xbfffff70'00008fff'ff5e0000'c2666573_u128},
        {Sign::NEG, -151, 0xb7ffff7b'c0007ebd'54ccb135'f2787966_u128},
        {Sign::NEG, -151, 0xafffff87'00006eea'aa3848ab'287cdd4e_u128},
        {Sign::NEG, -151, 0xa7ffff91'c0006077'ffa109e0'63b5a12d_u128},
        {Sign::NEG, -151, 0x9fffff9c'00005355'55073555'a3755504_u128},
        {Sign::NEG, -151, 0x97ffffa5'c0004772'aa6b088a'e71e48d5_u128},
        {Sign::NEG, -151, 0x8fffffaf'00003cbf'ffccbe00'2e21cca2_u128},
        {Sign::NEG, -151, 0x87ffffb7'c000332d'552c8d35'77ff706a_u128},
        {Sign::NEG, -152, 0xffffff80'00005555'55155555'8888885e_u128},
        {Sign::NEG, -152, 0xefffff8f'8000464f'ffce8fc0'25142fe3_u128},
        {Sign::NEG, -152, 0xdfffff9e'0000392a'aa8526aa'c4ed7764_u128},
        {Sign::NEG, -152, 0xcfffffab'80002dc5'55397115'67767ee3_u128},
        {Sign::NEG, -152, 0xbfffffb8'000023ff'ffebc000'0c26665f_u128},
        {Sign::NEG, -152, 0xafffffc3'80001bba'aa9c5e6a'b287cdd9_u128},
        {Sign::NEG, -152, 0x9fffffce'000014d5'554b9155'5a375553_u128},
        {Sign::NEG, -152, 0x8fffffd7'80000f2f'fff997c0'02e21ccb_u128},
        {Sign::NEG, -153, 0xffffffc0'00001555'554d5555'58888887_u128},
        {Sign::NEG, -153, 0xdfffffcf'00000e4a'aaa5fa2a'ac4ed777_u128},
        {Sign::NEG, -153, 0xbfffffdc'000008ff'fffd7800'00c26666_u128},
        {Sign::NEG, -153, 0x9fffffe7'00000535'55541cd5'55a37555_u128},
        {Sign::NEG, -154, 0xffffffe0'00000555'55545555'55888888_u128},
        {Sign::NEG, -154, 0xbfffffee'0000023f'ffffaf00'000c2666_u128},
        {Sign::NEG, -155, 0xfffffff0'00000155'55553555'55588889_u128},
        {Sign::NEG, -156, 0xfffffff8'00000055'55555155'55558889_u128},
        {Sign::POS, 0, 0_u128},
        {Sign::POS, -155, 0x80000004'0000002a'aaaaacaa'aaaac444_u128},
        {Sign::POS, -154, 0x80000008'000000aa'aaaabaaa'aaac4444_u128},
        {Sign::POS, -154, 0xc0000012'00000240'00005100'000c2666_u128},
        {Sign::POS, -153, 0x80000010'000002aa'aaab2aaa'aac44444_u128},
        {Sign::POS, -153, 0xa0000019'00000535'55568dd5'55a37555_u128},
        {Sign::POS, -153, 0xc0000024'00000900'00028800'00c26667_u128},
        {Sign::POS, -153, 0xe0000031'00000e4a'aaaf5b2a'ac4ed778_u128},
        {Sign::POS, -152, 0x80000020'00000aaa'aaaeaaaa'ac444445_u128},
        {Sign::POS, -152, 0x90000028'80000f30'00066840'02e21cce_u128},
        {Sign::POS, -152, 0xa0000032'000014d5'555f1955'5a375558_u128},
        {Sign::POS, -152, 0xb000003c'80001bba'aab8f6ea'b287cde2_u128},
        {Sign::POS, -152, 0xc0000048'00002400'00144000'0c26666e_u128},
        {Sign::POS, -152, 0xd0000054'80002dc5'55713995'67767efb_u128},
        {Sign::POS, -152, 0xe0000062'0000392a'aad02eaa'c4ed778b_u128},
        {Sign::POS, -152, 0xf0000070'80004650'00317040'2514301d_u128},
        {Sign::POS, -151, 0x80000040'00002aaa'aacaaaaa'c444445a_u128},
        {Sign::POS, -151, 0x88000048'4000332d'557e1d75'77ff70a7_u128},
        {Sign::POS, -151, 0x90000051'00003cc0'00334200'2e21ccf8_u128},
        {Sign::POS, -151, 0x9800005a'40004772'aaea4cca'e71e494d_u128},
        {Sign::POS, -151, 0xa0000064'00005355'55a37555'a37555a7_u128},
        {Sign::POS, -151, 0xa800006e'40006078'005ef620'63b5a207_u128},
        {Sign::POS, -151, 0xb0000079'00006eea'ab1d0cab'287cde6e_u128},
        {Sign::POS, -151, 0xb8000084'40007ebd'55ddf975'f2787ade_u128},
        {Sign::POS, -151, 0xc0000090'00009000'00a20000'c2666759_u128},
        {Sign::POS, -151, 0xc800009c'4000a2c2'ab6966cb'9915d3e1_u128},
        {Sign::POS, -151, 0xd00000a9'0000b715'56347756'7767f078_u128},
        {Sign::POS, -151, 0xd80000b6'4000cd08'01037e21'5e50ad20_u128},
        {Sign::POS, -151, 0xe00000c4'0000e4aa'abd6caac'4ed779dc_u128},
        {Sign::POS, -151, 0xe80000d2'4000fe0d'56aeaf77'4a1806b0_u128},
        {Sign::POS, -151, 0xf00000e1'00011940'018b8202'5143039f_u128},
        {Sign::POS, -151, 0xf80000f0'40013652'ac6d9acd'659ee0ad_u128},
        {Sign::POS, -150, 0x80000080'0000aaaa'abaaaaac'444446ef_u128},
        {Sign::POS, -150, 0x84000088'2000bb2c'01218811'ddba1d9b_u128},
        {Sign::POS, -150, 0x88000090'8000ccb5'569b9657'7ff70c5f_u128},
        {Sign::POS, -150, 0x8c000099'2000df4e'ac1907bd'2bcd8b3b_u128},
        {Sign::POS, -150, 0x900000a2'0000f300'019a1002'e21cd235_u128},
        {Sign::POS, -150, 0x940000ab'200107d1'571ee468'a3d1394e_u128},
        {Sign::POS, -150, 0x980000b4'80011dca'aca7bbae'71e4988b_u128},
        {Sign::POS, -150, 0x9c0000be'200134f4'0234ce14'4d5ea7f0_u128},
        {Sign::POS, -150, 0xa00000c8'00014d55'57c6555a'37555f82_u128},
        {Sign::POS, -150, 0xa40000d2'200166f6'ad5c8cc0'30ed5744_u128},
        {Sign::POS, -150, 0xa80000dc'800181e0'02f7b106'3b5a273b_u128},
        {Sign::POS, -150, 0xac0000e7'20019e19'5898006c'57dec76f_u128},
        {Sign::POS, -150, 0xb00000f2'0001bbaa'ae3dbab2'87cdefe3_u128},
        {Sign::POS, -150, 0xb40000fd'2001da9c'03e92118'cc8a789f_u128},
        {Sign::POS, -150, 0xb8000108'8001faf5'599a765f'2787b9aa_u128},
        {Sign::POS, -150, 0xbc000114'20021cbe'af51fec5'9a49eb0a_u128},
        {Sign::POS, -150, 0xc0000120'00024000'0510000c'266684c6_u128},
        {Sign::POS, -150, 0xc400012c'200264c1'5ad4c172'cd849ee9_u128},
        {Sign::POS, -150, 0xc8000138'80028b0a'b0a08bb9'915d5179_u128},
        {Sign::POS, -150, 0xcc000145'2002b2e4'0673a920'73bc1480_u128},
        {Sign::POS, -150, 0xd0000152'0002dc55'5c4e6567'767f2009_u128},
        {Sign::POS, -150, 0xd400015f'20030766'b2310dce'9b97cc1d_u128},
        {Sign::POS, -150, 0xd800016c'80033420'081bf115'e50af0c7_u128},
        {Sign::POS, -150, 0xdc00017a'20036289'5e0f5f7d'54f14614_u128},
        {Sign::POS, -150, 0xe0000188'000392aa'b40baac4'ed77c410_u128},
        {Sign::POS, -150, 0xe4000196'2003c48c'0a11262c'b0e002c7_u128},
        {Sign::POS, -150, 0xe80001a4'8003f835'60202674'a1809a47_u128},
        {Sign::POS, -150, 0xec0001b3'20042dae'b63901dc'c1c582a0_u128},
        {Sign::POS, -150, 0xf00001c2'00046500'0c5c1025'143073df_u128},
        {Sign::POS, -150, 0xf40001d1'20049e31'6289aa8d'9b594616_u128},
        {Sign::POS, -150, 0xf80001e0'8004d94a'b8c22bd6'59ee5155_u128},
        {Sign::POS, -150, 0xfc0001f0'20051654'0f05f03f'52b4cdae_u128},
        {Sign::POS, -149, 0x80000100'0002aaaa'b2aaaac4'4444999a_u128},

    }};
// > P = fpminimax((log(1 + x) - x)/x^2, 2, [|1, 128...|],
//                 [-0x1.0002143p-29 , 0x1p-29]);
// > P;
// > dirtyinfnorm(log(1 + x)/x - x*P, [-0x1.0002143p-29 , 0x1p-29]);
// 0x1.99a3...p-121
LIBC_INLINE_VAR constexpr DFloat128 BIG_COEFFS[3]{
    {Sign::NEG, -129, 0x80000000'0006a710'b59c58e5'554d581c_u128},
    {Sign::POS, -129, 0xaaaaaaaa'aaaaaabd'de05c7c9'4ae9cbae_u128},
    {Sign::NEG, -128, 0x80000000'00000000'00000000'00000000_u128},
};

#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS

// Reuse the output of the fast pass range reduction.
// -2^-8 <= m_x < 2^-7
#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
LIBC_INLINE double log_accurate(int e_x, int index, double m_x) {
  DFloat128 e_x_f128(static_cast<float>(e_x));
  DFloat128 sum = fputil::quick_mul(LOG_2, e_x_f128);
  sum = fputil::quick_add(sum, LOG_TABLE.step_1[index]);

  DFloat128 v_f128 = log_range_reduction(m_x, LOG_TABLE, sum);
  sum = fputil::quick_add(sum, v_f128);

  // Polynomial approximation
  DFloat128 p = fputil::quick_mul(v_f128, BIG_COEFFS[0]);
  p = fputil::quick_mul(v_f128, fputil::quick_add(p, BIG_COEFFS[1]));
  p = fputil::quick_mul(v_f128, fputil::quick_add(p, BIG_COEFFS[2]));
  p = fputil::quick_mul(v_f128, p);

  DFloat128 r = fputil::quick_add(sum, p);

  return static_cast<double>(r);
}
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS

} // namespace log_internal

LIBC_INLINE LIBC_CONSTEXPR double log(double x) {
  using namespace log_internal;
  using FPBits_t = typename fputil::FPBits<double>;

  FPBits_t xbits(x);
  uint64_t x_u = xbits.uintval();

  int x_e = -FPBits_t::EXP_BIAS;

  if (LIBC_UNLIKELY(xbits == FPBits_t::one())) {
    // log(1.0) = +0.0
    return 0.0;
  }

  if (LIBC_UNLIKELY(xbits.uintval() < FPBits_t::min_normal().uintval() ||
                    xbits.uintval() > FPBits_t::max_normal().uintval())) {
    if (xbits.is_inf_or_nan()) {
      if (xbits.is_signaling_nan()) {
        fputil::raise_except_if_required(FE_INVALID);
        return FPBits_t::quiet_nan().get_val();
      }
      if (xbits.is_neg() && !xbits.is_nan()) {
        fputil::set_errno_if_required(EDOM);
        fputil::raise_except_if_required(FE_INVALID);
        return FPBits_t::quiet_nan().get_val();
      }
      return x;
    }
    if (x == 0.0) {
      fputil::set_errno_if_required(ERANGE);
      fputil::raise_except_if_required(FE_DIVBYZERO);
      return FPBits_t::inf(Sign::NEG).get_val();
    }
    if (xbits.is_neg()) {
      fputil::set_errno_if_required(EDOM);
      fputil::raise_except_if_required(FE_INVALID);
      return FPBits_t::quiet_nan().get_val();
    }
    // Normalize denormal inputs.
    xbits = FPBits_t(x * 0x1.0p52);
    x_e -= 52;
    x_u = xbits.uintval();
  }

  // log(x) = log(2^x_e * x_m)
  //        = x_e * log(2) + log(x_m)

  // Range reduction for log(x_m):
  // For each x_m, we would like to find r such that:
  //   -2^-8 <= r * x_m - 1 < 2^-7
  int shifted = static_cast<int>(x_u >> 45);
  int index = shifted & 0x7F;
  double r = RD[index];

  // Add unbiased exponent. Add an extra 1 if the 8 leading fractional bits are
  // all 1's.
  x_e += static_cast<int>((x_u + (1ULL << 45)) >> 52);
  double e_x = static_cast<double>(x_e);

  // hi is exact
  double hi = fputil::multiply_add(e_x, LOG_2_HI, LOG_R_DD[index].hi);
  // lo errors ~ e_x * LSB(LOG_2_LO) + LSB(LOG_R[index].lo) + rounding err
  //           <= 2 * (e_x * LSB(LOG_2_LO) + LSB(LOG_R[index].lo))
  double lo = fputil::multiply_add(e_x, LOG_2_LO, LOG_R_DD[index].lo);

  // Set m = 1.mantissa.
  uint64_t x_m = (x_u & 0x000F'FFFF'FFFF'FFFFULL) | 0x3FF0'0000'0000'0000ULL;
  double m = FPBits_t(x_m).get_val();

  double u{}, u_sq{};
  fputil::DoubleDouble r1;

  // Perform exact range reduction
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  u = fputil::multiply_sub(r, m, 1.0); // exact
#else
  uint64_t c_m = x_m & 0x3FFF'E000'0000'0000ULL;
  double c = FPBits_t(c_m).get_val();
  u = fputil::multiply_add(r, m - c, CD[index]); // exact
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

  // Exact sum:
  //   r1.hi + r1.lo = e_x * log(2)_hi - log(r)_hi + u
  r1 = fputil::exact_add(hi, u);

  // Error of u_sq = ulp(u^2);
  u_sq = u * u;
  // Total error is bounded by ~ C * ulp(u^2).
  // Degree-7 minimax polynomial
  double p0 = fputil::multiply_add(u, LOG_COEFFS[1], LOG_COEFFS[0]);
  double p1 = fputil::multiply_add(u, LOG_COEFFS[3], LOG_COEFFS[2]);
  double p2 = fputil::multiply_add(u, LOG_COEFFS[5], LOG_COEFFS[4]);
  double p = fputil::polyeval(u_sq, lo + r1.lo, p0, p1, p2);

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  return r1.hi + p;
#else
  // Technicallly error of r1.lo is bounded by:
  //    hi*ulp(log(2)_lo) + C*ulp(u^2)
  // To simplify the error computation a bit, we replace |hi|*ulp(log(2)_lo)
  // with the upper bound: 2^11 * ulp(log(2)_lo) = 2^-85.
  // Total error is bounded by ~ C * ulp(u^2) + 2^-85.
  double err = fputil::multiply_add(u_sq, P_ERR, HI_ERR);

  // Lower bound from the result
  double left = r1.hi + (p - err);
  // Upper bound from the result
  double right = r1.hi + (p + err);

  // Ziv's test if fast pass is accurate enough.
  if (left == right)
    return left;

  return log_accurate(x_e, index, u);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_LOG_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::log;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_LOG_H

//===-- Shared sin function -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_SIN_H
#define LLVM_LIBC_SHARED_MATH_SIN_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for sin.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_SIN_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_SIN_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Helpers for exceptional, overflow, underflow, and small-argument rounding.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_EXCEPT_VALUE_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_EXCEPT_VALUE_UTILS_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Conversion between floating-point types.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_CAST_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_CAST_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation of algorithms analogous to <algorithm>.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_CPP_ALGORITHM_H
#define LLVM_LIBC_SRC___SUPPORT_CPP_ALGORITHM_H


namespace LIBC_NAMESPACE_DECL {
namespace cpp {

template <class T = void> struct plus {};
template <class T = void> struct multiplies {};
template <class T = void> struct bit_and {};
template <class T = void> struct bit_or {};
template <class T = void> struct bit_xor {};

template <class T>
LIBC_INLINE constexpr const T &max(const T &a LIBC_LIFETIMEBOUND,
                                   const T &b LIBC_LIFETIMEBOUND) {
  return (a < b) ? b : a;
}

template <class T>
LIBC_INLINE constexpr const T &min(const T &a LIBC_LIFETIMEBOUND,
                                   const T &b LIBC_LIFETIMEBOUND) {
  return (a < b) ? a : b;
}

template <class T>
LIBC_INLINE constexpr const T &clamp(const T &v LIBC_LIFETIMEBOUND,
                                     const T &lo LIBC_LIFETIMEBOUND,
                                     const T &hi LIBC_LIFETIMEBOUND) {
  return (v < lo) ? lo : (hi < v) ? hi : v;
}

template <class T, class Compare>
LIBC_INLINE constexpr const T &
clamp(const T &v LIBC_LIFETIMEBOUND, const T &lo LIBC_LIFETIMEBOUND,
      const T &hi LIBC_LIFETIMEBOUND, Compare comp) {
  return comp(v, lo) ? lo : comp(hi, v) ? hi : v;
}

template <class T> LIBC_INLINE constexpr T abs(T a) { return a < 0 ? -a : a; }

template <class InputIt, class UnaryPred>
LIBC_INLINE constexpr InputIt find_if_not(InputIt first LIBC_LIFETIMEBOUND,
                                          InputIt last LIBC_LIFETIMEBOUND,
                                          UnaryPred q) {
  for (; first != last; ++first)
    if (!q(*first))
      return first;

  return last;
}

template <class InputIt, class UnaryPred>
LIBC_INLINE constexpr bool all_of(InputIt first, InputIt last, UnaryPred p) {
  return find_if_not(first, last, p) == last;
}

template <typename It, typename T, typename Comp>
LIBC_INLINE constexpr It lower_bound(It first LIBC_LIFETIMEBOUND, It last,
                                     const T &value, Comp comp) {
  auto count = last - first;

  while (count > 0) {
    It it = first;
    auto step = count / 2;
    it += step;

    if (comp(*it, value)) {
      first = ++it;
      count -= step + 1;
    } else {
      count = step;
    }
  }
  return first;
}

} // namespace cpp
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_CPP_ALGORITHM_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

#if !defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                       \
    !defined(LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL)
namespace internal {

// Handle double-to-float conversion on [2^-127, 2^-126) for after-rounding
// tininess on before-rounding hardware. Kept non-inlined with volatile barriers
// so compilers do not if-convert the branch and speculatively execute
// static_cast<float>(x) (which would raise FE_UNDERFLOW when 24-bit rounding
// reaches 2^-126).
LIBC_COLD LIBC_NOINLINE LIBC_INLINE float
cast_double_to_float_after_rounding_boundary(double x) {
  volatile double vx = x;
  double x_scaled = vx * 0x1.0p+26;
  float res_scaled = static_cast<float>(x_scaled);
  // 0x1.0p-100f in float encoding (biased exponent 127 - 100 = 27).
  constexpr uint32_t SCALED_MIN_NORMAL_F = 0x0d80'0000U;
  if (FPBits<float>(res_scaled).abs().uintval() >= SCALED_MIN_NORMAL_F) {
    volatile float out = res_scaled * 0x1.0p-26f;
    return out;
  }
  volatile float out = static_cast<float>(vx);
  return out;
}

} // namespace internal
#endif // !LIBC_MATH_HAS_NO_EXCEPT && !LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL

// TODO: Add optimization for known good targets with fast
// float to float16 conversion:
// https://github.com/llvm/llvm-project/issues/133517
template <typename OutType, typename InType,
          bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING>
LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<OutType> &&
                                           cpp::is_floating_point_v<InType>,
                                       OutType>
cast(InType x) {
  // Casting to the same type is a no-op.
  if constexpr (cpp::is_same_v<InType, OutType>) {
    return x;
  } else if constexpr (cpp::is_same_v<OutType, bfloat16> ||
                       cpp::is_same_v<InType, bfloat16> ||
                       cpp::is_same_v<OutType, Float128> ||
                       cpp::is_same_v<InType, Float128> ||
                       cpp::is_same_v<OutType, Float80> ||
                       cpp::is_same_v<InType, Float80> ||
                       cpp::is_same_v<OutType, Float16> ||
                       cpp::is_same_v<InType, Float16>
#if defined(LIBC_TYPES_HAS_FLOAT16) && !defined(__LIBC_USE_FLOAT16_CONVERSION)
                       || cpp::is_same_v<OutType, float16> ||
                       cpp::is_same_v<InType, float16>
#endif // LIBC_TYPES_HAS_FLOAT16 && !__LIBC_USE_FLOAT16_CONVERSION
  ) {
    using InFPBits = FPBits<InType>;
    using InStorageType = typename InFPBits::StorageType;
    using OutFPBits = FPBits<OutType>;
    using OutStorageType = typename OutFPBits::StorageType;

    InFPBits x_bits(x);

    if (x_bits.is_nan()) {
      if (x_bits.is_signaling_nan()) {
        raise_except_if_required(FE_INVALID);
        return OutFPBits::quiet_nan().get_val();
      }

      OutStorageType out_mant = 0;
      if constexpr (InFPBits::FRACTION_LEN > OutFPBits::FRACTION_LEN) {
        InStorageType in_mant = x_bits.get_mantissa();
        in_mant >>= InFPBits::FRACTION_LEN - OutFPBits::FRACTION_LEN;
        out_mant = static_cast<OutStorageType>(in_mant);
      } else if constexpr (InFPBits::FRACTION_LEN < OutFPBits::FRACTION_LEN) {
        out_mant = static_cast<OutStorageType>(x_bits.get_mantissa());
        out_mant <<= OutFPBits::FRACTION_LEN - InFPBits::FRACTION_LEN;
      } else {
        out_mant = static_cast<OutStorageType>(x_bits.get_mantissa());
      }
      return OutFPBits::quiet_nan(x_bits.sign(), out_mant).get_val();
    }

    if (x_bits.is_inf())
      return OutFPBits::inf(x_bits.sign()).get_val();

    constexpr size_t MAX_FRACTION_LEN =
        cpp::max(OutFPBits::FRACTION_LEN, InFPBits::FRACTION_LEN);
    DyadicFloat<cpp::bit_ceil(MAX_FRACTION_LEN)> xd(x);
    return xd.template as<OutType, /*ShouldSignalExceptions=*/true,
                          UnderflowAfterRounding>();
#if !defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                       \
    !defined(LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL)
  } else if constexpr (cpp::is_same_v<OutType, float> &&
                       cpp::is_same_v<InType, double> &&
                       (UnderflowAfterRounding !=
                        TARGET_CPU_UNDERFLOW_AFTER_ROUNDING)) {
    if (cpp::is_constant_evaluated())
      return static_cast<float>(x);

    // Float min_normal = 2^-126 in double encoding (0x3810'0000'0000'0000).
    constexpr uint64_t FLOAT_MIN_NORMAL_D = 0x3810'0000'0000'0000ULL;
    uint64_t x_abs = FPBits<double>(x).abs().uintval();

    if constexpr (!UnderflowAfterRounding &&
                  TARGET_CPU_UNDERFLOW_AFTER_ROUNDING) {
      float res = static_cast<float>(x);
      if (LIBC_UNLIKELY(x_abs < FLOAT_MIN_NORMAL_D)) {
        if (static_cast<double>(res) != x)
          raise_underflow_except_if_required<float>();
      }
      return res;
    } else {
      // UnderflowAfterRounding && !TARGET_CPU_UNDERFLOW_AFTER_ROUNDING:
      // On [2^-127, 2^-126), check if 24-bit unbounded rounding reaches 2^-126.
      // 2^-127 in double encoding (0x3800'0000'0000'0000).
      constexpr uint64_t FLOAT_HALF_MIN_NORMAL_D = 0x3800'0000'0000'0000ULL;
      if (LIBC_UNLIKELY(x_abs >= FLOAT_HALF_MIN_NORMAL_D &&
                        x_abs < FLOAT_MIN_NORMAL_D)) {
        return internal::cast_double_to_float_after_rounding_boundary(x);
      }
      return static_cast<float>(x);
    }
#endif // !LIBC_MATH_HAS_NO_EXCEPT && !LIBC_FPUTIL_HAS_DUMMY_FENV_IMPL
  } else {
    return static_cast<OutType>(x);
  }
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_CAST_H


namespace LIBC_NAMESPACE_DECL {

namespace fputil {

// This file contains utility functions and classes to manage exceptional values
// when there are many of them.
//
// Example usage:
//
// Define list of exceptional inputs and outputs:
//   static constexpr int N = ...;  // Number of exceptional values.
//   static constexpr fputil::ExceptValues<StorageType, N> Excepts {
//     <list of input bits, output bits and offsets>
//   };
//
// Check for exceptional inputs:
//   if (auto r = Excepts.lookup(x_bits); LIBC_UNLIKELY(r.has_value()))
//     return r.value();

template <typename T, size_t N> struct ExceptValues {
  static_assert(cpp::is_floating_point_v<T>, "Must be a floating point type.");

  using StorageType = typename FPBits<T>::StorageType;

  struct Mapping {
    StorageType input;
    StorageType rnd_towardzero_result;
    StorageType rnd_upward_offset;
    StorageType rnd_downward_offset;
    StorageType rnd_tonearest_offset;
  };

  Mapping values[N];

  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT cpp::optional<T>
  lookup(StorageType x_bits) const {
    for (size_t i = 0; i < N; ++i) {
      if (LIBC_UNLIKELY(x_bits == values[i].input)) {
        StorageType out_bits = values[i].rnd_towardzero_result;
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
        out_bits += values[i].rnd_tonearest_offset;
#else
        switch (fputil::quick_get_round()) {
        case FE_UPWARD:
          out_bits += values[i].rnd_upward_offset;
          break;
        case FE_DOWNWARD:
          out_bits += values[i].rnd_downward_offset;
          break;
        case FE_TONEAREST:
          out_bits += values[i].rnd_tonearest_offset;
          break;
        }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
        return FPBits<T>(out_bits).get_val();
      }
    }
    return cpp::nullopt;
  }

  LIBC_INLINE LIBC_CONSTEXPR_DEFAULT cpp::optional<T>
  lookup_odd(StorageType x_abs, bool sign) const {
    for (size_t i = 0; i < N; ++i) {
      if (LIBC_UNLIKELY(x_abs == values[i].input)) {
        StorageType out_bits = values[i].rnd_towardzero_result;
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
        out_bits += values[i].rnd_tonearest_offset;
#else
        switch (fputil::quick_get_round()) {
        case FE_UPWARD:
          if (sign)
            out_bits += values[i].rnd_downward_offset;
          else
            out_bits += values[i].rnd_upward_offset;
          break;
        case FE_DOWNWARD:
          // Use conditionals instead of ternary operator to work around gcc's
          // -Wconversion false positive bug:
          // https://gcc.gnu.org/bugzilla/show_bug.cgi?id=101537
          if (sign)
            out_bits += values[i].rnd_upward_offset;
          else
            out_bits += values[i].rnd_downward_offset;
          break;
        case FE_TONEAREST:
          out_bits += values[i].rnd_tonearest_offset;
          break;
        }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
        T result = FPBits<T>(out_bits).get_val();
        if (sign)
          result = -result;

        return result;
      }
    }
    return cpp::nullopt;
  }
};

namespace internal {

template <typename T> LIBC_INLINE_VAR constexpr T MIN_NORMAL_FACTOR = T(0);

#if defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT)
template <>
LIBC_INLINE_VAR constexpr float MIN_NORMAL_FACTOR<float> = 0x1.0p-126f;
#endif // LIBC_TARGET_CPU_HAS_FPU_FLOAT

#if defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE)
template <>
LIBC_INLINE_VAR constexpr double MIN_NORMAL_FACTOR<double> = 0x1.0p-1022;
#endif // LIBC_TARGET_CPU_HAS_FPU_DOUBLE

template <typename T>
LIBC_INLINE_VAR const volatile T MIN_NORMAL_VAL = MIN_NORMAL_FACTOR<T>;

} // namespace internal

// Helper functions to set results for exceptional cases.
// Return value_rn rounded slightly downward (value_rn - eps with
// 0 < eps < ulp(value_rn) / 2), raising FE_INEXACT if required.
// Requires |value_rn| >= 2^(E_min + FRACTION_LEN + 2) so that
// min_normal < ulp(value_rn) / 2.
template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T round_result_slightly_down(T value_rn) {
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
  return value_rn;
#else
  if (cpp::is_constant_evaluated()) {
    return value_rn;
  } else if constexpr (internal::HAS_HW_FPU<T>) {
    // Reading min_normal through const volatile prevents constant folding and
    // branch speculation while computing directed rounding and raising
    // FE_INEXACT natively in hardware.
    return value_rn - internal::MIN_NORMAL_VAL<T>;
  } else {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    fputil::raise_except_if_required(FE_INEXACT);
    return value_rn;
#else
    volatile T tmp = value_rn;
    tmp -= FPBits<T>::min_normal().get_val();
    fputil::raise_except_if_required(FE_INEXACT);
    return tmp;
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  }
#endif // LIBC_MATH_HAS_NO_EXCEPT && LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Return value_rn rounded slightly upward (value_rn + eps with
// 0 < eps < ulp(value_rn) / 2), raising FE_INEXACT if required.
// Requires |value_rn| >= 2^(E_min + FRACTION_LEN + 2) so that
// min_normal < ulp(value_rn) / 2.
template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T round_result_slightly_up(T value_rn) {
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
  return value_rn;
#else
  if (cpp::is_constant_evaluated()) {
    return value_rn;
  } else if constexpr (internal::HAS_HW_FPU<T>) {
    return value_rn + internal::MIN_NORMAL_VAL<T>;
  } else {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    fputil::raise_except_if_required(FE_INEXACT);
    return value_rn;
#else
    volatile T tmp = value_rn;
    tmp += FPBits<T>::min_normal().get_val();
    fputil::raise_except_if_required(FE_INEXACT);
    return tmp;
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  }
#endif // LIBC_MATH_HAS_NO_EXCEPT && LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

#if defined(LIBC_TYPES_HAS_FLOAT16) && !defined(LIBC_TARGET_CPU_HAS_FLOAT16_CVT)
template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT float16
round_result_slightly_down(float16 value_rn) {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  fputil::raise_except_if_required(FE_INEXACT);
  return value_rn;
#else
  if (cpp::is_constant_evaluated()) {
    return value_rn;
  } else {
    volatile float tmp = value_rn;
    tmp -= FPBits<float16>::min_normal().get_val();
    fputil::raise_except_if_required(FE_INEXACT);
    return cast<float16>(tmp);
  }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT float16
round_result_slightly_up(float16 value_rn) {
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  fputil::raise_except_if_required(FE_INEXACT);
  return value_rn;
#else
  if (cpp::is_constant_evaluated()) {
    return value_rn;
  } else {
    volatile float tmp = value_rn;
    tmp += FPBits<float16>::min_normal().get_val();
    fputil::raise_except_if_required(FE_INEXACT);
    return cast<float16>(tmp);
  }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}
#endif // LIBC_TYPES_HAS_FLOAT16 && !LIBC_TARGET_CPU_HAS_FLOAT16_CVT

// Return value_rn rounded slightly toward zero (value_rn - copysign(eps,
// value_rn) with 0 < eps < ulp(value_rn) / 2), raising FE_INEXACT if required.
// Requires |value_rn| >= 2^(E_min + FRACTION_LEN + 2).
template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T
round_result_slightly_toward_zero(T value_rn) {
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
  return value_rn;
#else
  if (cpp::is_constant_evaluated()) {
    return value_rn;
  } else if constexpr (internal::HAS_HW_FPU<T>) {
    T sign_mask = fp_and(value_rn, FPBits<T>::zero(Sign::NEG).get_val());
    T min_normal = internal::MIN_NORMAL_VAL<T>;
    T step = fp_or(min_normal, sign_mask);
    return value_rn - step;
  } else {
    return FPBits<T>(value_rn).is_neg() ? round_result_slightly_up(value_rn)
                                        : round_result_slightly_down(value_rn);
  }
#endif // LIBC_MATH_HAS_NO_EXCEPT && LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Return value_rn rounded slightly away from zero (value_rn + copysign(eps,
// value_rn) with 0 < eps < ulp(value_rn) / 2), raising FE_INEXACT if required.
// Requires |value_rn| >= 2^(E_min + FRACTION_LEN + 2).
template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T
round_result_slightly_away_from_zero(T value_rn) {
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
  return value_rn;
#else
  if (cpp::is_constant_evaluated()) {
    return value_rn;
  } else if constexpr (internal::HAS_HW_FPU<T>) {
    T sign_mask = fp_and(value_rn, FPBits<T>::zero(Sign::NEG).get_val());
    T min_normal = internal::MIN_NORMAL_VAL<T>;
    T step = fp_or(min_normal, sign_mask);
    return value_rn + step;
  } else {
    return FPBits<T>(value_rn).is_neg() ? round_result_slightly_down(value_rn)
                                        : round_result_slightly_up(value_rn);
  }
#endif // LIBC_MATH_HAS_NO_EXCEPT && LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Set errno = ERANGE, raise FE_OVERFLOW | FE_INEXACT if required, and return
// the rounded overflow result (+/-inf or +/-max_normal) for the active
// rounding mode.
template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T set_overflow(Sign sign = Sign::POS) {
  static_assert(cpp::is_floating_point_v<T>, "Must be a floating point type.");
  if (cpp::is_constant_evaluated())
    return FPBits<T>::inf(sign).get_val();

  fputil::set_errno_if_required(ERANGE);
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
  return FPBits<T>::inf(sign).get_val();
#else
  if constexpr (internal::HAS_HW_FPU<T>) {
    return internal::OVERFLOW_FACTOR<T> *
           internal::OVERFLOW_VAL<T>[sign.is_neg()];
  } else {
    fputil::raise_overflow_except_if_required<T>();
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    int rounding = fputil::quick_get_round();
    if (rounding == FE_TOWARDZERO ||
        (rounding == FE_DOWNWARD && sign.is_pos()) ||
        (rounding == FE_UPWARD && sign.is_neg()))
      return FPBits<T>::max_normal(sign).get_val();
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    return FPBits<T>::inf(sign).get_val();
  }
#endif
}

// Set errno = ERANGE, raise FE_UNDERFLOW | FE_INEXACT if required, and return
// the rounded underflow result (+/-0.0 or +/-min_subnormal) for the active
// rounding mode.
template <typename T>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT T set_underflow(Sign sign = Sign::POS) {
  static_assert(cpp::is_floating_point_v<T>, "Must be a floating point type.");
  if (cpp::is_constant_evaluated())
    return FPBits<T>::zero(sign).get_val();

  fputil::set_errno_if_required(ERANGE);
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
  return FPBits<T>::zero(sign).get_val();
#else
  if constexpr (internal::HAS_HW_FPU<T>) {
    return internal::UNDERFLOW_FACTOR<T> *
           internal::UNDERFLOW_VAL<T>[sign.is_neg()];
  } else {
    fputil::raise_underflow_except_if_required<T>();
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    int rounding = fputil::quick_get_round();
    if ((rounding == FE_UPWARD && sign.is_pos()) ||
        (rounding == FE_DOWNWARD && sign.is_neg()))
      return FPBits<T>::min_subnormal(sign).get_val();
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    return FPBits<T>::zero(sign).get_val();
  }
#endif
}

namespace internal {

template <typename T> LIBC_INLINE_VAR constexpr bool HAS_FMA = false;
template <typename T> LIBC_INLINE_VAR constexpr T SMALL_SCALE_UP = T(0);
template <typename T> LIBC_INLINE_VAR constexpr T SMALL_SCALE_DOWN = T(0);

#ifdef LIBC_TARGET_CPU_HAS_FMA_FLOAT
template <> LIBC_INLINE_VAR constexpr bool HAS_FMA<float> = true;
#endif // LIBC_TARGET_CPU_HAS_FMA_FLOAT

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
template <> LIBC_INLINE_VAR constexpr bool HAS_FMA<double> = true;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

// Scale factors 2^(FRACTION_LEN + 3) and 2^-(FRACTION_LEN + 3):
template <> LIBC_INLINE_VAR constexpr float SMALL_SCALE_UP<float> = 0x1.0p+26f;
template <>
LIBC_INLINE_VAR constexpr float SMALL_SCALE_DOWN<float> = 0x1.0p-26f;
template <> LIBC_INLINE_VAR constexpr double SMALL_SCALE_UP<double> = 0x1.0p+55;
template <>
LIBC_INLINE_VAR constexpr double SMALL_SCALE_DOWN<double> = 0x1.0p-55;

} // namespace internal

// Compute the rounded value of x + (-1)^s * x * 2^-(FRACTION_LEN + 3) for
// |x| <= 1, where s = Sign::POS (0) moves away from zero and s = Sign::NEG (1)
// moves toward zero. Raises FE_INEXACT for x != 0, and raises FE_UNDERFLOW
// (with errno = ERANGE when SetErrno is true) according to
// UnderflowAfterRounding.
template <typename T, bool SetErrno = true,
          bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING>
LIBC_INLINE T round_small_add(T x, [[maybe_unused]] Sign s) {
  static_assert(cpp::is_same_v<T, float> || cpp::is_same_v<T, double>,
                "Must be float or double.");
  using Bits = FPBits<T>;
  using StorageType = typename Bits::StorageType;
  constexpr StorageType MIN_NORMAL_U = Bits::min_normal().uintval();

  // Preserve +-0.0 and flush subnormal inputs under DAZ:
  if (LIBC_UNLIKELY(x == T(0)))
    return x + x;

  Bits xbits(x);
  StorageType x_abs = xbits.abs().uintval();

#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  // Under round-to-nearest-even, |x * 2^-(FRACTION_LEN + 3)| < ulp(x) / 4, so
  // the rounded result is always x (flushed to +-0.0 under FTZ):
  bool underflow;
  if constexpr (UnderflowAfterRounding)
    underflow = x_abs < MIN_NORMAL_U;
  else
    underflow = (x_abs < MIN_NORMAL_U) || (x_abs == MIN_NORMAL_U && s.is_neg());
  if (LIBC_UNLIKELY(underflow)) {
    if constexpr (SetErrno)
      set_errno_if_required(ERANGE);
    raise_underflow_except_if_required<T>();
    if (x_abs < MIN_NORMAL_U) {
      return Bits(xbits.uintval() | MIN_NORMAL_U).get_val() -
             Bits::min_normal(xbits.sign()).get_val();
    }
  } else {
    raise_except_if_required(FE_INEXACT);
  }
  return x;
#else
  T res;

  if constexpr (internal::HAS_FMA<T> && (!UnderflowAfterRounding ||
                                         TARGET_CPU_UNDERFLOW_AFTER_ROUNDING)) {
    // Hardware FMA evaluates x + (-1)^s * x * 2^-(FRACTION_LEN + 3) in one
    // rounding. Skip when requesting after-rounding on before-rounding hardware
    // so FMA does not raise a spurious FE_UNDERFLOW at |x| == min_normal:
    T scale = s.is_neg() ? -internal::SMALL_SCALE_DOWN<T>
                         : internal::SMALL_SCALE_DOWN<T>;
    LIBC_DO_NOT_OPTIMIZE(scale);
    res = multiply_add(x, scale, x);
    if constexpr (!SetErrno && (UnderflowAfterRounding ==
                                TARGET_CPU_UNDERFLOW_AFTER_ROUNDING)) {
      return res;
    }
  } else if (LIBC_LIKELY(x_abs > MIN_NORMAL_U)) {
    // Normal |x| > min_normal: without FMA, x * 2^-(FRACTION_LEN + 3) becomes
    // subnormal for small normal |x| and can round to ulp(x) / 2, flush in
    // directed rounding, or raise spurious FE_UNDERFLOW. Scaling up by
    // 2^(FRACTION_LEN + 3) before adding (-1)^s * x keeps both intermediate
    // and final results normal while keeping |x| < ulp(x_scaled) / 2:
    T scale = internal::SMALL_SCALE_UP<T>;
    LIBC_DO_NOT_OPTIMIZE(scale);
    T x_scaled = multiply_add(x, scale, s.is_neg() ? -x : x);
    return x_scaled * internal::SMALL_SCALE_DOWN<T>;
  } else {
    // |x| <= min_normal (non-FMA, or after-rounding on before-rounding
    // hardware): probe the active rounding mode with +-1.0 + step_dir (raises
    // FE_INEXACT without FE_UNDERFLOW) and step the bit representation by 1 ulp
    // when rounding moves away from x:
    T one_x = Bits::one(xbits.sign()).get_val();
    T step_dir = (xbits.is_neg() != s.is_neg()) ? -internal::SMALL_SCALE_DOWN<T>
                                                : internal::SMALL_SCALE_DOWN<T>;
    LIBC_DO_NOT_OPTIMIZE(one_x);
    T probe = one_x + step_dir;
    StorageType res_u = xbits.uintval();
    if (probe != one_x)
      res_u = s.is_neg() ? (res_u - 1) : (res_u + 1);
    StorageType res_abs = res_u & Bits::EXP_SIG_MASK;
    // Produce nonzero subnormal results from normal operands so FTZ flushes
    // to +-0.0 without DAZ flushing the result when FTZ is off:
    if (res_abs != 0 && res_abs < MIN_NORMAL_U) {
      res = Bits(res_u | MIN_NORMAL_U).get_val() -
            Bits::min_normal(xbits.sign()).get_val();
    } else {
      res = Bits(res_u).get_val();
    }
  }

  // Signal underflow (and ERANGE if enabled) for |x| <= min_normal. At
  // |x| == min_normal, before-rounding underflows whenever s is negative
  // (moving toward zero), while after-rounding underflows only if res is
  // subnormal:
  if (LIBC_UNLIKELY(x_abs <= MIN_NORMAL_U)) {
    bool underflow;
    if constexpr (UnderflowAfterRounding)
      underflow = (x_abs < MIN_NORMAL_U) || !Bits(res).is_normal();
    else
      underflow = (x_abs < MIN_NORMAL_U) || s.is_neg();
    if (underflow) {
      if constexpr (SetErrno)
        set_errno_if_required(ERANGE);
      if constexpr (!internal::HAS_FMA<T> ||
                    (UnderflowAfterRounding !=
                     TARGET_CPU_UNDERFLOW_AFTER_ROUNDING))
        raise_underflow_except_if_required<T>();
    }
  }

  return res;
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
}

// Round x + |x| * eps for |x| <= 1 (e.g. expm1 near 0):
template <bool SetErrno = true,
          bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING, typename T>
LIBC_INLINE T round_small_up(T x) {
  return round_small_add<T, SetErrno, UnderflowAfterRounding>(
      x, FPBits<T>(x).sign());
}

// Round x - |x| * eps for |x| <= 1 (e.g. log1p near 0):
template <bool SetErrno = true,
          bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING, typename T>
LIBC_INLINE T round_small_down(T x) {
  return round_small_add<T, SetErrno, UnderflowAfterRounding>(
      x, FPBits<T>(x).sign().negate());
}

// Round x + x * eps for |x| <= 1 (e.g. tan, asin, sinh near 0):
template <bool SetErrno = true,
          bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING, typename T>
LIBC_INLINE T round_small_away_from_zero(T x) {
  return round_small_add<T, SetErrno, UnderflowAfterRounding>(x, Sign::POS);
}

// Round x - x * eps for |x| <= 1 (e.g. sin, atan, tanh near 0):
template <bool SetErrno = true,
          bool UnderflowAfterRounding = UNDERFLOW_AFTER_ROUNDING, typename T>
LIBC_INLINE T round_small_toward_zero(T x) {
  return round_small_add<T, SetErrno, UnderflowAfterRounding>(x, Sign::NEG);
}

} // namespace fputil

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_EXCEPT_VALUE_UTILS_H

//===-- Range reduction for double precision sin/cos/tan -*- C++ --------*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_RANGE_REDUCTION_DOUBLE_COMMON_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_RANGE_REDUCTION_DOUBLE_COMMON_H

//===-- Fast rounding to nearest integer for floating point -----*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_NEAREST_INTEGER_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_NEAREST_INTEGER_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {
namespace generic {

// This is a fast implementation for rounding to a nearest integer that.
//
// Notice that for AARCH64 and x86-64 with SSE4.2 support, we will use their
// corresponding rounding instruction instead.  And in those cases, the results
// are rounded to the nearest integer, tie-to-even.
LIBC_INLINE constexpr float nearest_integer(float x) {
#if __has_builtin(__builtin_roundevenf) && defined(__ARM_ARCH) &&              \
    (__ARM_ARCH >= 8) && defined(LIBC_TARGET_CPU_HAS_ARM_FPU_FLOAT)
  if (!cpp::is_constant_evaluated())
    return __builtin_roundevenf(x);
#endif
  if (x < 0x1p24f && x > -0x1p24f) {
    float r = x < 0 ? (x - 0x1.0p23f) + 0x1.0p23f : (x + 0x1.0p23f) - 0x1.0p23f;
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    float diff = x - r;
    // The expression above is correct for the default rounding mode, round-to-
    // nearest, tie-to-even.  For other rounding modes, it might be off by 1,
    // which is corrected below.
    if (LIBC_UNLIKELY(diff > 0.5f))
      return r + 1.0f;
    if (LIBC_UNLIKELY(diff < -0.5f))
      return r - 1.0f;
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    return r;
  }
  return x;
}

LIBC_INLINE constexpr double nearest_integer(double x) {
#if __has_builtin(__builtin_roundeven) && defined(__ARM_ARCH) &&               \
    (__ARM_ARCH >= 8) && defined(LIBC_TARGET_CPU_HAS_ARM_FPU_DOUBLE)
  if (!cpp::is_constant_evaluated())
    return __builtin_roundeven(x);
#endif
  if (x < 0x1p53 && x > -0x1p53) {
    double r = x < 0 ? (x - 0x1.0p52) + 0x1.0p52 : (x + 0x1.0p52) - 0x1.0p52;
#ifndef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    double diff = x - r;
    // The expression above is correct for the default rounding mode, round-to-
    // nearest, tie-to-even.  For other rounding modes, it might be off by 1,
    // which is corrected below.
    if (LIBC_UNLIKELY(diff > 0.5))
      return r + 1.0;
    if (LIBC_UNLIKELY(diff < -0.5))
      return r - 1.0;
#endif // !LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    return r;
  }
  return x;
}

} // namespace generic
} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

// The target specific headers below define fputil::nearest_integer using the
// rounding instructions of the target, and dispatch to generic::nearest_integer
// during constant evaluation.
#if (defined(LIBC_TARGET_ARCH_IS_X86_64) && defined(LIBC_TARGET_CPU_HAS_SSE4_2))
#include "x86_64/nearest_integer.h"
#elif (defined(LIBC_TARGET_ARCH_IS_AARCH64) &&                                 \
       defined(LIBC_TARGET_CPU_HAS_FPU_FLOAT) &&                               \
       defined(LIBC_TARGET_CPU_HAS_FPU_DOUBLE))
#include "aarch64/nearest_integer.h"
#elif defined(LIBC_TARGET_ARCH_IS_GPU)

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

LIBC_INLINE float nearest_integer(float x) { return __builtin_rintf(x); }

LIBC_INLINE double nearest_integer(double x) { return __builtin_rint(x); }

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#else

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

LIBC_INLINE constexpr float nearest_integer(float x) {
  return generic::nearest_integer(x);
}

LIBC_INLINE constexpr double nearest_integer(double x) {
  return generic::nearest_integer(x);
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif
#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_NEAREST_INTEGER_H


namespace LIBC_NAMESPACE_DECL {

namespace math {

namespace range_reduction_double_internal {

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
LIBC_INLINE_VAR constexpr unsigned SPLIT = fputil::DefaultSplit<double>::VALUE;
#else
// When there is no-FMA instructions, in order to have exact product of 2 double
// precision with directional roundings, we need to lower the precision of the
// constants by at least 1 bit, and use a different splitting constant.
LIBC_INLINE_VAR constexpr unsigned SPLIT = 28;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

using LIBC_NAMESPACE::fputil::DoubleDouble;
using DFloat128 = LIBC_NAMESPACE::fputil::DyadicFloat<128>;

#define FAST_PASS_EXPONENT 16

// For 2^-7 < |x| < 2^16, return k and u such that:
//   k = round(x * 128/pi)
//   x mod pi/128 = x - k * pi/128 ~ u.hi + u.lo
// Error bound:
//   |(x - k * pi/128) - (u_hi + u_lo)| <= max(ulp(ulp(u_hi)), 2^-119)
//                                      <= 2^-111.
LIBC_INLINE unsigned range_reduction_small(double x, DoubleDouble &u) {
  // Values of -pi/128 used for inputs with absolute value <= 2^16.
  // The first 3 parts are generated with (53 - 21 = 32)-bit precision, so that
  // the product k * MPI_OVER_128[i] is exact.
  // Generated by Sollya with:
  // > display = hexadecimal!;
  // > a = round(pi/128, 32, RN);
  // > b = round(pi/128 - a, 32, RN);
  // > c = round(pi/128 - a - b, D, RN);
  // > print(-a, ",", -b, ",", -c);
  constexpr double MPI_OVER_128[3] = {-0x1.921fb544p-6, -0x1.0b4611a6p-40,
                                      -0x1.3198a2e037073p-75};
  constexpr double ONE_TWENTY_EIGHT_OVER_PI_D = 0x1.45f306dc9c883p5;
  double prod_hi = x * ONE_TWENTY_EIGHT_OVER_PI_D;
  double kd = fputil::nearest_integer(prod_hi);

  // Let y = x - k * (pi/128)
  // Then |y| < pi / 256
  // With extra rounding errors, we can bound |y| < 1.6 * 2^-7.
  double y_hi = fputil::multiply_add(kd, MPI_OVER_128[0], x); // Exact
  // |u.hi| < 1.6*2^-7
  u.hi = fputil::multiply_add(kd, MPI_OVER_128[1], y_hi);
  double u0 = y_hi - u.hi; // Exact
  // |u.lo| <= max(ulp(u.hi), |kd * MPI_OVER_128[2]|)
  double u1 = fputil::multiply_add(kd, MPI_OVER_128[1], u0); // Exact
  u.lo = fputil::multiply_add(kd, MPI_OVER_128[2], u1);
  // Error bound:
  // |x - k * pi/128| - (u.hi + u.lo) <= ulp(u.lo)
  //                                  <= ulp(max(ulp(u.hi), kd*MPI_OVER_128[2]))
  //                                  <= 2^(-7 - 104) = 2^-111.

  return static_cast<unsigned>(static_cast<int64_t>(kd));
}

// Digits of 2^(16*i) / pi, generated by Sollya with:
// > procedure ulp(x, n) { return 2^(floor(log2(abs(x))) - n); };
// > for i from 0 to 63 do {
//     if i < 3 then { pi_inv = 0.25 + 2^(16*(i - 3)) / pi; }
//     else { pi_inv = 2^(16*(i-3)) / pi; };
//     pn = nearestint(pi_inv);
//     pi_frac = pi_inv - pn;
//     a = round(pi_frac, 51, RN);
//     b = round(pi_frac - a, 51, RN);
//     c = round(pi_frac - a - b, 51, RN);
//     d = round(pi_frac - a - b - c, D, RN);
//     print("{", 2^7 * a, ",", 2^7 * b, ",", 2^7 * c, ",", 2^7 * d, "},");
// };
//
// Notice that for [0..2] the leading bit of 2^(16*(i - 3)) / pi is very small,
// so we add 0.25 so that the conditions for the algorithms are still satisfied,
// and one of those conditions guarantees that ulp(0.25 * x_reduced) >= 2, and
// will safely be discarded.

LIBC_INLINE_VAR constexpr double ONE_TWENTY_EIGHT_OVER_PI[64][4] = {
    {0x1.0000000000014p5, 0x1.7cc1b727220a8p-49, 0x1.4fe13abe8fa9cp-101,
     -0x1.911f924eb5336p-153},
    {0x1.0000000145f3p5, 0x1.b727220a94fep-49, 0x1.3abe8fa9a6eep-101,
     0x1.b6c52b3278872p-155},
    {0x1.000145f306dc8p5, 0x1.c882a53f84ebp-47, -0x1.70565911f925p-101,
     0x1.4acc9e21c821p-153},
    {0x1.45f306dc9c884p5, -0x1.5ac07b1505c14p-47, -0x1.96447e493ad4cp-99,
     -0x1.b0ef1bef806bap-152},
    {-0x1.f246c6efab58p4, -0x1.ec5417056591p-49, -0x1.f924eb53361ep-101,
     0x1.c820ff28b1d5fp-153},
    {0x1.391054a7f09d4p4, 0x1.f47d4d377036cp-48, 0x1.8a5664f10e41p-100,
     0x1.fe5163abdebbcp-154},
    {0x1.529fc2757d1f4p2, 0x1.34ddc0db62958p-50, 0x1.93c439041fe5p-102,
     0x1.63abdebbc561bp-154},
    {-0x1.ec5417056591p-1, -0x1.f924eb53361ep-53, 0x1.c820ff28b1d6p-105,
     -0x1.0a21d4f246dc9p-157},
    {-0x1.505c1596447e4p5, -0x1.275a99b0ef1cp-48, 0x1.07f9458eaf7bp-100,
     -0x1.0ea79236e4717p-152},
    {-0x1.596447e493ad4p1, -0x1.9b0ef1bef806cp-52, 0x1.63abdebbc561cp-106,
     -0x1.1b7238b7b645ap-159},
    {0x1.bb81b6c52b328p5, -0x1.de37df00d74e4p-49, 0x1.5ef5de2b0db94p-101,
     -0x1.c8e2ded9169p-153},
    {0x1.b6c52b3278874p5, -0x1.f7c035d38a844p-47, 0x1.778ac36e48dc8p-99,
     -0x1.6f6c8b47fe6dbp-152},
    {0x1.2b3278872084p5, -0x1.ae9c5421443a8p-50, -0x1.e48db91c5bdb4p-102,
     0x1.d2e006492eea1p-154},
    {-0x1.8778df7c035d4p5, 0x1.d5ef5de2b0db8p-49, 0x1.2371d2126e97p-101,
     0x1.924bba8274648p-160},
    {-0x1.bef806ba71508p4, -0x1.443a9e48db91cp-50, -0x1.6f6c8b47fe6dcp-104,
     0x1.77504e8c90e7fp-157},
    {-0x1.ae9c5421443a8p-2, -0x1.e48db91c5bdb4p-54, 0x1.d2e006492eeap-106,
     0x1.3a32439fc3bd6p-159},
    {-0x1.38a84288753c8p5, -0x1.1b7238b7b645cp-47, 0x1.c00c925dd413cp-99,
     -0x1.cdbc603c429c7p-151},
    {-0x1.0a21d4f246dc8p3, -0x1.c5bdb22d1ff9cp-50, 0x1.25dd413a32438p-103,
     0x1.fc3bd63962535p-155},
    {-0x1.d4f246dc8e2ep3, 0x1.26e9700324978p-49, -0x1.5f62e6de301e4p-102,
     0x1.eb1cb129a73efp-154},
    {-0x1.236e4716f6c8cp4, 0x1.700324977505p-49, -0x1.736f180f10a7p-101,
     -0x1.a76b2c608bbeep-153},
    {0x1.b8e909374b8p4, 0x1.924bba8274648p-48, 0x1.cfe1deb1cb128p-102,
     0x1.a73ee88235f53p-154},
    {0x1.09374b801924cp4, -0x1.15f62e6de302p-50, 0x1.deb1cb129a74p-102,
     -0x1.177dca0ad144cp-154},
    {-0x1.68ffcdb688afcp3, 0x1.d1921cfe1debp-50, 0x1.cb129a73ee884p-102,
     -0x1.ca0ad144bb7b1p-154},
    {0x1.924bba8274648p0, 0x1.cfe1deb1cb128p-54, 0x1.a73ee88235f54p-106,
     -0x1.144bb7b16639p-158},
    {-0x1.a22bec5cdbc6p5, -0x1.e214e34ed658cp-50, -0x1.177dca0ad144cp-106,
     0x1.213a671c09ad1p-160},
    {0x1.3a32439fc3bd8p1, -0x1.c69dacb1822fp-51, 0x1.1afa975da2428p-105,
     -0x1.6638fd94ba082p-158},
    {-0x1.b78c0788538d4p4, 0x1.29a73ee88236p-50, -0x1.5a28976f62cc8p-103,
     0x1.c09ad17df904ep-156},
    {0x1.fc3bd63962534p5, 0x1.cfba208d7d4bcp-48, -0x1.12edec598e3f8p-100,
     0x1.ad17df904e647p-152},
    {-0x1.4e34ed658c118p2, 0x1.046bea5d7689p-51, 0x1.3a671c09ad17cp-104,
     0x1.f904e64758e61p-156},
    {0x1.62534e7dd1048p5, -0x1.415a28976f62cp-47, -0x1.8e3f652e8207p-100,
     0x1.3991d63983534p-154},
    {-0x1.63045df7282b4p4, -0x1.44bb7b16638fcp-50, -0x1.94ba081bec67p-102,
     0x1.d639835339f4ap-154},
    {0x1.d1046bea5d768p5, 0x1.213a671c09adp-48, 0x1.7df904e64759p-100,
     -0x1.9f2b3182d8defp-152},
    {0x1.afa975da24274p3, 0x1.9c7026b45f7e4p-50, 0x1.3991d63983534p-106,
     -0x1.82d8dee81d108p-160},
    {-0x1.a28976f62cc7p5, -0x1.fb29741037d8cp-47, -0x1.b8a719f2b3184p-100,
     0x1.272117e2ef7e5p-152},
    {-0x1.76f62cc71fb28p5, -0x1.741037d8cdc54p-47, 0x1.cc1a99cfa4e44p-101,
     -0x1.d03a21036be27p-153},
    {0x1.d338e04d68bfp5, -0x1.bec66e29c67ccp-50, 0x1.339f49c845f8cp-102,
     -0x1.081b5f13801dap-156},
    {0x1.c09ad17df905p4, -0x1.9b8a719f2b318p-48, -0x1.6c6f740e8840cp-103,
     -0x1.af89c00ed0004p-155},
    {0x1.68befc827323cp5, -0x1.38cf9598c16c8p-47, 0x1.08bf177bf2508p-99,
     -0x1.3801da00087eap-152},
    {-0x1.037d8cdc538dp5, 0x1.a99cfa4e422fcp-49, 0x1.77bf250763ffp-103,
     0x1.2fffbc0b301fep-155},
    {-0x1.8cdc538cf9598p5, -0x1.82d8dee81d108p-48, -0x1.b5f13801dap-104,
     -0x1.0fd33f8086877p-157},
    {-0x1.4e33e566305bp3, -0x1.bdd03a21036cp-49, 0x1.d8ffc4bffef04p-101,
     -0x1.33f80868773a5p-153},
    {-0x1.f2b3182d8dee8p4, -0x1.d1081b5f138p-52, -0x1.da00087e99fcp-104,
     -0x1.0d0ee74a5f593p-158},
    {-0x1.8c16c6f740e88p5, -0x1.036be27003b4p-49, -0x1.0fd33f8086878p-109,
     0x1.8b5a0a6d1f6d3p-162},
    {0x1.3908bf177bf24p5, 0x1.0763ff12fffbcp-47, 0x1.6603fbcbc462cp-104,
     0x1.6829b47db4dap-156},
    {0x1.7e2ef7e4a0ec8p4, -0x1.da00087e99fcp-56, -0x1.0d0ee74a5f594p-110,
     0x1.1f6d367ecf27dp-162},
    {-0x1.081b5f13801dcp4, 0x1.fff7816603fbcp-48, 0x1.788c5ad05369p-101,
     -0x1.25930261b069fp-155},
    {-0x1.af89c00ed0004p5, -0x1.fa67f010d0ee8p-50, 0x1.6b414da3eda6cp-103,
     0x1.fb3c9f2c26dd4p-156},
    {-0x1.c00ed00043f4cp5, -0x1.fc04343b9d298p-48, 0x1.4da3eda6cfdap-103,
     -0x1.b069ec9161738p-155},
    {0x1.2fffbc0b301fcp5, 0x1.e5e2316b414dcp-47, -0x1.c125930261b08p-99,
     0x1.6136e9e8c7ecdp-151},
    {-0x1.0fd33f8086878p3, 0x1.8b5a0a6d1f6d4p-50, -0x1.30261b069ec9p-103,
     -0x1.61738132c3403p-155},
    {-0x1.9fc04343b9d28p4, -0x1.7d64b824b2604p-48, -0x1.86c1a7b24585cp-101,
     -0x1.c09961a015d29p-154},
    {-0x1.0d0ee74a5f594p2, 0x1.1f6d367ecf27cp-50, 0x1.6136e9e8c7eccp-103,
     0x1.3cbfd45aea4f7p-155},
    {-0x1.dce94beb25c14p5, 0x1.a6cfd9e4f9614p-47, -0x1.22c2e70265868p-100,
     -0x1.5d28ad8453814p-158},
    {-0x1.4beb25c12593p5, -0x1.30d834f648b0cp-50, 0x1.8fd9a797fa8b4p-104,
     0x1.d49eeb1faf97cp-156},
    {0x1.b47db4d9fb3c8p4, 0x1.f2c26dd3d18fcp-48, 0x1.9a797fa8b5d48p-100,
     0x1.eeb1faf97c5edp-152},
    {-0x1.25930261b06ap5, 0x1.36e9e8c7ecd3cp-47, 0x1.7fa8b5d49eebp-100,
     0x1.faf97c5ecf41dp-152},
    {0x1.fb3c9f2c26dd4p4, -0x1.738132c3402bcp-51, 0x1.aea4f758fd7ccp-103,
     -0x1.d0985f18c10ebp-159},
    {-0x1.b069ec9161738p5, -0x1.32c3402ba515cp-51, 0x1.eeb1faf97c5ecp-104,
     0x1.e839cfbc52949p-157},
    {-0x1.ec9161738132cp5, -0x1.a015d28ad8454p-50, 0x1.faf97c5ecf41cp-104,
     0x1.cfbc529497536p-157},
    {-0x1.61738132c3404p5, 0x1.45aea4f758fd8p-47, -0x1.a0e84c2f8c608p-102,
     -0x1.d6b5b45650128p-156},
    {0x1.fb34f2ff516bcp3, -0x1.6c229c0a0d074p-49, -0x1.30be31821d6b4p-104,
     -0x1.b4565012813b8p-156},
    {0x1.3cbfd45aea4f8p5, -0x1.4e050683a130cp-48, 0x1.ce7de294a4ba8p-104,
     0x1.afed7ec47e357p-156},
    {-0x1.5d28ad8453814p2, -0x1.a0e84c2f8c608p-54, -0x1.d6b5b45650128p-108,
     -0x1.3b81ca8bdea7fp-164},
    {-0x1.15b08a702834p5, -0x1.d0985f18c10ecp-47, 0x1.4a4ba9afed7ecp-100,
     0x1.1f8d5d0856033p-154},
};

// For large range |x| >= 2^16, we perform the range reduction computations as:
//   u = x - k * pi/128 = (pi/128) * (x * (128/pi) - k).
// We use the exponent of x to find 4 double-chunks of 128/pi:
// c_hi, c_mid, c_lo, c_lo_2 such that:
//   1) ulp(round(x * c_hi, D, RN)) >= 2^8 = 256,
//   2) If x * c_hi = ph_hi + ph_lo and x * c_mid = pm_hi + pm_lo, then
//        min(ulp(ph_lo), ulp(pm_hi)) >= 2^-53.
// This will allow us to drop the high part ph_hi and the addition:
//   (ph_lo + pm_hi) mod 1
// can be exactly representable in a double precision.
// This will allow us to do split the computations as:
//   (x * 256/pi) ~ x * (c_hi + c_mid + c_lo + c_lo_2)    (mod 256)
//                ~ (ph_lo + pm_hi) + (pm_lo + x * c_lo) + x * c_lo_2.
// Then,
//   round(x * 128/pi) = round(ph_lo + pm_hi)    (mod 256)
// And the high part of fractional part of (x * 128/pi) can simply be:
//   {x * 128/pi}_hi = {ph_lo + pm_hi}.
// To prevent overflow when x is very large, we simply scale up
// (c_hi, c_mid, c_lo, c_lo_2) by a fixed power of 2 (based on the index) and
// scale down x by the same amount.

struct LargeRangeReduction {

  // To be implemented in range_reduction_double_fma.h and
  // range_reduction_double_nofma.h.
  unsigned fast(double x, DoubleDouble &u);

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  LIBC_INLINE DFloat128 accurate() const {
    constexpr DFloat128 PI_OVER_128_F128 = {
        Sign::POS, -133, 0xc90f'daa2'2168'c234'c4c6'628b'80dc'1cd1_u128};

    // y_lo = x * c_lo + pm.lo
    DFloat128 y_lo_0(x_reduced * ONE_TWENTY_EIGHT_OVER_PI[idx][3]);
    DFloat128 y_lo_1 = fputil::quick_add(DFloat128(y_lo), y_lo_0);
    DFloat128 y_mid_f128 = fputil::quick_add(DFloat128(y_mid.lo), y_lo_1);
    DFloat128 y_hi_f128 =
        fputil::quick_add(DFloat128(y_hi), DFloat128(y_mid.hi));
    DFloat128 y = fputil::quick_add(y_hi_f128, y_mid_f128);

    return fputil::quick_mul(y, PI_OVER_128_F128);
  }
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

  LIBC_INLINE LargeRangeReduction() = default;

private:
  // Index of x in the look-up table ONE_TWENTY_EIGHT_OVER_PI.
  unsigned idx = 0;
  // x scaled down by 2^(-16 *(idx - 3))).
  double x_reduced = 0;
  // Parts of (x * 128/pi) mod 1.
  double y_hi = 0, y_lo = 0;
  DoubleDouble y_mid;
};

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
LIBC_INLINE DFloat128 range_reduction_small_f128(double x) {
  constexpr DFloat128 PI_OVER_128_F128 = {
      Sign::POS, -133, 0xc90f'daa2'2168'c234'c4c6'628b'80dc'1cd1_u128};
  constexpr double ONE_TWENTY_EIGHT_OVER_PI_D = 0x1.45f306dc9c883p5;
  double prod_hi = x * ONE_TWENTY_EIGHT_OVER_PI_D;
  double kd = fputil::nearest_integer(prod_hi);

  DFloat128 mk_f128(-kd);
  DFloat128 x_f128(x);
  DFloat128 p_hi =
      fputil::quick_mul(x_f128, DFloat128(ONE_TWENTY_EIGHT_OVER_PI[3][0]));
  DFloat128 p_mid =
      fputil::quick_mul(x_f128, DFloat128(ONE_TWENTY_EIGHT_OVER_PI[3][1]));
  DFloat128 p_lo =
      fputil::quick_mul(x_f128, DFloat128(ONE_TWENTY_EIGHT_OVER_PI[3][2]));
  DFloat128 s_hi = fputil::quick_add(p_hi, mk_f128);
  DFloat128 s_lo = fputil::quick_add(p_mid, p_lo);
  DFloat128 y = fputil::quick_add(s_hi, s_lo);

  return fputil::quick_mul(y, PI_OVER_128_F128);
}

LIBC_INLINE_VAR constexpr DFloat128 SIN_K_PI_OVER_128_F128[65] = {
    {Sign::POS, 0, 0},
    {Sign::POS, -133, 0xc90a'afbd'1b33'efc9'c539'edcb'fda0'cf2c_u128},
    {Sign::POS, -132, 0xc8fb'2f88'6ec0'9f37'6a17'954b'2b7c'5171_u128},
    {Sign::POS, -131, 0x96a9'0496'70cf'ae65'f775'7409'4d3c'35c4_u128},
    {Sign::POS, -131, 0xc8bd'35e1'4da1'5f0e'c739'6c89'4bbf'7389_u128},
    {Sign::POS, -131, 0xfab2'72b5'4b98'71a2'7047'29ae'56d7'8a37_u128},
    {Sign::POS, -130, 0x9640'8374'7309'd113'000a'89a1'1e07'c1fe_u128},
    {Sign::POS, -130, 0xaf10'a224'59fe'32a6'3fee'f3bb'58b1'f10d_u128},
    {Sign::POS, -130, 0xc7c5'c1e3'4d30'55b2'5cc8'c00e'4fcc'd850_u128},
    {Sign::POS, -130, 0xe05c'1353'f27b'17e5'0ebc'61ad'e6ca'83cd_u128},
    {Sign::POS, -130, 0xf8cf'cbd9'0af8'd57a'4221'dc4b'a772'598d_u128},
    {Sign::POS, -129, 0x888e'9315'8fb3'bb04'9841'56f5'5334'4306_u128},
    {Sign::POS, -129, 0x94a0'3176'acf8'2d45'ae4b'a773'da6b'f754_u128},
    {Sign::POS, -129, 0xa09a'e4a0'bb30'0a19'2f89'5f44'a303'cc0b_u128},
    {Sign::POS, -129, 0xac7c'd3ad'58fe'e7f0'811f'9539'84ef'f83e_u128},
    {Sign::POS, -129, 0xb844'2987'd22c'f576'9cc3'ef36'746d'e3b8_u128},
    {Sign::POS, -129, 0xc3ef'1535'754b'168d'3122'c2a5'9efd'dc37_u128},
    {Sign::POS, -129, 0xcf7b'ca1d'476c'516d'a812'90bd'baad'62e4_u128},
    {Sign::POS, -129, 0xdae8'804f'0ae6'015b'362c'b974'182e'3030_u128},
    {Sign::POS, -129, 0xe633'74c9'8e22'f0b4'2872'ce1b'fc7a'd1cd_u128},
    {Sign::POS, -129, 0xf15a'e9c0'37b1'd8f0'6c48'e9e3'420b'0f1e_u128},
    {Sign::POS, -129, 0xfc5d'26df'c4d5'cfda'27c0'7c91'1290'b8d1_u128},
    {Sign::POS, -128, 0x839c'3cc9'17ff'6cb4'bfd7'9717'f288'0abf_u128},
    {Sign::POS, -128, 0x88f5'9aa0'da59'1421'b892'ca83'61d8'c84c_u128},
    {Sign::POS, -128, 0x8e39'd9cd'7346'4364'bba4'cfec'bff5'4867_u128},
    {Sign::POS, -128, 0x9368'2a66'e896'f544'b178'2191'1e71'c16e_u128},
    {Sign::POS, -128, 0x987f'bfe7'0b81'a708'19ce'c845'ac87'a5c6_u128},
    {Sign::POS, -128, 0x9d7f'd149'0285'c9e3'e25e'3954'9638'ae68_u128},
    {Sign::POS, -128, 0xa267'9928'48ee'b0c0'3b51'67ee'359a'234e_u128},
    {Sign::POS, -128, 0xa736'55df'1f2f'489e'149f'6e75'9934'68a3_u128},
    {Sign::POS, -128, 0xabeb'49a4'6764'fd15'1bec'da80'89c1'a94c_u128},
    {Sign::POS, -128, 0xb085'baa8'e966'f6da'e4ca'd00d'5c94'bcd2_u128},
    {Sign::POS, -128, 0xb504'f333'f9de'6484'597d'89b3'754a'be9f_u128},
    {Sign::POS, -128, 0xb968'41bf'7ffc'b21a'9de1'e3b2'2b8b'f4db_u128},
    {Sign::POS, -128, 0xbdae'f913'557d'76f0'ac85'320f'528d'6d5d_u128},
    {Sign::POS, -128, 0xc1d8'705f'fcbb'6e90'bdf0'715c'b8b2'0bd7_u128},
    {Sign::POS, -128, 0xc5e4'0358'a8ba'05a7'43da'25d9'9267'326b_u128},
    {Sign::POS, -128, 0xc9d1'124c'931f'da7a'8335'241b'e169'3225_u128},
    {Sign::POS, -128, 0xcd9f'023f'9c3a'059e'23af'31db'7179'a4aa_u128},
    {Sign::POS, -128, 0xd14d'3d02'313c'0eed'744f'ea20'e8ab'ef92_u128},
    {Sign::POS, -128, 0xd4db'3148'750d'1819'f630'e8b6'dac8'3e69_u128},
    {Sign::POS, -128, 0xd848'52c0'a80f'fcdb'24b9'fe00'6635'74a4_u128},
    {Sign::POS, -128, 0xdb94'1a28'cb71'ec87'2c19'b632'53da'43fc_u128},
    {Sign::POS, -128, 0xdebe'0563'7ca9'4cfb'4b19'aa71'fec3'ae6d_u128},
    {Sign::POS, -128, 0xe1c5'978c'05ed'8691'f4e8'a837'2f8c'5810_u128},
    {Sign::POS, -128, 0xe4aa'5909'a08f'a7b4'1227'85ae'67f5'515d_u128},
    {Sign::POS, -128, 0xe76b'd7a1'e63b'9786'1251'2952'9d48'a92f_u128},
    {Sign::POS, -128, 0xea09'a68a'6e49'cd62'15ad'45b4'a1b5'e823_u128},
    {Sign::POS, -128, 0xec83'5e79'946a'3145'7e61'0231'ac1d'6181_u128},
    {Sign::POS, -128, 0xeed8'9db6'6611'e307'86f8'c20f'b664'b01b_u128},
    {Sign::POS, -128, 0xf109'0827'b437'25fd'6712'7db3'5b28'7316_u128},
    {Sign::POS, -128, 0xf314'4762'4708'8f74'a548'6bdc'455d'56a2_u128},
    {Sign::POS, -128, 0xf4fa'0ab6'316e'd2ec'163c'5c7f'03b7'18c5_u128},
    {Sign::POS, -128, 0xf6ba'073b'424b'19e8'2c79'1f59'cc1f'fc23_u128},
    {Sign::POS, -128, 0xf853'f7dc'9186'b952'c7ad'c6b4'9888'91bb_u128},
    {Sign::POS, -128, 0xf9c7'9d63'272c'4628'4504'ae08'd19b'2980_u128},
    {Sign::POS, -128, 0xfb14'be7f'bae5'8156'2172'a361'fd2a'722f_u128},
    {Sign::POS, -128, 0xfc3b'27d3'8a5d'49ab'2567'78ff'cb5c'1769_u128},
    {Sign::POS, -128, 0xfd3a'abf8'4528'b50b'eae6'bd95'1c1d'abbe_u128},
    {Sign::POS, -128, 0xfe13'2387'0cfe'9a3d'90cd'1d95'9db6'74ef_u128},
    {Sign::POS, -128, 0xfec4'6d1e'8929'2cf0'4139'0efd'c726'e9ef_u128},
    {Sign::POS, -128, 0xff4e'6d68'0c41'd0a9'0f66'8633'f1ab'858a_u128},
    {Sign::POS, -128, 0xffb1'0f1b'cb6b'ef1d'421e'8eda'af59'453e_u128},
    {Sign::POS, -128, 0xffec'4304'2668'65d9'5657'5523'6696'1732_u128},
    {Sign::POS, 0, 1},
};
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

} // namespace range_reduction_double_internal

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_RANGE_REDUCTION_DOUBLE_COMMON_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Compute sin and cos simultaneously for small reduced angles.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_SINCOS_EVAL_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_SINCOS_EVAL_H


namespace LIBC_NAMESPACE_DECL {

namespace math {

namespace sincos_eval_internal {

using fputil::DoubleDouble;
using DFloat128 = fputil::DyadicFloat<128>;

LIBC_INLINE double sincos_eval(const DoubleDouble &u, DoubleDouble &sin_u,
                               DoubleDouble &cos_u) {
  // Evaluate sin(y) = sin(x - k * (pi/128))
  // We use the degree-7 Taylor approximation:
  //   sin(y) ~ y - y^3/3! + y^5/5! - y^7/7!
  // Then the error is bounded by:
  //   |sin(y) - (y - y^3/3! + y^5/5! - y^7/7!)| < |y|^9/9! < 2^-54/9! < 2^-72.
  // For y ~ u_hi + u_lo, fully expanding the polynomial and drop any terms
  // < ulp(u_hi^3) gives us:
  //   y - y^3/3! + y^5/5! - y^7/7! = ...
  // ~ u_hi + u_hi^3 * (-1/6 + u_hi^2 * (1/120 - u_hi^2 * 1/5040)) +
  //        + u_lo (1 + u_hi^2 * (-1/2 + u_hi^2 / 24))
  double u_hi_sq = u.hi * u.hi; // Error < ulp(u_hi^2) < 2^(-6 - 52) = 2^-58.
  // p1 ~ 1/120 + u_hi^2 / 5040.
  double p1 = fputil::sub_multiply(0x1.1111111111111p-7, u_hi_sq,
                                   0x1.a01a01a01a01ap-13);
  // q1 ~ -1/2 + u_hi^2 / 24.
  double q1 = fputil::multiply_sub(u_hi_sq, 0x1.5555555555555p-5, 0x1.0p-1);
  double u_hi_3 = u_hi_sq * u.hi;
  // p2 ~ -1/6 + u_hi^2 (1/120 - u_hi^2 * 1/5040)
  double p2 = fputil::multiply_sub(u_hi_sq, p1, 0x1.5555555555555p-3);
  // q2 ~ 1 + u_hi^2 (-1/2 + u_hi^2 / 24)
  double q2 = fputil::multiply_add(u_hi_sq, q1, 1.0);
  double u_lo_q2 = u.lo * q2;
  double sin_lo = fputil::multiply_add(u_hi_3, p2, u_lo_q2);
  // Overall, |sin(y) - (u_hi + sin_lo)| < 2*ulp(u_hi^3) < 2^-69.

  // Evaluate cos(y) = cos(x - k * (pi/128))
  // We use the degree-8 Taylor approximation:
  //   cos(y) ~ 1 - y^2/2 + y^4/4! - y^6/6! + y^8/8!
  // Then the error is bounded by:
  //   |cos(y) - (...)| < |y|^10/10! < 2^-81
  // For y ~ u_hi + u_lo, fully expanding the polynomial and drop any terms
  // < ulp(u_hi^3) gives us:
  //   1 - y^2/2 + y^4/4! - y^6/6! + y^8/8! = ...
  // ~ 1 - u_hi^2/2 + u_hi^4(1/24 + u_hi^2 (-1/720 + u_hi^2/40320)) +
  //     + u_hi u_lo (-1 + u_hi^2/6)
  // We compute 1 - u_hi^2 accurately:
  //   v_hi + v_lo ~ 1 - u_hi^2/2
  // with error <= 2^-105.
  double u_hi_neg_half = (-0.5) * u.hi;
  DoubleDouble v;

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  v.hi = fputil::multiply_add(u.hi, u_hi_neg_half, 1.0);
  v.lo = 1.0 - v.hi; // Exact
  v.lo = fputil::multiply_add(u.hi, u_hi_neg_half, v.lo);
#else
  DoubleDouble u_hi_sq_neg_half = fputil::exact_mult(u.hi, u_hi_neg_half);
  v = fputil::exact_add(1.0, u_hi_sq_neg_half.hi);
  v.lo += u_hi_sq_neg_half.lo;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

  // r1 ~ -1/720 + u_hi^2 / 40320
  double r1 = fputil::multiply_sub(u_hi_sq, 0x1.a01a01a01a01ap-16,
                                   0x1.6c16c16c16c17p-10);
  // s1 ~ -1 + u_hi^2 / 6
  double s1 = fputil::multiply_sub(u_hi_sq, 0x1.5555555555555p-3, 1.0);
  double u_hi_4 = u_hi_sq * u_hi_sq;
  double u_hi_u_lo = u.hi * u.lo;
  // r2 ~ 1/24 + u_hi^2 (-1/720 + u_hi^2 / 40320)
  double r2 = fputil::multiply_add(u_hi_sq, r1, 0x1.5555555555555p-5);
  // s2 ~ v_lo + u_hi * u_lo * (-1 + u_hi^2 / 6)
  double s2 = fputil::multiply_add(u_hi_u_lo, s1, v.lo);
  double cos_lo = fputil::multiply_add(u_hi_4, r2, s2);
  // Overall, |cos(y) - (v_hi + cos_lo)| < 2*ulp(u_hi^4) < 2^-75.

  sin_u = fputil::exact_add(u.hi, sin_lo);
  cos_u = fputil::exact_add(v.hi, cos_lo);

  // Error from range reduction (<= 2^-104 for |x| < 2^16) and polynomial
  // evaluation (<= |u.hi|^3 * 2^-51).
  return fputil::multiply_add(fputil::FPBits<double>(u_hi_3).abs().get_val(),
                              0x1.0p-51, 0x1.0p-102);
}

// sin(u) ~ x - x^3/3! + x^5/5! - x^7/7! + x^9/9! - x^11/11! + x^13/13!
LIBC_INLINE_VAR constexpr DFloat128 SIN_COEFFS[7] = {
    {Sign::POS, -127, 0x80000000'00000000'00000000'00000000_u128}, // 1
    {Sign::NEG, -130, 0xaaaaaaaa'aaaaaaaa'aaaaaaaa'aaaaaaab_u128}, // -1/3!
    {Sign::POS, -134, 0x88888888'88888888'88888888'88888889_u128}, // 1/5!
    {Sign::NEG, -140, 0xd00d00d0'0d00d00d'00d00d00'd00d00d0_u128}, // -1/7!
    {Sign::POS, -146, 0xb8ef1d2a'b6399c7d'560e4472'800b8ef2_u128}, // 1/9!
    {Sign::NEG, -153, 0xd7322b3f'aa271c7f'3a3f25c1'bee38f10_u128}, // -1/11!
    {Sign::POS, -160, 0xb092309d'43684be5'1c198e91'd7b4269e_u128}, // 1/13!
};

// cos(u) ~ 1 - x^2/2 + x^4/4! - x^6/6! + x^8/8! - x^10/10! + x^12/12!
LIBC_INLINE_VAR constexpr DFloat128 COS_COEFFS[7] = {
    {Sign::POS, -127, 0x80000000'00000000'00000000'00000000_u128}, // 1.0
    {Sign::NEG, -128, 0x80000000'00000000'00000000'00000000_u128}, // 1/2
    {Sign::POS, -132, 0xaaaaaaaa'aaaaaaaa'aaaaaaaa'aaaaaaab_u128}, // 1/4!
    {Sign::NEG, -137, 0xb60b60b6'0b60b60b'60b60b60'b60b60b6_u128}, // 1/6!
    {Sign::POS, -143, 0xd00d00d0'0d00d00d'00d00d00'd00d00d0_u128}, // 1/8!
    {Sign::NEG, -149, 0x93f27dbb'c4fae397'780b69f5'333c725b_u128}, // 1/10!
    {Sign::POS, -156, 0x8f76c77f'c6c4bdaa'26d4c3d6'7f425f60_u128}, // 1/12!
};

LIBC_INLINE void sincos_eval(const DFloat128 &u, DFloat128 &sin_u,
                             DFloat128 &cos_u) {
  DFloat128 u_sq = fputil::quick_mul(u, u);
  sin_u = fputil::quick_mul(u, fputil::loop_polyeval(u_sq, SIN_COEFFS));
  cos_u = fputil::loop_polyeval(u_sq, COS_COEFFS);
}

} // namespace sincos_eval_internal

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_SINCOS_EVAL_H


#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#include "src/__support/math/range_reduction_double_fma.h"
#else
//===-- Range reduction for double precision sin/cos/tan --------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_RANGE_REDUCTION_DOUBLE_NOFMA_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_RANGE_REDUCTION_DOUBLE_NOFMA_H


namespace LIBC_NAMESPACE_DECL {

namespace math {

namespace range_reduction_double_internal {

using fputil::DoubleDouble;

LIBC_INLINE unsigned LargeRangeReduction::fast(double x, DoubleDouble &u) {
  using FPBits = typename fputil::FPBits<double>;
  FPBits xbits(x);

  int x_e_m62 = xbits.get_biased_exponent() - (FPBits::EXP_BIAS + 62);
  idx = static_cast<unsigned>((x_e_m62 >> 4) + 3);
  // Scale x down by 2^(-(16 * (idx - 3))
  xbits.set_biased_exponent((x_e_m62 & 15) + FPBits::EXP_BIAS + 62);
  // 2^62 <= |x_reduced| < 2^(62 + 16) = 2^78
  x_reduced = xbits.get_val();
  // x * c_hi = ph.hi + ph.lo exactly.
  DoubleDouble x_split = fputil::split(x_reduced);
  DoubleDouble ph = fputil::exact_mult<double, SPLIT>(
      x_split, x_reduced, ONE_TWENTY_EIGHT_OVER_PI[idx][0]);
  // x * c_mid = pm.hi + pm.lo exactly.
  DoubleDouble pm = fputil::exact_mult<double, SPLIT>(
      x_split, x_reduced, ONE_TWENTY_EIGHT_OVER_PI[idx][1]);
  // x * c_lo = pl.hi + pl.lo exactly.
  DoubleDouble pl = fputil::exact_mult<double, SPLIT>(
      x_split, x_reduced, ONE_TWENTY_EIGHT_OVER_PI[idx][2]);
  // Extract integral parts and fractional parts of (ph.lo + pm.hi).
  double sum_hi = ph.lo + pm.hi;
  double kd = fputil::nearest_integer(sum_hi);

  // x * 128/pi mod 1 ~ y_hi + y_mid + y_lo
  y_hi = (ph.lo - kd) + pm.hi; // Exact
  y_mid = fputil::exact_add(pm.lo, pl.hi);
  y_lo = pl.lo;

  // y_l = x * c_lo_2 + pl.lo
  double y_l =
      fputil::multiply_add(x_reduced, ONE_TWENTY_EIGHT_OVER_PI[idx][3], y_lo);
  DoubleDouble y = fputil::exact_add(y_hi, y_mid.hi);
  y.lo += (y_mid.lo + y_l);

  // Digits of pi/128, generated by Sollya with:
  // > a = round(pi/128, D, RN);
  // > b = round(pi/128 - a, D, RN);
  constexpr DoubleDouble PI_OVER_128_DD = {0x1.1a62633145c07p-60,
                                           0x1.921fb54442d18p-6};

  // Error bound: with {a} denote the fractional part of a, i.e.:
  //   {a} = a - round(a)
  // Then,
  //   | {x * 128/pi} - (y_hi + y_lo) | <=  ulp(ulp(y_hi)) <= 2^-105
  //   | {x mod pi/128} - (u.hi + u.lo) | < 2 * 2^-6 * 2^-105 = 2^-110
  u = fputil::quick_mult<SPLIT>(y, PI_OVER_128_DD);

  return static_cast<unsigned>(static_cast<int64_t>(kd));
}

// Lookup table for sin(k * pi / 128) with k = 0, ..., 255.
// Table is generated with Sollya as follow:
// > display = hexadecimal;
// > for k from 0 to 255 do {
//     a = round(sin(k * pi/128), 51, RN);
//     b = round(sin(k * pi/128) - a, D, RN);
//     print("{", b, ",", a, "},");
//   };
LIBC_INLINE_VAR constexpr DoubleDouble SIN_K_PI_OVER_128[] = {
    {0, 0},
    {0x1.f938a73db97fbp-58, 0x1.92155f7a3667cp-6},
    {-0x1.912bd0d569a9p-61, 0x1.91f65f10dd814p-5},
    {0x1.ccbeeeae8129ap-56, 0x1.2d52092ce19f4p-4},
    {-0x1.e2718d26ed688p-60, 0x1.917a6bc29b42cp-4},
    {-0x1.cbb1f71aca352p-56, 0x1.f564e56a9731p-4},
    {-0x1.dd9ffeaecbdc4p-55, 0x1.2c8106e8e613cp-3},
    {-0x1.ab3802218894fp-55, 0x1.5e214448b3fc8p-3},
    {-0x1.49b466e7fe36p-55, 0x1.8f8b83c69a60cp-3},
    {-0x1.035e2873ca432p-55, 0x1.c0b826a7e4f64p-3},
    {-0x1.50b7bbc4768b1p-55, 0x1.f19f97b215f1cp-3},
    {-0x1.3ed9efaa42ab3p-55, 0x1.111d262b1f678p-2},
    {0x1.a8b5c974ee7b5p-54, 0x1.294062ed59f04p-2},
    {0x1.4325f12be8946p-54, 0x1.4135c941766p-2},
    {0x1.fc2047e54e614p-55, 0x1.58f9a75ab1fdcp-2},
    {-0x1.512c678219317p-54, 0x1.7088530fa45ap-2},
    {-0x1.2e59dba7ab4c2p-54, 0x1.87de2a6aea964p-2},
    {-0x1.d24afdade848bp-54, 0x1.9ef7943a8ed8cp-2},
    {0x1.5b362cb974183p-57, 0x1.b5d1009e15ccp-2},
    {-0x1.e97af1a63c807p-54, 0x1.cc66e9931c46p-2},
    {-0x1.c3e4edc5872f8p-55, 0x1.e2b5d3806f63cp-2},
    {0x1.fb44f80f92225p-54, 0x1.f8ba4dbf89ab8p-2},
    {0x1.9697faf2e2fe5p-53, 0x1.073879922ffecp-1},
    {-0x1.7bc8eda6af93cp-53, 0x1.11eb3541b4b24p-1},
    {0x1.b25dd267f66p-55, 0x1.1c73b39ae68c8p-1},
    {-0x1.5769d0fbcddc3p-53, 0x1.26d054cdd12ep-1},
    {0x1.c20673b2116b2p-54, 0x1.30ff7fce17034p-1},
    {0x1.3c7c4bc72a92cp-53, 0x1.3affa292050b8p-1},
    {-0x1.e7f895d302395p-53, 0x1.44cf325091dd8p-1},
    {0x1.13c293edceb32p-53, 0x1.4e6cabbe3e5e8p-1},
    {-0x1.75720992bfbb2p-55, 0x1.57d69348cecap-1},
    {-0x1.24a366a5fe547p-53, 0x1.610b7551d2cep-1},
    {0x1.21165f626cdd5p-54, 0x1.6a09e667f3bccp-1},
    {-0x1.bcac43c389ba9p-53, 0x1.72d0837efff98p-1},
    {-0x1.21ea6f59be15bp-53, 0x1.7b5df226aafbp-1},
    {0x1.d217be0e2b971p-53, 0x1.83b0e0bff976cp-1},
    {0x1.69d0f6897664ap-54, 0x1.8bc806b15174p-1},
    {-0x1.615f32b6f907ap-54, 0x1.93a22499263fcp-1},
    {0x1.6788ebcc76dc6p-54, 0x1.9b3e047f3874p-1},
    {0x1.ddae89fd441d1p-53, 0x1.a29a7a046278p-1},
    {-0x1.f98273c5d2495p-54, 0x1.a9b66290ea1a4p-1},
    {-0x1.926da300ffccep-55, 0x1.b090a581502p-1},
    {0x1.90e58336c64a8p-53, 0x1.b728345196e3cp-1},
    {0x1.9f6963354e3fep-53, 0x1.bd7c0ac6f9528p-1},
    {0x1.a47d3a2a0dcbep-54, 0x1.c38b2f180bdbp-1},
    {0x1.ed0489e16b9ap-54, 0x1.c954b213411f4p-1},
    {-0x1.0f3db5dad5ac5p-53, 0x1.ced7af43cc774p-1},
    {0x1.ac42b5a8b6943p-53, 0x1.d4134d14dc938p-1},
    {-0x1.d75033dfb9ca8p-53, 0x1.d906bcf328d48p-1},
    {0x1.83c37c6107db3p-55, 0x1.ddb13b6ccc23cp-1},
    {0x1.7f59c49f6cd6dp-54, 0x1.e212104f686e4p-1},
    {0x1.ee94a90d7b88bp-53, 0x1.e6288ec48e11p-1},
    {-0x1.a27d3874701f9p-53, 0x1.e9f4156c62ddcp-1},
    {-0x1.85f4e1b8298dp-54, 0x1.ed740e7684964p-1},
    {-0x1.ab4e148e52d9ep-54, 0x1.f0a7efb9230d8p-1},
    {0x1.8a11412b82346p-54, 0x1.f38f3ac64e588p-1},
    {0x1.562172a361fd3p-56, 0x1.f6297cff75cbp-1},
    {0x1.3564acef1ff97p-53, 0x1.f8764fa714ba8p-1},
    {-0x1.5e82a3284d5c8p-53, 0x1.fa7557f08a518p-1},
    {-0x1.709bccb89a989p-54, 0x1.fc26470e19fd4p-1},
    {0x1.9e082721dfb8ep-53, 0x1.fd88da3d12524p-1},
    {-0x1.eade132f3981dp-53, 0x1.fe9cdad01883cp-1},
    {0x1.e3a843d1db55fp-53, 0x1.ff621e3796d7cp-1},
    {0x1.765595d548d9ap-54, 0x1.ffd886084cd0cp-1},
    {0, 1},
#ifndef LIBC_MATH_HAS_SMALL_TABLES
    {0x1.765595d548d9ap-54, 0x1.ffd886084cd0cp-1},
    {0x1.e3a843d1db55fp-53, 0x1.ff621e3796d7cp-1},
    {-0x1.eade132f3981dp-53, 0x1.fe9cdad01883cp-1},
    {0x1.9e082721dfb8ep-53, 0x1.fd88da3d12524p-1},
    {-0x1.709bccb89a989p-54, 0x1.fc26470e19fd4p-1},
    {-0x1.5e82a3284d5c8p-53, 0x1.fa7557f08a518p-1},
    {0x1.3564acef1ff97p-53, 0x1.f8764fa714ba8p-1},
    {0x1.562172a361fd3p-56, 0x1.f6297cff75cbp-1},
    {0x1.8a11412b82346p-54, 0x1.f38f3ac64e588p-1},
    {-0x1.ab4e148e52d9ep-54, 0x1.f0a7efb9230d8p-1},
    {-0x1.85f4e1b8298dp-54, 0x1.ed740e7684964p-1},
    {-0x1.a27d3874701f9p-53, 0x1.e9f4156c62ddcp-1},
    {0x1.ee94a90d7b88bp-53, 0x1.e6288ec48e11p-1},
    {0x1.7f59c49f6cd6dp-54, 0x1.e212104f686e4p-1},
    {0x1.83c37c6107db3p-55, 0x1.ddb13b6ccc23cp-1},
    {-0x1.d75033dfb9ca8p-53, 0x1.d906bcf328d48p-1},
    {0x1.ac42b5a8b6943p-53, 0x1.d4134d14dc938p-1},
    {-0x1.0f3db5dad5ac5p-53, 0x1.ced7af43cc774p-1},
    {0x1.ed0489e16b9ap-54, 0x1.c954b213411f4p-1},
    {0x1.a47d3a2a0dcbep-54, 0x1.c38b2f180bdbp-1},
    {0x1.9f6963354e3fep-53, 0x1.bd7c0ac6f9528p-1},
    {0x1.90e58336c64a8p-53, 0x1.b728345196e3cp-1},
    {-0x1.926da300ffccep-55, 0x1.b090a581502p-1},
    {-0x1.f98273c5d2495p-54, 0x1.a9b66290ea1a4p-1},
    {0x1.ddae89fd441d1p-53, 0x1.a29a7a046278p-1},
    {0x1.6788ebcc76dc6p-54, 0x1.9b3e047f3874p-1},
    {-0x1.615f32b6f907ap-54, 0x1.93a22499263fcp-1},
    {0x1.69d0f6897664ap-54, 0x1.8bc806b15174p-1},
    {0x1.d217be0e2b971p-53, 0x1.83b0e0bff976cp-1},
    {-0x1.21ea6f59be15bp-53, 0x1.7b5df226aafbp-1},
    {-0x1.bcac43c389ba9p-53, 0x1.72d0837efff98p-1},
    {0x1.21165f626cdd5p-54, 0x1.6a09e667f3bccp-1},
    {-0x1.24a366a5fe547p-53, 0x1.610b7551d2cep-1},
    {-0x1.75720992bfbb2p-55, 0x1.57d69348cecap-1},
    {0x1.13c293edceb32p-53, 0x1.4e6cabbe3e5e8p-1},
    {-0x1.e7f895d302395p-53, 0x1.44cf325091dd8p-1},
    {0x1.3c7c4bc72a92cp-53, 0x1.3affa292050b8p-1},
    {0x1.c20673b2116b2p-54, 0x1.30ff7fce17034p-1},
    {-0x1.5769d0fbcddc3p-53, 0x1.26d054cdd12ep-1},
    {0x1.b25dd267f66p-55, 0x1.1c73b39ae68c8p-1},
    {-0x1.7bc8eda6af93cp-53, 0x1.11eb3541b4b24p-1},
    {0x1.9697faf2e2fe5p-53, 0x1.073879922ffecp-1},
    {0x1.fb44f80f92225p-54, 0x1.f8ba4dbf89ab8p-2},
    {-0x1.c3e4edc5872f8p-55, 0x1.e2b5d3806f63cp-2},
    {-0x1.e97af1a63c807p-54, 0x1.cc66e9931c46p-2},
    {0x1.5b362cb974183p-57, 0x1.b5d1009e15ccp-2},
    {-0x1.d24afdade848bp-54, 0x1.9ef7943a8ed8cp-2},
    {-0x1.2e59dba7ab4c2p-54, 0x1.87de2a6aea964p-2},
    {-0x1.512c678219317p-54, 0x1.7088530fa45ap-2},
    {0x1.fc2047e54e614p-55, 0x1.58f9a75ab1fdcp-2},
    {0x1.4325f12be8946p-54, 0x1.4135c941766p-2},
    {0x1.a8b5c974ee7b5p-54, 0x1.294062ed59f04p-2},
    {-0x1.3ed9efaa42ab3p-55, 0x1.111d262b1f678p-2},
    {-0x1.50b7bbc4768b1p-55, 0x1.f19f97b215f1cp-3},
    {-0x1.035e2873ca432p-55, 0x1.c0b826a7e4f64p-3},
    {-0x1.49b466e7fe36p-55, 0x1.8f8b83c69a60cp-3},
    {-0x1.ab3802218894fp-55, 0x1.5e214448b3fc8p-3},
    {-0x1.dd9ffeaecbdc4p-55, 0x1.2c8106e8e613cp-3},
    {-0x1.cbb1f71aca352p-56, 0x1.f564e56a9731p-4},
    {-0x1.e2718d26ed688p-60, 0x1.917a6bc29b42cp-4},
    {0x1.ccbeeeae8129ap-56, 0x1.2d52092ce19f4p-4},
    {-0x1.912bd0d569a9p-61, 0x1.91f65f10dd814p-5},
    {0x1.f938a73db97fbp-58, 0x1.92155f7a3667cp-6},
    {0, 0},
    {-0x1.f938a73db97fbp-58, -0x1.92155f7a3667cp-6},
    {0x1.912bd0d569a9p-61, -0x1.91f65f10dd814p-5},
    {-0x1.ccbeeeae8129ap-56, -0x1.2d52092ce19f4p-4},
    {0x1.e2718d26ed688p-60, -0x1.917a6bc29b42cp-4},
    {0x1.cbb1f71aca352p-56, -0x1.f564e56a9731p-4},
    {0x1.dd9ffeaecbdc4p-55, -0x1.2c8106e8e613cp-3},
    {0x1.ab3802218894fp-55, -0x1.5e214448b3fc8p-3},
    {0x1.49b466e7fe36p-55, -0x1.8f8b83c69a60cp-3},
    {0x1.035e2873ca432p-55, -0x1.c0b826a7e4f64p-3},
    {0x1.50b7bbc4768b1p-55, -0x1.f19f97b215f1cp-3},
    {0x1.3ed9efaa42ab3p-55, -0x1.111d262b1f678p-2},
    {-0x1.a8b5c974ee7b5p-54, -0x1.294062ed59f04p-2},
    {-0x1.4325f12be8946p-54, -0x1.4135c941766p-2},
    {-0x1.fc2047e54e614p-55, -0x1.58f9a75ab1fdcp-2},
    {0x1.512c678219317p-54, -0x1.7088530fa45ap-2},
    {0x1.2e59dba7ab4c2p-54, -0x1.87de2a6aea964p-2},
    {0x1.d24afdade848bp-54, -0x1.9ef7943a8ed8cp-2},
    {-0x1.5b362cb974183p-57, -0x1.b5d1009e15ccp-2},
    {0x1.e97af1a63c807p-54, -0x1.cc66e9931c46p-2},
    {0x1.c3e4edc5872f8p-55, -0x1.e2b5d3806f63cp-2},
    {-0x1.fb44f80f92225p-54, -0x1.f8ba4dbf89ab8p-2},
    {-0x1.9697faf2e2fe5p-53, -0x1.073879922ffecp-1},
    {0x1.7bc8eda6af93cp-53, -0x1.11eb3541b4b24p-1},
    {-0x1.b25dd267f66p-55, -0x1.1c73b39ae68c8p-1},
    {0x1.5769d0fbcddc3p-53, -0x1.26d054cdd12ep-1},
    {-0x1.c20673b2116b2p-54, -0x1.30ff7fce17034p-1},
    {-0x1.3c7c4bc72a92cp-53, -0x1.3affa292050b8p-1},
    {0x1.e7f895d302395p-53, -0x1.44cf325091dd8p-1},
    {-0x1.13c293edceb32p-53, -0x1.4e6cabbe3e5e8p-1},
    {0x1.75720992bfbb2p-55, -0x1.57d69348cecap-1},
    {0x1.24a366a5fe547p-53, -0x1.610b7551d2cep-1},
    {-0x1.21165f626cdd5p-54, -0x1.6a09e667f3bccp-1},
    {0x1.bcac43c389ba9p-53, -0x1.72d0837efff98p-1},
    {0x1.21ea6f59be15bp-53, -0x1.7b5df226aafbp-1},
    {-0x1.d217be0e2b971p-53, -0x1.83b0e0bff976cp-1},
    {-0x1.69d0f6897664ap-54, -0x1.8bc806b15174p-1},
    {0x1.615f32b6f907ap-54, -0x1.93a22499263fcp-1},
    {-0x1.6788ebcc76dc6p-54, -0x1.9b3e047f3874p-1},
    {-0x1.ddae89fd441d1p-53, -0x1.a29a7a046278p-1},
    {0x1.f98273c5d2495p-54, -0x1.a9b66290ea1a4p-1},
    {0x1.926da300ffccep-55, -0x1.b090a581502p-1},
    {-0x1.90e58336c64a8p-53, -0x1.b728345196e3cp-1},
    {-0x1.9f6963354e3fep-53, -0x1.bd7c0ac6f9528p-1},
    {-0x1.a47d3a2a0dcbep-54, -0x1.c38b2f180bdbp-1},
    {-0x1.ed0489e16b9ap-54, -0x1.c954b213411f4p-1},
    {0x1.0f3db5dad5ac5p-53, -0x1.ced7af43cc774p-1},
    {-0x1.ac42b5a8b6943p-53, -0x1.d4134d14dc938p-1},
    {0x1.d75033dfb9ca8p-53, -0x1.d906bcf328d48p-1},
    {-0x1.83c37c6107db3p-55, -0x1.ddb13b6ccc23cp-1},
    {-0x1.7f59c49f6cd6dp-54, -0x1.e212104f686e4p-1},
    {-0x1.ee94a90d7b88bp-53, -0x1.e6288ec48e11p-1},
    {0x1.a27d3874701f9p-53, -0x1.e9f4156c62ddcp-1},
    {0x1.85f4e1b8298dp-54, -0x1.ed740e7684964p-1},
    {0x1.ab4e148e52d9ep-54, -0x1.f0a7efb9230d8p-1},
    {-0x1.8a11412b82346p-54, -0x1.f38f3ac64e588p-1},
    {-0x1.562172a361fd3p-56, -0x1.f6297cff75cbp-1},
    {-0x1.3564acef1ff97p-53, -0x1.f8764fa714ba8p-1},
    {0x1.5e82a3284d5c8p-53, -0x1.fa7557f08a518p-1},
    {0x1.709bccb89a989p-54, -0x1.fc26470e19fd4p-1},
    {-0x1.9e082721dfb8ep-53, -0x1.fd88da3d12524p-1},
    {0x1.eade132f3981dp-53, -0x1.fe9cdad01883cp-1},
    {-0x1.e3a843d1db55fp-53, -0x1.ff621e3796d7cp-1},
    {-0x1.765595d548d9ap-54, -0x1.ffd886084cd0cp-1},
    {0, -1},
    {-0x1.765595d548d9ap-54, -0x1.ffd886084cd0cp-1},
    {-0x1.e3a843d1db55fp-53, -0x1.ff621e3796d7cp-1},
    {0x1.eade132f3981dp-53, -0x1.fe9cdad01883cp-1},
    {-0x1.9e082721dfb8ep-53, -0x1.fd88da3d12524p-1},
    {0x1.709bccb89a989p-54, -0x1.fc26470e19fd4p-1},
    {0x1.5e82a3284d5c8p-53, -0x1.fa7557f08a518p-1},
    {-0x1.3564acef1ff97p-53, -0x1.f8764fa714ba8p-1},
    {-0x1.562172a361fd3p-56, -0x1.f6297cff75cbp-1},
    {-0x1.8a11412b82346p-54, -0x1.f38f3ac64e588p-1},
    {0x1.ab4e148e52d9ep-54, -0x1.f0a7efb9230d8p-1},
    {0x1.85f4e1b8298dp-54, -0x1.ed740e7684964p-1},
    {0x1.a27d3874701f9p-53, -0x1.e9f4156c62ddcp-1},
    {-0x1.ee94a90d7b88bp-53, -0x1.e6288ec48e11p-1},
    {-0x1.7f59c49f6cd6dp-54, -0x1.e212104f686e4p-1},
    {-0x1.83c37c6107db3p-55, -0x1.ddb13b6ccc23cp-1},
    {0x1.d75033dfb9ca8p-53, -0x1.d906bcf328d48p-1},
    {-0x1.ac42b5a8b6943p-53, -0x1.d4134d14dc938p-1},
    {0x1.0f3db5dad5ac5p-53, -0x1.ced7af43cc774p-1},
    {-0x1.ed0489e16b9ap-54, -0x1.c954b213411f4p-1},
    {-0x1.a47d3a2a0dcbep-54, -0x1.c38b2f180bdbp-1},
    {-0x1.9f6963354e3fep-53, -0x1.bd7c0ac6f9528p-1},
    {-0x1.90e58336c64a8p-53, -0x1.b728345196e3cp-1},
    {0x1.926da300ffccep-55, -0x1.b090a581502p-1},
    {0x1.f98273c5d2495p-54, -0x1.a9b66290ea1a4p-1},
    {-0x1.ddae89fd441d1p-53, -0x1.a29a7a046278p-1},
    {-0x1.6788ebcc76dc6p-54, -0x1.9b3e047f3874p-1},
    {0x1.615f32b6f907ap-54, -0x1.93a22499263fcp-1},
    {-0x1.69d0f6897664ap-54, -0x1.8bc806b15174p-1},
    {-0x1.d217be0e2b971p-53, -0x1.83b0e0bff976cp-1},
    {0x1.21ea6f59be15bp-53, -0x1.7b5df226aafbp-1},
    {0x1.bcac43c389ba9p-53, -0x1.72d0837efff98p-1},
    {-0x1.21165f626cdd5p-54, -0x1.6a09e667f3bccp-1},
    {0x1.24a366a5fe547p-53, -0x1.610b7551d2cep-1},
    {0x1.75720992bfbb2p-55, -0x1.57d69348cecap-1},
    {-0x1.13c293edceb32p-53, -0x1.4e6cabbe3e5e8p-1},
    {0x1.e7f895d302395p-53, -0x1.44cf325091dd8p-1},
    {-0x1.3c7c4bc72a92cp-53, -0x1.3affa292050b8p-1},
    {-0x1.c20673b2116b2p-54, -0x1.30ff7fce17034p-1},
    {0x1.5769d0fbcddc3p-53, -0x1.26d054cdd12ep-1},
    {-0x1.b25dd267f66p-55, -0x1.1c73b39ae68c8p-1},
    {0x1.7bc8eda6af93cp-53, -0x1.11eb3541b4b24p-1},
    {-0x1.9697faf2e2fe5p-53, -0x1.073879922ffecp-1},
    {-0x1.fb44f80f92225p-54, -0x1.f8ba4dbf89ab8p-2},
    {0x1.c3e4edc5872f8p-55, -0x1.e2b5d3806f63cp-2},
    {0x1.e97af1a63c807p-54, -0x1.cc66e9931c46p-2},
    {-0x1.5b362cb974183p-57, -0x1.b5d1009e15ccp-2},
    {0x1.d24afdade848bp-54, -0x1.9ef7943a8ed8cp-2},
    {0x1.2e59dba7ab4c2p-54, -0x1.87de2a6aea964p-2},
    {0x1.512c678219317p-54, -0x1.7088530fa45ap-2},
    {-0x1.fc2047e54e614p-55, -0x1.58f9a75ab1fdcp-2},
    {-0x1.4325f12be8946p-54, -0x1.4135c941766p-2},
    {-0x1.a8b5c974ee7b5p-54, -0x1.294062ed59f04p-2},
    {0x1.3ed9efaa42ab3p-55, -0x1.111d262b1f678p-2},
    {0x1.50b7bbc4768b1p-55, -0x1.f19f97b215f1cp-3},
    {0x1.035e2873ca432p-55, -0x1.c0b826a7e4f64p-3},
    {0x1.49b466e7fe36p-55, -0x1.8f8b83c69a60cp-3},
    {0x1.ab3802218894fp-55, -0x1.5e214448b3fc8p-3},
    {0x1.dd9ffeaecbdc4p-55, -0x1.2c8106e8e613cp-3},
    {0x1.cbb1f71aca352p-56, -0x1.f564e56a9731p-4},
    {0x1.e2718d26ed688p-60, -0x1.917a6bc29b42cp-4},
    {-0x1.ccbeeeae8129ap-56, -0x1.2d52092ce19f4p-4},
    {0x1.912bd0d569a9p-61, -0x1.91f65f10dd814p-5},
    {-0x1.f938a73db97fbp-58, -0x1.92155f7a3667cp-6},
#endif // !LIBC_MATH_HAS_SMALL_TABLES
};

} // namespace range_reduction_double_internal

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_RANGE_REDUCTION_DOUBLE_NOFMA_H

#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

namespace LIBC_NAMESPACE_DECL {

namespace math {

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
LIBC_INLINE double
sin_accurate(double x, uint16_t x_e, unsigned k,
             const range_reduction_double_internal::LargeRangeReduction
                 &range_reduction_large) {
  using namespace math::range_reduction_double_internal;
  using FPBits = typename fputil::FPBits<double>;

  DFloat128 u_f128, sin_u, cos_u;
  if (LIBC_LIKELY(x_e < FPBits::EXP_BIAS + FAST_PASS_EXPONENT))
    u_f128 = range_reduction_small_f128(x);
  else
    u_f128 = range_reduction_large.accurate();

  math::sincos_eval_internal::sincos_eval(u_f128, sin_u, cos_u);

  auto get_sin_k = [](unsigned kk) -> DFloat128 {
    unsigned idx = (kk & 64) ? 64 - (kk & 63) : (kk & 63);
    DFloat128 ans = SIN_K_PI_OVER_128_F128[idx];
    if (kk & 128)
      ans.sign = Sign::NEG;
    return ans;
  };

  // cos(k * pi/128) = sin(k * pi/128 + pi/2) = sin((k + 64) * pi/128).
  DFloat128 sin_k_f128 = get_sin_k(k);
  DFloat128 cos_k_f128 = get_sin_k(k + 64);

  // sin(x) = sin(k * pi/128 + u)
  //        = sin(u) * cos(k*pi/128) + cos(u) * sin(k*pi/128)
  DFloat128 r = fputil::quick_add(fputil::quick_mul(sin_k_f128, cos_u),
                                  fputil::quick_mul(cos_k_f128, sin_u));

  // TODO: Add assertion if Ziv's accuracy tests fail in debug mode.
  // https://github.com/llvm/llvm-project/issues/96452.

  return static_cast<double>(r);
}
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

LIBC_INLINE double sin(double x) {
  using namespace math::range_reduction_double_internal;
  using FPBits = typename fputil::FPBits<double>;
  FPBits xbits(x);

  uint16_t x_e = xbits.get_biased_exponent();

  DoubleDouble y;
  unsigned k = 0;
  LargeRangeReduction range_reduction_large{};

  // |x| < 2^16
  if (LIBC_LIKELY(x_e < FPBits::EXP_BIAS + FAST_PASS_EXPONENT)) {
    // |x| < 2^-4
    if (LIBC_UNLIKELY(x_e < FPBits::EXP_BIAS - 4)) {
      // |x| < 2^-26: 0 <= (|x| - |sin(x)|) / |x| ~ x^2 / 6 < 2^-54.
      if (LIBC_UNLIKELY(x_e < FPBits::EXP_BIAS - 26))
        return fputil::round_small_toward_zero(x);
      // No range reduction needed.

      // Use degree-9 polynomial approximation:
      //   sin(x) ~ x + a1 * x^3 + a2 * x^5 + a3 * x^7 + a4 * x^9
      //          ~ x + x^3 * Q(x^2).
      // > P = fpminimax(sin(x)/x, [|0, 2, 4, 6, 8|], [|1, D...|], [0, 2^-4]);
      // > dirtyinfnorm((sin(x) - x*P)/sin(x), [-2^-4, 2^-4]);
      // 0x1.3c2e...p-69
      // > P;
      constexpr double COEFFS[] = {-0x1.5555555555555p-3, 0x1.111111110f491p-7,
                                   -0x1.a01a00e16af3ep-13,
                                   0x1.71c24233f1bafp-19};
      double x_sq = x * x;
      double c0 = fputil::multiply_add(x_sq, COEFFS[1], COEFFS[0]);
      double c1 = fputil::multiply_add(x_sq, COEFFS[3], COEFFS[2]);
      double x4 = x_sq * x_sq;
      double x3 = x * x_sq;
      double r_lo = fputil::multiply_add(x4, c1, c0) * x3;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
      return x + r_lo;
#else
      // Overall errors <= ulp(x^3) + |x| * 2^-68.
      double err = fputil::multiply_add(x_sq, 0x1.0p-52, 0x1.0p-68);
      double r_lo_u = fputil::multiply_add(x, err, r_lo);
      double r_lo_l = fputil::sub_multiply(r_lo, x, err);
      double r_upper = x + r_lo_u;
      double r_lower = x + r_lo_l;

      if (LIBC_LIKELY(r_upper == r_lower))
        return r_upper;

      k = range_reduction_small(x, y);
      return sin_accurate(x, x_e, k, range_reduction_large);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    } else {
      // Small range reduction.
      k = range_reduction_small(x, y);
    }
  } else {
    // Inf or NaN
    if (LIBC_UNLIKELY(x_e > 2 * FPBits::EXP_BIAS)) {
      // sin(+-Inf) = NaN
      if (xbits.is_signaling_nan()) {
        fputil::raise_except_if_required(FE_INVALID);
        return FPBits::quiet_nan().get_val();
      }

      if (xbits.get_mantissa() == 0) {
        fputil::set_errno_if_required(EDOM);
        fputil::raise_except_if_required(FE_INVALID);
      }
      return x + FPBits::quiet_nan().get_val();
    }

    // Large range reduction.
    k = range_reduction_large.fast(x, y);
  }

  DoubleDouble sin_y, cos_y;

  [[maybe_unused]] double err =
      math::sincos_eval_internal::sincos_eval(y, sin_y, cos_y);

  // Look up sin(k * pi/128) and cos(k * pi/128)
#ifdef LIBC_MATH_HAS_SMALL_TABLES
  // Memory saving versions.  Use 65-entry table.
  auto get_idx_dd = [](unsigned kk) -> DoubleDouble {
    unsigned idx = (kk & 64) ? 64 - (kk & 63) : (kk & 63);
    DoubleDouble ans = SIN_K_PI_OVER_128[idx];
    if (kk & 128) {
      ans.hi = -ans.hi;
      ans.lo = -ans.lo;
    }
    return ans;
  };
  DoubleDouble sin_k = get_idx_dd(k);
  DoubleDouble cos_k = get_idx_dd(k + 64);
#else
  // Fast look up version, but needs 256-entry table.
  // cos(k * pi/128) = sin(k * pi/128 + pi/2) = sin((k + 64) * pi/128).
  DoubleDouble sin_k = SIN_K_PI_OVER_128[k & 255];
  DoubleDouble cos_k = SIN_K_PI_OVER_128[(k + 64) & 255];
#endif

  // After range reduction, k = round(x * 128 / pi) and y = x - k * (pi / 128).
  // So k is an integer and -pi / 256 <= y <= pi / 256.
  // Then sin(x) = sin((k * pi/128 + y)
  //             = sin(y) * cos(k*pi/128) + cos(y) * sin(k*pi/128)
  DoubleDouble sin_k_cos_y = fputil::quick_mult(cos_y, sin_k);
  DoubleDouble cos_k_sin_y = fputil::quick_mult(sin_y, cos_k);
  // When k != 0 mod 128,
  //   |sin( k * pi/128 )| > pi/128 - epsilon > |y| >= |sin(y)|,
  // and cos(y) > 1 - pi/128.  So we can use Fast2Sum for the addition:
  //   sin(y) * cos(k*pi/128) + cos(y) * sin(k*pi/128).
  DoubleDouble rr = fputil::exact_add(sin_k_cos_y.hi, cos_k_sin_y.hi);
  rr.lo += sin_k_cos_y.lo + cos_k_sin_y.lo;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  return rr.hi + rr.lo;
#else
  // Accurate test and pass for correctly rounded implementation.

  double rlp = rr.lo + err;
  double rlm = rr.lo - err;

  double r_upper = rr.hi + rlp; // (rr.lo + ERR);
  double r_lower = rr.hi + rlm; // (rr.lo - ERR);

  // Ziv's rounding test.
  if (LIBC_LIKELY(r_upper == r_lower))
    return r_upper;

  return sin_accurate(x, x_e, k, range_reduction_large);
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_SIN_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::sin;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_SIN_H

//===-- Shared cos function -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_COS_H
#define LLVM_LIBC_SHARED_MATH_COS_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for cos.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_COS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_COS_H


#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#include "range_reduction_double_fma.h"
#else
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

namespace LIBC_NAMESPACE_DECL {

namespace math {

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
LIBC_INLINE double
cos_accurate(double x, uint16_t x_e, unsigned k,
             const range_reduction_double_internal::LargeRangeReduction
                 &range_reduction_large) {
  using namespace math::range_reduction_double_internal;
  using FPBits = typename fputil::FPBits<double>;

  DFloat128 u_f128, sin_u, cos_u;
  if (LIBC_LIKELY(x_e < FPBits::EXP_BIAS + FAST_PASS_EXPONENT))
    u_f128 = range_reduction_small_f128(x);
  else
    u_f128 = range_reduction_large.accurate();

  math::sincos_eval_internal::sincos_eval(u_f128, sin_u, cos_u);

  auto get_sin_k = [](unsigned kk) -> DFloat128 {
    unsigned idx = (kk & 64) ? 64 - (kk & 63) : (kk & 63);
    DFloat128 ans = SIN_K_PI_OVER_128_F128[idx];
    if (kk & 128)
      ans.sign = Sign::NEG;
    return ans;
  };

  // -sin(k * pi/128) = sin((k + 128) * pi/128)
  // cos(k * pi/128) = sin(k * pi/128 + pi/2) = sin((k + 64) * pi/128).
  DFloat128 msin_k_f128 = get_sin_k(k + 128);
  DFloat128 cos_k_f128 = get_sin_k(k + 64);

  // cos(x) = cos((k * pi/128 + u)
  //        = cos(u) * cos(k*pi/128) - sin(u) * sin(k*pi/128)
  DFloat128 r = fputil::quick_add(fputil::quick_mul(cos_k_f128, cos_u),
                                  fputil::quick_mul(msin_k_f128, sin_u));

  // TODO: Add assertion if Ziv's accuracy tests fail in debug mode.
  // https://github.com/llvm/llvm-project/issues/96452.

  return static_cast<double>(r);
}
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

LIBC_INLINE double cos(double x) {
  using namespace range_reduction_double_internal;
  using FPBits = typename fputil::FPBits<double>;
  FPBits xbits(x);

  uint16_t x_e = xbits.get_biased_exponent();

  DoubleDouble y;
  unsigned k = 0;
  LargeRangeReduction range_reduction_large;

  // |x| < 2^16.
  if (LIBC_LIKELY(x_e < FPBits::EXP_BIAS + FAST_PASS_EXPONENT)) {
    // |x| < 2^-4
    if (LIBC_UNLIKELY(x_e < FPBits::EXP_BIAS - 4)) {
      // |x| < 2^-27
      if (LIBC_UNLIKELY(x_e < FPBits::EXP_BIAS - 27)) {
        // Signed zeros.
        if (LIBC_UNLIKELY(x == 0.0))
          return 1.0;

        // For |x| < 2^-27, |cos(x) - 1| < |x|^2/2 < 2^-54 = ulp(1 - 2^-53)/2.
        return fputil::round_result_slightly_down(1.0);
      }
      // No range reduction needed.

      // Use degree-8 polynomial approximation:
      //   cos(x) ~ 1 + a1 * x^2 + a2 * x^4 + a3 * x^6 + a4 * x^8
      //          ~ 1 + x^2 * Q(x^2).
      // > P = fpminimax(cos(x), [|0, 2, 4, 6, 8|], [|1, D...|], [0, 2^-4]);
      // > dirtyinfnorm(cos(x) - P, [-2^-4, 2^-4]);
      // 0x1.3cfe...p-70
      // > P;
      constexpr double COEFFS[] = {-0x1p-1, 0x1.5555555555262p-5,
                                   -0x1.6c16c1508bff1p-10,
                                   0x1.a00ffd769159ap-16};
      double x_sq = x * x;
      double c0 = fputil::multiply_add(x_sq, COEFFS[1], COEFFS[0]);
      double c1 = fputil::multiply_add(x_sq, COEFFS[3], COEFFS[2]);
      double x4 = x_sq * x_sq;
      double r_lo = fputil::multiply_add(x4, c1, c0) * x_sq;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
      return 1.0 + r_lo;
#else
      // Overall errors <= 1.0 * ulp(x^2) + 2^-69 for default rounding mode
      //                <= 2.0 * ulp(x^2) + 2^-69 for directed rounding mode.
      double err = fputil::multiply_add(x_sq, 0x1.0p-51, 0x1.0p-69);
      double r_lo_u = r_lo + err;
      double r_lo_l = r_lo - err;
      double r_upper = 1.0 + r_lo_u;
      double r_lower = 1.0 + r_lo_l;

      if (LIBC_LIKELY(r_upper == r_lower))
        return r_upper;

      k = range_reduction_small(x, y);
      return cos_accurate(x, x_e, k, range_reduction_large);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    } else {
      // Small range reduction.
      k = range_reduction_small(x, y);
    }
  } else {
    // Inf or NaN
    if (LIBC_UNLIKELY(x_e > 2 * FPBits::EXP_BIAS)) {
      if (xbits.is_signaling_nan()) {
        fputil::raise_except_if_required(FE_INVALID);
        return FPBits::quiet_nan().get_val();
      }
      // cos(+-Inf) = NaN
      if (xbits.get_mantissa() == 0) {
        fputil::set_errno_if_required(EDOM);
        fputil::raise_except_if_required(FE_INVALID);
      }
      return x + FPBits::quiet_nan().get_val();
    }

    // Large range reduction.
    k = range_reduction_large.fast(x, y);
  }

  DoubleDouble sin_y, cos_y;

  [[maybe_unused]] double err =
      math::sincos_eval_internal::sincos_eval(y, sin_y, cos_y);

  // Look up sin(k * pi/128) and cos(k * pi/128)
#ifdef LIBC_MATH_HAS_SMALL_TABLES
  // Memory saving versions.  Use 65-entry table.
  auto get_idx_dd = [](unsigned kk) -> DoubleDouble {
    unsigned idx = (kk & 64) ? 64 - (kk & 63) : (kk & 63);
    DoubleDouble ans = SIN_K_PI_OVER_128[idx];
    if (kk & 128) {
      ans.hi = -ans.hi;
      ans.lo = -ans.lo;
    }
    return ans;
  };
  DoubleDouble msin_k = get_idx_dd(k + 128);
  DoubleDouble cos_k = get_idx_dd(k + 64);
#else
  // Fast look up version, but needs 256-entry table.
  // -sin(k * pi/128) = sin((k + 128) * pi/128)
  // cos(k * pi/128) = sin(k * pi/128 + pi/2) = sin((k + 64) * pi/128).
  DoubleDouble msin_k = SIN_K_PI_OVER_128[(k + 128) & 255];
  DoubleDouble cos_k = SIN_K_PI_OVER_128[(k + 64) & 255];
#endif // LIBC_MATH_HAS_SMALL_TABLES

  // After range reduction, k = round(x * 128 / pi) and y = x - k * (pi / 128).
  // So k is an integer and -pi / 256 <= y <= pi / 256.
  // Then cos(x) = cos((k * pi/128 + y)
  //             = cos(y) * cos(k*pi/128) - sin(y) * sin(k*pi/128)
  DoubleDouble cos_k_cos_y = fputil::quick_mult(cos_y, cos_k);
  DoubleDouble msin_k_sin_y = fputil::quick_mult(sin_y, msin_k);
  // When k != 64 mod 128,
  //   |cos( k * pi/128 )| > pi/128 - epsilon > |y| >= |sin(y)|,
  // and cos(y) > 1 - pi/128.  So we can use Fast2Sum for the subtraction:
  //   cos(y) * cos(k*pi/128) - sin(y) * sin(k*pi/128).
  DoubleDouble rr = fputil::exact_add(cos_k_cos_y.hi, msin_k_sin_y.hi);
  rr.lo += msin_k_sin_y.lo + cos_k_cos_y.lo;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  return rr.hi + rr.lo;
#else
  double rlp = rr.lo + err;
  double rlm = rr.lo - err;

  double r_upper = rr.hi + rlp; // (rr.lo + ERR);
  double r_lower = rr.hi + rlm; // (rr.lo - ERR);

  // Ziv's rounding test.
  if (LIBC_LIKELY(r_upper == r_lower))
    return r_upper;

  return cos_accurate(x, x_e, k, range_reduction_large);
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_COS_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::cos;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_COS_H

//===-- Shared tan function -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_TAN_H
#define LLVM_LIBC_SHARED_MATH_TAN_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Double-precision tan implementation.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_TAN_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_TAN_H


#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#include "src/__support/math/range_reduction_double_fma.h"
#else
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

namespace LIBC_NAMESPACE_DECL {

namespace math {

namespace tan_internal {

using DoubleDouble = fputil::DoubleDouble;
using DFloat128 = typename fputil::DyadicFloat<128>;

LIBC_INLINE double tan_eval(const DoubleDouble &u, DoubleDouble &result) {
  // Evaluate tan(y) = tan(x - k * (pi/128))
  // We use the degree-9 Taylor approximation:
  //   tan(y) ~ P(y) = y + y^3/3 + 2*y^5/15 + 17*y^7/315 + 62*y^9/2835
  // Then the error is bounded by:
  //   |tan(y) - P(y)| < 2^-6 * |y|^11 < 2^-6 * 2^-66 = 2^-72.
  // For y ~ u_hi + u_lo, fully expanding the polynomial and drop any terms
  // < ulp(u_hi^3) gives us:
  //   P(y) = y + y^3/3 + 2*y^5/15 + 17*y^7/315 + 62*y^9/2835 = ...
  // ~ u_hi + u_hi^3 * (1/3 + u_hi^2 * (2/15 + u_hi^2 * (17/315 +
  //                                                     + u_hi^2 * 62/2835))) +
  //        + u_lo (1 + u_hi^2 * (1 + u_hi^2 * 2/3))
  double u_hi_sq = u.hi * u.hi; // Error < ulp(u_hi^2) < 2^(-6 - 52) = 2^-58.
  // p1 ~ 17/315 + u_hi^2 62 / 2835.
  double p1 =
      fputil::multiply_add(u_hi_sq, 0x1.664f4882c10fap-6, 0x1.ba1ba1ba1ba1cp-5);
  // p2 ~ 1/3 + u_hi^2 2 / 15.
  double p2 =
      fputil::multiply_add(u_hi_sq, 0x1.1111111111111p-3, 0x1.5555555555555p-2);
  // q1 ~ 1 + u_hi^2 * 2/3.
  double q1 = fputil::multiply_add(u_hi_sq, 0x1.5555555555555p-1, 1.0);
  double u_hi_3 = u_hi_sq * u.hi;
  double u_hi_4 = u_hi_sq * u_hi_sq;
  // p3 ~ 1/3 + u_hi^2 * (2/15 + u_hi^2 * (17/315 + u_hi^2 * 62/2835))
  double p3 = fputil::multiply_add(u_hi_4, p1, p2);
  // q2 ~ 1 + u_hi^2 * (1 + u_hi^2 * 2/3)
  double q2 = fputil::multiply_add(u_hi_sq, q1, 1.0);
  double tan_lo = fputil::multiply_add(u_hi_3, p3, u.lo * q2);
  // Overall, |tan(y) - (u_hi + tan_lo)| < ulp(u_hi^3) <= 2^-71.
  // And the relative errors is:
  // |(tan(y) - (u_hi + tan_lo)) / tan(y) | <= 2*ulp(u_hi^2) < 2^-64
  result = fputil::exact_add(u.hi, tan_lo);
  return fputil::multiply_add(fputil::FPBits<double>(u_hi_3).abs().get_val(),
                              0x1.0p-51, 0x1.0p-102);
}

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
// tan(x) ~ x + x^3/3 + x^5 * 2/15 + x^7 * 17/315 + x^9 * 62/2835 +
//          + x^11 * 1382/155925 + x^13 * 21844/6081075 +
//          + x^15 * 929569/638512875 + x^17 * 6404582/10854718875
// Relative errors < 2^-127 for |u| < pi/256.
LIBC_INLINE_VAR constexpr DFloat128 TAN_COEFFS[9] = {
    {Sign::POS, -127, 0x80000000'00000000'00000000'00000000_u128}, // 1
    {Sign::POS, -129, 0xaaaaaaaa'aaaaaaaa'aaaaaaaa'aaaaaaab_u128}, // 1
    {Sign::POS, -130, 0x88888888'88888888'88888888'88888889_u128}, // 2/15
    {Sign::POS, -132, 0xdd0dd0dd'0dd0dd0d'd0dd0dd0'dd0dd0dd_u128}, // 17/315
    {Sign::POS, -133, 0xb327a441'6087cf99'6b5dd24e'ec0b327a_u128}, // 62/2835
    {Sign::POS, -134,
     0x91371aaf'3611e47a'da8e1cba'7d900eca_u128}, // 1382/155925
    {Sign::POS, -136,
     0xeb69e870'abeefdaf'e606d2e4'd1e65fbc_u128}, // 21844/6081075
    {Sign::POS, -137,
     0xbed1b229'5baf15b5'0ec9af45'a2619971_u128}, // 929569/638512875
    {Sign::POS, -138,
     0x9aac1240'1b3a2291'1b2ac7e3'e4627d0a_u128}, // 6404582/10854718875
};

// Accurate evaluation of tan for small u.
[[maybe_unused]] LIBC_INLINE DFloat128 tan_eval(const DFloat128 &u) {
  DFloat128 u_sq = fputil::quick_mul(u, u);
  return fputil::quick_mul(u, fputil::loop_polyeval(u_sq, TAN_COEFFS));
}

// Calculation a / b = a * (1/b) for DFloat128.
// Using the initial approximation of q ~ (1/b), then apply 2 Newton-Raphson
// iterations, before multiplying by a.
[[maybe_unused]] LIBC_INLINE DFloat128 newton_raphson_div(const DFloat128 &a,
                                                          DFloat128 b,
                                                          double q) {
  DFloat128 q0(q);
  LIBC_BIT_CAST_CONSTEXPR_VAR DFloat128 TWO(2.0);
  b.sign = (b.sign == Sign::POS) ? Sign::NEG : Sign::POS;
  DFloat128 q1 =
      fputil::quick_mul(q0, fputil::quick_add(TWO, fputil::quick_mul(b, q0)));
  DFloat128 q2 =
      fputil::quick_mul(q1, fputil::quick_add(TWO, fputil::quick_mul(b, q1)));
  return fputil::quick_mul(a, q2);
}
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

} // namespace tan_internal

LIBC_INLINE double tan(double x) {
  using namespace tan_internal;
  using namespace math::range_reduction_double_internal;
  using FPBits = typename fputil::FPBits<double>;
  FPBits xbits(x);

  uint16_t x_e = xbits.get_biased_exponent();

  DoubleDouble y;
  unsigned k;
  LargeRangeReduction range_reduction_large{};

  // |x| < 2^16
  if (LIBC_LIKELY(x_e < FPBits::EXP_BIAS + FAST_PASS_EXPONENT)) {
    // |x| < 2^-7
    if (LIBC_UNLIKELY(x_e < FPBits::EXP_BIAS - 7)) {
      // |x| < 2^-27: 0 <= (|tan(x)| - |x|) / |x| ~ x^2 / 3 < 2^-55.
      if (LIBC_UNLIKELY(x_e < FPBits::EXP_BIAS - 27))
        return fputil::round_small_away_from_zero(x);
      // No range reduction needed.
      k = 0;
      y.lo = 0.0;
      y.hi = x;
    } else {
      // Small range reduction.
      k = range_reduction_small(x, y);
    }
  } else {
    // Inf or NaN
    if (LIBC_UNLIKELY(x_e > 2 * FPBits::EXP_BIAS)) {
      if (xbits.is_signaling_nan()) {
        fputil::raise_except_if_required(FE_INVALID);
        return FPBits::quiet_nan().get_val();
      }
      // tan(+-Inf) = NaN
      if (xbits.get_mantissa() == 0) {
        fputil::set_errno_if_required(EDOM);
        fputil::raise_except_if_required(FE_INVALID);
      }
      return x + FPBits::quiet_nan().get_val();
    }

    // Large range reduction.
    k = range_reduction_large.fast(x, y);
  }

  DoubleDouble tan_y;
  [[maybe_unused]] double err = tan_eval(y, tan_y);

  // Look up sin(k * pi/128) and cos(k * pi/128)
#ifdef LIBC_MATH_HAS_SMALL_TABLES
  // Memory saving versions. Use 65-entry table:
  auto get_idx_dd = [](unsigned kk) -> DoubleDouble {
    unsigned idx = (kk & 64) ? 64 - (kk & 63) : (kk & 63);
    DoubleDouble ans = SIN_K_PI_OVER_128[idx];
    if (kk & 128) {
      ans.hi = -ans.hi;
      ans.lo = -ans.lo;
    }
    return ans;
  };
  DoubleDouble msin_k = get_idx_dd(k + 128);
  DoubleDouble cos_k = get_idx_dd(k + 64);
#else
  // Fast look up version, but needs 256-entry table.
  // cos(k * pi/128) = sin(k * pi/128 + pi/2) = sin((k + 64) * pi/128).
  DoubleDouble msin_k = SIN_K_PI_OVER_128[(k + 128) & 255];
  DoubleDouble cos_k = SIN_K_PI_OVER_128[(k + 64) & 255];
#endif // LIBC_MATH_HAS_SMALL_TABLES

  // After range reduction, k = round(x * 128 / pi) and y = x - k * (pi / 128).
  // So k is an integer and -pi / 256 <= y <= pi / 256.
  // Then tan(x) = sin(x) / cos(x)
  //             = sin((k * pi/128 + y) / cos((k * pi/128 + y)
  //             = (cos(y) * sin(k*pi/128) + sin(y) * cos(k*pi/128)) /
  //               / (cos(y) * cos(k*pi/128) - sin(y) * sin(k*pi/128))
  //             = (sin(k*pi/128) + tan(y) * cos(k*pi/128)) /
  //               / (cos(k*pi/128) - tan(y) * sin(k*pi/128))
  DoubleDouble cos_k_tan_y = fputil::quick_mult(tan_y, cos_k);
  DoubleDouble msin_k_tan_y = fputil::quick_mult(tan_y, msin_k);

  // num_dd = sin(k*pi/128) + tan(y) * cos(k*pi/128)
  DoubleDouble num_dd = fputil::exact_add<false>(cos_k_tan_y.hi, -msin_k.hi);
  // den_dd = cos(k*pi/128) - tan(y) * sin(k*pi/128)
  DoubleDouble den_dd = fputil::exact_add<false>(msin_k_tan_y.hi, cos_k.hi);
  num_dd.lo += cos_k_tan_y.lo - msin_k.lo;
  den_dd.lo += msin_k_tan_y.lo + cos_k.lo;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  double tan_x = (num_dd.hi + num_dd.lo) / (den_dd.hi + den_dd.lo);
  return tan_x;
#else
  // Accurate test and pass for correctly rounded implementation.

  // Accurate double-double division
  DoubleDouble tan_x = fputil::div(num_dd, den_dd);

  // Simple error bound: |1 / den_dd| < 2^(1 + floor(-log2(den_dd)))).
  uint64_t den_inv = (static_cast<uint64_t>(FPBits::EXP_BIAS + 1)
                      << (FPBits::FRACTION_LEN + 1)) -
                     (FPBits(den_dd.hi).uintval() & FPBits::EXP_MASK);

  // For tan_x = (num_dd + err) / (den_dd + err), the error is bounded by:
  //   | tan_x - num_dd / den_dd |  <= err * ( 1 + | tan_x * den_dd | ).
  double tan_err =
      err * fputil::multiply_add(FPBits(den_inv).get_val(),
                                 FPBits(tan_x.hi).abs().get_val(), 1.0);

  double err_higher = tan_x.lo + tan_err;
  double err_lower = tan_x.lo - tan_err;

  double tan_upper = tan_x.hi + err_higher;
  double tan_lower = tan_x.hi + err_lower;

  // Ziv's rounding test.
  if (LIBC_LIKELY(tan_upper == tan_lower))
    return tan_upper;

  DFloat128 u_f128;
  if (LIBC_LIKELY(x_e < FPBits::EXP_BIAS + FAST_PASS_EXPONENT))
    u_f128 = range_reduction_small_f128(x);
  else
    u_f128 = range_reduction_large.accurate();

  DFloat128 tan_u = tan_eval(u_f128);

  auto get_sin_k = [](unsigned kk) -> DFloat128 {
    unsigned idx = (kk & 64) ? 64 - (kk & 63) : (kk & 63);
    DFloat128 ans = SIN_K_PI_OVER_128_F128[idx];
    if (kk & 128)
      ans.sign = Sign::NEG;
    return ans;
  };

  // cos(k * pi/128) = sin(k * pi/128 + pi/2) = sin((k + 64) * pi/128).
  DFloat128 sin_k_f128 = get_sin_k(k);
  DFloat128 cos_k_f128 = get_sin_k(k + 64);
  DFloat128 msin_k_f128 = get_sin_k(k + 128);

  // num_f128 = sin(k*pi/128) + tan(y) * cos(k*pi/128)
  DFloat128 num_f128 =
      fputil::quick_add(sin_k_f128, fputil::quick_mul(cos_k_f128, tan_u));
  // den_f128 = cos(k*pi/128) - tan(y) * sin(k*pi/128)
  DFloat128 den_f128 =
      fputil::quick_add(cos_k_f128, fputil::quick_mul(msin_k_f128, tan_u));

  // tan(x) = (sin(k*pi/128) + tan(y) * cos(k*pi/128)) /
  //          / (cos(k*pi/128) - tan(y) * sin(k*pi/128))
  // TODO: The initial seed 1.0/den_dd.hi for Newton-Raphson reciprocal can be
  // reused from DoubleDouble fputil::div in the fast pass.
  DFloat128 result = newton_raphson_div(num_f128, den_f128, 1.0 / den_dd.hi);

  // TODO: Add assertion if Ziv's accuracy tests fail in debug mode.
  // https://github.com/llvm/llvm-project/issues/96452.
  return static_cast<double>(result);

#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_TAN_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::tan;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_TAN_H

//===-- Shared exp function -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_EXP_H
#define LLVM_LIBC_SHARED_MATH_EXP_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for exp.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP_H


#ifndef LIBC_MATH_EXP_IMPL
#define LIBC_MATH_EXP_IMPL double_eval
#endif // !LIBC_MATH_EXP_IMPL

#if LIBC_MATH_IMPL_IS(LIBC_MATH_EXP_IMPL, double_eval)
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Double-precision implementation of exp.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP_DOUBLE_EVAL_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP_DOUBLE_EVAL_H


#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#include "src/__support/math/exp_double_utils.h"
#else
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Shared utilities and tables for double-precision exponential functions.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP_UTILS_H


#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// 128-bit accurate path for double-precision exp2(x).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_ACCURATE_128_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_ACCURATE_128_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file contains the declaration of 128-bit unsigned fractional type.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FRAC128_H
#define LLVM_LIBC_SRC___SUPPORT_FRAC128_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file contains the declaration of 64-bit unsigned fractional type.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FRAC64_H
#define LLVM_LIBC_SRC___SUPPORT_FRAC64_H


namespace LIBC_NAMESPACE_DECL {

struct Frac64 : public UInt<64> {
  using UInt<64>::UInt;

  LIBC_ALWAYS_INLINE constexpr Frac64 operator~() const {
    return Frac64(~val[0]);
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 operator+(Frac64 other) const {
    return Frac64(val[0] + other.val[0]);
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 operator-(Frac64 other) const {
    return Frac64(val[0] - other.val[0]);
  }

  // Fast hi part of the 128-bit product:
  //   0 <= ((a * b) >> 64) - (Frac64(a) * Frac64(b)).val[0] <= 1.
  LIBC_ALWAYS_INLINE constexpr Frac64 operator*(Frac64 other) const {
    return Frac64(UInt<64>::quick_mul_hi(other).val);
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 &operator+=(Frac64 other) {
    *this = *this + other;
    return *this;
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 &operator-=(Frac64 other) {
    *this = *this - other;
    return *this;
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 &operator*=(Frac64 other) {
    *this = *this * other;
    return *this;
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 operator<<(size_t s) const {
    return Frac64(val[0] << s);
  }

  LIBC_ALWAYS_INLINE constexpr Frac64 operator>>(size_t s) const {
    return Frac64(val[0] >> s);
  }
};

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FRAC64_H


namespace LIBC_NAMESPACE_DECL {

struct Frac128 : public UInt<128> {
  using UInt<128>::UInt;

  // Convert Frac128 number to Frac64 with truncation.
  LIBC_INLINE constexpr Frac64 to_frac64() const { return Frac64(val[1]); }

  LIBC_INLINE constexpr explicit operator Frac64() const { return to_frac64(); }

  LIBC_INLINE constexpr Frac128 operator~() const {
    Frac128 r{};
    r.val[0] = ~val[0];
    r.val[1] = ~val[1];
    return r;
  }

  LIBC_INLINE constexpr Frac128 operator+(const Frac128 &other) const {
    UInt<128> r = UInt<128>(*this) + (UInt<128>(other));
    return Frac128(r.val);
  }

  LIBC_INLINE constexpr Frac128 operator-(const Frac128 &other) const {
    UInt<128> r = UInt<128>(*this) - (UInt<128>(other));
    return Frac128(r.val);
  }

  LIBC_INLINE constexpr Frac128 operator*(const Frac128 &other) const {
    UInt<128> r = UInt<128>::quick_mul_hi(UInt<128>(other));
    return Frac128(r.val);
  }

  LIBC_INLINE constexpr Frac128 &operator+=(const Frac128 &other) {
    *this = *this + other;
    return *this;
  }

  LIBC_INLINE constexpr Frac128 &operator-=(const Frac128 &other) {
    *this = *this - other;
    return *this;
  }

  LIBC_INLINE constexpr Frac128 &operator*=(const Frac128 &other) {
    *this = *this * other;
    return *this;
  }

  LIBC_INLINE constexpr Frac128 operator<<(size_t s) const {
    return Frac128((UInt<128>(*this) << s).val);
  }

  LIBC_INLINE constexpr Frac128 operator>>(size_t s) const {
    return Frac128((UInt<128>(*this) >> s).val);
  }
};

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FRAC128_H


namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace double_eval {

using DFloat128 = fputil::DyadicFloat<128>;

// Table of 2^(i / 16) with i = 0..15 in 128-bit fixed-point format:
// Generated by Sollya with:
// > display = hexadecimal!;
// > prec = 256;
// > for i from 0 to 15 do {
//     a = 2^(i / 16);
//     c_int = round(a * 2^127, 256, RN);
//     hi = floor(c_int * 2^(-64));
//     lo = c_int - hi * 2^64;
//     print("    Frac128({", lo, "ULL,", hi, "ULL}), // 2^(", i, "/16)");
//   };
LIBC_INLINE_VAR constexpr Frac128 EXP2_MID_FRAC128[16] = {
    // lsb = 2^-127
    Frac128({0x0000000000000000ULL, 0x8000000000000000ULL}), // 2^(0/16)
    Frac128({0xc5c95b8c2154c1b2ULL, 0x85aac367cc487b14ULL}), // 2^(1/16)
    Frac128({0xfbe4628758a53c90ULL, 0x8b95c1e3ea8bd6e6ULL}), // 2^(2/16)
    Frac128({0x0fd6d8e0ae5ac9d8ULL, 0x91c3d373ab11c336ULL}), // 2^(3/16)
    Frac128({0x46ad23182e42f6f6ULL, 0x9837f0518db8a96fULL}), // 2^(4/16)
    Frac128({0xa0911f09ebb9fdd1ULL, 0x9ef5326091a111adULL}), // 2^(5/16)
    Frac128({0x1cbd7f621710701bULL, 0xa5fed6a9b15138eaULL}), // 2^(6/16)
    Frac128({0x4980a8c8f59a2ec4ULL, 0xad583eea42a14ac6ULL}), // 2^(7/16)
    Frac128({0x597d89b3754abe9fULL, 0xb504f333f9de6484ULL}), // 2^(8/16)
    Frac128({0xa8811fb66d0faf7aULL, 0xbd08a39f580c36beULL}), // 2^(9/16)
    Frac128({0x3e2ad0c964dd9f37ULL, 0xc5672a115506daddULL}), // 2^(10/16)
    Frac128({0xe235838f95f2c6edULL, 0xce248c151f8480e3ULL}), // 2^(11/16)
    Frac128({0x39a68bb9902d3fdeULL, 0xd744fccad69d6af4ULL}), // 2^(12/16)
    Frac128({0x065895048dd333caULL, 0xe0ccdeec2a94e111ULL}), // 2^(13/16)
    Frac128({0xd02d75b3706e54fbULL, 0xeac0c6e7dd24392eULL}), // 2^(14/16)
    Frac128({0x7b9d0c7aed980fc3ULL, 0xf5257d152486cc2cULL}), // 2^(15/16)
};

// Polynomial approximation for (2^x - 1) / x:
// For x in [0, 2^-4], we approximate:
//   P(x) ~ (2^x - 1) / x
// then:
//   2^x = 1 + x * P(x).
//
// Minimax polynomial coefficients generated by Sollya with:
// > prec = 500;
// > P = fpminimax((2^x - 1)/x, 14, [|128...|], [2^(-150), 2^(-4)], fixed);
// > for i from 0 to 14 do {
//     c = coeff(P, i);
//     c_int = round(c * 2^128, 256, RN);
//     hi = floor(c_int * 2^(-64));
//     lo = c_int - hi * 2^64;
//     print("Frac128({", lo, "ULL,", hi, "ULL}), // c_", i);
//   };
// > dirtyinfnorm(2^x - (1 + x * P), [0, 2^(-4)]);
//   0x1.278a...p-139 < 2^-138.
//
// Expanding P(x) in Horner form:
//   P(x) = c_0 + x * (c_1 + x * (c_2 + ...))
// where c_k ~ (log(2))^(k+1) / (k+1)! are all positive and in (0, 1).
LIBC_INLINE_VAR constexpr Frac128 EXP2_POLY_128[15] = {
    // lsb = 2^-128
    Frac128({0xc9e3b39803f2f6afULL, 0xb17217f7d1cf79abULL}), // c_0
    Frac128({0xde2d60dd92e6c1ceULL, 0x3d7f7bff058b1d50ULL}), // c_1
    Frac128({0x99d3b15d9958cfa0ULL, 0x0e35846b82505fc5ULL}), // c_2
    Frac128({0x39977c16aee20457ULL, 0x0276556df749cee5ULL}), // c_3
    Frac128({0x41c5fda1c13b8fb1ULL, 0x005761ff9e299cc4ULL}), // c_4
    Frac128({0xb7a58759e18c05e7ULL, 0x000a184897c363c3ULL}), // c_5
    Frac128({0x3434f0e418799c8bULL, 0x0000ffe5fe2c4586ULL}), // c_6
    Frac128({0x241c41f55c65febbULL, 0x0000162c0223a5c8ULL}), // c_7
    Frac128({0x77e77364ac415ce2ULL, 0x000001b5253d395eULL}), // c_8
    Frac128({0xfe79c174054850e2ULL, 0x0000001e4cf5158bULL}), // c_9
    Frac128({0x29d719d4d61d89c9ULL, 0x00000001e8cac72dULL}), // c_10
    Frac128({0xd15314bfa6b56886ULL, 0x000000001c3bd6b4ULL}), // c_11
    Frac128({0xd8de7d5b7789dd3aULL, 0x0000000001815e5dULL}), // c_12
    Frac128({0x491912c310d5531bULL, 0x0000000000132403ULL}), // c_13
    Frac128({0x8d1d877caeba1cfcULL, 0x000000000000c220ULL}), // c_14
};

struct ExpBase192 {
  int base_exp;
  UInt<192> log2_b; // lsb = 2^(base_exp - 191)
};

// log2(e) in 192-bit fixed-point format (lsb = 2^-191), generated by Sollya
// with:
// > display = hexadecimal!;
// > prec = 500;
// > c = round(log2(exp(1)) * 2^191, 192, RN);
// > d2 = floor(c * 2^(-128));
// > c = c - d2 * 2^128;
// > d1 = floor(c * 2^(-64));
// > d0 = c - d1 * 2^64;
// > print("{", d0, ",", d1, ",", d2, "}");
LIBC_INLINE_VAR constexpr ExpBase192 LOG2_E_192 = {
    0,
    UInt<192>({
        0xeb577aa8dd695a59ULL,
        0xbe87fed0691d3e88ULL,
        0xb8aa3b295c17f0bbULL,
    }),
};

// log2(10) in 192-bit fixed-point format (lsb = 2^-190, base_exp = 1),
// generated by Sollya with:
// > display = hexadecimal!;
// > prec = 500;
// > c = round(log2(10) * 2^190, 192, RN);
// > d2 = floor(c * 2^(-128));
// > c = c - d2 * 2^128;
// > d1 = floor(c * 2^(-64));
// > d0 = c - d1 * 2^64;
// > print("{", d0, ",", d1, ",", d2, "}");
LIBC_INLINE_VAR constexpr ExpBase192 LOG2_10_192 = {
    1,
    UInt<192>({
        0xd96c55fe37b3ad4fULL,
        0x492bf6ff4dafdb4cULL,
        0xd49a784bcd1b8afeULL,
    }),
};

// Evaluate 2^(idx * 2^-4 + u) in [1, 2) as Frac128 (lsb = 2^-127) for
// idx in [0, 15] and u in [0, 2^-4) (lsb = 2^-128).
LIBC_INLINE Frac128 exp2_eval_frac128(unsigned idx, const Frac128 &u) {
  // p ~ (2^u - 1) / u
  Frac128 p = fputil::loop_polyeval(u, EXP2_POLY_128); // lsb = 2^-128

  // Reconstruction:
  //   u * p ~ 2^u - 1           (lsb = 2^-128)
  //   m     = 2^(idx * 2^-4)    (lsb = 2^-127)
  //   m + m * (u * p) ~ m * 2^u (lsb = 2^-127)
  Frac128 m = EXP2_MID_FRAC128[idx]; // lsb = 2^-127
  return m + m * (u * p);            // lsb = 2^-127
}

// Compute 2^z in 128-bit precision for a DyadicFloat<128> z with leading bit at
// bit 126 or 127 of z.mantissa, 2^-54 < |z| < 2^11 (z.exponent in
// [-181, -117]), and optional extra low limb lo (lsb = 2^(z.exponent - 64)):
//   z = k * 2^-4 + u,  0 <= u < 2^-4
//   hi = k >> 4
//   idx = k & 0x0f
//   2^z = 2^hi * EXP2_MID_FRAC128[idx] * (1 + u * P(u)).
LIBC_INLINE DFloat128 exp2_df128(const DFloat128 &z, uint64_t lo = 0) {
  // z.mantissa has lsb = 2^z.exponent, so the 2^-4 bit of |z| is at bit
  // (-4 - z.exponent) of z.mantissa, leaving
  //   shift = 128 - (-4 - z.exponent) = z.exponent + 132 bits
  // at or above 2^-4 in z.mantissa.val[1].
  // After range reduction, 2^-54 < |z| < 2^11 and z.exponent is in
  // [-181, -117], so shift is in [-49, 15].
  int shift = z.exponent + 132;
  int k = 0;
  UInt<128> frac;
  if (LIBC_LIKELY(shift > 0)) {
    // |z| >= 2^-5 (all |z| >= 2^-4, plus 2^-5 <= |z| < 2^-4 with k = 0 when
    // bit 127 of z.mantissa is 0): split
    //   |z| = k * 2^-4 + frac * 2^-132.
    // Here shift is in [1, 15] and shr = 64 - shift is in [49, 63], so all
    // 64-bit shifts below are strictly in [1, 63] (no undefined behavior).
    int shr = 64 - shift; // in [49, 63]
    // k = floor(|z| * 2^4)
    k = static_cast<int>(z.mantissa.val[1] >> shr); // lsb = 2^-4
    // Shift z.mantissa left by shift and fill the low shift bits from lo:
    frac = UInt<128>({(z.mantissa.val[0] << shift) | (lo >> shr),
                      (z.mantissa.val[1] << shift) |
                          (z.mantissa.val[0] >> shr)}); // lsb = 2^-132
  } else {
    // |z| < 2^-4: k = 0 and frac = |z| * 2^132, with -shift in [0, 49].
    frac = z.mantissa >> (-shift); // lsb = 2^-132
  }

  if (z.sign.is_neg()) {
    if (LIBC_UNLIKELY(frac.is_zero())) {
      k = -k;
    } else {
      // One's-complement negation on frac (differs from two's-complement by
      // 2^-132 = 2^-4 * lsb(u)):
      //   -|z| ~ (-k - 1) * 2^-4 + (2^-4 - (frac + 1) * 2^-132).
      frac = ~frac;
      k = ~k;
    }
  }

  // Decompose:
  //   k * 2^-4 = hi + idx * 2^-4
  // and scale frac from lsb = 2^-132 to u in [0, 2^-4) with lsb = 2^-128:
  int hi = k >> 4;                                // lsb = 1
  unsigned idx = static_cast<unsigned>(k & 0x0f); // lsb = 2^-4
  Frac128 u((frac >> 4).val);                     // lsb = 2^-128
  Frac128 m_final = exp2_eval_frac128(idx, u);    // lsb = 2^-127

  // For tiny negative inputs x = -a - a^2 / 2 (where 1 - a is an exact double),
  //   exp(x) = (1 - a) + a^3 / 3 + O(a^4)
  // is strictly greater than 1 - a by a residual that can be smaller than
  // 2^-128 (down to ~2^-155 for a = 2^-51).
  //
  // When z in (-2^-4, 0) (shift <= 0 and z < 0), the downward truncations of
  // u, u * p, and m * (u * p) bias m_final by:
  //   (-5, 0) * lsb(m_final).
  // Adding 5 shifts this error to:
  //   (0, 5) * lsb(m_final),
  // so 2^-1 * m_final is strictly above 1 - a (preserving a non-zero sticky bit
  // in all rounding modes).
  if (shift <= 0 && z.sign.is_neg())
    m_final += Frac128(5);

  // Since m_final is in [1, 2) with lsb = 2^-127, its leading bit is already
  // at bit 127, so r is normalized with exponent = hi - 127:
  DFloat128 r;
  r.sign = Sign::POS;
  r.exponent = hi - 127;
  r.mantissa = UInt<128>(m_final.val);
  return r;
}

// Compute b^x (for b = 2, e, or 10) in 128-bit precision using direct base-2
// 192-bit fixed-point range reduction. Here log2_base->log2_b holds:
//   round(log2(b) * 2^(191 - base_exp)),
// or log2_base is nullptr when b = 2.
LIBC_NOINLINE LIBC_INLINE double
exp_accurate_128(double x, const ExpBase192 *log2_base = nullptr) {
  using FPBits = fputil::FPBits<double>;
  FPBits xbits(x);
  int exp_x = xbits.get_exponent();

  // Normalize |x|'s 53-bit mantissa to [2^63, 2^64):
  uint64_t mant_x = (xbits.get_mantissa() | (1ULL << 52)) << 11;

  DFloat128 z;
  z.sign = xbits.sign();
  uint64_t w0 = 0;

  if (log2_base != nullptr) {
    // 1-limb x 3-limb product:
    //   mant_x            has lsb = 2^(exp_x - 63)
    //   log2_base->log2_b has lsb = 2^(base_exp - 191)
    //   p = mant_x * log2_base->log2_b has lsb = 2^(exp_x + base_exp - 254)
    UInt<256> p = log2_base->log2_b.ful_mul(UInt<64>(mant_x));
    // Extract the top 192 bits (p.val[3], p.val[2], p.val[1]) as
    // (z.mantissa, w0):
    z.exponent = exp_x + log2_base->base_exp - 126;
    z.mantissa = UInt<128>({p.val[2], p.val[3]}); // lsb = 2^z.exponent
    w0 = p.val[1];                                // lsb = 2^(z.exponent - 64)
  } else {
    // For b = 2, log2(b) = 1, so z = x directly:
    z.exponent = exp_x - 127;
    z.mantissa = UInt<128>({0, mant_x}); // lsb = 2^(exp_x - 127)
  }

  return static_cast<double>(exp2_df128(z, w0));
}

} // namespace double_eval
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_ACCURATE_128_H

#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

namespace LIBC_NAMESPACE_DECL {

// Rounding tests for 2^hi * (mid + lo) when the output might be denormal. We
// assume further that hi is in [-1077, -1022], 0.5 <= |mid| < 2 (with
// mid < 0 iff is_neg), |mid + lo| < 2, and |lo| << |mid|.
// Notice that, if |x| < 2^-1022,
//   double(+-2^-1022 + x) - (+-2^-1022) = double(x).
// So if we scale x up by 2^1022, we can use
//   double(+-1.0 + 2^1022 * x) - (+-1.0)
// to test how x is rounded in denormal range.
template <bool SKIP_ZIV_TEST = false>
LIBC_INLINE constexpr cpp::optional<double>
ziv_test_denorm(int hi, double mid, double lo, double err,
                bool is_neg = false) {
  using FPBits = fputil::FPBits<double>;

  // Scaling factor = 2^(hi + 1022), with biased exponent hi + 1022 + 1023.
  uint64_t scale_u = static_cast<uint64_t>(hi + 2045) << FPBits::FRACTION_LEN;
  double exp_scale = cpp::bit_cast<double>(scale_u);

  double mid_hi = mid * exp_scale;
  double lo_scaled = lo * exp_scale;

  double extra_factor = 0.0;
  int scale_down = -1022;

  // Result is denormal if |mid_hi + lo_scaled| < 1.0.
  if (is_neg) {
    if ((-1.0 - mid_hi) < lo_scaled) {
      // Extra rounding step is needed, which adds more rounding errors.
      extra_factor = -1.0;
      scale_down = -1023;
      err += 0x1.0p-52;
    }
  } else {
    if ((1.0 - mid_hi) > lo_scaled) {
      // Extra rounding step is needed, which adds more rounding errors.
      err += 0x1.0p-52;
      extra_factor = 1.0;
      scale_down = -1023;
    }
  }

  // By adding +-1.0, the results will have similar rounding points as denormal
  // outputs.
  if constexpr (SKIP_ZIV_TEST) {
    double r = extra_factor + (mid_hi + lo_scaled);
    return fputil::scale_exp2(r, scale_down);
  } else {
    double err_scaled = err * exp_scale;

    double lo_u = lo_scaled + err_scaled;
    double lo_l = lo_scaled - err_scaled;

    double upper = extra_factor + (mid_hi + lo_u);
    double lower = extra_factor + (mid_hi + lo_l);

    if (LIBC_LIKELY(upper == lower)) {
      double res = fputil::scale_exp2(upper, scale_down);
      // Fall back to the 128-bit path when res rounds to +-min_normal to
      // resolve the exact underflow boundary for all rounding modes.
      if (LIBC_UNLIKELY(FPBits(res).abs() == FPBits::min_normal()))
        return cpp::nullopt;
      return res;
    }

    return cpp::nullopt;
  }
}

namespace math {
namespace double_eval {

using fputil::DoubleDouble;
using fputil::scale_exp2;

// log(2) in double-double precision, generated by Sollya with:
// > display = hexadecimal!;
// > prec = 500;
// > hi = round(log(2), D, RN);
// > lo = round(log(2) - hi, D, RN);
// > print("{", lo, ",", hi, "};");
LIBC_INLINE_VAR constexpr DoubleDouble LOG_2_DD = {0x1.abc9e3b39803fp-56,
                                                   0x1.62e42fefa39efp-1};

// log2(e) in double-double precision, generated by Sollya with:
// > display = hexadecimal!;
// > prec = 500;
// > hi = round(log2(exp(1)), D, RN);
// > lo = round(log2(exp(1)) - hi, D, RN);
// > print("{", lo, ",", hi, "};");
LIBC_INLINE_VAR constexpr DoubleDouble LOG2_E_DD = {0x1.777d0ffda0d24p-56,
                                                    0x1.71547652b82fep+0};

// Check for exceptional cases (tiny, overflow, underflow, inf, or nan) for
// exp, exp2, and exp10. Callers have already verified that x is in the exact
// tiny, underflow, or overflow/inf/nan range for the specific function before
// calling this helper.
LIBC_NOINLINE LIBC_INLINE double set_exceptional(double x) {
  using FPBits = fputil::FPBits<double>;
  FPBits xbits(x);

  // |x| <= 0x1.0p-53 (caller has already checked the exact tiny bound):
  constexpr uint64_t TINY_BOUND = 0x3ca0'0000'0000'0000ULL;
  if (xbits.abs().uintval() <= TINY_BOUND) {
    // b^x ~ 1 + x
    return 1.0 + x;
  }

  // Negative underflow or -inf/nan (caller has already excluded
  // non-underflowing negative inputs):
  if (xbits.is_neg()) {
    // b^(-Inf) = 0
    if (xbits.is_inf())
      return 0.0;

    // b^(nan) = nan
    // Adding 0.0 to silence signaling nan.
    if (xbits.is_nan())
      return x + 0.0;

    return fputil::set_underflow<double>();
  }

  // Positive overflow or +inf/nan (caller has already checked the exact
  // overflow bound)

  // x is finite and positive
  if (xbits.uintval() < FPBits::inf().uintval())
    return fputil::set_overflow<double>();

  // x is +inf or nan
  // Adding `inf` to silence signaling nan.
  return x + FPBits::inf().get_val();
}

// Fast range-reduction rounding constants for exp, exp2, sinh, and cosh:
//
// Instead of calling fputil::nearest_integer(x * SCALE) and
// static_cast<int>(kd) (which has a serial dependency chain:
//   multiply -> roundsd/frintn -> cvttsd2si/fcvtzs),
// we fuse the scaling and rounding bias into a single FMA:
//   k_biased = fma(x, SCALE, ROUND_BIAS).
//
// Derivation of ROUND_SHIFT, ROUND_BIAS, and ROUND_MASK:
// 1) Why we cannot use 1.5 * 2^52:
//    Adding 1.5 * 2^52 (ulp = 1) relies on the hardware FMA rounding mode to
//    round z = x * SCALE to an integer. In directed rounding modes
//    (FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO), that rounds toward -inf/+inf/0
//    instead of nearest, doubling the reduced argument |u| from <= 0.5 * 2^-N
//    to <= 2^-N.
//    To round to nearest in all rounding modes, we keep F = 52 - M > 0
//    fractional bits in the 52-bit mantissa using:
//      ROUND_SHIFT = 1.5 * 2^M,
//    add +0.5 explicitly in ROUND_BIAS, and mask out the F fractional bits.
//
// 2) Choosing M = 20 (20 integer bits + 32 fractional bits):
//    For all non-overflowing/non-underflowing inputs of exp, exp2, sinh, and
//    cosh, the scaled input z = x * SCALE satisfies |z| < 2^18. To keep
//    z + 1.5 * 2^M inside the single binade:
//      [1.25 * 2^M, 1.75 * 2^M) subset [2^M, 2^(M + 1))
//    without carrying across 2^M, we need 2^18 <= 2^(M - 2), i.e., M >= 20.
//    Choosing the minimum M = 20 maximizes the fractional precision at
//    F = 52 - 20 = 32 fractional bits and aligns the binary point of k right
//    at the 32-bit word boundary (bit 32):
//      ROUND_SHIFT = 1.5 * 2^20 = 0x1.8p+20,  ulp = 2^(20 - 52) = 2^-32.
//    In k_biased = z + ROUND_BIAS:
//    - The low 32 bits [31:0] hold the 32 fractional bits in [0, 1).
//    - Bits [50:32] hold the 19-bit signed two's-complement integer k (with
//      |k| < 2^18 and sign bit at bit 50).
//
// 3) Deriving the bias (+0.5 + 2^-32):
//    Masking out the low 32 fractional bits with:
//      ROUND_MASK = 0xffff'ffff'0000'0000
//    truncates toward -inf (floor). Adding +0.5 turns floor into nearest:
//      floor(z + 0.5) = round(z).
//    However, the FMA rounds z + ROUND_BIAS at ulp = 2^-32 before the mask.
//    With only +0.5, a tiny negative input (-2^-32 < z < 0) in FE_DOWNWARD or
//    FE_TOWARDZERO would round z + (1.5 * 2^20 + 0.5) down by 1 ULP to:
//      1.5 * 2^20 + 0.5 - 2^-32,
//    which truncates to k = -1 instead of k = 0.
//    Adding +2^-32 (1 ULP at 2^20, i.e., mantissa bit 0) gives:
//      ROUND_BIAS = 1.5 * 2^20 + 0.5 + 2^-32 = 0x1.8000080000001p+20,
//    ensuring k_biased >= 1.5 * 2^20 (so k = 0 and kd = 0.0) for all
//    |x| < 2^-9 across all rounding modes.
//
// 4) Note on rounding errors:
//    Rounding the FMA at ulp(k_biased) = 2^-32 before truncating the 32
//    fractional bits gives:
//      k = floor(z + 0.5 + 2^-32 + delta),  |delta| < 2^-32.
//    Since k (extracted from bits [50:32]) and:
//      kd = (k_biased & ROUND_MASK) - ROUND_SHIFT
//    are still equal integers, the range-reduction identity remains exact; the
//    extra rounding error only shifts the half-integer rounding boundary by at
//    most 2^-31, widening the reduced argument |u| by at most a factor of
//    (1 + 2^-30) and increasing the polynomial approximation error by < 2^-90.
LIBC_INLINE_VAR constexpr double ROUND_BIAS = 0x1.8000080000001p+20;
LIBC_INLINE_VAR constexpr double ROUND_SHIFT = 0x1.8p+20;
// High 32 bits of ROUND_SHIFT = 1.5 * 2^20 = 0x1.8p+20.
LIBC_INLINE_VAR constexpr uint32_t ROUND_SHIFT_HI = 0x4138'0000U;
LIBC_BIT_CAST_CONSTEXPR_VAR double ROUND_MASK =
    cpp::bit_cast<double>(0xffff'ffff'0000'0000ULL);

} // namespace double_eval

namespace exp_fast_internal {

LIBC_INLINE_VAR constexpr int EXP_N_BITS = 7;
LIBC_INLINE_VAR constexpr double EXP_SCALE = 128.0; // 2^EXP_N_BITS = 2^7
LIBC_INLINE_VAR constexpr double EXP_SCALE_INV = 0x1.0p-7;
LIBC_INLINE_VAR constexpr int EXP_MASK = 0x7f;

// Polynomial approximation for (exp(x) - 1 - x) / x^2 on
// [-B, B] with B = 2^-8 * log(2):
//
// 1) A degree-3 minimax polynomial P0 for (exp(x) - 1 - x) / x^2 on [-B, B]
// (which minimizes the error of exp(x) - (1 + x + x^2 * P0(x)) weighted by
// 1 / x^2, i.e., relative error with respect to x^2):
// > display = hexadecimal!;
// > prec = 500;
// > B = 2^(-8) * log(2);
// > P0 = fpminimax((exp(x) - 1 - x)/x^2, 3, [|D...|], [-B, B]);
// > dirtyinfnorm(exp(x) - (1 + x + x^2 * P0), [-B, B]);
//   0x1.4362...p-64 < 2^-63.
//
// Some explanation for the errors (from Chebyshev polynomials):
// Because P0 minimizes |(exp(x) - 1 - x) / x^2 - P0(x)|, its error is governed
// by the degree-4 Chebyshev polynomial:
//   T_4(x / B) = 8*(x / B)^4 - 8*(x / B)^2 + 1
// approximating the leading omitted Taylor term x^4 / 720, with magnitude:
//   B^4 / (720 * 8).
// Multiplying by x^2 gives an absolute error of:
//   x^2 * B^4 / (720 * 8) * T_4(x / B),
// peaking at x = +-B with:
//   B^6 / (720 * 8) ~ 0x1.4309...p-64 < 2^-63.
//
// 2) If we instead minimize the absolute error of exp(x) - (1 + x + P(x))
// directly on [-B, B] with monomials [|2, 3, 4, 5|]:
// > P = fpminimax(exp(x) - 1 - x, [|2, 3, 4, 5|], [|D...|], [-B, B],
//                 absolute);
// > dirtyinfnorm(exp(x) - (1 + x + P), [-B, B]);
//   0x1.8e05...p-66 < 2^-65.
//
// Some explanation for the better errors from Chebyshev polynomials:
// The free x^2 and x^4 coefficients in P(x) approximate the omitted x^6 / 720
// term on [-B, B] subject to vanishing at x = 0. Setting t = (x / B)^2 in
// [0, 1], this is equivalent to approximating t^3 on [0, 1] by:
//   a_2 * t^2 + a_1 * t
// vanishing at t = 0.
// The degree-3 Chebyshev polynomial:
//   T_3(z) = 4*z^3 - 3*z
// has a root at z = -sqrt(3)/2 and three alternating extrema +-1 on
// [-sqrt(3)/2, 1] at z = -1/2, 1/2, 1.
// Mapping t in [0, 1] affinely onto z in [-sqrt(3)/2, 1] via:
//   z = ((2 + sqrt(3)) / 2) * t - sqrt(3) / 2
// gives an error curve T_3(z) that vanishes at t = 0 and equioscillates three
// times on (0, 1], with leading coefficient:
//   4 * ((2 + sqrt(3)) / 2)^3 = (2 + sqrt(3))^3 / 2.
// Dividing by this leading coefficient gives a maximum error on [-B, B] of:
//   (2 / (2 + sqrt(3))^3) * B^6 / 720 = 2 * (2 - sqrt(3))^3 * B^6 / 720
//                                     ~ 0x1.8dba...p-66 < 2^-65,
// reducing the maximum error compared to P0 by:
//   (2 + sqrt(3))^3 / 16 > 3x.
LIBC_INLINE_VAR constexpr double EXP_P_COEFFS[4] = {
    0x1.ffffffffffdbdp-2, // p_0
    0x1.555555555543dp-3, // p_1
    0x1.55555cf16d6eep-5, // p_2
    0x1.111116782220ap-7, // p_3
};

// Splitting -2^-7 * log(2) ~ hi + lo with 35-bit-precision hi part so that
// kd * MLOG_2_EXP2_HI is exact for |kd| < 2^18:
// > hi = round(-2^-7 * log(2), 35, RN);
// > lo = round(-2^-7 * log(2) - hi, D, RN);
LIBC_INLINE_VAR constexpr double MLOG_2_EXP2_HI = -0x1.62e42fefcp-8;
LIBC_INLINE_VAR constexpr double MLOG_2_EXP2_MID = 0x1.c610ca86c3899p-44;

} // namespace exp_fast_internal

namespace double_eval {

#if !defined(LIBC_MATH_HAS_SKIP_ACCURATE_PASS) ||                              \
    !defined(LIBC_MATH_HAS_SMALL_TABLES)
using exp_fast_internal::EXP_MASK;
using exp_fast_internal::EXP_N_BITS;
using exp_fast_internal::EXP_P_COEFFS;
using exp_fast_internal::EXP_SCALE;
using exp_fast_internal::EXP_SCALE_INV;
using exp_fast_internal::MLOG_2_EXP2_HI;
using exp_fast_internal::MLOG_2_EXP2_MID;
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS || !LIBC_MATH_HAS_SMALL_TABLES

// Fixed-point splitting constants (ulp = 2^-18, 2^-30) and pre-split
// 12-bit + 53-bit logarithm constants for exact non-FMA multiplication without
// Veltkamp splitting:
LIBC_INLINE_VAR constexpr double SPLIT_18 = 0x1.8p34; // 1.5 * 2^(-18 + 52)
LIBC_INLINE_VAR constexpr double SPLIT_30 = 0x1.8p22; // 1.5 * 2^(-30 + 52)

// Splitting log(2) ~ hi + lo with 12-bit-precision hi part.
// > hi = round(log(2), 12, RN);
// > lo = round(log(2) - hi, D, RN);
LIBC_INLINE_VAR constexpr double LOG_2_HI_12 = 0x1.62ep-1;
LIBC_INLINE_VAR constexpr double LOG_2_LO_12 = 0x1.0bfbe8e7bcd5ep-15;

// Error bounds for double precision fast path (N = 7, Ziv failure rate <
// 0.05%):
LIBC_INLINE_VAR constexpr double EXP_ERR_D = 0x1.4p-62;
LIBC_INLINE_VAR constexpr double EXP2_ERR_D = 0x1.0p-64;

// Lookup table for 2^(i * 2^-7) with i = 0..127.
// Generated by Sollya with:
// > for i from 0 to 127 do {
//     a = 2^(i * 2^-7);
//     b = round(a, D, RN);
//     c = round(a - b, D, RN);
//     print("{", c, ",", b, "},");
//   };
LIBC_INLINE_VAR constexpr DoubleDouble EXP2_MID[128] = {
    {0, 0x1p0},
    {0x1.b61299ab8cdb7p-54, 0x1.0163da9fb3335p0},
    {-0x1.19083535b085dp-56, 0x1.02c9a3e778061p0},
    {-0x1.0a31c1977c96ep-54, 0x1.04315e86e7f85p0},
    {0x1.d73e2a475b465p-55, 0x1.059b0d3158574p0},
    {-0x1.c91dfe2b13c27p-55, 0x1.0706b29ddf6dep0},
    {0x1.186be4bb284ffp-57, 0x1.0874518759bc8p0},
    {0x1.1487818316136p-54, 0x1.09e3ecac6f383p0},
    {0x1.8a62e4adc610bp-54, 0x1.0b5586cf9890fp0},
    {0x1.01edc16e24f71p-54, 0x1.0cc922b7247f7p0},
    {0x1.03a1727c57b53p-59, 0x1.0e3ec32d3d1a2p0},
    {-0x1.b9bedc44ebd7bp-57, 0x1.0fb66affed31bp0},
    {-0x1.6c51039449b3ap-54, 0x1.11301d0125b51p0},
    {-0x1.1b514b36ca5c7p-58, 0x1.12abdc06c31ccp0},
    {-0x1.32fbf9af1369ep-54, 0x1.1429aaea92dep0},
    {0x1.2406ab9eeab0ap-55, 0x1.15a98c8a58e51p0},
    {-0x1.19041b9d78a76p-55, 0x1.172b83c7d517bp0},
    {-0x1.11023d1970f6cp-54, 0x1.18af9388c8deap0},
    {0x1.e5b4c7b4968e4p-55, 0x1.1a35beb6fcb75p0},
    {-0x1.95386352ef607p-54, 0x1.1bbe084045cd4p0},
    {0x1.e016e00a2643cp-54, 0x1.1d4873168b9aap0},
    {-0x1.1df98027bb78cp-54, 0x1.1ed5022fcd91dp0},
    {0x1.dc775814a8495p-55, 0x1.2063b88628cd6p0},
    {0x1.2a97e9494a5eep-55, 0x1.21f49917ddc96p0},
    {0x1.9b07eb6c70573p-54, 0x1.2387a6e756238p0},
    {0x1.ac155bef4f4a4p-55, 0x1.251ce4fb2a63fp0},
    {0x1.2bd339940e9d9p-55, 0x1.26b4565e27cddp0},
    {-0x1.a4c3a8c3f0d7ep-54, 0x1.284dfe1f56381p0},
    {0x1.612e8afad1255p-55, 0x1.29e9df51fdee1p0},
    {-0x1.10adcd6381aa4p-59, 0x1.2b87fd0dad99p0},
    {0x1.0024754db41d5p-54, 0x1.2d285a6e4030bp0},
    {0x1.1ca0f45d52383p-56, 0x1.2ecafa93e2f56p0},
    {0x1.6f46ad23182e4p-55, 0x1.306fe0a31b715p0},
    {0x1.a9ce78e18047cp-55, 0x1.32170fc4cd831p0},
    {0x1.32721843659a6p-54, 0x1.33c08b26416ffp0},
    {-0x1.b5cee5c4e4628p-55, 0x1.356c55f929ff1p0},
    {-0x1.63aeabf42eae2p-54, 0x1.371a7373aa9cbp0},
    {-0x1.e958d3c9904bdp-54, 0x1.38cae6d05d866p0},
    {-0x1.5e436d661f5e3p-56, 0x1.3a7db34e59ff7p0},
    {-0x1.efff8375d29c3p-54, 0x1.3c32dc313a8e5p0},
    {0x1.ada0911f09ebcp-55, 0x1.3dea64c123422p0},
    {-0x1.7d023f956f9f3p-54, 0x1.3fa4504ac801cp0},
    {-0x1.ef3691c309278p-58, 0x1.4160a21f72e2ap0},
    {-0x1.1c7dde35f7999p-55, 0x1.431f5d950a897p0},
    {0x1.89b7a04ef80dp-59, 0x1.44e086061892dp0},
    {0x1.c944bd1648a76p-54, 0x1.46a41ed1d0057p0},
    {0x1.3c1a3b69062fp-56, 0x1.486a2b5c13cdp0},
    {0x1.9cb62f3d1be56p-54, 0x1.4a32af0d7d3dep0},
    {0x1.d4397afec42e2p-56, 0x1.4bfdad5362a27p0},
    {0x1.8ecdbbc6a7833p-54, 0x1.4dcb299fddd0dp0},
    {-0x1.4b309d25957e3p-54, 0x1.4f9b2769d2ca7p0},
    {-0x1.f768569bd93efp-55, 0x1.516daa2cf6642p0},
    {-0x1.07abe1db13cadp-55, 0x1.5342b569d4f82p0},
    {-0x1.d689cefede59bp-55, 0x1.551a4ca5d920fp0},
    {0x1.9bb2c011d93adp-54, 0x1.56f4736b527dap0},
    {0x1.295e15b9a1de8p-55, 0x1.58d12d497c7fdp0},
    {0x1.6324c054647adp-54, 0x1.5ab07dd485429p0},
    {0x1.c4b1b816986a2p-60, 0x1.5c9268a5946b7p0},
    {0x1.ba6f93080e65ep-54, 0x1.5e76f15ad2148p0},
    {-0x1.3e2429b56de47p-54, 0x1.605e1b976dc09p0},
    {-0x1.383c17e40b497p-54, 0x1.6247eb03a5585p0},
    {-0x1.c483c759d8933p-55, 0x1.6434634ccc32p0},
    {-0x1.bb60987591c34p-54, 0x1.6623882552225p0},
    {0x1.038ae44f73e65p-57, 0x1.68155d44ca973p0},
    {-0x1.bdd3413b26456p-54, 0x1.6a09e667f3bcdp0},
    {-0x1.2895667ff0b0dp-56, 0x1.6c012750bdabfp0},
    {-0x1.bbe3a683c88abp-57, 0x1.6dfb23c651a2fp0},
    {-0x1.83c0f25860ef6p-55, 0x1.6ff7df9519484p0},
    {-0x1.16e4786887a99p-55, 0x1.71f75e8ec5f74p0},
    {-0x1.0a8d96c65d53cp-54, 0x1.73f9a48a58174p0},
    {-0x1.0245957316dd3p-54, 0x1.75feb564267c9p0},
    {0x1.866b80a02162dp-54, 0x1.780694fde5d3fp0},
    {-0x1.41577ee04992fp-55, 0x1.7a11473eb0187p0},
    {0x1.f124cd1164dd6p-54, 0x1.7c1ed0130c132p0},
    {0x1.05d02ba15797ep-56, 0x1.7e2f336cf4e62p0},
    {-0x1.27c86626d972bp-54, 0x1.80427543e1a12p0},
    {-0x1.d4c1dd41532d8p-54, 0x1.82589994cce13p0},
    {-0x1.8d684a341cdfbp-55, 0x1.8471a4623c7adp0},
    {-0x1.fc6f89bd4f6bap-54, 0x1.868d99b4492edp0},
    {0x1.994c2f37cb53ap-54, 0x1.88ac7d98a6699p0},
    {0x1.6e9f156864b27p-54, 0x1.8ace5422aa0dbp0},
    {-0x1.0d55e32e9e3aap-56, 0x1.8cf3216b5448cp0},
    {0x1.5cc13a2e3976cp-55, 0x1.8f1ae99157736p0},
    {-0x1.dd6792e582524p-54, 0x1.9145b0b91ffc6p0},
    {-0x1.75fc781b57ebcp-57, 0x1.93737b0cdc5e5p0},
    {-0x1.64b7c96a5f039p-56, 0x1.95a44cbc8520fp0},
    {-0x1.d185b7c1b85d1p-54, 0x1.97d829fde4e5p0},
    {-0x1.173bd91cee632p-54, 0x1.9a0f170ca07bap0},
    {0x1.c7c46b071f2bep-56, 0x1.9c49182a3f09p0},
    {0x1.824ca78e64c6ep-56, 0x1.9e86319e32323p0},
    {-0x1.359495d1cd533p-54, 0x1.a0c667b5de565p0},
    {0x1.6305c7ddc36abp-54, 0x1.a309bec4a2d33p0},
    {-0x1.d2f6edb8d41e1p-54, 0x1.a5503b23e255dp0},
    {0x1.bcb7ecac563c7p-54, 0x1.a799e1330b358p0},
    {0x1.0fac90ef7fd31p-54, 0x1.a9e6b5579fdbfp0},
    {-0x1.f9234cae76cdp-55, 0x1.ac36bbfd3f37ap0},
    {0x1.7a1cd345dcc81p-54, 0x1.ae89f995ad3adp0},
    {-0x1.bdef54c80e425p-54, 0x1.b0e07298db666p0},
    {-0x1.2805e3084d708p-57, 0x1.b33a2b84f15fbp0},
    {-0x1.c71dfbbba6de3p-54, 0x1.b59728de5593ap0},
    {-0x1.5584f7e54ac3bp-56, 0x1.b7f76f2fb5e47p0},
    {-0x1.efcd30e54292ep-54, 0x1.ba5b030a1064ap0},
    {0x1.23dd07a2d9e84p-55, 0x1.bcc1e904bc1d2p0},
    {-0x1.efdca3f6b9c73p-54, 0x1.bf2c25bd71e09p0},
    {0x1.11065895048ddp-55, 0x1.c199bdd85529cp0},
    {0x1.b4537e083c60ap-54, 0x1.c40ab5fffd07ap0},
    {0x1.2884dff483cadp-54, 0x1.c67f12e57d14bp0},
    {0x1.1acbc48805c44p-56, 0x1.c8f6d9406e7b5p0},
    {0x1.503cbd1e949dbp-56, 0x1.cb720dcef9069p0},
    {-0x1.dd83b53829d72p-55, 0x1.cdf0b555dc3fap0},
    {-0x1.cbc3743797a9cp-54, 0x1.d072d4a07897cp0},
    {-0x1.d487b719d8578p-54, 0x1.d2f87080d89f2p0},
    {0x1.2ed02d75b3707p-55, 0x1.d5818dcfba487p0},
    {-0x1.11ec18beddfe8p-54, 0x1.d80e316c98398p0},
    {0x1.c2300696db532p-54, 0x1.da9e603db3285p0},
    {0x1.2da5778f018c3p-54, 0x1.dd321f301b46p0},
    {-0x1.1a5cd4f184b5cp-54, 0x1.dfc97337b9b5fp0},
    {-0x1.7b627817a1496p-54, 0x1.e264614f5a129p0},
    {0x1.39e8980a9cc8fp-55, 0x1.e502ee78b3ff6p0},
    {0x1.2d522ca0c8de2p-54, 0x1.e7a51fbc74c83p0},
    {-0x1.e9c23179c2893p-54, 0x1.ea4afa2a490dap0},
    {-0x1.c93f3b411ad8cp-54, 0x1.ecf482d8e67f1p0},
    {0x1.dc7f486a4b6bp-54, 0x1.efa1bee615a27p0},
    {0x1.3a1a5bf0d8e43p-54, 0x1.f252b376bba97p0},
    {0x1.9d3e12dd8a18bp-54, 0x1.f50765b6e454p0},
    {-0x1.dbb12d006350ap-54, 0x1.f7bfdad9cbe14p0},
    {0x1.74853f3a5931ep-55, 0x1.fa7c1819e90d8p0},
    {0x1.2eb74966579e7p-57, 0x1.fd3c22b8f71f1p0},
};

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
// Cold path for scaling and rounding:
//   2^hi * (r_hi + r_lo) ~ b^x
// when the result may be subnormal (hi <= -1022). Falls back to 128-bit
// evaluation exp_accurate_128(x, log2_base) if Ziv's denormal rounding test
// fails.
//
// Input expectations:
//   - x: original input in the non-overflowing/non-underflowing range of b^x.
//   - hi: integer exponent k >> 7 in [-1075, -1022].
//   - r_hi, lo_u: high part and upper-bounded low part (r_lo + err_d) of the
//     unscaled mantissa:
//       2^(idx / 2^7) * exp(u) in [1 - 2^-8, 2),
//     with |lo_u - err_d| << r_hi.
//   - err_d: Ziv error bound on r_hi + r_lo.
//   - log2_base: pointer to 192-bit log2(b) table (or nullptr when b = 2).
LIBC_NOINLINE LIBC_INLINE double
exp_denorm(double x, int hi, double r_hi, double lo_u, double err_d,
           const ExpBase192 *log2_base = nullptr) {
  using FPBits = fputil::FPBits<double>;
  // Exact subnormal power of 2 when x is an integer in [-1074, -1022].
  if (log2_base == nullptr && LIBC_UNLIKELY(static_cast<double>(hi) == x))
    return FPBits(uint64_t(1) << (hi + 1074)).get_val();

  if (auto r_denorm = ziv_test_denorm(hi, r_hi, lo_u - err_d, err_d);
      LIBC_LIKELY(r_denorm.has_value())) {
    double res = r_denorm.value();
    if (LIBC_UNLIKELY(FPBits(res).is_normal()))
      return res;

    fputil::set_errno_if_required(ERANGE);
    fputil::raise_underflow_except_if_required<double>();
    return res;
  }
  return exp_accurate_128(x, log2_base);
}
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

// Result of exp2_mant_eval:
//   exp2_mid * exp(u) ~ r_hi + r_lo
// with Ziv's upper and lower bounds:
//   lo_u = r_lo + err_d
//   lo_l = r_lo - err_d
struct Exp2MantResult {
  double r_hi;
  double lo_u;
  double lo_l;
};

// Evaluate:
//   exp2_mid * exp(u) ~ exp2_mid * (1 + u + u^2 * P(u))
// in double-double precision, returning r_hi and Ziv's bounds lo_u and lo_l.
//
// Input expectations:
//   - exp2_mid: 1 <= |exp2_mid.hi| < 2 (with sign applied for negative
//     outputs) and |exp2_mid.lo| <= 2^-53 * |exp2_mid.hi|.
//   - u: reduced argument:
//       u = u.hi + u.lo
//     with |u.hi + u.lo| <= 2^-8 * log(2) and |u.lo + u^2 * P(u)| < 2^-18.
//     On targets without FMA,
//       lsb(u.hi) >= 2^-30 and |u.lo| < 2^-18
//     so that m_hi * u.hi is exact in double.
//   - err_d: Ziv error bound on the double-double approximation r_hi + r_lo.
//   - LARGE_U_LO: on FMA targets, set to true when |u.lo| is too large to
//     drop the cross-terms u.hi * u.lo and 0.5 * u.hi^2 * u.lo in
//     exp(u.hi + u.lo).
template <bool LARGE_U_LO = false>
LIBC_ALWAYS_INLINE Exp2MantResult exp2_mant_eval(
    const DoubleDouble &exp2_mid, const DoubleDouble &u, double err_d,
    const double (&p_coeffs)[4] = exp_fast_internal::EXP_P_COEFFS) {
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // Decompose exp2_mid * (1 + u + u^2 * P(u)) ~ r_hi + (r_lo + tail):
  //   r_hi + r_lo = exp2_mid.hi * (1 + u.hi)
  //   tail        = exp2_mid.hi * (u.lo + u^2 * P(u))
  //                 + exp2_mid.lo * (1 + u.hi)
  // where the omitted term:
  //   exp2_mid.lo * (u.lo + u^2 * P(u))
  // is bounded by 2^(-54 - 18) = 2^-72 and absorbed into err_d.

  // p ~ (exp(u.hi) - 1 - u.hi) / u.hi^2
  double u2 = u.hi * u.hi;
  double p = fputil::estrin_polyeval(u.hi, p_coeffs);
  double u_lo = u.lo;
  if constexpr (LARGE_U_LO) {
    // Keep cross-terms from exp(u.hi + u.lo) ~ exp(u.hi) * (1 + u.lo):
    //   exp(u.hi + u.lo) ~ 1 + u.hi + u.lo * (1 + u.hi)
    //                      + u.hi^2 * (P(u.hi) + 0.5 * u.lo)
    p = fputil::multiply_add(0.5, u.lo, p);
    u_lo = fputil::multiply_add(u.hi, u.lo, u.lo);
  }

  // r_hi = round(exp2_mid.hi * (1 + u.hi))
  double r_hi = fputil::multiply_add(exp2_mid.hi, u.hi, exp2_mid.hi);
  // mid_lo ~ exp2_mid.lo * (1 + u.hi)
  double mid_lo = fputil::multiply_add(exp2_mid.lo, u.hi, exp2_mid.lo);
  // poly_lo ~ u_lo + u.hi^2 * p
  double poly_lo = fputil::multiply_add(u2, p, u_lo);

  // Fold +/-err_d into mid_lo so tail_u, tail_l, and r_lo can be evaluated in
  // parallel:
  //   mid_u = mid_lo + err_d
  //   mid_l = mid_lo - err_d
  double mid_u = mid_lo + err_d;
  double mid_l = mid_lo - err_d;
  // tail_{u,l} ~ exp2_mid.hi * (u.lo + u^2 * P(u)) + exp2_mid.lo * (1 + u.hi)
  //              +/- err_d
  double tail_u = fputil::multiply_add(exp2_mid.hi, poly_lo, mid_u);
  double tail_l = fputil::multiply_add(exp2_mid.hi, poly_lo, mid_l);
  // r_lo = exp2_mid.hi * (1 + u.hi) - r_hi (exact to within 2^-105)
  double r_lo = fputil::multiply_add(exp2_mid.hi, u.hi, exp2_mid.hi - r_hi);

  // lo_{u,l} ~ r_lo + tail +/- err_d
  double lo_u = r_lo + tail_u;
  double lo_l = r_lo + tail_l;
  return {r_hi, lo_u, lo_l};
#else
  double u_sum = u.hi + u.lo;
  // p ~ (exp(u) - 1 - u) / u^2
  double u2 = u_sum * u_sum;
  double p = fputil::estrin_polyeval(u_sum, p_coeffs);

  // Split exp2_mid = m_hi + m_lo with lsb(m_hi) >= 2^-22 and |m_lo| < 2^-22:
  LIBC_BIT_CAST_CONSTEXPR_VAR double HI_MASK_22 =
      cpp::bit_cast<double>(0xffff'ffff'c000'0000ULL);
  double m_hi = fputil::fp_and(exp2_mid.hi, HI_MASK_22); // lsb = 2^-22
  double m_lo = (exp2_mid.hi - m_hi) + exp2_mid.lo;

  // Since lsb(u.hi) >= 2^-30 and |r_hi| is in [1 - 2^-8, 2), both:
  //   m_hi * u.hi  and  r_hi = m_hi * (1 + u.hi)
  // are exact:
  double prod_hi = m_hi * u.hi; // exact, lsb = 2^-52
  double r_hi = m_hi + prod_hi; // exact

  // poly_lo ~ u.lo + u^2 * P(u)
  double u2_p = u2 * p;
  double poly_lo = u.lo + u2_p;

  // r_lo ~ exp2_mid.hi * (u.lo + u^2 * P(u)) + m_lo * (1 + u.hi)
  double l0 = exp2_mid.hi * poly_lo;
  double l1 = m_lo * (1.0 + u.hi);
  double r_lo = l0 + l1;

  // lo_{u,l} = r_lo +/- err_d
  double lo_u = r_lo + err_d;
  double lo_l = r_lo - err_d;
  return {r_hi, lo_u, lo_l};
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE
}

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
// Evaluate:
//   b^x = 2^hi * 2^(idx / 2^7) * exp(u)
// in double-double precision and apply Ziv's rounding test, falling back to
// exp_denorm (when hi <= -1022) or exp_accurate_128 (when Ziv's test fails).
//
// Input expectations:
//   - x: original input after filtering out small, overflow, underflow, and
//     Inf/NaN cases.
//   - u: reduced argument:
//       u.hi + u.lo ~ x * log(b) - k * 2^-7 * log(2)
//     with |u.hi + u.lo| <= 2^-8 * log(2). On targets without FMA,
//       lsb(u.hi) >= 2^-30 and |u.lo| < 2^-18
//     so that exp2_mant_eval's m_hi * u.hi is exact in double.
//   - hi: integer exponent k >> 7 in [-1075, 1024].
//     When hi == 1024, k = 1024 * 2^7 so
//       idx = 0 (exp2_mid = 1.0) and u < -2^-46 < 0,
//     since x is strictly below the overflow threshold, which keeps upper in
//     [1 - 2^-8, 1) with unbiased exponent -1 (biased exponent 1022). Adding
//     hi = 1024 in scale_exp2(upper, hi) then produces biased exponent 2046
//     (unbiased exponent 1023) without overflowing.
//   - idx: table index k & 0x7f in [0, 127].
//   - err_d: Ziv error bound on exp2_mant_eval's double-double output.
//   - log2_base: pointer to 192-bit log2(b) table (or nullptr when b = 2).
LIBC_ALWAYS_INLINE double exp2_eval(double x, const DoubleDouble &u, int hi,
                                    unsigned idx, double err_d = EXP2_ERR_D,
                                    const ExpBase192 *log2_base = nullptr) {
  Exp2MantResult m = exp2_mant_eval(EXP2_MID[idx], u, err_d);

  // Ziv's rounding test in the current rounding mode:
  double upper = m.r_hi + m.lo_u;
  double lower = m.r_hi + m.lo_l;

  if (LIBC_LIKELY(upper == lower && hi > -1022))
    return scale_exp2(upper, hi);

  if (LIBC_UNLIKELY(hi <= -1022))
    return exp_denorm(x, hi, m.r_hi, m.lo_u, err_d, log2_base);

  return exp_accurate_128(x, log2_base);
}

#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

} // namespace double_eval
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP_UTILS_H

#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS

namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace double_eval {

LIBC_ALWAYS_INLINE double exp(double x) {
  using FPBits = fputil::FPBits<double>;
  FPBits xbits(x);

  uint64_t x_u = xbits.uintval();
  uint64_t x_abs = xbits.abs().uintval();

  // Bound constants (with biased exponent and mantissa bits):
  // - Tiny bound: 2^-53 = 0x1.0p-53 (for |x| < 2^-53, exp(x) rounds to 1.0 + x)
  constexpr uint64_t TINY_BOUND = 0x3ca0'0000'0000'0000ULL;
  // - Overflow bound:
  //   > round(log(2^1023 * (2 - 2^-52)), D, RU) = 0x1.62e42fefa39f0p+9
  //   > round(log(2^1023 * (2 - 2^-52)), D, RD) = 0x1.62e42fefa39efp+9
  //   > round(log(2^1023 * (2 - 2^-52)), D, RN) = 0x1.62e42fefa39efp+9
  //   > round(exp(0x1.62e42fefa39f0p+9), D, RN) = +inf
  constexpr uint64_t OVERFLOW_BOUND = 0x4086'2e42'fefa'39f0ULL;
  // -0x1.62e42fefa39f0p+9:
  constexpr uint64_t NEG_OVERFLOW_BOUND = 0xc086'2e42'fefa'39f0ULL;
  // - Underflow bound: min denormal number / 2 = 2^-1075
  //   > round(log(2^-1075), D, RN) = -0x1.74910d52d3052p+9
  constexpr uint64_t UNDERFLOW_BOUND = 0xc087'4910'd52d'3052ULL;

  // Normal range: 2^-53 <= |x| < 0x1.62e42fefa39f0p+9.
  if (LIBC_UNLIKELY(x_abs - TINY_BOUND >= OVERFLOW_BOUND - TINY_BOUND)) {
    // Exclude non-underflowing negative inputs in
    // (UNDERFLOW_BOUND, NEG_OVERFLOW_BOUND].
    if (LIBC_LIKELY(x_u < NEG_OVERFLOW_BOUND || x_u >= UNDERFLOW_BOUND))
      return set_exceptional(x);
  }

  // Now -0x1.74910d52d3052p+9 < x <= -0x1.0p-53 or
  //      0x1.0p-53 <= x < 0x1.62e42fefa39f0p+9.

  // Range reduction:
  // Let x = k * (log(2) / 2^N) + u
  // in which:
  //   k   = round(x * 2^N * log2(e))
  //   hi  = k >> N
  //   idx = k & (2^N - 1)
  // then:
  //   exp(x) = 2^hi * 2^(idx / 2^N) * exp(u).
  //
  // Using ROUND_BIAS, ROUND_SHIFT, and ROUND_MASK (see exp_utils.h), we compute
  // k_biased = fma(x, LOG2_E_SCALE, ROUND_BIAS) and extract in parallel:
  //   kd  = (k_biased & ROUND_MASK) - ROUND_SHIFT
  //   hi  = (int32_t)(k_bits >> 19) >> (13 + N)
  //   idx = (k_bits >> 32) & (2^N - 1).
  constexpr double LOG2_E_SCALE = EXP_SCALE * LOG2_E_DD.hi;

  double k_biased = fputil::multiply_add(x, LOG2_E_SCALE, ROUND_BIAS);
  double kd = fputil::fp_and(k_biased, ROUND_MASK) - ROUND_SHIFT;
  uint64_t k_bits = cpp::bit_cast<uint64_t>(k_biased);

  int hi = static_cast<int32_t>(k_bits >> 19) >> (13 + EXP_N_BITS);
  unsigned idx = static_cast<unsigned>(k_bits >> 32) & EXP_MASK;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  double t1 = fputil::multiply_add(kd, MLOG_2_EXP2_HI, x); // exact
  double u = fputil::multiply_add(kd, MLOG_2_EXP2_MID, t1);
  return exp2_eval(x, u, hi, idx);
#else // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // With FMA, we use the full 53-bit:
  //   MLOG_2_HI_53 = -2^-7 * log(2) = -LOG_2_DD.hi * EXP_SCALE_INV (lsb =
  //   2^-60)
  // to compute:
  //   u = x - k * 2^-7 * log(2) ~ t1 + d
  // where:
  //   t1 = fma(kd, MLOG_2_HI_53, x)
  //   d  = kd * MLOG_2_LO_53         (|d| < 2^18 * 2^-62 = 2^-44).
  //
  // For k != 0, |x| >= 2^-8 * log(2) > 2^-9 so lsb(x) >= 2^-61, and since kd is
  // an integer, lsb(kd * MLOG_2_HI_53) >= 2^-60. Because |t1| < 2^-8, every
  // non-zero bit of x + kd * MLOG_2_HI_53 lies in [2^-61, 2^-9] (at most 53
  // bits), so:
  //   t1 = fma(kd, MLOG_2_HI_53, x)
  // is exact.
  //
  // In exp2_eval, P(u.hi) is evaluated at u.hi = t1 alone. Writing:
  //   exp(t1 + d) = exp(t1) * exp(d)
  //               ~ (1 + t1 + t1^2 * P(t1)) * (1 + d)
  //               ~ 1 + t1 + d * (1 + t1) + t1^2 * P(t1),
  // we fold the linear cross-term t1 * d into:
  //   u.lo = fma(t1, d, d),
  // bounding the omitted term:
  //   |t1^2 * P(t1) * d| < 2^-63.
  constexpr double MLOG_2_HI_53 = -LOG_2_DD.hi * EXP_SCALE_INV;
  constexpr double MLOG_2_LO_53 = -LOG_2_DD.lo * EXP_SCALE_INV;

  double t1 = fputil::multiply_add(kd, MLOG_2_HI_53, x); // exact
  double d = kd * MLOG_2_LO_53;
  double u_lo = fputil::multiply_add(t1, d, d);
  DoubleDouble u = {u_lo, t1};
#else  // !LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // Without FMA, we use a 35-bit-precision high part MLOG_2_EXP2_HI (with lsb =
  // 2^-42) so that:
  //   kd * MLOG_2_EXP2_HI
  // has at most 18 + 35 = 53 significant bits and is exact in double precision
  // for |kd| < 2^18, and:
  //   t1 = x + kd * MLOG_2_EXP2_HI
  // is exact by Sterbenz's lemma.
  //
  // We then split t1 at 2^-30 before adding t2 = kd * MLOG_2_EXP2_MID:
  //   u_hi  = (t1 + SPLIT_30) - SPLIT_30   (exact, lsb = 2^-30)
  //   t1_lo = t1 - u_hi                    (exact, |t1_lo| <= 2^-31)
  //   u_lo  = t1_lo + t2                   (|u_lo| < 2^-26).
  // This gives lsb(u_hi) >= 2^-30 so that m_hi * u_hi is exact in exp2_eval,
  // while keeping |u_lo| < 2^-26 so the rounding error of:
  //   u_lo = t1_lo + t2
  // is bounded by 2^(-26 - 53) = 2^-79.
  double t1 = fputil::multiply_add(kd, MLOG_2_EXP2_HI, x); // exact
  double t2 = kd * MLOG_2_EXP2_MID;
  double u_hi = (t1 + SPLIT_30) - SPLIT_30; // exact, lsb = 2^-30
  double t1_lo = t1 - u_hi;                 // exact
  double u_lo = t1_lo + t2;
  DoubleDouble u = {u_lo, u_hi};
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  return exp2_eval(x, u, hi, idx, EXP_ERR_D, &LOG2_E_192);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace double_eval
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP_DOUBLE_EVAL_H

#else
#error "Unsupported LIBC_MATH_EXP_IMPL"
#endif // LIBC_MATH_IMPL_IS

namespace LIBC_NAMESPACE_DECL {
namespace math {

using LIBC_MATH_EXP_IMPL::exp;

} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#undef LIBC_MATH_EXP_IMPL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::exp;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_EXP_H

//===-- Shared asin function ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_ASIN_H
#define LLVM_LIBC_SHARED_MATH_ASIN_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for asin.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_ASIN_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_ASIN_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Square root of IEEE 754 floating-point numbers.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_SQRT_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_SQRT_H


//===-- Square root of IEEE 754 floating point numbers ----------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_GENERIC_SQRT_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_GENERIC_SQRT_H



#ifdef LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80
//===-- Square root of x86 long double numbers ------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_GENERIC_SQRT_80_BIT_LONG_DOUBLE_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_GENERIC_SQRT_80_BIT_LONG_DOUBLE_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {
namespace x86 {

LIBC_INLINE constexpr void
normalize(int &exponent, FPBits<long double>::StorageType &mantissa) {
  const unsigned int shift = static_cast<unsigned int>(
      static_cast<size_t>(cpp::countl_zero(static_cast<uint64_t>(mantissa))) -
      (8 * sizeof(uint64_t) - 1 - FPBits<long double>::FRACTION_LEN));
  exponent -= shift;
  mantissa <<= shift;
}

// if constexpr statement in sqrt.h still requires x86::sqrt to be declared
// even when it's not used.
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT long double sqrt(long double x);

// Correctly rounded SQRT for all rounding modes.
// Shift-and-add algorithm.
#if defined(LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80)
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT long double sqrt(long double x) {
  using LDBits = FPBits<long double>;
  using StorageType = typename LDBits::StorageType;
  constexpr StorageType ONE = StorageType(1) << int(LDBits::FRACTION_LEN);
  LIBC_BIT_CAST_CONSTEXPR_VAR auto LDNAN = LDBits::quiet_nan().get_val();

  LDBits bits(x);

  if (bits == LDBits::inf(Sign::POS) || bits.is_zero() || bits.is_nan()) {
    // sqrt(+Inf) = +Inf
    // sqrt(+0) = +0
    // sqrt(-0) = -0
    // sqrt(NaN) = NaN
    // sqrt(-NaN) = -NaN
    return x;
  } else if (bits.is_neg()) {
    // sqrt(-Inf) = NaN
    // sqrt(-x) = NaN
    return LDNAN;
  } else {
    int x_exp = bits.get_explicit_exponent();
    StorageType x_mant = bits.get_mantissa();

    // Step 1a: Normalize denormal input
    if (bits.get_implicit_bit()) {
      x_mant |= ONE;
    } else if (bits.is_subnormal()) {
      normalize(x_exp, x_mant);
    }

    // Step 1b: Make sure the exponent is even.
    if (x_exp & 1) {
      --x_exp;
      x_mant <<= 1;
    }

    // After step 1b, x = 2^(x_exp) * x_mant, where x_exp is even, and
    // 1 <= x_mant < 4.  So sqrt(x) = 2^(x_exp / 2) * y, with 1 <= y < 2.
    // Notice that the output of sqrt is always in the normal range.
    // To perform shift-and-add algorithm to find y, let denote:
    //   y(n) = 1.y_1 y_2 ... y_n, we can define the nth residue to be:
    //   r(n) = 2^n ( x_mant - y(n)^2 ).
    // That leads to the following recurrence formula:
    //   r(n) = 2*r(n-1) - y_n*[ 2*y(n-1) + 2^(-n-1) ]
    // with the initial conditions: y(0) = 1, and r(0) = x - 1.
    // So the nth digit y_n of the mantissa of sqrt(x) can be found by:
    //   y_n = 1 if 2*r(n-1) >= 2*y(n - 1) + 2^(-n-1)
    //         0 otherwise.
    StorageType y = ONE;
    StorageType r = x_mant - ONE;

    for (StorageType current_bit = ONE >> 1; current_bit; current_bit >>= 1) {
      r <<= 1;
      StorageType tmp = (y << 1) + current_bit; // 2*y(n - 1) + 2^(-n-1)
      if (r >= tmp) {
        r -= tmp;
        y += current_bit;
      }
    }

    // We compute one more iteration in order to round correctly.
    bool lsb = static_cast<bool>(y & 1); // Least significant bit
    bool rb = false;                     // Round bit
    r <<= 2;
    StorageType tmp = (y << 2) + 1;
    if (r >= tmp) {
      r -= tmp;
      rb = true;
    }

    // Append the exponent field.
    x_exp = ((x_exp >> 1) + LDBits::EXP_BIAS);
    y |= (static_cast<StorageType>(x_exp) << (LDBits::FRACTION_LEN + 1));
#ifdef LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
    // Round to nearest, ties to even
    if (rb && (lsb || (r != 0)))
      ++y;
#else
    switch (quick_get_round()) {
    case FE_TONEAREST:
      // Round to nearest, ties to even
      if (rb && (lsb || (r != 0)))
        ++y;
      break;
    case FE_UPWARD:
      if (rb || (r != 0))
        ++y;
      break;
    }
#endif // LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY

    // Extract output
    FPBits<long double> out(0.0L);
    out.set_biased_exponent(x_exp);
    out.set_implicit_bit(1);
    out.set_mantissa((y & (ONE - 1)));

    return out.get_val();
  }
}
#endif // LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80

} // namespace x86
} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_GENERIC_SQRT_80_BIT_LONG_DOUBLE_H

#endif // !LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

namespace internal {

template <typename T> struct SpecialLongDouble {
  static constexpr bool VALUE = false;
};

#if defined(LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80)
template <> struct SpecialLongDouble<long double> {
  static constexpr bool VALUE = true;
};
#endif // LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80

template <typename T>
LIBC_INLINE constexpr void
normalize(int &exponent, typename FPBits<T>::StorageType &mantissa) {
  const int shift =
      cpp::countl_zero(mantissa) -
      (8 * static_cast<int>(sizeof(mantissa)) - 1 - FPBits<T>::FRACTION_LEN);
  exponent -= shift;
  mantissa <<= shift;
}

#ifdef LIBC_TYPES_LONG_DOUBLE_IS_FLOAT64
template <>
LIBC_INLINE constexpr void normalize<long double>(int &exponent,
                                                  uint64_t &mantissa) {
  normalize<double>(exponent, mantissa);
}
#elif defined(LIBC_TYPES_LONG_DOUBLE_IS_FLOAT128)
template <>
LIBC_INLINE constexpr void normalize<long double>(int &exponent,
                                                  UInt128 &mantissa) {
  const uint64_t hi_bits = static_cast<uint64_t>(mantissa >> 64);
  const int shift =
      hi_bits ? (cpp::countl_zero(hi_bits) - 15)
              : (cpp::countl_zero(static_cast<uint64_t>(mantissa)) + 49);
  exponent -= shift;
  mantissa <<= shift;
}
#endif

} // namespace internal

namespace generic {

// Correctly rounded IEEE 754 SQRT for all rounding modes.
// Shift-and-add algorithm.
template <typename OutType, typename InType>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT static cpp::enable_if_t<
    cpp::is_floating_point_v<OutType> && cpp::is_floating_point_v<InType> &&
        sizeof(OutType) <= sizeof(InType),
    OutType>
sqrt(InType x) {
  if constexpr (fputil::internal::SpecialLongDouble<OutType>::VALUE &&
                fputil::internal::SpecialLongDouble<InType>::VALUE) {
#ifdef LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80
    // Special 80-bit long double.
    return x86::sqrt(x);
#endif // !LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80
  } else {
    // IEEE floating points formats.
    using OutFPBits = FPBits<OutType>;
    using InFPBits = FPBits<InType>;
    using InStorageType = typename InFPBits::StorageType;
    using DyadicFloat =
        DyadicFloat<cpp::bit_ceil(static_cast<size_t>(InFPBits::STORAGE_LEN))>;

    constexpr InStorageType ONE = InStorageType(1) << InFPBits::FRACTION_LEN;
    LIBC_BIT_CAST_CONSTEXPR_VAR auto FLT_NAN = OutFPBits::quiet_nan().get_val();

    InFPBits bits(x);

    if (bits == InFPBits::inf(Sign::POS) || bits.is_zero() || bits.is_nan()) {
      // sqrt(+Inf) = +Inf
      // sqrt(+0) = +0
      // sqrt(-0) = -0
      // sqrt(NaN) = NaN
      // sqrt(-NaN) = -NaN
      return cast<OutType>(x);
    } else if (bits.is_neg()) {
      // sqrt(-Inf) = NaN
      // sqrt(-x) = NaN
      return FLT_NAN;
    } else {
      int x_exp = bits.get_exponent();
      InStorageType x_mant = bits.get_mantissa();

      // Step 1a: Normalize denormal input and append hidden bit to the mantissa
      if (bits.is_subnormal()) {
        ++x_exp; // let x_exp be the correct exponent of ONE bit.
        fputil::internal::normalize<InType>(x_exp, x_mant);
      } else {
        x_mant |= ONE;
      }

      // Step 1b: Make sure the exponent is even.
      if (x_exp & 1) {
        --x_exp;
        x_mant <<= 1;
      }

      // After step 1b, x = 2^(x_exp) * x_mant, where x_exp is even, and
      // 1 <= x_mant < 4.  So sqrt(x) = 2^(x_exp / 2) * y, with 1 <= y < 2.
      // Notice that the output of sqrt is always in the normal range.
      // To perform shift-and-add algorithm to find y, let denote:
      //   y(n) = 1.y_1 y_2 ... y_n, we can define the nth residue to be:
      //   r(n) = 2^n ( x_mant - y(n)^2 ).
      // That leads to the following recurrence formula:
      //   r(n) = 2*r(n-1) - y_n*[ 2*y(n-1) + 2^(-n-1) ]
      // with the initial conditions: y(0) = 1, and r(0) = x - 1.
      // So the nth digit y_n of the mantissa of sqrt(x) can be found by:
      //   y_n = 1 if 2*r(n-1) >= 2*y(n - 1) + 2^(-n-1)
      //         0 otherwise.
      InStorageType y = ONE;
      InStorageType r = x_mant - ONE;

      // TODO: Reduce iteration count to OutFPBits::FRACTION_LEN + 2 or + 3.
      for (InStorageType current_bit = ONE >> 1; current_bit;
           current_bit >>= 1) {
        r <<= 1;
        // 2*y(n - 1) + 2^(-n-1)
        InStorageType tmp = static_cast<InStorageType>((y << 1) + current_bit);
        if (r >= tmp) {
          r -= tmp;
          y += current_bit;
        }
      }

      // We compute one more iteration in order to round correctly.
      r <<= 2;
      y <<= 2;
      InStorageType tmp = y + 1;
      if (r >= tmp) {
        r -= tmp;
        // Rounding bit.
        y |= 2;
      }
      // Sticky bit.
      y |= static_cast<unsigned int>(r != 0);

      DyadicFloat yd(Sign::POS, (x_exp >> 1) - 2 - InFPBits::FRACTION_LEN, y);
      return yd.template as<OutType, /*ShouldSignalExceptions=*/true>();
    }
  }
}

} // namespace generic

// Targets with a square root instruction specialize this for the supported
// types in the target specific headers, dispatching to generic::sqrt during
// constant evaluation.
template <typename OutType, typename InType>
LIBC_INLINE constexpr cpp::enable_if_t<cpp::is_floating_point_v<OutType> &&
                                           cpp::is_floating_point_v<InType> &&
                                           sizeof(OutType) <= sizeof(InType),
                                       OutType>
sqrt(InType x) {
  return generic::sqrt<OutType>(x);
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_GENERIC_SQRT_H


// Generic instruction specializations with __builtin_elementwise_sqrt.
#if !defined(LIBC_USE_CONSTEXPR) &&                                            \
    (defined(LIBC_TARGET_CPU_HAS_SQRT_FLOAT) ||                                \
     defined(LIBC_TARGET_CPU_HAS_SQRT_DOUBLE))

#if __has_builtin(__builtin_elementwise_sqrt)

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

#ifdef LIBC_TARGET_CPU_HAS_SQRT_FLOAT
template <> LIBC_INLINE LIBC_CONSTEXPR_DEFAULT float sqrt<float>(float x) {
  if (cpp::is_constant_evaluated()) {
    return generic::sqrt<float>(x);
  } else {
    return __builtin_elementwise_sqrt(x);
  }
}
#endif // LIBC_TARGET_CPU_HAS_SQRT_FLOAT

#ifdef LIBC_TARGET_CPU_HAS_SQRT_DOUBLE
template <> LIBC_INLINE LIBC_CONSTEXPR_DEFAULT double sqrt<double>(double x) {
  if (cpp::is_constant_evaluated()) {
    return generic::sqrt<double>(x);
  } else {
    return __builtin_elementwise_sqrt(x);
  }
}
#endif // LIBC_TARGET_CPU_HAS_SQRT_DOUBLE

// Use 80-bit long double instruction on x86.
// https://godbolt.org/z/oWEaj6hxK
#ifdef LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80
template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT long double
sqrt<long double>(long double x) {
  if (cpp::is_constant_evaluated()) {
    return generic::sqrt<long double>(x);
  } else {
    return __builtin_elementwise_sqrt(x);
  }
}
#endif // LIBC_TYPES_LONG_DOUBLE_IS_X86_FLOAT80

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#else // __builtin_elementwise_sqrt
// Use inline assembly when __builtin_elementwise_sqrt is not available.
#if defined(LIBC_TARGET_CPU_HAS_SSE2) && defined(LIBC_TARGET_ARCH_IS_X86_64)
//===-- Square root of IEEE 754 floating point numbers ----------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_X86_64_SQRT_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_X86_64_SQRT_H


#if !defined(LIBC_TARGET_CPU_HAS_SSE2)
#error "sqrtss / sqrtsd need SSE2"
#endif


#ifdef LIBC_COMPILER_IS_MSVC
#include <immintrin.h>
#endif

namespace LIBC_NAMESPACE_DECL {
namespace fputil {

namespace internal {

// These wrappers are kept out of the constexpr specializations below because
// inline assembly is not allowed in a constexpr function before C++20.
LIBC_INLINE float hardware_sqrt(float x) {
#ifdef LIBC_COMPILER_IS_MSVC
  return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
#else
  float result;
  asm("sqrtss %x1, %x0" : "=x"(result) : "x"(x));
  return result;
#endif
}

LIBC_INLINE double hardware_sqrt(double x) {
#ifdef LIBC_COMPILER_IS_MSVC
  __m128d xmm = _mm_set_sd(x);
  return _mm_cvtsd_f64(_mm_sqrt_sd(xmm, xmm));
#else
  double result;
  asm("sqrtsd %x1, %x0" : "=x"(result) : "x"(x));
  return result;
#endif
}

#ifdef LIBC_TYPES_LONG_DOUBLE_IS_FLOAT64
LIBC_INLINE long double hardware_sqrt(long double x) {
#ifdef LIBC_COMPILER_IS_MSVC
  __m128d xmm = _mm_set_sd(static_cast<double>(x));
  return _mm_cvtsd_f64(_mm_sqrt_sd(xmm, xmm));
#else
  long double result;
  asm("sqrtsd %x1, %x0" : "=x"(result) : "x"(x));
  return result;
#endif
}
#else
LIBC_INLINE long double hardware_sqrt(long double x) {
  asm("fsqrt" : "+t"(x));
  return x;
}
#endif

} // namespace internal

template <> LIBC_INLINE LIBC_CONSTEXPR_DEFAULT float sqrt<float>(float x) {
  if (cpp::is_constant_evaluated()) {
    return generic::sqrt<float>(x);
  } else {
    return internal::hardware_sqrt(x);
  }
}

template <> LIBC_INLINE LIBC_CONSTEXPR_DEFAULT double sqrt<double>(double x) {
  if (cpp::is_constant_evaluated()) {
    return generic::sqrt<double>(x);
  } else {
    return internal::hardware_sqrt(x);
  }
}

template <>
LIBC_INLINE LIBC_CONSTEXPR_DEFAULT long double
sqrt<long double>(long double x) {
  if (cpp::is_constant_evaluated()) {
    return generic::sqrt<long double>(x);
  } else {
    return internal::hardware_sqrt(x);
  }
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_X86_64_SQRT_H

#elif defined(LIBC_TARGET_ARCH_IS_AARCH64)
#include "src/__support/FPUtil/aarch64/sqrt.h"
#elif defined(LIBC_TARGET_ARCH_IS_ARM)
#include "src/__support/FPUtil/arm/sqrt.h"
#elif defined(LIBC_TARGET_ARCH_IS_ANY_RISCV)
#include "src/__support/FPUtil/riscv/sqrt.h"
#endif // Target specific header of inline asm.

#endif // __builtin_elementwise_sqrt

#endif // LIBC_TARGET_CPU_HAS_SQRT_FLOAT or DOUBLE

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_SQRT_H

//===-- Collection of utils for asin/acos -----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_ASIN_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_ASIN_UTILS_H


namespace LIBC_NAMESPACE_DECL {

namespace asin_internal {

// Single-precision approximation of asin(x) / x for |x| <= 0.5, evaluated
// at xsq = x * x.  The coefficients are the same as those used by asinf16,
// generated with Sollya:
// > prec = 200;
// > display = hexadecimal;
// > P = fpminimax(asin(x)/x, [|0, 2, 4, 6, 8|], [|SG...|], [0, 0.5]);
// > dirtyinfnorm(asin(x)/x - P, [0, 0.5]);
//   0x1p-23
// This approximation is intended for 16-bit results, not float results.
LIBC_INLINE LIBC_CONSTEXPR float asin_eval_float(float xsq) {
  float x4 = xsq * xsq;
  float c0 = fputil::multiply_add(xsq, 0x1.554c2ap-3f, 0x1.000002p0f);
  float c1 = fputil::multiply_add(xsq, 0x1.43b2d6p-5f, 0x1.3541ccp-4f);
  return fputil::polyeval(x4, c0, c1, 0x1.a0d73ep-5f);
}

using DoubleDouble = fputil::DoubleDouble;
using DFloat128 = fputil::DyadicFloat<128>;

LIBC_INLINE_VAR constexpr DoubleDouble PI = {0x1.1a62633145c07p-53,
                                             0x1.921fb54442d18p1};

LIBC_INLINE_VAR constexpr DoubleDouble PI_OVER_TWO = {0x1.1a62633145c07p-54,
                                                      0x1.921fb54442d18p0};

// > Q = fpminimax(asin(x)/x, [|0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24|],
//                 [|1, D...|], [0, 0.5]);
// > dirtyinfnorm((asin(x) - x*Q)/x, [0, 0.5]);
//   0x1.feb2fcdba66447ccbe28a1a0f935b51678a718fb1p-59
// Coefficients for float-precision asin (ASINF_COEFFS excludes the leading 1
// term; used as: asin(x) ~ x + x^3 * asin_eval(x^2)).
LIBC_INLINE_VAR constexpr double ASINF_COEFFS[12] = {
    0x1.555555555538p-3,  0x1.333333336fd5bp-4,  0x1.6db6db41ce4bcp-5,
    0x1.f1c72c66896dep-6, 0x1.6e89f0a0ac64bp-6,  0x1.1c6c111de4074p-6,
    0x1.c6fa84b5699acp-7, 0x1.8ed60a3e6dd19p-7,  0x1.ab3a090750049p-8,
    0x1.405213cd1ef46p-6, -0x1.0a5a381f73f65p-6, 0x1.05985a32a9045p-5,
};

// Evaluate P(x^2) - 1, where P(x^2) ~ asin(x)/x, for float-precision asin.
// Used as: asin(x) ~ x + x^3 * asin_eval(x^2).
LIBC_INLINE double asin_eval(double xsq) {
  double x4 = xsq * xsq;
  double c0 = fputil::multiply_add(xsq, ASINF_COEFFS[1], ASINF_COEFFS[0]);
  double c1 = fputil::multiply_add(xsq, ASINF_COEFFS[3], ASINF_COEFFS[2]);
  double c2 = fputil::multiply_add(xsq, ASINF_COEFFS[5], ASINF_COEFFS[4]);
  double c3 = fputil::multiply_add(xsq, ASINF_COEFFS[7], ASINF_COEFFS[6]);
  double c4 = fputil::multiply_add(xsq, ASINF_COEFFS[9], ASINF_COEFFS[8]);
  double c5 = fputil::multiply_add(xsq, ASINF_COEFFS[11], ASINF_COEFFS[10]);
  double x8 = x4 * x4;
  double d0 = fputil::multiply_add(x4, c1, c0);
  double d1 = fputil::multiply_add(x4, c3, c2);
  double d2 = fputil::multiply_add(x4, c5, c4);
  return fputil::polyeval(x8, d0, d1, d2);
}

// the coefficients for the polynomial approximation of asin(x)/(pi*x) in the
// range [0, 0.5] extracted using Sollya, for float-precision asinpi.
//
// Sollya code:
// > prec = 200;
// > display = hexadecimal;
// > g = asin(x) / (pi * x);
// > P = fpminimax(g, [|0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22|],
// >              [|D...|], [0, 0.5]);
// > for i from 0 to degree(P) do coeff(P, i);
// > print("Error:", dirtyinfnorm(P - g, [1e-30; 0.25]));
// Error : 0x1.6b01ec54170565911f924eb53361de37df00d74e2a10a21d5p-56 ~ 2^−55.496
//
// Non-zero coefficients (even powers only):
LIBC_INLINE_VAR constexpr double ASINPIF_COEFFS[13] = {
    0x1.45f306dc9c883p-2,  // x^0
    0x1.b2995e7b7af0fp-5,  // x^2
    0x1.8723a1d61d2e9p-6,  // x^4
    0x1.d1a4529a30a69p-7,  // x^6
    0x1.3ce53861f8f1fp-7,  // x^8
    0x1.d2b076c914efep-8,  // x^10
    0x1.6a2b36f9aed68p-8,  // x^12
    0x1.21604ae2879a2p-8,  // x^14
    0x1.ff0549b4fd0d6p-9,  // x^16
    0x1.035d343508f72p-9,  // x^18
    0x1.a7b91f72b1592p-8,  // x^20
    -0x1.6a3fb073e97aep-8, // x^22
    0x1.547a51d51664ap-7   // x^24
};

// Evaluates P1(v2) = c1 + c2*v2 + ... + c12*v2^11 (tail of the asinpif
// polynomial without c0) using Estrin's scheme.
// Used as: asinpif(x) ~ x * (ASINPIF_COEFFS[0] + v2 * asinpi_eval(v2))
// where v2 = x^2.
LIBC_INLINE double asinpi_eval(double v2) {
  return fputil::estrin_polyeval</*OFFSET=*/1>(v2, ASINPIF_COEFFS);
}

// The Taylor expansion of asin(x) around 0 is:
//   asin(x) = x + x^3/6 + 3x^5/40 + ...
//           ~ x * P(x^2).
// Let u = x^2, then P(x^2) = P(u), and |x| = sqrt(u).  Note that when
// |x| <= 0.5, we have |u| <= 0.25.
// We approximate P(u) by breaking it down by performing range reduction mod
//   2^-5 = 1/32.
// So for:
//   k = round(u * 32),
//   y = u - k/32,
// we have that:
//   x = sqrt(u) = sqrt(k/32 + y),
//   |y| <= 2^-5 = 1/32,
// and:
//   P(u) = P(k/32 + y) = Q_k(y).
// Hence :
//   asin(x) = sqrt(k/32 + y) * Q_k(y),
// Or equivalently:
//   Q_k(y) = asin(sqrt(k/32 + y)) / sqrt(k/32 + y).
// We generate the coefficients of Q_k by Sollya as following:
// > procedure ASIN_APPROX(N, Deg) {
//     abs_error = 0;
//     rel_error = 0;
//     deg = [||];
//     for i from 2 to Deg do deg = deg :. i;
//     for i from 1 to N/4 do {
//       F = asin(sqrt(i/N + x))/sqrt(i/N + x);
//       T = taylor(F, 1, 0);
//       T_DD = roundcoefficients(T, [|DD...|]);
//       I = [-1/(2*N), 1/(2*N)];
//       Q = fpminimax(F, deg, [|D...|], I, T_DD);
//       abs_err = dirtyinfnorm(F - Q, I);
//       rel_err = dirtyinfnorm((F - Q)/x^2, I);
//       if (abs_err > abs_error) then abs_error = abs_err;
//       if (rel_err > rel_error) then rel_error = rel_err;
//       d0 = D(coeff(Q, 0));
//       d1 = coeff(Q, 0) - d0;
//       write("{", d0, ", ", d1);
//       d0 = D(coeff(Q, 1)); d1 = coeff(Q, 1) - d0;  write(", ", d0, ", ", d1);
//       for j from 2 to Deg do {
//         write(", ", coeff(Q, j));
//       };
//       print("},");
//     };
//     print("Absolute Errors:", D(abs_error));
//     print("Relative Errors:", D(rel_error));
//  };
// > ASIN_APPROX(32, 9);
// Absolute Errors: 0x1.69837b5183654p-72
// Relative Errors: 0x1.4d7f82835bf64p-55

// For k = 0, we use the degree-18 Taylor polynomial of asin(x)/x:
//
// > P = 1 + x^2 * DD(1/6) + x^4 * D(3/40) + x^6 * D(5/112) + x^8 * D(35/1152) +
//       x^10 * D(63/2816) + x^12 * D(231/13312) + x^14 * D(143/10240) +
//       x^16 * D(6435/557056) + x^18 * D(12155/1245184);
// > dirtyinfnorm(asin(x)/x - P, [-1/64, 1/64]);
// 0x1.999075402cafp-83

LIBC_INLINE_VAR constexpr double ASIN_COEFFS[9][12] = {
    {1.0, 0.0, 0x1.5555555555555p-3, 0x1.5555555555555p-57,
     0x1.3333333333333p-4, 0x1.6db6db6db6db7p-5, 0x1.f1c71c71c71c7p-6,
     0x1.6e8ba2e8ba2e9p-6, 0x1.1c4ec4ec4ec4fp-6, 0x1.c99999999999ap-7,
     0x1.7a87878787878p-7, 0x1.3fde50d79435ep-7},
    {0x1.015a397cf0f1cp0, -0x1.eebd6ccfe3ee3p-55, 0x1.5f3581be7b08bp-3,
     -0x1.5df80d0e7237dp-57, 0x1.4519ddf1ae53p-4, 0x1.8eb4b6eeb1696p-5,
     0x1.17bc85420fec8p-5, 0x1.a8e39b5dcad81p-6, 0x1.53f8df127539bp-6,
     0x1.1a485a0b0130ap-6, 0x1.e20e6e493002p-7, 0x1.a466a7030f4c9p-7},
    {0x1.02be9ce0b87cdp0, 0x1.e5d09da2e0f04p-56, 0x1.69ab5325bc359p-3,
     -0x1.92f480cfede2dp-57, 0x1.58a4c3097aab1p-4, 0x1.b3db36068dd8p-5,
     0x1.3b9482184625p-5, 0x1.eedc823765d21p-6, 0x1.98e35d756be6bp-6,
     0x1.5ea4f1b32731ap-6, 0x1.355115764148ep-6, 0x1.16a5853847c91p-6},
    {0x1.042dc6a65ffbfp0, -0x1.c7ea28dce95d1p-55, 0x1.74c4bd7412f9dp-3,
     0x1.447024c0a3c87p-58, 0x1.6e09c6d2b72b9p-4, 0x1.ddd9dcdae5315p-5,
     0x1.656f1f64058b8p-5, 0x1.21a42e4437101p-5, 0x1.eed0350b7edb2p-6,
     0x1.b6bc877e58c52p-6, 0x1.903a0872eb2a4p-6, 0x1.74da839ddd6d8p-6},
    {0x1.05a8621feb16bp0, -0x1.e5b33b1407c5fp-56, 0x1.809186c2e57ddp-3,
     -0x1.3dcb4d6069407p-60, 0x1.8587d99442dc5p-4, 0x1.06c23d1e75be3p-4,
     0x1.969024051c67dp-5, 0x1.54e4f934aacfdp-5, 0x1.2d60a732dbc9cp-5,
     0x1.149f0c046eac7p-5, 0x1.053a56dba1fbap-5, 0x1.f7face3343992p-6},
    {0x1.072f2b6f1e601p0, -0x1.2dcbb0541997p-54, 0x1.8d2397127aebap-3,
     0x1.ead0c497955fbp-57, 0x1.9f68df88da518p-4, 0x1.21ee26a5900d7p-4,
     0x1.d08e7081b53a9p-5, 0x1.938dd661713f7p-5, 0x1.71b9f299b72e6p-5,
     0x1.5fbc7d2450527p-5, 0x1.58573247ec325p-5, 0x1.585a174a6a4cep-5},
    {0x1.08c2f1d638e4cp0, 0x1.b47c159534a3dp-56, 0x1.9a8f592078624p-3,
     -0x1.ea339145b65cdp-57, 0x1.bc04165b57aabp-4, 0x1.410df5f58441dp-4,
     0x1.0ab6bdf5f8f7p-4, 0x1.e0b92eea1fce1p-5, 0x1.c9094e443a971p-5,
     0x1.c34651d64bc74p-5, 0x1.caa008d1af08p-5, 0x1.dc165bc0c4fc5p-5},
    {0x1.0a649a73e61f2p0, 0x1.74ac0d817e9c7p-55, 0x1.a8ec30dc9389p-3,
     -0x1.8ab1c0eef300cp-59, 0x1.dbc11ea95061bp-4, 0x1.64e371d661328p-4,
     0x1.33e0023b3d895p-4, 0x1.2042269c243cep-4, 0x1.1cce74bda223p-4,
     0x1.244d425572ce9p-4, 0x1.34d475c7f1e3ep-4, 0x1.4d4e653082ad3p-4},
    {0x1.0c152382d7366p0, -0x1.ee6913347c2a6p-54, 0x1.b8550d62bfb6dp-3,
     -0x1.d10aec3f116d5p-57, 0x1.ff1bde0fa3cap-4, 0x1.8e5f3ab69f6a4p-4,
     0x1.656be8b6527cep-4, 0x1.5c39755dc041ap-4, 0x1.661e6ebd40599p-4,
     0x1.7ea3dddee2a4fp-4, 0x1.a4f439abb4869p-4, 0x1.d9181c0fda658p-4},
};

// We calculate the lower part of the approximation P(u).
LIBC_INLINE DoubleDouble asin_eval(const DoubleDouble &u, unsigned &idx,
                                   double &err) {
  using fputil::multiply_add;
  // k = round(u * 32).
  double k = fputil::nearest_integer(u.hi * 0x1.0p5);
  idx = static_cast<unsigned>(k);
  // y = u - k/32.
  double y_hi = fputil::sub_multiply(u.hi, k, 0x1.0p-5); // Exact
  DoubleDouble y = fputil::exact_add(y_hi, u.lo);
  double y2 = y.hi * y.hi;
  // Add double-double errors in addition to the relative errors from y2.
  err = fputil::multiply_add(err, y2, 0x1.0p-102);
  DoubleDouble c0 = fputil::quick_mult(
      y, DoubleDouble{ASIN_COEFFS[idx][3], ASIN_COEFFS[idx][2]});
  double c1 = multiply_add(y.hi, ASIN_COEFFS[idx][5], ASIN_COEFFS[idx][4]);
  double c2 = multiply_add(y.hi, ASIN_COEFFS[idx][7], ASIN_COEFFS[idx][6]);
  double c3 = multiply_add(y.hi, ASIN_COEFFS[idx][9], ASIN_COEFFS[idx][8]);
  double c4 = multiply_add(y.hi, ASIN_COEFFS[idx][11], ASIN_COEFFS[idx][10]);

  double y4 = y2 * y2;
  double d0 = multiply_add(y2, c2, c1);
  double d1 = multiply_add(y2, c4, c3);

  DoubleDouble r = fputil::exact_add(ASIN_COEFFS[idx][0], c0.hi);

  double e1 = multiply_add(y4, d1, d0);

  r.lo = multiply_add(y2, e1, ASIN_COEFFS[idx][1] + c0.lo + r.lo);

  return r;
}

// Follow the discussion above, we generate the coefficients of Q_k by Sollya as
// following:
// > procedure PRINTF128(a) {
//   write("{");
//   if (a < 0)
//     then write("Sign::NEG, ") else write("Sign::POS, ");
//   a_exp = floor(log2(a)) + 1;
//   write((a + 2 ^ a_exp) * 2 ^ -128);
//   print("},");
// };
// > verbosity = 0;
// > procedure ASIN_APPROX(N, Deg) {
//     abs_error = 0;
//     rel_error = 0;
//     for i from 1 to N / 4 do {
//       Q = fpminimax(asin(sqrt(i / N + x)) / sqrt(i / N + x), Deg,
//                     [| 128... | ], [ -1 / (2 * N), 1 / (2 * N) ]);
//       abs_err = dirtyinfnorm(asin(sqrt(i / N + x)) - sqrt(i / N + x) * Q,
//                              [ -1 / (2 * N), 1 / (2 * N) ]);
//       rel_err = dirtyinfnorm(asin(sqrt(i / N + x)) / sqrt(i / N + x) - Q,
//                              [ -1 / (2 * N), 1 / (2 * N) ]);
//       if (abs_err > abs_error) then abs_error = abs_err;
//       if (rel_err > rel_error) then rel_error = rel_err;
//       write("{");
//       for j from 0 to Deg do PRINTF128(coeff(Q, j));
//       print("},");
//     };
//     print("Absolute Errors:", abs_error);
//     print("Relative Errors:", rel_error);
//   };
// > ASIN_APPROX(64, 15);
// ...
// Absolute Errors: 0x1.0b3...p-129
// Relative Errors: 0x1.1db...p-128
//
// For k = 0, we use Taylor polynomial of asin(x)/x around x = 0.
//   asin(x)/x ~ 1 + x^2/6 + (3 x^4)/40 + (5 x^6)/112 + (35 x^8)/1152 +
//               + (63 x^10)/2816 + (231 x^12)/13312 + (143 x^14)/10240 +
//               + (6435 x^16)/557056 + (12155 x^18)/1245184 +
//               + (46189 x^20)/5505024 + (88179 x^22)/12058624 +
//               + (676039 x^24)/104857600 + (1300075 x^26)/226492416 +
//               + (5014575 x^28)/973078528 + (9694845 x^30)/2080374784.

LIBC_INLINE_VAR constexpr DFloat128 ASIN_COEFFS_F128[17][16] = {
    {
        {Sign::POS, -127, 0x80000000'00000000'00000000'00000000_u128},
        {Sign::POS, -130, 0xaaaaaaaa'aaaaaaaa'aaaaaaaa'aaaaaaab_u128},
        {Sign::POS, -131, 0x99999999'99999999'99999999'9999999a_u128},
        {Sign::POS, -132, 0xb6db6db6'db6db6db'6db6db6d'b6db6db7_u128},
        {Sign::POS, -133, 0xf8e38e38'e38e38e3'8e38e38e'38e38e39_u128},
        {Sign::POS, -133, 0xb745d174'5d1745d1'745d1745'd1745d17_u128},
        {Sign::POS, -133, 0x8e276276'27627627'62762762'76276276_u128},
        {Sign::POS, -134, 0xe4cccccc'cccccccc'cccccccc'cccccccd_u128},
        {Sign::POS, -134, 0xbd43c3c3'c3c3c3c3'c3c3c3c3'c3c3c3c4_u128},
        {Sign::POS, -134, 0x9fef286b'ca1af286'bca1af28'6bca1af3_u128},
        {Sign::POS, -134, 0x89779e79'e79e79e7'9e79e79e'79e79e7a_u128},
        {Sign::POS, -135, 0xef9de9bd'37a6f4de'9bd37a6f'4de9bd38_u128},
        {Sign::POS, -135, 0xd3431eb8'51eb851e'b851eb85'1eb851ec_u128},
        {Sign::POS, -135, 0xbc16ed09'7b425ed0'97b425ed'097b425f_u128},
        {Sign::POS, -135, 0xa8dd1846'9ee58469'ee58469e'e58469ee_u128},
        {Sign::POS, -135, 0x98b41def'7bdef7bd'ef7bdef7'bdef7bdf_u128},
    },
    {
        {Sign::POS, -127, 0x8055f060'94f0f05f'3ac3b927'50a701d9_u128},
        {Sign::POS, -130, 0xad19c2ea'e3dd2429'8d04f71d'b965ee1b_u128},
        {Sign::POS, -131, 0x9dfa882b'7b31af17'f9f19d33'0c45d24b_u128},
        {Sign::POS, -132, 0xbedd3b58'c9e605ef'1404e1f0'4ba57940_u128},
        {Sign::POS, -132, 0x83df2581'cb4fea82'b406f201'2fde6d5c_u128},
        {Sign::POS, -133, 0xc534fe61'9b82dd16'ed5d8a43'f7710526_u128},
        {Sign::POS, -133, 0x9b56fa62'88295ddf'ce8425fe'a04d733e_u128},
        {Sign::POS, -134, 0xfdeddb19'4a030da7'27158080'd24caf46_u128},
        {Sign::POS, -134, 0xd55827db'ff416ea8'042c4d8c'07cddeeb_u128},
        {Sign::POS, -134, 0xb71d73a9'f2ba0688'5eaeeae9'413a0f5f_u128},
        {Sign::POS, -134, 0x9fde87e2'ace91274'38f82666'd619c1ba_u128},
        {Sign::POS, -134, 0x8d876557'5e4626a1'1b621336'93587847_u128},
        {Sign::POS, -135, 0xfd801840'c8710595'6880fe13'a9657f8f_u128},
        {Sign::POS, -135, 0xe54245a9'4c8c2ebb'30488494'64b0e34d_u128},
        {Sign::POS, -135, 0xd11eb46f'4095a661'8890d123'15c96482_u128},
        {Sign::POS, -135, 0xc01a4201'467fbc0b'960618d5'ec2adaa8_u128},
    },
    {
        {Sign::POS, -127, 0x80ad1cbe'7878de11'4293301c'11ce9d49_u128},
        {Sign::POS, -130, 0xaf9ac0df'3d845544'0fe5e31b'9051d03e_u128},
        {Sign::POS, -131, 0xa28ceef8'd7297e05'f94773ad'f4a695c6_u128},
        {Sign::POS, -132, 0xc75a5b77'58b4b11d'396c68ad'6733022b_u128},
        {Sign::POS, -132, 0x8bde42a1'084a6674'50c5bceb'005d4b62_u128},
        {Sign::POS, -133, 0xd471cdae'e2f35a96'bd4bc513'e0ccdf2c_u128},
        {Sign::POS, -133, 0xa9fc6fd5'd204a4e3'e609940c'6b991b67_u128},
        {Sign::POS, -133, 0x8d242d97'ba12b492'e25c7e7c'0c3fcf60_u128},
        {Sign::POS, -134, 0xf0f1ba74'b149afc3'2f0bbab5'a20c6199_u128},
        {Sign::POS, -134, 0xd21b42fb'd8e9098d'19612692'9a043332_u128},
        {Sign::POS, -134, 0xba5e5492'7896a3e7'193a74d5'78631587_u128},
        {Sign::POS, -134, 0xa7a17ae7'fc707f45'910e7a5d'c95251f4_u128},
        {Sign::POS, -134, 0x98889a6a'b0370464'50c950d3'61d79ed7_u128},
        {Sign::POS, -134, 0x8c29330e'4318fd29'25c5b528'84e39e7c_u128},
        {Sign::POS, -134, 0x81e7bf48'b25bc7c0'b9204a4f'd4f5fa8b_u128},
        {Sign::POS, -135, 0xf2801b09'11bf0768'773996dd'5224d852_u128},
    },
    {
        {Sign::POS, -127, 0x81058e3e'f82ba622'ab81cd63'e1a91d57_u128},
        {Sign::POS, -130, 0xb22e7055'c80dd354'8a2f2e8e'860d3f33_u128},
        {Sign::POS, -131, 0xa753ce1a'7e3d1f57'247b37e6'03f93624_u128},
        {Sign::POS, -132, 0xd05c5604'8eca8d18'dcdd76b7'f4b1f185_u128},
        {Sign::POS, -132, 0x947cdd5e'f1d64df0'84f78df1'e2ecb854_u128},
        {Sign::POS, -133, 0xe5218370'2ebbf6e8'3727a755'57843b93_u128},
        {Sign::POS, -133, 0xba482553'383b92eb'186f78f1'8c35d6af_u128},
        {Sign::POS, -133, 0x9d2b034a'7266c6a1'54b78a98'1a547429_u128},
        {Sign::POS, -133, 0x8852f723'feea6046'e125f5a9'64e168e6_u128},
        {Sign::POS, -134, 0xf19c9891'6c896c99'732052fe'5c54e992_u128},
        {Sign::POS, -134, 0xd9cc81a5'c5ddf0f0'd651011e'a8ecd936_u128},
        {Sign::POS, -134, 0xc7173169'dcb6095f'a6160847'b595aaff_u128},
        {Sign::POS, -134, 0xb81cd3f6'4a422ebe'07aeb734'e4dcf3a1_u128},
        {Sign::POS, -134, 0xabf01b1c'd15932aa'698d4382'512318a9_u128},
        {Sign::POS, -134, 0xa1f1cf1b'd889a1ac'7120ca2f'bbbc1745_u128},
        {Sign::POS, -134, 0x99a1b838'e38fbf11'429a4350'76b7d191_u128},
    },
    {
        {Sign::POS, -127, 0x815f4e70'5c3e68f2'e84ed170'78211dfd_u128},
        {Sign::POS, -130, 0xb4d5a992'de1ac4da'16fe6024'3a6cc371_u128},
        {Sign::POS, -131, 0xac526184'bd558c65'66642dce'edc4b04a_u128},
        {Sign::POS, -132, 0xd9ed9b03'46ec0bab'429ea221'4774bbc1_u128},
        {Sign::POS, -132, 0x9dca410c'1efaeb74'87956685'dd5fe848_u128},
        {Sign::POS, -133, 0xf76e411b'a926fc02'7f942265'9c39a882_u128},
        {Sign::POS, -133, 0xcc71b004'eeb60c0f'1d387f76'44b46bf8_u128},
        {Sign::POS, -133, 0xaf527a40'6f1084fb'5019904e'd12d384d_u128},
        {Sign::POS, -133, 0x9a9304b0'd8a9de19'e1803691'269be22c_u128},
        {Sign::POS, -133, 0x8b3d37c0'dbde09ef'342ddf4f'e80dd3fb_u128},
        {Sign::POS, -134, 0xff2e9111'3a961c78'92297bab'cc257804_u128},
        {Sign::POS, -134, 0xed1fb643'f2ca31c1'b0a1553a'e077285a_u128},
        {Sign::POS, -134, 0xdeeb0f5e'81ad5e30'78d79ae3'83be1c18_u128},
        {Sign::POS, -134, 0xd3a13ba6'8ce9abfc'a66eb1fd'c0c760fd_u128},
        {Sign::POS, -134, 0xcaa8c381'd44bb44f'0ab25126'9a5fae10_u128},
        {Sign::POS, -134, 0xc36fb2c4'244401cf'10dd8a39'78ccbf7f_u128},
    },
    {
        {Sign::POS, -127, 0x81ba6750'6064f4dd'08015b7c'713688f0_u128},
        {Sign::POS, -130, 0xb791524b'd975fdd1'584037b7'103b42ca_u128},
        {Sign::POS, -131, 0xb18c26c5'3ced9856'db5bc672'cc95a64f_u128},
        {Sign::POS, -132, 0xe4199ce5'd25be89b'4a0ad208'da77022d_u128},
        {Sign::POS, -132, 0xa7d77999'0f80e3e9'7e97e9d1'0e337550_u128},
        {Sign::POS, -132, 0x85c3e039'8959c95b'e6e1e87f'7e6636b1_u128},
        {Sign::POS, -133, 0xe0b90ecd'95f7e6eb'a675bae0'628bd214_u128},
        {Sign::POS, -133, 0xc3edb6b4'ed0a684c'c7a3ee4d'f1dcd3f9_u128},
        {Sign::POS, -133, 0xafa274d2'e66e1f61'9e8ab3c7'7221214e_u128},
        {Sign::POS, -133, 0xa0dd903d'e110b71a'8a1fc9df'cc080308_u128},
        {Sign::POS, -133, 0x95e2f38c'60441961'72b90625'e3a37573_u128},
        {Sign::POS, -133, 0x8d9fe38f'2c705139'029f857c'9f628b2b_u128},
        {Sign::POS, -133, 0x8762410a'4967a974'6b609e83'7c025a39_u128},
        {Sign::POS, -133, 0x82b220be'd9ec0e5a'9ce9af7c'c65c94b9_u128},
        {Sign::POS, -134, 0xfe866073'2312c056'4265d82a'3afea10c_u128},
        {Sign::POS, -134, 0xf99b667c'5f8ef6a6'11fafa4d'5c76ebb3_u128},
    },
    {
        {Sign::POS, -127, 0x8216e353'2ffdf638'15d72316'a2f327f2_u128},
        {Sign::POS, -130, 0xba625eba'097ce944'7024c0a3'c873729b_u128},
        {Sign::POS, -131, 0xb704e369'5b95ce44'cde30106'90e92cc3_u128},
        {Sign::POS, -132, 0xeeecee6d'7298b8a3'075da5d7'456bdcde_u128},
        {Sign::POS, -132, 0xb2b78fb1'fcfdc273'1d1ac11c'e29c16f1_u128},
        {Sign::POS, -132, 0x90d21722'148fdaf5'0d566a01'0bb8784b_u128},
        {Sign::POS, -133, 0xf7681c54'9771ebb6'17686858'eb5e1caf_u128},
        {Sign::POS, -133, 0xdb5e45c0'52ec0c1c'ff28765e'd4c44bfb_u128},
        {Sign::POS, -133, 0xc7ff0dd7'a34ee29b'7cb689af'fe887bf5_u128},
        {Sign::POS, -133, 0xba4e6f37'a98a3e3f'f1175427'20f45c82_u128},
        {Sign::POS, -133, 0xb08f6e11'688e4174'b3d48abe'c0a6d5cd_u128},
        {Sign::POS, -133, 0xa9af6a33'14aabe45'26da1218'05bbb52e_u128},
        {Sign::POS, -133, 0xa4fd22fa'1b4f0d7f'1456af96'cbd0cde6_u128},
        {Sign::POS, -133, 0xa20229b4'7e9c2e39'22c49987'66a05c5a_u128},
        {Sign::POS, -133, 0xa0775ca8'4409c735'351d01f1'34467927_u128},
        {Sign::POS, -133, 0xa010d2d9'08428a53'53603f20'66c8b8ba_u128},
    },
    {
        {Sign::POS, -127, 0x8274cd6a'f25e642d'0b1a02fb'03f53f3e_u128},
        {Sign::POS, -130, 0xbd49d2c8'b9005b2a'ee795b17'92181a48_u128},
        {Sign::POS, -131, 0xbcc0ac23'98e00fd7'c40811f5'486aca6a_u128},
        {Sign::POS, -132, 0xfa756493'b381b917'6cdea268'e44dd2fd_u128},
        {Sign::POS, -132, 0xbe7fce1e'462b43c6'0537d6f7'138c87ac_u128},
        {Sign::POS, -132, 0x9d00958b'edc83095'b4cc907c'a92c30f1_u128},
        {Sign::POS, -132, 0x886a2440'ed93d825'333c19c2'6de36d73_u128},
        {Sign::POS, -133, 0xf616ebc0'4f576462'd9312544'e8fbe0fd_u128},
        {Sign::POS, -133, 0xe43f4c9d'ebb5d685'00903a00'7bd6ad39_u128},
        {Sign::POS, -133, 0xd8516eab'32337672'569b4e19'a44e795c_u128},
        {Sign::POS, -133, 0xd091fa04'954666ee'cc4da283'82e977c0_u128},
        {Sign::POS, -133, 0xcbf13442'c4c0f859'0449c2c4'2fc046fe_u128},
        {Sign::POS, -133, 0xc9c1d1b4'dea4c76c'd101e562'dc3af77f_u128},
        {Sign::POS, -133, 0xc9924d2a'b8ec37d9'80af1780'0fb63e4e_u128},
        {Sign::POS, -133, 0xcb24b252'1ff37e4a'41f35260'2b9ace95_u128},
        {Sign::POS, -133, 0xce2d87ac'194a6304'1658ed0e'4cdb8161_u128},
    },
    {
        {Sign::POS, -127, 0x82d4310f'f58b570d'266275fc'1d085c87_u128},
        {Sign::POS, -130, 0xc048c361'72bee7b0'8d2ca7e5'afe4f335_u128},
        {Sign::POS, -131, 0xc2c3ecca'216e290e'b99c5c53'5d48595a_u128},
        {Sign::POS, -131, 0x83611e8f'3adf2217'be3c342a'dfb1c562_u128},
        {Sign::POS, -132, 0xcb481202'8b0ba9aa'e586f73d'faea68e4_u128},
        {Sign::POS, -132, 0xaa727c9a'4caba65d'c8dc13ef'8bed52e4_u128},
        {Sign::POS, -132, 0x96b05462'efac126e'db6871d0'0be1eff9_u128},
        {Sign::POS, -132, 0x8a4f8752'9b3c9232'63eb1596'a2c83eb4_u128},
        {Sign::POS, -132, 0x828be6f4'1b14e6e6'8efc1012'2afe425a_u128},
        {Sign::POS, -133, 0xfbd2f055'9d699ea9'b572008e'1fb08088_u128},
        {Sign::POS, -133, 0xf71b3c70'dc4610e6'bc1e581c'817b88bd_u128},
        {Sign::POS, -133, 0xf5e8ebf6'3b0aef3f'97ba4c8f'e49b6f0a_u128},
        {Sign::POS, -133, 0xf7986238'1eb8bd7a'73577ed0'c05e4abf_u128},
        {Sign::POS, -133, 0xfbc3832a'a903cd65'a46ee523'f342c621_u128},
        {Sign::POS, -132, 0x811ea5f3'7409245e'1777fdd1'59b29f80_u128},
        {Sign::POS, -132, 0x85619588'b83c90ef'67740d6a'd2f372a8_u128},
    },
    {
        {Sign::POS, -127, 0x83351a49'8764656f'e1774024'a5e751a6_u128},
        {Sign::POS, -130, 0xc36057da'23d39c2b'336474e0'3a893914_u128},
        {Sign::POS, -131, 0xc913714c'a46cc0bf'3bdd68ba'53a309d4_u128},
        {Sign::POS, -131, 0x89f2254d'f1469d60'e1324bac'95db6742_u128},
        {Sign::POS, -132, 0xd92b27f6'38df6911'5842365c'c120cc63_u128},
        {Sign::POS, -132, 0xb94ff079'7848d391'486efffa'a6fbc37f_u128},
        {Sign::POS, -132, 0xa6c03919'862e8437'70f86a73'43da3a6e_u128},
        {Sign::POS, -132, 0x9bcb70c9'a378e97f'a59f25f3'ba202e33_u128},
        {Sign::POS, -132, 0x95b103b0'62aa9f64'ee2d6146'76020bc5_u128},
        {Sign::POS, -132, 0x92fa4a1c'7d7fd161'8f25aa4e'f65ca52f_u128},
        {Sign::POS, -132, 0x92d387a2'c5dd771d'4015ca29'e3eda1d9_u128},
        {Sign::POS, -132, 0x94c13c5c'997615c3'8a2f63c8'c314226f_u128},
        {Sign::POS, -132, 0x987b8c8f'5e9e7a5f'e8497909'd60d1194_u128},
        {Sign::POS, -132, 0x9ddb0978'da99e6ad'83d5eca2'9d079ef7_u128},
        {Sign::POS, -132, 0xa4d9aeee'4b512ed4'5ec95cd1'37ce3f22_u128},
        {Sign::POS, -132, 0xad602af3'1e14d681'8a267da2'57c030de_u128},
    },
    {
        {Sign::POS, -127, 0x839795b7'8f3005a4'689f57cc'd201f7dc_u128},
        {Sign::POS, -130, 0xc691cb89'3d75d3d5'a1892f2a'bf54ec45_u128},
        {Sign::POS, -131, 0xcfb46fc4'6d28c32c'9ae5ad3d'a7749dc8_u128},
        {Sign::POS, -131, 0x90f71352'c806c830'20edb8b2'7594386b_u128},
        {Sign::POS, -132, 0xe8473840'd511dc77'd63def5d'7f4de9c0_u128},
        {Sign::POS, -132, 0xc9c6eb30'aaf2b63d'ec20f671'8689534a_u128},
        {Sign::POS, -132, 0xb8dcfa84'eb6cab93'3023ddcc'b8f68a2f_u128},
        {Sign::POS, -132, 0xafde4094'c1a14390'9609a3ea'847225a9_u128},
        {Sign::POS, -132, 0xac1254e7'5852a836'b2aca5e5'0cfc484f_u128},
        {Sign::POS, -132, 0xac0d3ffa'd6171016'b1a12557'858663c1_u128},
        {Sign::POS, -132, 0xaf0877f9'0ca5c52f'fc54b5af'b5cbc350_u128},
        {Sign::POS, -132, 0xb498574f'af349a2b'f391ff83'b3570919_u128},
        {Sign::POS, -132, 0xbc87c7bb'34182440'280647cd'976affb0_u128},
        {Sign::POS, -132, 0xc6c5688f'58a42593'4569de36'0855c393_u128},
        {Sign::POS, -132, 0xd368b088'5bb9496a'dd7c92df'8798aaf7_u128},
        {Sign::POS, -132, 0xe272168a'c8dbe668'381542bf'fc24c266_u128},
    },
    {
        {Sign::POS, -127, 0x83fbb09c'fbb0ebf4'208c9037'70373f79_u128},
        {Sign::POS, -130, 0xc9de6f84'8e652b0b'3b2a2bb9'f7ce3de8_u128},
        {Sign::POS, -131, 0xd6ac93c7'6e215233'f184fdcc'e5872970_u128},
        {Sign::POS, -131, 0x987a35b9'87c02522'1927dee9'70fc6b18_u128},
        {Sign::POS, -132, 0xf8be450d'266409a9'2e534ffd'905f4424_u128},
        {Sign::POS, -132, 0xdc0c36d7'34415e3b'c5121c4d'4e28c17d_u128},
        {Sign::POS, -132, 0xcd551b98'81d982a8'1399d9ba'ddf55821_u128},
        {Sign::POS, -132, 0xc6f91e3f'428d6be3'646f3147'20445145_u128},
        {Sign::POS, -132, 0xc64f100c'85e1e8f1'6f501d1e'2155f872_u128},
        {Sign::POS, -132, 0xc9fe25ae'295f1f24'5924cf9a'036a31f2_u128},
        {Sign::POS, -132, 0xd157410e'fcc10fbb'fceb318a'b4990bd7_u128},
        {Sign::POS, -132, 0xdc0aeb56'ca679f92'3b3c44d8'99b1add7_u128},
        {Sign::POS, -132, 0xea05b383'bc339550'e5c5c34b'bfa416a1_u128},
        {Sign::POS, -132, 0xfb5e3897'5a5c8f62'280a90dc'9ebe9107_u128},
        {Sign::POS, -131, 0x88301d81'b38f225d'2226ab7e'df342d90_u128},
        {Sign::POS, -131, 0x949e3465'e4a8aef7'46311182'5fc3fde8_u128},
    },
    {
        {Sign::POS, -127, 0x846178eb'1c7260da'3e0aca9a'51e68d84_u128},
        {Sign::POS, -130, 0xcd47ac90'3c311c2b'98dd7493'4656d210_u128},
        {Sign::POS, -131, 0xde020b2d'abd5628c'b88634e5'73f312fc_u128},
        {Sign::POS, -131, 0xa086fafa'c220fb73'9939cae3'2d69683f_u128},
        {Sign::POS, -131, 0x855b5efa'f6963d73'e4664cb1'd43f03a9_u128},
        {Sign::POS, -132, 0xf05c9774'fe0de25c'ccf1c1df'd2ed9941_u128},
        {Sign::POS, -132, 0xe484a941'19639229'f06ae955'f8edc7d1_u128},
        {Sign::POS, -132, 0xe1a32bb2'52ca122c'bf2f0904'cfc476cb_u128},
        {Sign::POS, -132, 0xe528e091'7bb8a01a'9218ce3e'1e85af60_u128},
        {Sign::POS, -132, 0xeddd556a'faa2d46f'e91c61fa'adf12aec_u128},
        {Sign::POS, -132, 0xfb390fa3'15e9d55f'5683c0c4'c7719f81_u128},
        {Sign::POS, -131, 0x868e5fa4'15597c8f'7c42a262'8f2d6332_u128},
        {Sign::POS, -131, 0x91d79767'a3d037f9'cd84ead5'c0714310_u128},
        {Sign::POS, -131, 0x9fa6a035'915bc052'377a8abb'faf4e3c6_u128},
        {Sign::POS, -131, 0xb04edefd'6ac2a93e'ec33e6f6'3d53e7c2_u128},
        {Sign::POS, -131, 0xc416980d'dc5c186b'7bdcded6'97ea5844_u128},
    },
    {
        {Sign::POS, -127, 0x84c8fd4d'ffdf9fc6'bdd7ebca'88183d7b_u128},
        {Sign::POS, -130, 0xd0cf0544'11dbf845'cb6eeae5'bc980e2f_u128},
        {Sign::POS, -131, 0xe5bb9480'7ce0eaca'74300a46'8398e944_u128},
        {Sign::POS, -131, 0xa92a18f8'd611860b'5f2ef8c6'8e8ca002_u128},
        {Sign::POS, -131, 0x8f2e1684'17eb4e6c'1ec44b9b'e4b1c3e5_u128},
        {Sign::POS, -131, 0x837f1764'0ee8f416'8694b4a1'c647af0c_u128},
        {Sign::POS, -132, 0xfed7e2a9'05a5190e'b7d70a61'a24ad801_u128},
        {Sign::POS, -131, 0x803f29ff'dc6fd2bc'3c3c4b50'a9dc860c_u128},
        {Sign::POS, -131, 0x84c61e09'b8aa35e4'96239f9c'b1d00b3c_u128},
        {Sign::POS, -131, 0x8c7ed311'f77980d6'842ddf90'6a68a0bc_u128},
        {Sign::POS, -131, 0x9746077b'd397c2d1'038a4744'a76f5fb5_u128},
        {Sign::POS, -131, 0xa5341277'c4185ace'54f26328'322158e8_u128},
        {Sign::POS, -131, 0xb68d78f5'0972f6de'9189aa23'd3ecefc2_u128},
        {Sign::POS, -131, 0xcbbcefc2'15bade4e'f1d36947'c8b6e460_u128},
        {Sign::POS, -131, 0xe564a459'c851390d'd45a4748'f29f182b_u128},
        {Sign::POS, -130, 0x820ea28b'c89662c3'2a64ccdc'efb2b259_u128},
    },
    {
        {Sign::POS, -127, 0x85324d39'f30f9174'ac0d817e'9c744b0b_u128},
        {Sign::POS, -130, 0xd476186e'49c47f3a'a71f8886'7f9f21c4_u128},
        {Sign::POS, -131, 0xede08f54'a830e87b'07881700'65e57b6c_u128},
        {Sign::POS, -131, 0xb271b8eb'309963ee'89187c73'0b92f7d5_u128},
        {Sign::POS, -131, 0x99f0011d'95d3a6dd'282bd00a'db808151_u128},
        {Sign::POS, -131, 0x9021134e'02b479e7'3aabf9bb'b7ab6cf3_u128},
        {Sign::POS, -131, 0x8e673bf2'f11db54a'909c4c72'6389499f_u128},
        {Sign::POS, -131, 0x9226a371'88dd55f7'bfe21777'4a42a7ae_u128},
        {Sign::POS, -131, 0x9a4d78fc'9df79d9a'44609c02'a625808a_u128},
        {Sign::POS, -131, 0xa68335fb'41d2d91c'e7bbd2a3'31a1d17b_u128},
        {Sign::POS, -131, 0xb6d89c39'28d0cb26'809d4df6'e55cba1a_u128},
        {Sign::POS, -131, 0xcba71468'9177fc2d'7f23df2f'37226488_u128},
        {Sign::POS, -131, 0xe5846de8'44833ae9'34416c87'0315eb9e_u128},
        {Sign::POS, -130, 0x82a07032'64e6226b'200d94a1'66fc7951_u128},
        {Sign::POS, -130, 0x9602695c'b6fa8886'68ca0cba'b59ea683_u128},
        {Sign::POS, -130, 0xad7d185a'ab3d14dd'd908a7b1'c57352bb_u128},
    },
    {
        {Sign::POS, -127, 0x859d78fa'4405d8fa'287dbc69'95d0975e_u128},
        {Sign::POS, -130, 0xd83ea3bc'131d6baa'67c51d88'4c4dae01_u128},
        {Sign::POS, -131, 0xf6790edb'df07342b'aad85870'167af128_u128},
        {Sign::POS, -131, 0xbc6daa33'12be0f85'bc7fa753'52b10a83_u128},
        {Sign::POS, -131, 0xa5bd41bc'9c986b13'1af2542e'92aacb59_u128},
        {Sign::POS, -131, 0x9e4358bc'24e04364'b4539b76'e444b790_u128},
        {Sign::POS, -131, 0x9f7fc21b'dca1f2b5'f3f6d44b'c5a37626_u128},
        {Sign::POS, -131, 0xa6fd793c'0b9c44c1'30a518cc'66b5e511_u128},
        {Sign::POS, -131, 0xb3dccfac'cd1592b3'bcd6b7c0'9749993d_u128},
        {Sign::POS, -131, 0xc6056c3a'4a5f329a'48f1429d'27f930fc_u128},
        {Sign::POS, -131, 0xddd9e529'858a4502'6e7f3d1c'1e7dcb89_u128},
        {Sign::POS, -131, 0xfc1bccee'dc8d2567'1721c468'6f7f53ec_u128},
        {Sign::POS, -130, 0x90f2bb21'5cdbe7e2'f9ef8e12'059cc66a_u128},
        {Sign::POS, -130, 0xa857d5df'5b4da940'15ce4e95'7201fc79_u128},
        {Sign::POS, -130, 0xc54119c0'10c02bf4'd87ece17'1ef85c5f_u128},
        {Sign::POS, -130, 0xe8c50ebc'880356de'2c1f4c42'9ee9748f_u128},
    },
    {
        {Sign::POS, -127, 0x860a91c1'6b9b2c23'2dd99707'ab3d688b_u128},
        {Sign::POS, -130, 0xdc2a86b1'5fdb645d'ea2781dd'25555f49_u128},
        {Sign::POS, -131, 0xff8def07'd1e514d7'b2e8ebb6'5c3afe5e_u128},
        {Sign::POS, -131, 0xc72f9d5b'4fb559e3'20db92e3'a5ae3f73_u128},
        {Sign::POS, -131, 0xb2b5f45b'1d26f4dd'0b210309'fb68914f_u128},
        {Sign::POS, -131, 0xae1cbaae'c7b55465'4da858f5'47e62a37_u128},
        {Sign::POS, -131, 0xb30f3998'10202a0d'a52ec085'a7d63289_u128},
        {Sign::POS, -131, 0xbf51f27f'b7aff89d'dc24e2aa'208d2054_u128},
        {Sign::POS, -131, 0xd250735e'87d0b527'6f99bcc9'bd6fc717_u128},
        {Sign::POS, -131, 0xec543ec2'bddb2efb'36d9ce81'a7c84336_u128},
        {Sign::POS, -130, 0x871f73e3'298ef45c'eed83998'2bc731b9_u128},
        {Sign::POS, -130, 0x9cbb5447'af8574f1'21fa4cda'93d82b7e_u128},
        {Sign::POS, -130, 0xb7f5a6c0'430a347f'11b22cde'91de0885_u128},
        {Sign::POS, -130, 0xda153cc4'14abdb96'840df7c2'3299fec0_u128},
        {Sign::POS, -129, 0x826c129b'3e4a2612'b2cd11f1'4d2ba60c_u128},
        {Sign::POS, -129, 0x9d19c289'fc0e8aa4'f351418b'b760ce90_u128},
    },
};

LIBC_INLINE_VAR constexpr DFloat128 PI_OVER_TWO_F128 = {
    Sign::POS, -127, 0xc90fdaa2'2168c234'c4c6628b'80dc1cd1_u128};

LIBC_INLINE_VAR constexpr DFloat128 PI_F128 = {
    Sign::POS, -126, 0xc90fdaa2'2168c234'c4c6628b'80dc1cd1_u128};

LIBC_INLINE constexpr DFloat128 asin_eval(const DFloat128 &u, unsigned idx) {
  return fputil::polyeval(u, ASIN_COEFFS_F128[idx][0], ASIN_COEFFS_F128[idx][1],
                          ASIN_COEFFS_F128[idx][2], ASIN_COEFFS_F128[idx][3],
                          ASIN_COEFFS_F128[idx][4], ASIN_COEFFS_F128[idx][5],
                          ASIN_COEFFS_F128[idx][6], ASIN_COEFFS_F128[idx][7],
                          ASIN_COEFFS_F128[idx][8], ASIN_COEFFS_F128[idx][9],
                          ASIN_COEFFS_F128[idx][10], ASIN_COEFFS_F128[idx][11],
                          ASIN_COEFFS_F128[idx][12], ASIN_COEFFS_F128[idx][13],
                          ASIN_COEFFS_F128[idx][14], ASIN_COEFFS_F128[idx][15]);
}

// 1/pi as DoubleDouble (~106 bits of precision).
LIBC_INLINE_VAR constexpr DoubleDouble ONE_OVER_PI_DD = {-0x1.6b01ec5417056p-56,
                                                         0x1.45f306dc9c883p-2};

// 1/pi as DFloat128 (~128 bits of precision).
LIBC_INLINE_VAR constexpr DFloat128 ONE_OVER_PI_F128 = {
    Sign::POS, -129, 0xa2f9836e'4e441529'fc2757d1'f534ddc0_u128};

// 0.5 as DFloat128 (exact).
LIBC_INLINE_VAR constexpr DFloat128 HALF_F128 = {
    Sign::POS, -128, 0x80000000'00000000'00000000'00000000_u128};

// Compute asin(sqrt(u))/(pi*sqrt(u)) in DoubleDouble precision by wrapping
// asin_eval and multiplying by 1/pi.
LIBC_INLINE DoubleDouble asinpi_eval(const DoubleDouble &u, unsigned &idx,
                                     double &err) {
  DoubleDouble p = asin_eval(u, idx, err);
  DoubleDouble result = fputil::quick_mult(p, ONE_OVER_PI_DD);
  // Scale error by ~1/pi and add multiplication rounding error.
  err = err * 0x1.46p-2 + 0x1.0p-98;
  return result;
}

// Compute asin(sqrt(u))/(pi*sqrt(u)) in DFloat128 precision.
LIBC_INLINE constexpr DFloat128 asinpi_eval(const DFloat128 &u, unsigned idx) {
  DFloat128 p = asin_eval(u, idx);
  return fputil::quick_mul(p, ONE_OVER_PI_F128);
}

} // namespace asin_internal

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_ASIN_UTILS_H


namespace LIBC_NAMESPACE_DECL {

namespace math {

LIBC_INLINE double asin(double x) {
  using namespace asin_internal;
  using FPBits = fputil::FPBits<double>;

  FPBits xbits(x);
  int x_exp = xbits.get_biased_exponent();

  // |x| < 0.5.
  if (x_exp < FPBits::EXP_BIAS - 1) {
    // |x| < 2^-26.
    if (LIBC_UNLIKELY(x_exp < FPBits::EXP_BIAS - 26)) {
      // When |x| < 2^-26, the relative error of the approximation asin(x) ~ x
      // is:
      //   |asin(x) - x| / |asin(x)| < |x^3| / (6|x|)
      //                             = x^2 / 6
      //                             < 2^-54
      //                             < epsilon(1)/2.
      // So the correctly rounded values of asin(x) are:
      //   = x + sign(x)*eps(x) if (rounding mode = FE_UPWARD and x > 0),
      //                        or (rounding mode = FE_DOWNWARD and x < 0),
      //   = x otherwise.
#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
      return x;
#else
      return fputil::round_small_away_from_zero(x);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    }

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    double xsq = x * x;
    return fputil::multiply_add(x * xsq, asin_eval(xsq), x);
#else
    using DFloat128 = fputil::DyadicFloat<128>;
    using DoubleDouble = fputil::DoubleDouble;

    unsigned idx = 0;
    DoubleDouble x_sq = fputil::exact_mult(x, x);
    double err = xbits.abs().get_val() * 0x1.0p-51;
    // Polynomial approximation:
    //   p ~ asin(x)/x

    DoubleDouble p = asin_eval(x_sq, idx, err);
    // asin(x) ~ x * (ASIN_COEFFS[idx][0] + p)
    DoubleDouble r0 = fputil::exact_mult(x, p.hi);
    double r_lo = fputil::multiply_add(x, p.lo, r0.lo);

    // Ziv's accuracy test.

    double r_upper = r0.hi + (r_lo + err);
    double r_lower = r0.hi + (r_lo - err);

    if (LIBC_LIKELY(r_upper == r_lower))
      return r_upper;

    // Ziv's accuracy test failed, perform 128-bit calculation.

    // Recalculate mod 1/64.
    idx = static_cast<unsigned>(fputil::nearest_integer(x_sq.hi * 0x1.0p6));

    // Get x^2 - idx/64 exactly.  When FMA is available, double-double
    // multiplication will be correct for all rounding modes.  Otherwise we use
    // DFloat128 directly.
    DFloat128 x_f128(x);

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
    // u = x^2 - idx/64
    DFloat128 u_hi(
        fputil::sub_multiply(x_sq.hi, static_cast<double>(idx), 0x1.0p-6));
    DFloat128 u = fputil::quick_add(u_hi, DFloat128(x_sq.lo));
#else
    DFloat128 x_sq_f128 = fputil::quick_mul(x_f128, x_f128);
    DFloat128 u = fputil::quick_add(
        x_sq_f128, DFloat128(static_cast<double>(idx) * (-0x1.0p-6)));
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

    DFloat128 p_f128 = asin_eval(u, idx);
    DFloat128 r = fputil::quick_mul(x_f128, p_f128);

    return static_cast<double>(r);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  }
  // |x| >= 0.5

  double x_abs = xbits.abs().get_val();

  // Maintaining the sign:
  constexpr double SIGN[2] = {1.0, -1.0};
  double x_sign = SIGN[xbits.is_neg()];

  // |x| >= 1
  if (LIBC_UNLIKELY(x_exp >= FPBits::EXP_BIAS)) {
    // x = +-1, asin(x) = +- pi/2
    if (x_abs == 1.0) {
      // return +- pi/2
      return fputil::multiply_add(x_sign, PI_OVER_TWO.hi,
                                  x_sign * PI_OVER_TWO.lo);
    }
    // |x| > 1, return NaN.
    if (xbits.is_quiet_nan())
      return x;

    // Set domain error for non-NaN input.
    if (!xbits.is_nan())
      fputil::set_errno_if_required(EDOM);

    fputil::raise_except_if_required(FE_INVALID);
    return FPBits::quiet_nan().get_val();
  }

  // When |x| >= 0.5, we perform range reduction as follow:
  //
  // Assume further that 0.5 <= x < 1, and let:
  //   y = asin(x)
  // We will use the double angle formula:
  //   cos(2y) = 1 - 2 sin^2(y)
  // and the complement angle identity:
  //   x = sin(y) = cos(pi/2 - y)
  //              = 1 - 2 sin^2 (pi/4 - y/2)
  // So:
  //   sin(pi/4 - y/2) = sqrt( (1 - x)/2 )
  // And hence:
  //   pi/4 - y/2 = asin( sqrt( (1 - x)/2 ) )
  // Equivalently:
  //   asin(x) = y = pi/2 - 2 * asin( sqrt( (1 - x)/2 ) )
  // Let u = (1 - x)/2, then:
  //   asin(x) = pi/2 - 2 * asin( sqrt(u) )
  // Moreover, since 0.5 <= x < 1:
  //   0 < u <= 1/4, and 0 < sqrt(u) <= 0.5,
  // And hence we can reuse the same polynomial approximation of asin(x) when
  // |x| <= 0.5:
  //   asin(x) ~ pi/2 - 2 * sqrt(u) * P(u),

  // u = (1 - |x|)/2
  double u = fputil::sub_multiply(0.5, x_abs, 0.5);
  // v_hi + v_lo ~ sqrt(u).
  // Let:
  //   h = u - v_hi^2 = (sqrt(u) - v_hi) * (sqrt(u) + v_hi)
  // Then:
  //   sqrt(u) = v_hi + h / (sqrt(u) + v_hi)
  //           ~ v_hi + h / (2 * v_hi)
  // So we can use:
  //   v_lo = h / (2 * v_hi).
  // Then,
  //   asin(x) ~ pi/2 - 2*(v_hi + v_lo) * P(u)
  double v_hi = fputil::sqrt<double>(u);

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  double neg2_v = -2.0 * v_hi;
  double r = x_sign * fputil::multiply_add(neg2_v * u, asin_eval(u),
                                           PI_OVER_TWO.hi + neg2_v);
  return r;
#else

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  double h = fputil::sub_multiply(u, v_hi, v_hi);
#else
  DoubleDouble v_hi_sq = fputil::exact_mult(v_hi, v_hi);
  double h = (u - v_hi_sq.hi) - v_hi_sq.lo;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

  // Scale v_lo and v_hi by 2 from the formula:
  //   vh = v_hi * 2
  //   vl = 2*v_lo = h / v_hi.
  double vh = v_hi * 2.0;
  double vl = h / v_hi;

  // Polynomial approximation:
  //   p ~ asin(sqrt(u))/sqrt(u)
  unsigned idx = 0;
  double err = vh * 0x1.0p-51;

  DoubleDouble p = asin_eval(DoubleDouble{0.0, u}, idx, err);

  // Perform computations in double-double arithmetic:
  //   asin(x) = pi/2 - (v_hi + v_lo) * (ASIN_COEFFS[idx][0] + p)
  DoubleDouble r0 = fputil::quick_mult(DoubleDouble{vl, vh}, p);
  DoubleDouble r = fputil::exact_add(PI_OVER_TWO.hi, -r0.hi);

  double r_lo = PI_OVER_TWO.lo - r0.lo + r.lo;

  // Ziv's accuracy test.

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  double r_upper = fputil::multiply_add(
      r.hi, x_sign, fputil::multiply_add(r_lo, x_sign, err));
  double r_lower = fputil::multiply_add(
      r.hi, x_sign, fputil::multiply_sub(r_lo, x_sign, err));
#else
  r_lo *= x_sign;
  r.hi *= x_sign;
  double r_upper = r.hi + (r_lo + err);
  double r_lower = r.hi + (r_lo - err);
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

  if (LIBC_LIKELY(r_upper == r_lower))
    return r_upper;

  // Ziv's accuracy test failed, we redo the computations in DFloat128.
  // Recalculate mod 1/64.
  idx = static_cast<unsigned>(fputil::nearest_integer(u * 0x1.0p6));

  // After the first step of Newton-Raphson approximating v = sqrt(u), we have
  // that:
  //   sqrt(u) = v_hi + h / (sqrt(u) + v_hi)
  //      v_lo = h / (2 * v_hi)
  // With error:
  //   sqrt(u) - (v_hi + v_lo) = h * ( 1/(sqrt(u) + v_hi) - 1/(2*v_hi) )
  //                           = -h^2 / (2*v * (sqrt(u) + v)^2).
  // Since:
  //   (sqrt(u) + v_hi)^2 ~ (2sqrt(u))^2 = 4u,
  // we can add another correction term to (v_hi + v_lo) that is:
  //   v_ll = -h^2 / (2*v_hi * 4u)
  //        = -v_lo * (h / 4u)
  //        = -vl * (h / 8u),
  // making the errors:
  //   sqrt(u) - (v_hi + v_lo + v_ll) = O(h^3)
  // well beyond 128-bit precision needed.

  // Get the rounding error of vl = 2 * v_lo ~ h / vh
  // Get full product of vh * vl
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  double vl_lo = fputil::sub_multiply(h, v_hi, vl) / v_hi;
#else
  DoubleDouble vh_vl = fputil::exact_mult(v_hi, vl);
  double vl_lo = ((h - vh_vl.hi) - vh_vl.lo) / v_hi;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // vll = 2*v_ll = -vl * (h / (4u)).
  double t = h * (-0.25) / u;
  double vll = fputil::multiply_add(vl, t, vl_lo);
  // m_v = -(v_hi + v_lo + v_ll).
  DFloat128 m_v = fputil::quick_add(
      DFloat128(vh), fputil::quick_add(DFloat128(vl), DFloat128(vll)));
  m_v.sign = Sign::NEG;

  // Perform computations in DFloat128:
  //   asin(x) = pi/2 - (v_hi + v_lo + vll) * P(u).
  DFloat128 y_f128(fputil::sub_multiply(u, static_cast<double>(idx), 0x1.0p-6));

  DFloat128 p_f128 = asin_eval(y_f128, idx);
  DFloat128 r0_f128 = fputil::quick_mul(m_v, p_f128);
  DFloat128 r_f128 = fputil::quick_add(PI_OVER_TWO_F128, r0_f128);

  if (xbits.is_neg())
    r_f128.sign = Sign::NEG;

  return static_cast<double>(r_f128);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_ASIN_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::asin;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_ASIN_H

//===-- Shared acos function ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_ACOS_H
#define LLVM_LIBC_SHARED_MATH_ACOS_H

//===-- Implementation header for acos --------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_ACOS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_ACOS_H


namespace LIBC_NAMESPACE_DECL {

namespace math {

LIBC_INLINE double acos(double x) {
  using DoubleDouble = fputil::DoubleDouble;
  using namespace asin_internal;
  using FPBits = fputil::FPBits<double>;

  FPBits xbits(x);
  int x_exp = xbits.get_biased_exponent();

  // |x| < 0.5.
  if (x_exp < FPBits::EXP_BIAS - 1) {
    // |x| < 2^-55.
    if (LIBC_UNLIKELY(x_exp < FPBits::EXP_BIAS - 55)) {
      // When |x| < 2^-55, acos(x) = pi/2
#if defined(LIBC_MATH_HAS_SKIP_ACCURATE_PASS)
      return PI_OVER_TWO.hi;
#else
      // Force the evaluation and prevent constant propagation so that it
      // is rounded correctly for FE_UPWARD rounding mode.
      return (xbits.abs().get_val() + 0x1.0p-160) + PI_OVER_TWO.hi;
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    }

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    // acos(x) = pi/2 - asin(x)
    //         = pi/2 - x * (1 + x^2 * P1(x^2))
    //         = pi/2 - x - x^3 * P1(x^2)
    double xsq = x * x;
    return PI_OVER_TWO.hi +
           fputil::sub_multiply(PI_OVER_TWO.lo - x, x * xsq, asin_eval(xsq));
#else
    unsigned idx = 0;
    DoubleDouble x_sq = fputil::exact_mult(x, x);
    double err = xbits.abs().get_val() * 0x1.0p-51;
    // Polynomial approximation:
    //   p ~ asin(x)/x
    DoubleDouble p = asin_eval(x_sq, idx, err);
    // asin(x) ~ x * p
    DoubleDouble r0 = fputil::exact_mult(x, p.hi);
    // acos(x) = pi/2 - asin(x)
    //         ~ pi/2 - x * p
    //         = pi/2 - x * (p.hi + p.lo)
    double r_hi = fputil::sub_multiply(PI_OVER_TWO.hi, x, p.hi);
    // Use Dekker's 2SUM algorithm to compute the lower part.
    double r_lo = ((PI_OVER_TWO.hi - r_hi) - r0.hi) - r0.lo;
    r_lo = fputil::sub_multiply(r_lo + PI_OVER_TWO.lo, x, p.lo);

    // Ziv's accuracy test.

    double r_upper = r_hi + (r_lo + err);
    double r_lower = r_hi + (r_lo - err);

    if (LIBC_LIKELY(r_upper == r_lower))
      return r_upper;

    // Ziv's accuracy test failed, perform 128-bit calculation.

    // Recalculate mod 1/64.
    idx = static_cast<unsigned>(fputil::nearest_integer(x_sq.hi * 0x1.0p6));

    // Get x^2 - idx/64 exactly.  When FMA is available, double-double
    // multiplication will be correct for all rounding modes.  Otherwise we use
    // DFloat128 directly.
    DFloat128 x_f128(x);

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
    // u = x^2 - idx/64
    DFloat128 u_hi(
        fputil::sub_multiply(x_sq.hi, static_cast<double>(idx), 0x1.0p-6));
    DFloat128 u = fputil::quick_add(u_hi, DFloat128(x_sq.lo));
#else
    DFloat128 x_sq_f128 = fputil::quick_mul(x_f128, x_f128);
    DFloat128 u = fputil::quick_add(
        x_sq_f128, DFloat128(static_cast<double>(idx) * (-0x1.0p-6)));
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

    DFloat128 p_f128 = asin_eval(u, idx);
    // Flip the sign of x_f128 to perform subtraction.
    x_f128.sign = x_f128.sign.negate();
    DFloat128 r =
        fputil::quick_add(PI_OVER_TWO_F128, fputil::quick_mul(x_f128, p_f128));

    return static_cast<double>(r);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  }
  // |x| >= 0.5

  double x_abs = xbits.abs().get_val();

  // Maintaining the sign:
  constexpr double SIGN[2] = {1.0, -1.0};
  double x_sign = SIGN[xbits.is_neg()];
  // |x| >= 1
  if (LIBC_UNLIKELY(x_exp >= FPBits::EXP_BIAS)) {
    // x = +-1, asin(x) = +- pi/2
    if (x_abs == 1.0) {
      // x = 1, acos(x) = 0,
      // x = -1, acos(x) = pi
      return x == 1.0 ? 0.0 : fputil::sub_multiply(PI.lo, x_sign, PI.hi);
    }
    // |x| > 1, return NaN.
    if (xbits.is_quiet_nan())
      return x;

    // Set domain error for non-NaN input.
    if (!xbits.is_nan())
      fputil::set_errno_if_required(EDOM);

    fputil::raise_except_if_required(FE_INVALID);
    return FPBits::quiet_nan().get_val();
  }

  // When |x| >= 0.5, we perform range reduction as follow:
  //
  // When 0.5 <= x < 1, let:
  //   y = acos(x)
  // We will use the double angle formula:
  //   cos(2y) = 1 - 2 sin^2(y)
  // and the complement angle identity:
  //   x = cos(y) = 1 - 2 sin^2 (y/2)
  // So:
  //   sin(y/2) = sqrt( (1 - x)/2 )
  // And hence:
  //   y/2 = asin( sqrt( (1 - x)/2 ) )
  // Equivalently:
  //   acos(x) = y = 2 * asin( sqrt( (1 - x)/2 ) )
  // Let u = (1 - x)/2, then:
  //   acos(x) = 2 * asin( sqrt(u) )
  // Moreover, since 0.5 <= x < 1:
  //   0 < u <= 1/4, and 0 < sqrt(u) <= 0.5,
  // And hence we can reuse the same polynomial approximation of asin(x) when
  // |x| <= 0.5:
  //   acos(x) ~ 2 * sqrt(u) * P(u).
  //
  // When -1 < x <= -0.5, we reduce to the previous case using the formula:
  //   acos(x) = pi - acos(-x)
  //           = pi - 2 * asin ( sqrt( (1 + x)/2 ) )
  //           ~ pi - 2 * sqrt(u) * P(u),
  // where u = (1 - |x|)/2.

  // u = (1 - |x|)/2
  double u = fputil::sub_multiply(0.5, x_abs, 0.5);
  // v_hi + v_lo ~ sqrt(u).
  // Let:
  //   h = u - v_hi^2 = (sqrt(u) - v_hi) * (sqrt(u) + v_hi)
  // Then:
  //   sqrt(u) = v_hi + h / (sqrt(u) + v_hi)
  //            ~ v_hi + h / (2 * v_hi)
  // So we can use:
  //   v_lo = h / (2 * v_hi).
  double v_hi = fputil::sqrt<double>(u);

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  constexpr DoubleDouble CONST_TERM[2] = {{0.0, 0.0}, PI};
  DoubleDouble const_term = CONST_TERM[xbits.is_neg()];

  double scale = x_sign * 2.0 * v_hi;
  double r = const_term.hi + fputil::multiply_add(scale * u, asin_eval(u),
                                                  const_term.lo + scale);
  return r;
#else

#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  double h = fputil::sub_multiply(u, v_hi, v_hi);
#else
  DoubleDouble v_hi_sq = fputil::exact_mult(v_hi, v_hi);
  double h = (u - v_hi_sq.hi) - v_hi_sq.lo;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE

  // Scale v_lo and v_hi by 2 from the formula:
  //   vh = v_hi * 2
  //   vl = 2*v_lo = h / v_hi.
  double vh = v_hi * 2.0;
  double vl = h / v_hi;

  // Polynomial approximation:
  //   p ~ asin(sqrt(u))/sqrt(u)
  unsigned idx = 0;
  double err = vh * 0x1.0p-51;

  DoubleDouble p = asin_eval(DoubleDouble{0.0, u}, idx, err);

  // Perform computations in double-double arithmetic:
  //   asin(x) = pi/2 - (v_hi + v_lo) * (ASIN_COEFFS[idx][0] + p)
  DoubleDouble r0 = fputil::quick_mult(DoubleDouble{vl, vh}, p);

  double r_hi = 0, r_lo = 0;
  if (xbits.is_pos()) {
    r_hi = r0.hi;
    r_lo = r0.lo;
  } else {
    DoubleDouble r = fputil::exact_add(PI.hi, -r0.hi);
    r_hi = r.hi;
    r_lo = (PI.lo - r0.lo) + r.lo;
  }

  // Ziv's accuracy test.

  double r_upper = r_hi + (r_lo + err);
  double r_lower = r_hi + (r_lo - err);

  if (LIBC_LIKELY(r_upper == r_lower))
    return r_upper;

  // Ziv's accuracy test failed, we redo the computations in DFloat128.
  // Recalculate mod 1/64.
  idx = static_cast<unsigned>(fputil::nearest_integer(u * 0x1.0p6));

  // After the first step of Newton-Raphson approximating v = sqrt(u), we have
  // that:
  //   sqrt(u) = v_hi + h / (sqrt(u) + v_hi)
  //      v_lo = h / (2 * v_hi)
  // With error:
  //   sqrt(u) - (v_hi + v_lo) = h * ( 1/(sqrt(u) + v_hi) - 1/(2*v_hi) )
  //                           = -h^2 / (2*v * (sqrt(u) + v)^2).
  // Since:
  //   (sqrt(u) + v_hi)^2 ~ (2sqrt(u))^2 = 4u,
  // we can add another correction term to (v_hi + v_lo) that is:
  //   v_ll = -h^2 / (2*v_hi * 4u)
  //        = -v_lo * (h / 4u)
  //        = -vl * (h / 8u),
  // making the errors:
  //   sqrt(u) - (v_hi + v_lo + v_ll) = O(h^3)
  // well beyond 128-bit precision needed.

  // Get the rounding error of vl = 2 * v_lo ~ h / vh
  // Get full product of vh * vl
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  double vl_lo = fputil::sub_multiply(h, v_hi, vl) / v_hi;
#else
  DoubleDouble vh_vl = fputil::exact_mult(v_hi, vl);
  double vl_lo = ((h - vh_vl.hi) - vh_vl.lo) / v_hi;
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // vll = 2*v_ll = -vl * (h / (4u)).
  double t = h * (-0.25) / u;
  double vll = fputil::multiply_add(vl, t, vl_lo);
  // m_v = -(v_hi + v_lo + v_ll).
  DFloat128 m_v = fputil::quick_add(
      DFloat128(vh), fputil::quick_add(DFloat128(vl), DFloat128(vll)));
  m_v.sign = xbits.sign();

  // Perform computations in DFloat128:
  //   acos(x) = (v_hi + v_lo + vll) * P(u)         , when 0.5 <= x < 1,
  //           = pi - (v_hi + v_lo + vll) * P(u)    , when -1 < x <= -0.5.
  DFloat128 y_f128(fputil::sub_multiply(u, static_cast<double>(idx), 0x1.0p-6));

  DFloat128 p_f128 = asin_eval(y_f128, idx);
  DFloat128 r_f128 = fputil::quick_mul(m_v, p_f128);

  if (xbits.is_neg())
    r_f128 = fputil::quick_add(PI_F128, r_f128);

  return static_cast<double>(r_f128);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_ACOS_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::acos;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_ACOS_H

//===-- Shared atan function ------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_ATAN_H
#define LLVM_LIBC_SHARED_MATH_ATAN_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for atan.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_H


#ifndef LIBC_MATH_ATAN_IMPL
#define LIBC_MATH_ATAN_IMPL double_eval
#endif // !LIBC_MATH_ATAN_IMPL

#if LIBC_MATH_IMPL_IS(LIBC_MATH_ATAN_IMPL, double_eval)
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Double-precision implementation of atan(x).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_DOUBLE_EVAL_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_DOUBLE_EVAL_H

//===-- Collection of utils for atan/atan2 ----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_UTILS_H


namespace LIBC_NAMESPACE_DECL {

namespace atan_internal {

using DoubleDouble = fputil::DoubleDouble;
using DFloat128 = fputil::DyadicFloat<128>;

// atan(i/64) with i = 0..64, generated by Sollya with:
// > for i from 0 to 64 do {
//     a = round(atan(i/64), D, RN);
//     b = round(atan(i/64) - a, D, RN);
//     print("{", b, ",", a, "},");
//   };
LIBC_INLINE_VAR constexpr DoubleDouble ATAN_I[65] = {
    {0.0, 0.0},
    {-0x1.220c39d4dff5p-61, 0x1.fff555bbb729bp-7},
    {-0x1.5ec431444912cp-60, 0x1.ffd55bba97625p-6},
    {-0x1.86ef8f794f105p-63, 0x1.7fb818430da2ap-5},
    {-0x1.c934d86d23f1dp-60, 0x1.ff55bb72cfdeap-5},
    {0x1.ac4ce285df847p-58, 0x1.3f59f0e7c559dp-4},
    {-0x1.cfb654c0c3d98p-58, 0x1.7ee182602f10fp-4},
    {0x1.f7b8f29a05987p-58, 0x1.be39ebe6f07c3p-4},
    {-0x1.cd37686760c17p-59, 0x1.fd5ba9aac2f6ep-4},
    {-0x1.b485914dacf8cp-59, 0x1.1e1fafb043727p-3},
    {0x1.61a3b0ce9281bp-57, 0x1.3d6eee8c6626cp-3},
    {-0x1.054ab2c010f3dp-58, 0x1.5c9811e3ec26ap-3},
    {0x1.347b0b4f881cap-58, 0x1.7b97b4bce5b02p-3},
    {0x1.cf601e7b4348ep-59, 0x1.9a6a8e96c8626p-3},
    {0x1.17b10d2e0e5abp-61, 0x1.b90d7529260a2p-3},
    {0x1.c648d1534597ep-57, 0x1.d77d5df205736p-3},
    {0x1.8ab6e3cf7afbdp-57, 0x1.f5b75f92c80ddp-3},
    {0x1.62e47390cb865p-56, 0x1.09dc597d86362p-2},
    {0x1.30ca4748b1bf9p-57, 0x1.18bf5a30bf178p-2},
    {-0x1.077cdd36dfc81p-56, 0x1.278372057ef46p-2},
    {-0x1.963a544b672d8p-57, 0x1.362773707ebccp-2},
    {-0x1.5d5e43c55b3bap-56, 0x1.44aa436c2af0ap-2},
    {-0x1.2566480884082p-57, 0x1.530ad9951cd4ap-2},
    {-0x1.a725715711fp-56, 0x1.614840309cfe2p-2},
    {-0x1.c63aae6f6e918p-56, 0x1.6f61941e4def1p-2},
    {0x1.69c885c2b249ap-56, 0x1.7d5604b63b3f7p-2},
    {0x1.b6d0ba3748fa8p-56, 0x1.8b24d394a1b25p-2},
    {0x1.9e6c988fd0a77p-56, 0x1.98cd5454d6b18p-2},
    {-0x1.24dec1b50b7ffp-56, 0x1.a64eec3cc23fdp-2},
    {0x1.ae187b1ca504p-56, 0x1.b3a911da65c6cp-2},
    {-0x1.cc1ce70934c34p-56, 0x1.c0db4c94ec9fp-2},
    {-0x1.a2cfa4418f1adp-56, 0x1.cde53432c1351p-2},
    {0x1.a2b7f222f65e2p-56, 0x1.dac670561bb4fp-2},
    {0x1.0e53dc1bf3435p-56, 0x1.e77eb7f175a34p-2},
    {-0x1.a3992dc382a23p-57, 0x1.f40dd0b541418p-2},
    {-0x1.b32c949c9d593p-55, 0x1.0039c73c1a40cp-1},
    {-0x1.d5b495f6349e6p-56, 0x1.0657e94db30dp-1},
    {0x1.974fa13b5404fp-58, 0x1.0c6145b5b43dap-1},
    {-0x1.2bdaee1c0ee35p-58, 0x1.1255d9bfbd2a9p-1},
    {0x1.c621cec00c301p-55, 0x1.1835a88be7c13p-1},
    {-0x1.928df287a668fp-58, 0x1.1e00babdefeb4p-1},
    {0x1.c421c9f38224ep-57, 0x1.23b71e2cc9e6ap-1},
    {-0x1.09e73b0c6c087p-56, 0x1.2958e59308e31p-1},
    {0x1.c5d5e9ff0cf8dp-55, 0x1.2ee628406cbcap-1},
    {0x1.1021137c71102p-55, 0x1.345f01cce37bbp-1},
    {-0x1.2304331d8bf46p-55, 0x1.39c391cd4171ap-1},
    {0x1.ecf8b492644fp-56, 0x1.3f13fb89e96f4p-1},
    {-0x1.f76d0163f79c8p-56, 0x1.445065b795b56p-1},
    {0x1.2419a87f2a458p-56, 0x1.4978fa3269ee1p-1},
    {0x1.4a33dbeb3796cp-55, 0x1.4e8de5bb6ec04p-1},
    {-0x1.1bb74abda520cp-55, 0x1.538f57b89061fp-1},
    {-0x1.5e5c9d8c5a95p-56, 0x1.587d81f732fbbp-1},
    {0x1.0028e4bc5e7cap-57, 0x1.5d58987169b18p-1},
    {-0x1.2b785350ee8c1p-57, 0x1.6220d115d7b8ep-1},
    {-0x1.6ea6febe8bbbap-56, 0x1.66d663923e087p-1},
    {-0x1.a80386188c50ep-55, 0x1.6b798920b3d99p-1},
    {-0x1.8c34d25aadef6p-56, 0x1.700a7c5784634p-1},
    {0x1.7b2a6165884a1p-59, 0x1.748978fba8e0fp-1},
    {0x1.406a08980374p-55, 0x1.78f6bbd5d315ep-1},
    {0x1.560821e2f3aa9p-55, 0x1.7d528289fa093p-1},
    {-0x1.bf76229d3b917p-56, 0x1.819d0b7158a4dp-1},
    {0x1.6b66e7fc8b8c3p-57, 0x1.85d69576cc2c5p-1},
    {-0x1.55b9a5e177a1bp-55, 0x1.89ff5ff57f1f8p-1},
    {-0x1.ec182ab042f61p-56, 0x1.8e17aa99cc05ep-1},
    {0x1.1a62633145c07p-55, 0x1.921fb54442d18p-1},
};

// Approximate atan(x) for |x| <= 2^-7.
// Using degree-9 Taylor polynomial:
//  P = x - x^3/3 + x^5/5 -x^7/7 + x^9/9;
// Then the absolute error is bounded by:
//   |atan(x) - P(x)| < |x|^11/11 < 2^(-7*11) / 11 < 2^-80.
// And the relative error is bounded by:
//   |(atan(x) - P(x))/atan(x)| < |x|^10 / 10 < 2^-73.
// For x = x_hi + x_lo, fully expand the polynomial and drop any terms less than
//   ulp(x_hi^3 / 3) gives us:
// P(x) ~ x_hi - x_hi^3/3 + x_hi^5/5 - x_hi^7/7 + x_hi^9/9 +
//        + x_lo * (1 - x_hi^2 + x_hi^4)
// Since p.lo is ~ x^3/3, the relative error from rounding is bounded by:
//   |(atan(x) - P(x))/atan(x)| < ulp(x^2) <= 2^(-14-52) = 2^-66.
[[maybe_unused]] LIBC_INLINE DoubleDouble atan_eval(const DoubleDouble &x) {
  DoubleDouble p;
  p.hi = x.hi;
  double x_hi_sq = x.hi * x.hi;
  // c0 ~ x_hi^2 * 1/5 - 1/3
  double c0 =
      fputil::multiply_sub(x_hi_sq, 0x1.999999999999ap-3, 0x1.5555555555555p-2);
  // c1 ~ x_hi^2 * 1/9 - 1/7
  double c1 =
      fputil::multiply_sub(x_hi_sq, 0x1.c71c71c71c71cp-4, 0x1.2492492492492p-3);
  // x_hi^3
  double x_hi_3 = x_hi_sq * x.hi;
  // x_hi^4
  double x_hi_4 = x_hi_sq * x_hi_sq;
  // d0 ~ 1/3 - x_hi^2 / 5 + x_hi^4 / 7 - x_hi^6 / 9
  double d0 = fputil::multiply_add(x_hi_4, c1, c0);
  // x_lo - x_lo * x_hi^2 + x_lo * x_hi^4
  double d1 = fputil::multiply_add(x_hi_4 - x_hi_sq, x.lo, x.lo);
  // p.lo ~ -x_hi^3/3 + x_hi^5/5 - x_hi^7/7 + x_hi^9/9 +
  //        + x_lo * (1 - x_hi^2 + x_hi^4)
  p.lo = fputil::multiply_add(x_hi_3, d0, d1);
  return p;
}

// DFloat128 versions.
// atan(i/64) with i = 0..64, generated by Sollya with:
// > for i from 1 to 64 do {
//     a = round(atan(i/64), 128, RN);
//     ll = ceil(log2(a));
//     b = 2^ll + a;
//     print("{Sign::POS, ", 2^(ll - 128), ",", b, "},");
// };
LIBC_INLINE_VAR constexpr DFloat128 ATAN_I_F128[65] = {
    {Sign::POS, 0, 0_u128},
    {Sign::POS, -134, 0xfffaaadd'db94d5bb'e78c5640'15f76048_u128},
    {Sign::POS, -133, 0xffeaaddd'4bb12542'779d776d'da8c6214_u128},
    {Sign::POS, -132, 0xbfdc0c21'86d14fcf'220e10d6'1df56ec7_u128},
    {Sign::POS, -132, 0xffaaddb9'67ef4e36'cb2792dc'0e2e0d51_u128},
    {Sign::POS, -131, 0x9facf873'e2aceb58'99c50bbf'08e6cdf6_u128},
    {Sign::POS, -131, 0xbf70c130'17887460'93567e78'4cf83676_u128},
    {Sign::POS, -131, 0xdf1cf5f3'783e1bef'71e5340b'30e5d9ef_u128},
    {Sign::POS, -131, 0xfeadd4d5'617b6e32'c897989f'3e888ef8_u128},
    {Sign::POS, -130, 0x8f0fd7d8'21b93725'bd375929'83a0af9a_u128},
    {Sign::POS, -130, 0x9eb77746'331362c3'47619d25'0360fe85_u128},
    {Sign::POS, -130, 0xae4c08f1'f6134efa'b54d3fef'0c2de994_u128},
    {Sign::POS, -130, 0xbdcbda5e'72d81134'7b0b4f88'1c9c7488_u128},
    {Sign::POS, -130, 0xcd35474b'643130e7'b00f3da1'a46eeb3b_u128},
    {Sign::POS, -130, 0xdc86ba94'93051022'f621a5c1'cb552f03_u128},
    {Sign::POS, -130, 0xebbeaef9'02b9b38c'91a2a68b'2fbd78e8_u128},
    {Sign::POS, -130, 0xfadbafc9'6406eb15'6dc79ef5'f7a217e6_u128},
    {Sign::POS, -129, 0x84ee2cbe'c31b12c5'c8e72197'0cabd3a3_u128},
    {Sign::POS, -129, 0x8c5fad18'5f8bc130'ca4748b1'bf88298d_u128},
    {Sign::POS, -129, 0x93c1b902'bf7a2df1'06459240'6fe1447a_u128},
    {Sign::POS, -129, 0x9b13b9b8'3f5e5e69'c5abb498'd27af328_u128},
    {Sign::POS, -129, 0xa25521b6'15784d45'43787549'88b8d9e3_u128},
    {Sign::POS, -129, 0xa9856cca'8e6a4eda'99b7f77b'f7d9e8c1_u128},
    {Sign::POS, -129, 0xb0a42018'4e7f0cb1'b51d51dc'200a0fc3_u128},
    {Sign::POS, -129, 0xb7b0ca0f'26f78473'8aa32122'dcfe4483_u128},
    {Sign::POS, -129, 0xbeab025b'1d9fbad3'910b8564'93411026_u128},
    {Sign::POS, -129, 0xc59269ca'50d92b6d'a1746e91'f50a28de_u128},
    {Sign::POS, -129, 0xcc66aa2a'6b58c33c'd9311fa1'4ed9b7c4_u128},
    {Sign::POS, -129, 0xd327761e'611fe5b6'427c95e9'001e7136_u128},
    {Sign::POS, -129, 0xd9d488ed'32e3635c'30f6394a'0806345d_u128},
    {Sign::POS, -129, 0xe06da64a'764f7c67'c631ed96'798cb804_u128},
    {Sign::POS, -129, 0xe6f29a19'609a84ba'60b77ce1'ca6dc2c8_u128},
    {Sign::POS, -129, 0xed63382b'0dda7b45'6fe445ec'bc3a8d03_u128},
    {Sign::POS, -129, 0xf3bf5bf8'bad1a21c'a7b837e6'86adf3fa_u128},
    {Sign::POS, -129, 0xfa06e85a'a0a0be5c'66d23c7d'5dc8ecc2_u128},
    {Sign::POS, -128, 0x801ce39e'0d205c99'a6d6c6c5'4d938596_u128},
    {Sign::POS, -128, 0x832bf4a6'd9867e2a'4b6a09cb'61a515c1_u128},
    {Sign::POS, -128, 0x8630a2da'da1ed065'd3e84ed5'013ca37e_u128},
    {Sign::POS, -128, 0x892aecdf'de9547b5'094478fc'472b4afc_u128},
    {Sign::POS, -128, 0x8c1ad445'f3e09b8c'439d8018'60205921_u128},
    {Sign::POS, -128, 0x8f005d5e'f7f59f9b'5c835e16'65c43748_u128},
    {Sign::POS, -128, 0x91db8f16'64f350e2'10e4f9c1'126e0220_u128},
    {Sign::POS, -128, 0x94ac72c9'847186f6'18c4f393'f78a32f9_u128},
    {Sign::POS, -128, 0x97731420'365e538b'abd3fe19'f1aeb6b3_u128},
    {Sign::POS, -128, 0x9a2f80e6'71bdda20'4226f8e2'204ff3bd_u128},
    {Sign::POS, -128, 0x9ce1c8e6'a0b8cdb9'f799c4e8'174cf11c_u128},
    {Sign::POS, -128, 0x9f89fdc4'f4b7a1ec'f8b49264'4f0701e0_u128},
    {Sign::POS, -128, 0xa22832db'cadaae08'92fe9c08'637af0e6_u128},
    {Sign::POS, -128, 0xa4bc7d19'34f70924'19a87f2a'457dac9f_u128},
    {Sign::POS, -128, 0xa746f2dd'b7602294'67b7d66f'2d74e019_u128},
    {Sign::POS, -128, 0xa9c7abdc'4830f5c8'916a84b5'be7933f6_u128},
    {Sign::POS, -128, 0xac3ec0fb'997dd6a1'a36273a5'6afa8ef4_u128},
    {Sign::POS, -128, 0xaeac4c38'b4d8c080'14725e2f'3e52070a_u128},
    {Sign::POS, -128, 0xb110688a'ebdc6f6a'43d65788'b9f6a7b5_u128},
    {Sign::POS, -128, 0xb36b31c9'1f043691'59014174'4462f93a_u128},
    {Sign::POS, -128, 0xb5bcc490'59ecc4af'f8f3cee7'5e3907d5_u128},
    {Sign::POS, -128, 0xb8053e2b'c2319e73'cb2da552'10a4443d_u128},
    {Sign::POS, -128, 0xba44bc7d'd470782f'654c2cb1'0942e386_u128},
    {Sign::POS, -128, 0xbc7b5dea'e98af280'd4113006'e80fb290_u128},
    {Sign::POS, -128, 0xbea94144'fd049aac'1043c5e7'55282e7d_u128},
    {Sign::POS, -128, 0xc0ce85b8'ac526640'89dd62c4'6e92fa25_u128},
    {Sign::POS, -128, 0xc2eb4abb'661628b5'b373fe45'c61bb9fb_u128},
    {Sign::POS, -128, 0xc4ffaffa'bf8fbd54'8cb43d10'bc9e0221_u128},
    {Sign::POS, -128, 0xc70bd54c'e602ee13'e7d54fbd'09f2be38_u128},
    {Sign::POS, -128, 0xc90fdaa2'2168c234'c4c6628b'80dc1cd1_u128},
};

// Degree-13 minimax polynomial generated by Sollya with:
// > P = fpminimax(atan(x), [|1, 3, 5, 7, 9, 11, 13|], [|1, 128...|],
//                 [0, 2^-7]);
// > dirtyinfnorm(atan(x) - P, [0, 2^-7]);
// 0x1.26016ad97f323875760f869684c0898d7b7bb8bep-122
LIBC_INLINE_VAR constexpr DFloat128 ATAN_POLY_F128[] = {
    {Sign::NEG, -129, 0xaaaaaaaa'aaaaaaaa'aaaaaaa6'003c5d1d_u128},
    {Sign::POS, -130, 0xcccccccc'cccccccc'cca00232'8776b063_u128},
    {Sign::NEG, -130, 0x92492492'49249201'27f5268a'cb24aec0_u128},
    {Sign::POS, -131, 0xe38e38e3'8dce3d96'626a1643'f8eb68f3_u128},
    {Sign::NEG, -131, 0xba2e8b7a'ea4ad00f'005a35c7'6ef609b1_u128},
    {Sign::POS, -131, 0x9d82765e'd22a7d92'ac09c405'c0a69214_u128},
};

// Approximate atan for |x| <= 2^-7.
[[maybe_unused]] LIBC_INLINE constexpr DFloat128 atan_eval(const DFloat128 &x) {
  DFloat128 x_sq = fputil::quick_mul(x, x);
  DFloat128 x3 = fputil::quick_mul(x, x_sq);
  DFloat128 p = fputil::polyeval(x_sq, ATAN_POLY_F128);
  return fputil::multiply_add(x3, p, x);
}

// Polynomial approximation for 0 <= x <= 1:
//   atan(x) ~ atan((i/16) + (x - (i/16)) * Q(x - i/16)
//           = P(x - i/16)
// Generated by Sollya with:
// > for i from 1 to 16 do {
//     mid_point = i/16;
//     P = fpminimax(atan(mid_point + x), 8, [|D...|], [-1/32, 1/32]);
//     print("{", coeff(P, 0), ",", coeff(P, 1), ",", coeff(P, 2), ",",
//           coeff(P, 3), ",", coeff(P, 4), ",", coeff(P, 5), ",", coeff(P, 6),
//           ",", coeff(P, 7), ",", coeff(P, 8), "},");
//   };
// For i = 0, the polynomial is generated by:
// > P = fpminimax(atan(x)/x, 7, [|1, D...|], [0, 1/32]);
// > dirtyinfnorm((atan(x) - x*P)/x, [0, 1/32]);
//   0x1.feb2fcdba66447ccbe28a1a0f935b51678a718fb1p-59
// Notice that degree-7 is good enough for atanf, but degree-8 helps reduce the
// error bounds for atan2f's fast pass 16 times, and it does not affect the
// performance of atanf much.
LIBC_INLINE_VAR constexpr double ATAN_COEFFS[17][9] = {
    {0.0, 1.0, 0x1.3f8d76d26d61bp-47, -0x1.5555555574cd8p-2,
     0x1.0dde5d06878eap-29, 0x1.99997738acc77p-3, 0x1.2c43eac9797cap-16,
     -0x1.25fb020007dbdp-3, 0x1.c1b6c31d7b0aep-7},
    {0x1.ff55bb72cfde9p-5, 0x1.fe01fe01fe007p-1, -0x1.fc05f809ed8dap-5,
     -0x1.4d69303afe04ep-2, 0x1.f61bc3e8349cp-5, 0x1.820839278756bp-3,
     -0x1.eda4de1c6bf3fp-5, -0x1.0514d42d64a63p-3, 0x1.db3746a442dcbp-5},
    {0x1.fd5ba9aac2f6ep-4, 0x1.f81f81f81f813p-1, -0x1.f05e09d0dc378p-4,
     -0x1.368c3aa719215p-2, 0x1.d9b16b33ff9c9p-4, 0x1.40488f9c6262ap-3,
     -0x1.ba55933e62ea5p-4, -0x1.64c6a15cd9116p-4, 0x1.9273d5939a75ap-4},
    {0x1.7b97b4bce5b02p-3, 0x1.ee9c7f8458e05p-1, -0x1.665c226d6961p-3,
     -0x1.1344bb7391703p-2, 0x1.42aca8b0081b9p-3, 0x1.c32d9381d7c03p-4,
     -0x1.13e970672e246p-3, -0x1.181ed934dd733p-5, 0x1.bad81ea190c08p-4},
    {0x1.f5b75f92c80ddp-3, 0x1.e1e1e1e1e1e2cp-1, -0x1.c5894d10d363dp-3,
     -0x1.ce6de025f9f5ep-3, 0x1.78a3a07c8dd7fp-3, 0x1.dd5f5180f386ep-5,
     -0x1.1b1f513c4536bp-3, 0x1.0df852e58c43cp-6, 0x1.722e7a7e42505p-4},
    {0x1.362773707ebccp-2, 0x1.d272ca3fc5b2ep-1, -0x1.0997e8aeca8fbp-2,
     -0x1.6cf6666e5e693p-3, 0x1.8dd1e907e88adp-3, 0x1.24849ac0caa5dp-7,
     -0x1.f496be486229dp-4, 0x1.b7d54b8e759ecp-5, 0x1.d39c0d39c3922p-5},
    {0x1.6f61941e4def1p-2, 0x1.c0e070381c0f2p-1, -0x1.2726dd135d9eep-2,
     -0x1.09f37b39b70e4p-3, 0x1.85eacdaadd712p-3, -0x1.04d66340d5b9p-5,
     -0x1.8056b15a22b98p-4, 0x1.29baf494ad3ddp-4, 0x1.52d5881322a7ap-6},
    {0x1.a64eec3cc23fdp-2, 0x1.adbe87f94906ap-1, -0x1.3b9d8eab55addp-2,
     -0x1.57c09646eb7p-4, 0x1.6795319e3b8dfp-3, -0x1.f2d89b5ef31bep-5,
     -0x1.f38aac26203cap-5, 0x1.3262802235e3fp-4, -0x1.2afd6b9a57d66p-7},
    {0x1.dac670561bb4fp-2, 0x1.99999999999ap-1, -0x1.47ae147adff11p-2,
     -0x1.5d867c40188b7p-5, 0x1.3a92a2df85e7ap-3, -0x1.3ec457c46e851p-4,
     -0x1.ec1b9777e2e5bp-6, 0x1.0a542992a821ep-4, -0x1.ccffbe2f0d945p-6},
    {0x1.0657e94db30dp-1, 0x1.84f00c2780615p-1, -0x1.4c62cb562defap-2,
     -0x1.e6495b3c14e03p-8, 0x1.063c2fa617bfcp-3, -0x1.58b782d9907aap-4,
     -0x1.41e6ff524b7fp-8, 0x1.937dfff3205a7p-5, -0x1.0fb1fd1c729dp-5},
    {0x1.1e00babdefeb4p-1, 0x1.702e05c0b816ep-1, -0x1.4af2b78215fbep-2,
     0x1.5d0b7e9f36997p-6, 0x1.a1247cb978debp-4, -0x1.519e1457734cap-4,
     0x1.a755cf86b5bfbp-7, 0x1.096d174284564p-5, -0x1.081adf539ad58p-5},
    {0x1.345f01cce37bbp-1, 0x1.5babcc647fa8ep-1, -0x1.449db09426a6dp-2,
     0x1.655caac5896dap-5, 0x1.3bbbd22d05a61p-4, -0x1.34a2febee042fp-4,
     0x1.84df9c8269e34p-6, 0x1.200e8176c899ap-6, -0x1.c00b23c3ce222p-6},
    {0x1.4978fa3269ee1p-1, 0x1.47ae147ae1477p-1, -0x1.3a92a3055231ap-2,
     0x1.ec21b515a4a2p-5, 0x1.c2f8b81f9a0d2p-5, -0x1.0ba9964125453p-4,
     0x1.d7b5614777a05p-6, 0x1.971e91ed73595p-8, -0x1.3fc375a78dc74p-6},
    {0x1.5d58987169b18p-1, 0x1.34679ace01343p-1, -0x1.2ddfb039136e5p-2,
     0x1.2491307b9fb73p-4, 0x1.29c7e4886dc22p-5, -0x1.bca78bcca83ap-5,
     0x1.e63efd7cbe1ddp-6, -0x1.8ea6c4f03b42dp-10, -0x1.9385b5c3a6997p-7},
    {0x1.700a7c5784634p-1, 0x1.21fb78121fb76p-1, -0x1.1f6a8499e5d1ap-2,
     0x1.41b15e5e29423p-4, 0x1.59bc953163345p-6, -0x1.63b54b13184ddp-5,
     0x1.c9086666d213p-6, -0x1.90c3b4ad8d4bcp-8, -0x1.80f08ed9f6f57p-8},
    {0x1.819d0b7158a4dp-1, 0x1.107fbbe01107ep-1, -0x1.0feeb4089670ep-2,
     0x1.50e5afb93f5cbp-4, 0x1.2a7c2adffeffbp-7, -0x1.12bd29b4f1b43p-5,
     0x1.93f71f0eb00eap-6, -0x1.10ece5ad30e28p-7, -0x1.db1a76bcd2b9cp-10},
    {0x1.921fb54442d18p-1, 0x1.ffffffffffffep-2, -0x1.fffffffffc51cp-3,
     0x1.555555557002ep-4, -0x1.a88260c338e75p-30, -0x1.99999f9a7614fp-6,
     0x1.555e31a1e15e9p-6, -0x1.245240d65e629p-7, -0x1.fa9ba66478903p-11},
};

// Look-up table for atan(k/16) with k = 0..16.
LIBC_INLINE_VAR constexpr double ATAN_K_OVER_16[17] = {
    0x0.000p+0,           0x1.ff55bb72cfdeap-5, 0x1.fd5ba9aac2f6ep-4,
    0x1.7b97b4bce5b02p-3, 0x1.f5b75f92c80ddp-3, 0x1.362773707ebccp-2,
    0x1.6f61941e4def1p-2, 0x1.a64eec3cc23fdp-2, 0x1.dac670561bb4fp-2,
    0x1.0657e94db30dp-1,  0x1.1e00babdefeb4p-1, 0x1.345f01cce37bbp-1,
    0x1.4978fa3269ee1p-1, 0x1.5d58987169b18p-1, 0x1.700a7c5784634p-1,
    0x1.819d0b7158a4dp-1, 0x1.921fb54442d18p-1};

// For |x| <= 1/32 and 0 <= i <= 16, return Q(x) such that:
//   Q(x) ~ (atan(x + i/16) - atan(i/16)) / x.
LIBC_INLINE double atan_eval(double x, unsigned i) {
  return fputil::estrin_polyeval</*OFFSET=*/1>(x, ATAN_COEFFS[i]);
}

LIBC_INLINE_VAR constexpr double ATAN_TAYLOR[4] = {
    -0x1.5555555555555p-2,
    0x1.999999999999ap-3,
    -0x1.2492492492492p-3,
    0x1.c71c71c71c71cp-4,
};

// Evaluate atan without big lookup table.
//   atan(n/d) - atan(k/16) = atan((n/d - k/16) / (1 + (n/d) * (k/16)))
//                          = atan((n - d * k/16)) / (d + n * k/16))
// So we let q = (n - d * k/16) / (d + n * k/16),
// and approximate with Taylor polynomial:
//   atan(q) ~ q - q^3/3 + q^5/5 - q^7/7 + q^9/9
LIBC_INLINE double atan_eval_no_table(double num, double den,
                                      double k_over_16) {
  double num_r = fputil::sub_multiply(num, den, k_over_16);
  double den_r = fputil::multiply_add(num, k_over_16, den);
  double q = num_r / den_r;

  double q2 = q * q;
  double q3 = q2 * q;
  double d = fputil::estrin_polyeval(q2, ATAN_TAYLOR);
  return fputil::multiply_add(q3, d, q);
}

} // namespace atan_internal

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_UTILS_H


namespace LIBC_NAMESPACE_DECL {

namespace math {

namespace double_eval {

// To compute atan(x), we divided it into the following cases:
// * |x| < 2^-26:
//      Since |x| > atan(|x|) > |x| - |x|^3/3, and |x|^3/3 < ulp(x)/2, we simply
//      return atan(x) = x - sign(x) * epsilon.
// * 2^-26 <= |x| < 1:
//      We perform range reduction mod 2^-6 = 1/64 as follow:
//      Let k = 2^(-6) * round(|x| * 2^6), then
//        atan(x) = sign(x) * atan(|x|)
//                = sign(x) * (atan(k) + atan((|x| - k) / (1 + |x|*k)).
//      We store atan(k) in a look up table, and perform intermediate steps in
//      double-double.
// * 1 < |x| < 2^53:
//      First we perform the transformation y = 1/|x|:
//        atan(x) = sign(x) * (pi/2 - atan(1/|x|))
//                = sign(x) * (pi/2 - atan(y)).
//      Then we compute atan(y) using range reduction mod 2^-6 = 1/64 as the
//      previous case:
//      Let k = 2^(-6) * round(y * 2^6), then
//        atan(y) = atan(k) + atan((y - k) / (1 + y*k))
//                = atan(k) + atan((1/|x| - k) / (1 + k/|x|)
//                = atan(k) + atan((1 - k*|x|) / (|x| + k)).
// * |x| >= 2^53:
//      Using the reciprocal transformation:
//        atan(x) = sign(x) * (pi/2 - atan(1/|x|)).
//      We have that:
//        atan(1/|x|) <= 1/|x| <= 2^-53,
//      which is smaller than ulp(pi/2) / 2.
//      So we can return:
//        atan(x) = sign(x) * (pi/2 - epsilon)

LIBC_INLINE double atan(double x) {

  using namespace atan_internal;
  using FPBits = fputil::FPBits<double>;

  constexpr double IS_NEG[2] = {1.0, -1.0};
  constexpr DoubleDouble PI_OVER_2 = {0x1.1a62633145c07p-54,
                                      0x1.921fb54442d18p0};
  constexpr DoubleDouble MPI_OVER_2 = {-0x1.1a62633145c07p-54,
                                       -0x1.921fb54442d18p0};

  FPBits xbits(x);
  bool x_sign = xbits.is_neg();
  xbits = xbits.abs();
  uint64_t x_abs = xbits.uintval();
  int x_exp =
      static_cast<int>(x_abs >> FPBits::FRACTION_LEN) - FPBits::EXP_BIAS;

  // |x| < 1.
  if (x_exp < 0) {
    if (LIBC_UNLIKELY(x_exp < -26)) {
#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
      return x;
#else
      return fputil::round_small_toward_zero(x);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    }

    double x_d = xbits.get_val();
    // k = 2^-6 * round(2^6 * |x|)
    double k = fputil::nearest_integer(0x1.0p6 * x_d);
    unsigned idx = static_cast<unsigned>(k);
    k *= 0x1.0p-6;

    // numerator = |x| - k
    DoubleDouble num, den;
    num.lo = 0.0;
    num.hi = x_d - k;

    // denominator = 1 - k * |x|
    den.hi = fputil::multiply_add(x_d, k, 1.0);
    DoubleDouble prod = fputil::exact_mult(x_d, k);
    // Using Dekker's 2SUM algorithm to compute the lower part.
    den.lo = ((1.0 - den.hi) + prod.hi) + prod.lo;

    // x_r = (|x| - k) / (1 + k * |x|)
    DoubleDouble x_r = fputil::div(num, den);

    // Approximating atan(x_r) using Taylor polynomial.
    DoubleDouble p = atan_eval(x_r);

    // atan(x) = sign(x) * (atan(k) + atan(x_r))
    //         = sign(x) * (atan(k) + atan( (|x| - k) / (1 + k * |x|) ))
#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
    return IS_NEG[x_sign] * (ATAN_I[idx].hi + (p.hi + (p.lo + ATAN_I[idx].lo)));
#else

    DoubleDouble c0 = fputil::exact_add(ATAN_I[idx].hi, p.hi);
    double c1 = c0.lo + (ATAN_I[idx].lo + p.lo);
    double r = IS_NEG[x_sign] * (c0.hi + c1);

    return r;
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  }

  // |x| >= 2^53 or x is NaN.
  if (LIBC_UNLIKELY(x_exp >= 53)) {
    // x is nan
    if (xbits.is_nan()) {
      if (xbits.is_signaling_nan()) {
        fputil::raise_except_if_required(FE_INVALID);
        return FPBits::quiet_nan().get_val();
      }
      return x;
    }
    // |x| >= 2^53
    // atan(x) ~ sign(x) * pi/2.
    if (x_exp >= 53)
#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
      return IS_NEG[x_sign] * PI_OVER_2.hi;
#else
      return fputil::multiply_add(IS_NEG[x_sign], PI_OVER_2.hi,
                                  IS_NEG[x_sign] * PI_OVER_2.lo);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  }

  double x_d = xbits.get_val();
  double y = 1.0 / x_d;

  // k = 2^-6 * round(2^6 / |x|)
  double k = fputil::nearest_integer(0x1.0p6 * y);
  unsigned idx = static_cast<unsigned>(k);
  k *= 0x1.0p-6;

  // denominator = |x| + k
  DoubleDouble den = fputil::exact_add(x_d, k);
  // numerator = 1 - k * |x|
  DoubleDouble num;
  num.hi = fputil::sub_multiply(1.0, x_d, k);
  DoubleDouble prod = fputil::exact_mult(x_d, k);
  // Using Dekker's 2SUM algorithm to compute the lower part.
  num.lo = ((1.0 - num.hi) - prod.hi) - prod.lo;

  // x_r = (1/|x| - k) / (1 - k/|x|)
  //     = (1 - k * |x|) / (|x| - k)
  DoubleDouble x_r = fputil::div(num, den);

  // Approximating atan(x_r) using Taylor polynomial.
  DoubleDouble p = atan_eval(x_r);

  // atan(x) = sign(x) * (pi/2 - atan(1/|x|))
  //         = sign(x) * (pi/2 - atan(k) - atan(x_r))
  //         = (-sign(x)) * (-pi/2 + atan(k) + atan((1 - k*|x|)/(|x| - k)))
#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  double lo_part = p.lo + ATAN_I[idx].lo + MPI_OVER_2.lo;
  return IS_NEG[!x_sign] * (MPI_OVER_2.hi + ATAN_I[idx].hi + (p.hi + lo_part));
#else
  DoubleDouble c0 = fputil::exact_add(MPI_OVER_2.hi, ATAN_I[idx].hi);
  DoubleDouble c1 = fputil::exact_add(c0.hi, p.hi);
  double c2 = c1.lo + (c0.lo + p.lo) + (ATAN_I[idx].lo + MPI_OVER_2.lo);

  double r = IS_NEG[!x_sign] * (c1.hi + c2);

  return r;
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace double_eval

} // namespace math

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_DOUBLE_EVAL_H

#else
#error "Unsupported LIBC_MATH_ATAN_IMPL"
#endif // LIBC_MATH_IMPL_IS

namespace LIBC_NAMESPACE_DECL {
namespace math {

using LIBC_MATH_ATAN_IMPL::atan;

} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#undef LIBC_MATH_ATAN_IMPL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_ATAN_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::atan;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_ATAN_H

//===-- Shared pow function -------------------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SHARED_MATH_POW_H
#define LLVM_LIBC_SHARED_MATH_POW_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for pow.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_POW_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_POW_H


// clang-format off
#ifndef LIBC_MATH_POW_IMPL
#  ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#    ifdef LIBC_MATH_HAS_SMALL_TABLES
#      define LIBC_MATH_POW_IMPL double_eval_small
#    else
#      define LIBC_MATH_POW_IMPL double_eval_fast
#    endif // LIBC_MATH_HAS_SMALL_TABLES
#  else
#    define LIBC_MATH_POW_IMPL double_eval
#  endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#endif // !LIBC_MATH_POW_IMPL
// clang-format on

#if LIBC_MATH_IMPL_IS(LIBC_MATH_POW_IMPL, double_eval_small) ||                \
    LIBC_MATH_IMPL_IS(LIBC_MATH_POW_IMPL, double_eval_fast)
#include "src/__support/math/pow_double_eval_fast.h"
#elif LIBC_MATH_IMPL_IS(LIBC_MATH_POW_IMPL, double_eval)
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Correctly rounded double-precision implementation of pow(x, y).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_POW_DOUBLE_EVAL_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_POW_DOUBLE_EVAL_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Floating-point integer check functions.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FPUTIL_IS_INTEGER_H
#define LLVM_LIBC_SRC___SUPPORT_FPUTIL_IS_INTEGER_H


namespace LIBC_NAMESPACE_DECL {
namespace fputil {

// These helpers require finite inputs.

// Check if x is an odd integer: its lowest set significand bit must be at the
// unit position, so x_e + lsb == UNIT_EXPONENT.
template <typename T> LIBC_INLINE constexpr bool is_odd_integer(T x) {
  using FPBits = FPBits<T>;
  using StorageType = typename FPBits::StorageType;
  FPBits xbits(x);
  StorageType x_u = xbits.uintval();
  unsigned x_e = static_cast<unsigned>(xbits.get_biased_exponent());
  unsigned lsb = static_cast<unsigned>(
      cpp::countr_zero(static_cast<StorageType>(x_u | FPBits::EXP_MASK)));
  constexpr unsigned UNIT_EXPONENT =
      static_cast<unsigned>(FPBits::EXP_BIAS + FPBits::FRACTION_LEN);
  return x_e + lsb == UNIT_EXPONENT;
}

// Check if x is an integer: its lowest set significand bit must be at or above
// the unit position, so x_e + lsb >= UNIT_EXPONENT.
template <typename T> LIBC_INLINE constexpr bool is_integer(T x) {
  using FPBits = FPBits<T>;
  using StorageType = typename FPBits::StorageType;
  FPBits xbits(x);
  if (xbits.is_zero())
    return true;
  StorageType x_u = xbits.uintval();
  unsigned x_e = static_cast<unsigned>(xbits.get_biased_exponent());
  unsigned lsb = static_cast<unsigned>(
      cpp::countr_zero(static_cast<StorageType>(x_u | FPBits::EXP_MASK)));
  constexpr unsigned UNIT_EXPONENT =
      static_cast<unsigned>(FPBits::EXP_BIAS + FPBits::FRACTION_LEN);
  return x_e + lsb >= UNIT_EXPONENT;
}

} // namespace fputil
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FPUTIL_IS_INTEGER_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for exp10.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP10_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP10_H


#ifndef LIBC_MATH_EXP10_IMPL
#define LIBC_MATH_EXP10_IMPL double_eval
#endif // !LIBC_MATH_EXP10_IMPL

#if LIBC_MATH_IMPL_IS(LIBC_MATH_EXP10_IMPL, double_eval)
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Double-precision implementation of exp10.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP10_DOUBLE_EVAL_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP10_DOUBLE_EVAL_H


#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#include "src/__support/math/exp_double_utils.h"
#else
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS

namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace double_eval {

// log2(10) = 0x1.a934f0979a371p+1 + 0x1.7f2495fb7fa7bp-52
LIBC_INLINE_VAR constexpr double LOG2_10_HI = 0x1.a934f0979a371p+1;

// log(10) = 0x1.26bb1bbb55516p+1 - 0x1.f48ad494ea3e9p-53
LIBC_INLINE_VAR constexpr DoubleDouble LOG_10_DD = {-0x1.f48ad494ea3e9p-53,
                                                    0x1.26bb1bbb55516p+1};

#if defined(LIBC_MATH_HAS_SKIP_ACCURATE_PASS) &&                               \
    defined(LIBC_MATH_HAS_SMALL_TABLES)
// Splitting -2^-3 * log10(2) ~ hi + lo with 36-bit-precision hi part so that
// kd * MLOG10_2_EXP2_HI is exact for |kd| < 2^14:
// > a = -2^-3 * log10(2);
// > hi = round(a, 36, RN); // -0x1.34413509f8p-5
// > lo = round(a - hi, D, RN); // 0x1.80433b83b532ap-47
LIBC_INLINE_VAR constexpr double MLOG10_2_EXP2_HI = -0x1.34413509f8p-5;
LIBC_INLINE_VAR constexpr double MLOG10_2_EXP2_MID = 0x1.80433b83b532ap-47;
#else
// Splitting -2^-7 * log10(2) ~ hi + lo with 35-bit-precision hi part so that
// kd * MLOG10_2_EXP2_HI is exact for |kd| < 2^18:
// > a = -2^-7 * log10(2);
// > hi = round(a, 35, RN); // -0x1.3441350ap-9
// > lo = round(a - hi, D, RN); // 0x1.0c0219dc1da99p-46
LIBC_INLINE_VAR constexpr double MLOG10_2_EXP2_HI = -0x1.3441350ap-9;
LIBC_INLINE_VAR constexpr double MLOG10_2_EXP2_MID = 0x1.0c0219dc1da99p-46;
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS && LIBC_MATH_HAS_SMALL_TABLES

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
// Splitting log(10) ~ hi + lo with 12-bit-precision hi part for exact non-FMA
// multiplication without Veltkamp splitting:
// > hi = round(log(10), 12, RN);
// > lo = round(log(10) - hi, D, RN);
LIBC_INLINE_VAR constexpr double LOG_10_HI_12 = 0x1.26cp+1;
LIBC_INLINE_VAR constexpr double LOG_10_LO_12 =
    (LOG_10_DD.hi - LOG_10_HI_12) + LOG_10_DD.lo;

// Fast-path Ziv error bound for exp10:
LIBC_INLINE_VAR constexpr double EXP10_ERR_D = 0x1.8p-64;
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

// Exact powers of 10 in double precision: 10^1, 10^2, ..., 10^22.
LIBC_INLINE_VAR constexpr double EXP10_EXACT[22] = {
    0x1.4p+3,              // 10^1
    0x1.9p+6,              // 10^2
    0x1.f4p+9,             // 10^3
    0x1.388p+13,           // 10^4
    0x1.86ap+16,           // 10^5
    0x1.e848p+19,          // 10^6
    0x1.312dp+23,          // 10^7
    0x1.7d784p+26,         // 10^8
    0x1.dcd65p+29,         // 10^9
    0x1.2a05f2p+33,        // 10^10
    0x1.74876e8p+36,       // 10^11
    0x1.d1a94a2p+39,       // 10^12
    0x1.2309ce54p+43,      // 10^13
    0x1.6bcc41e9p+46,      // 10^14
    0x1.c6bf52634p+49,     // 10^15
    0x1.1c37937e08p+53,    // 10^16
    0x1.6345785d8ap+56,    // 10^17
    0x1.bc16d674ec8p+59,   // 10^18
    0x1.158e460913d00p+63, // 10^19
    0x1.5af1d78b58c40p+66, // 10^20
    0x1.b1ae4d6e2ef50p+69, // 10^21
    0x1.0f0cf064dd592p+73, // 10^22
};

LIBC_ALWAYS_INLINE double exp10(double x) {
  using FPBits = fputil::FPBits<double>;
  FPBits xbits(x);

  uint64_t x_u = xbits.uintval();
  uint64_t x_abs = xbits.abs().uintval();

  // Bound constants (with biased exponent and mantissa bits):
  // - Tiny bound: 10^x ~ 1 when |x| <= 2^-54 / log(10)
  //   > round(2^-54 / log(10), D, RD) = 0x1.bcb7b1526e50ep-56
  //   > round(2^-54 / log(10), D, RU) = 0x1.bcb7b1526e50fp-56
  constexpr uint64_t TINY_BOUND = 0x3c7b'cb7b'1526'e50fULL;
  // - Overflow bound: 10^x overflows when x >= log10(2^1024)
  //   > round(log10(2^1024), D, RU) = 0x1.34413509f79ffp+8
  constexpr uint64_t OVERFLOW_BOUND = 0x4073'4413'509f'79ffULL;
  // -0x1.34413509f79ffp+8:
  constexpr uint64_t NEG_OVERFLOW_BOUND = 0xc073'4413'509f'79ffULL;
  // - Underflow bound: 10^x underflows to 0 when x <= log10(2^-1075)
  //   > round(log10(2^-1075), D, RD) = -0x1.439b746e36b53p+8
  constexpr uint64_t UNDERFLOW_BOUND = 0xc074'39b7'46e3'6b53ULL;

  // Normal non-tiny range: TINY_BOUND <= |x| < OVERFLOW_BOUND.
  if (LIBC_UNLIKELY(x_abs - TINY_BOUND >= OVERFLOW_BOUND - TINY_BOUND)) {
    // Exclude non-underflowing negative inputs in
    // (UNDERFLOW_BOUND, NEG_OVERFLOW_BOUND].
    if (LIBC_LIKELY(x_u < NEG_OVERFLOW_BOUND || x_u >= UNDERFLOW_BOUND))
      return set_exceptional(x);
  }

#ifndef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  // Exact outputs when x = 1, 2, ..., 22 (must not raise FE_INEXACT).
  // 0x3ff0 = high 16 bits of 0x1.0p+0 (1.0)
  // 0x4036 = high 16 bits of 0x1.6p+4 (22.0)
  if (LIBC_UNLIKELY((x_u << 16) == 0ULL)) {
    uint32_t d = static_cast<uint32_t>(x_u >> 48) - 0x3ff0U;
    if (d <= 0x46U) {
      uint32_t scaled = (16U | (d & 0xfU)) << (d >> 4);
      if ((scaled & 0xfU) == 0U)
        return EXP10_EXACT[(scaled >> 4) - 1];
    }
  }
#endif // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS

  // Now -0x1.439b746e36b53p+8 < x < -0x1.bcb7b1526e50ep-56 or
  //     0x1.bcb7b1526e50ep-56 < x < 0x1.34413509f79ffp+8.

  // Range reduction:
  // Let x = k * (log10(2) / 2^N) + dx
  // in which:
  //   k   = round(x * 2^N * log2(10))
  //   hi  = k >> N
  //   idx = k & (2^N - 1)
  // then:
  //   10^x = 2^hi * 2^(idx / 2^N) * exp(dx * log(10)).
  //
  // Using ROUND_BIAS, ROUND_SHIFT, and ROUND_MASK (see exp_utils.h), we compute
  // k_biased = fma(x, LOG2_10_SCALE, ROUND_BIAS) and extract in parallel:
  //   kd  = (k_biased & ROUND_MASK) - ROUND_SHIFT
  //   hi  = (int32_t)(k_bits >> 19) >> (13 + N)
  //   idx = (k_bits >> 32) & (2^N - 1).
  constexpr double LOG2_10_SCALE = EXP_SCALE * LOG2_10_HI;

  double k_biased = fputil::multiply_add(x, LOG2_10_SCALE, ROUND_BIAS);
  double kd = fputil::fp_and(k_biased, ROUND_MASK) - ROUND_SHIFT;
  uint64_t k_bits = cpp::bit_cast<uint64_t>(k_biased);

  int hi = static_cast<int32_t>(k_bits >> 19) >> (13 + EXP_N_BITS);
  unsigned idx = static_cast<unsigned>(k_bits >> 32) & EXP_MASK;

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  double t1 = fputil::multiply_add(kd, MLOG10_2_EXP2_HI, x); // exact
  double dx = fputil::multiply_add(kd, MLOG10_2_EXP2_MID, t1);
  double u = dx * LOG_10_DD.hi;
  return exp2_eval(x, u, hi, idx);
#else // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // With FMA, we use the full 53-bit:
  //   MLOG10_2_HI_53 = -2^-7 * log10(2) = -0x1.34413509f79ffp-9 (lsb = 2^-61)
  // and pre-multiplied remainder:
  //   MLOG10_2_MID_53_LOG10 = (-2^-7 * log10(2) - MLOG10_2_HI_53) * log(10)
  //                         = 0x1.dc5b0a78f8364p-65
  // to compute:
  //   u = (x - k * 2^-7 * log10(2)) * log(10) ~ t1 * log(10) + corr
  // where:
  //   t1   = fma(kd, MLOG10_2_HI_53, x)   (exact for k != 0)
  //   corr = kd * MLOG10_2_MID_53_LOG10   (|corr| < 2^18 * 2^-64 = 2^-46).
  //
  // Writing:
  //   exp(u.hi + d) = exp(u.hi) * exp(d)
  //                 ~ (1 + u.hi + u.hi^2 * P(u.hi)) * (1 + d),
  // we fold the linear cross-term u.hi * corr into u.lo.
  constexpr double MLOG10_2_HI_53 = -0x1.34413509f79ffp-2 * EXP_SCALE_INV;
  constexpr double MLOG10_2_MID_53_LOG10 =
      0x1.dc5b0a78f8364p-58 * EXP_SCALE_INV;

  double t1 = fputil::multiply_add(kd, MLOG10_2_HI_53, x); // exact
  double corr = kd * MLOG10_2_MID_53_LOG10;
  DoubleDouble u = fputil::exact_mult(t1, LOG_10_DD.hi);
  double lo1 = fputil::multiply_add(t1, LOG_10_DD.lo, corr);
  double lo2 = fputil::multiply_add(u.hi, corr, lo1);
  u.lo += lo2;
  return exp2_eval(x, u, hi, idx, EXP10_ERR_D, &LOG2_10_192);
#else  // !LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // Without FMA, we use a 35-bit-precision high part MLOG10_2_EXP2_HI (with
  // lsb = 2^-43) so that:
  //   dx1 = x + kd * MLOG10_2_EXP2_HI
  // is exact for |kd| < 2^18.
  //
  // We then split dx1 at 2^-18 before multiplying by the 12-bit LOG_10_HI_12
  // (with lsb = 2^-10):
  //   dx_hi = (dx1 + SPLIT_18) - SPLIT_18   (exact, lsb = 2^-18)
  //   dx_lo = (dx1 - dx_hi) + dx2           (|dx_lo| < 2^-18)
  //   u_hi  = dx_hi * LOG_10_HI_12          (exact, lsb = 2^-28 >= 2^-30)
  //   u_lo  = dx_lo * LOG_10_HI_12 + dx_sum * LOG_10_LO_12.
  double dx1 = fputil::multiply_add(kd, MLOG10_2_EXP2_HI, x); // exact
  double dx2 = kd * MLOG10_2_EXP2_MID;
  double dx_sum = dx1 + dx2;
  double dx_hi = (dx1 + SPLIT_18) - SPLIT_18;
  double dx_lo = (dx1 - dx_hi) + dx2;
  double u_hi = dx_hi * LOG_10_HI_12; // exact, lsb = 2^-28 >= 2^-30
  double u_lo = dx_lo * LOG_10_HI_12 + dx_sum * LOG_10_LO_12;
  return exp2_eval(x, {u_lo, u_hi}, hi, idx, EXP10_ERR_D, &LOG2_10_192);
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace double_eval
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP10_DOUBLE_EVAL_H

#else
#error "Unsupported LIBC_MATH_EXP10_IMPL"
#endif // LIBC_MATH_IMPL_IS

namespace LIBC_NAMESPACE_DECL {
namespace math {

using LIBC_MATH_EXP10_IMPL::exp10;

} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#undef LIBC_MATH_EXP10_IMPL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP10_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Implementation header for exp2.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_H


#ifndef LIBC_MATH_EXP2_IMPL
#define LIBC_MATH_EXP2_IMPL double_eval
#endif // !LIBC_MATH_EXP2_IMPL

#if LIBC_MATH_IMPL_IS(LIBC_MATH_EXP2_IMPL, double_eval)
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Double-precision implementation of exp2.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_DOUBLE_EVAL_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_DOUBLE_EVAL_H

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#include "src/__support/math/exp_double_utils.h"
#else
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS

namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace double_eval {

LIBC_ALWAYS_INLINE double exp2(double x) {
  using FPBits = fputil::FPBits<double>;
  FPBits xbits(x);

  uint64_t x_u = xbits.uintval();
  uint64_t x_abs = xbits.abs().uintval();

  // Bound constants (with biased exponent and mantissa bits):
  // - Tiny bound: nextafter(2^-54, +inf) = 0x1.0000000000001p-54
  //   (since |x| <= 2^-54 is handled by 1.0 + x in set_exceptional)
  constexpr uint64_t TINY_BOUND = 0x3c90'0000'0000'0001ULL;
  // - Overflow bound: 1024.0
  constexpr uint64_t OVERFLOW_BOUND = 0x4090'0000'0000'0000ULL;
  // -1024.0
  constexpr uint64_t NEG_OVERFLOW_BOUND = 0xc090'0000'0000'0000ULL;
  // - Underflow bound: -1075.0
  constexpr uint64_t UNDERFLOW_BOUND = 0xc090'cc00'0000'0000ULL;

  // Normal range: 2^-54 <= |x| < 1024.
  if (LIBC_UNLIKELY(x_abs - TINY_BOUND >= OVERFLOW_BOUND - TINY_BOUND)) {
    // Exclude non-underflowing negative inputs in (-1075, -1024].
    if (LIBC_LIKELY(x_u < NEG_OVERFLOW_BOUND || x_u >= UNDERFLOW_BOUND))
      return set_exceptional(x);
  }

  // Now -1075 < x < -2^-54 or 2^-54 < x < 1024.

  // Range reduction:
  // Let x = k * 2^-N + dx
  // in which:
  //   k   = round(x * 2^N)
  //   hi  = k >> N
  //   idx = k & (2^N - 1)
  // then:
  //   2^x = 2^hi * 2^(idx / 2^N) * 2^dx.
  //
  // Using ROUND_BIAS, ROUND_SHIFT, and ROUND_MASK (see exp_utils.h), we compute
  // k_biased = fma(x, EXP_SCALE, ROUND_BIAS) and extract in parallel:
  //   kd  = (k_biased & ROUND_MASK) - ROUND_SHIFT
  //   hi  = (int32_t)(k_bits >> 19) >> (13 + N)
  //   idx = (k_bits >> 32) & (2^N - 1).
  double k_biased = fputil::multiply_add(x, EXP_SCALE, ROUND_BIAS);
  double kd = fputil::fp_and(k_biased, ROUND_MASK) - ROUND_SHIFT;
  uint64_t k_bits = cpp::bit_cast<uint64_t>(k_biased);

  int hi = static_cast<int32_t>(k_bits >> 19) >> (13 + EXP_N_BITS);
  unsigned idx = static_cast<unsigned>(k_bits >> 32) & EXP_MASK;

  double dx = fputil::sub_multiply(x, kd, EXP_SCALE_INV); // exact

#ifdef LIBC_MATH_HAS_SKIP_ACCURATE_PASS
  double u = dx * LOG_2_DD.hi;
  return exp2_eval(x, u, hi, idx, /*is_exp2=*/true);
#else // !LIBC_MATH_HAS_SKIP_ACCURATE_PASS
#ifdef LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  DoubleDouble u = fputil::exact_mult(dx, LOG_2_DD.hi);
  u.lo = fputil::multiply_add(dx, LOG_2_DD.lo, u.lo);
#else  // !LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  // Without FMA, we use fixed-point splitting to avoid Veltkamp's splitting:
  // Let:
  //   m = 2^(idx / 2^7) = m_hi + m_lo
  //   u = dx * log(2)   = u_hi + u_lo
  //
  // In exp2_eval, we approximate 2^(idx / 2^7) * 2^dx = m * exp(u) by:
  //   m * (1 + u + u^2 * P(u)) ~ r_hi + r_lo
  // where:
  //   r_hi = m_hi + m_hi * u_hi
  //   r_lo = m * (u_lo + u^2 * P(u)) + m_lo * (1 + u_hi)
  //
  // Since r_hi is in [1 - 2^-8, 2), for r_hi to be exact in double precision,
  // we need:
  //   lsb(m_hi * u_hi) >= 2^-52.
  // We choose:
  //   lsb(m_hi) >= 2^-22  =>  |m_lo| < 2^-22
  //   lsb(u_hi) >= 2^-30
  // so that lsb(m_hi * u_hi) >= 2^-52, and the rounding errors from
  // m_lo * (1 + u_hi) are bounded by 2^(-22 - 52) = 2^-74.
  //
  // To get lsb(u_hi) >= 2^-30 from u = dx * log(2), since |dx| <= 2^-8 and
  // log(2) < 1, we split dx at 2^-18 and log(2) at 2^-12:
  //   dx     = dx_hi + dx_lo             (|dx_lo| <= 2^-19)
  //   log(2) = LOG_2_HI_12 + LOG_2_LO_12 (|LOG_2_LO_12| < 2^-13)
  // Then:
  //   u_hi = dx_hi * LOG_2_HI_12
  // is an exact multiple of 2^-30, and the two remainder products in:
  //   u_lo = dx_lo * LOG_2_HI_12 + dx * LOG_2_LO_12
  // are both bounded by 2^-19, keeping the rounding errors of u_lo below 2^-71.
  double dx_hi = (dx + SPLIT_18) - SPLIT_18; // lsb = 2^-18
  double dx_lo = dx - dx_hi;
  double u_hi = dx_hi * LOG_2_HI_12; // exact, lsb = 2^-30
  double t0 = dx_lo * LOG_2_HI_12;
  double t1 = dx * LOG_2_LO_12;
  double u_lo = t0 + t1;
  DoubleDouble u = {u_lo, u_hi};
#endif // LIBC_TARGET_CPU_HAS_FMA_DOUBLE
  return exp2_eval(x, u, hi, idx);
#endif // LIBC_MATH_HAS_SKIP_ACCURATE_PASS
}

} // namespace double_eval
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_DOUBLE_EVAL_H

#else
#error "Unsupported LIBC_MATH_EXP2_IMPL"
#endif // LIBC_MATH_IMPL_IS

namespace LIBC_NAMESPACE_DECL {
namespace math {

using LIBC_MATH_EXP2_IMPL::exp2;

} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#undef LIBC_MATH_EXP2_IMPL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_EXP2_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// 128-bit accurate path for double-precision pow(x, y).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_POW_ACCURATE_128_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_POW_ACCURATE_128_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// 256-bit accurate path for double-precision pow(x, y).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_POW_ACCURATE_256_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_POW_ACCURATE_256_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file contains the declaration of 256-bit unsigned fractional type.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_FRAC256_H
#define LLVM_LIBC_SRC___SUPPORT_FRAC256_H


namespace LIBC_NAMESPACE_DECL {

struct Frac256 : public UInt<256> {
  using UInt<256>::UInt;

  // Convert Frac256 number to Frac128 with truncation.
  LIBC_INLINE constexpr Frac128 to_frac128() const {
    return Frac128({val[2], val[3]});
  }

  LIBC_INLINE constexpr explicit operator Frac128() const {
    return to_frac128();
  }

  // Convert Frac256 number to Frac64 with truncation.
  LIBC_INLINE constexpr Frac64 to_frac64() const { return Frac64(val[3]); }

  LIBC_INLINE constexpr explicit operator Frac64() const { return to_frac64(); }

  LIBC_INLINE constexpr Frac256 operator~() const {
    Frac256 r{};
    r.val[0] = ~val[0];
    r.val[1] = ~val[1];
    r.val[2] = ~val[2];
    r.val[3] = ~val[3];
    return r;
  }

  LIBC_INLINE constexpr Frac256 operator+(const Frac256 &other) const {
    UInt<256> r = UInt<256>(*this) + UInt<256>(other);
    return Frac256(r.val);
  }

  LIBC_INLINE constexpr Frac256 operator-(const Frac256 &other) const {
    UInt<256> r = UInt<256>(*this) - UInt<256>(other);
    return Frac256(r.val);
  }

  LIBC_INLINE constexpr Frac256 operator*(const Frac256 &other) const {
    UInt<256> r = UInt<256>::quick_mul_hi(UInt<256>(other));
    return Frac256(r.val);
  }

  LIBC_INLINE constexpr Frac256 &operator+=(const Frac256 &other) {
    *this = *this + other;
    return *this;
  }

  LIBC_INLINE constexpr Frac256 &operator-=(const Frac256 &other) {
    *this = *this - other;
    return *this;
  }

  LIBC_INLINE constexpr Frac256 &operator*=(const Frac256 &other) {
    *this = *this * other;
    return *this;
  }

  LIBC_INLINE constexpr Frac256 operator<<(size_t s) const {
    return Frac256((UInt<256>(*this) << s).val);
  }

  LIBC_INLINE constexpr Frac256 operator>>(size_t s) const {
    return Frac256((UInt<256>(*this) >> s).val);
  }
};

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_FRAC256_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Lookup tables and constants for double-precision logarithms.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_LOG_CONSTANTS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_LOG_CONSTANTS_H


namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace log_internal {

using fputil::DoubleDouble;

// Range reduction constants for small-table logarithms (17 entries).
// For m_x in [1, 2), rounding the top 4 fractional bits gives index
// i in [0, 16] with m_x in [max(1, 1 + (i - 0.5) * 2^-4),
// min(2, 1 + (i + 0.5) * 2^-4)]. Choosing:
//   RD_SMALL_K[i] = floor(2^6 * (1 + 2^-5) / (1 + (i + 0.5) * 2^-4))
//   RD_SMALL[i]   = RD_SMALL_K[i] * 2^-6
// ensures dx = RD_SMALL[i] * m_x - 1 is exact in double precision with
// -35/1024 <= dx <= 1/32 (with RD_SMALL[0] = 1 and RD_SMALL[16] = 0.5).
//
// Generated by Sollya with:
// > for i from 0 to 16 do {
//     k = floor(2^6 * (1 + 2^(-5)) / (1 + (i + 0.5) * 2^(-4)));
//     print(k);
//   };
LIBC_INLINE_VAR constexpr uint8_t RD_SMALL_K[17] = {
    0x40, 0x3c, 0x39, 0x36, 0x33, 0x31, 0x2e, 0x2c, 0x2b,
    0x29, 0x27, 0x26, 0x25, 0x23, 0x22, 0x21, 0x20,
};

// Floating-point form RD_SMALL[i] = RD_SMALL_K[i] * 2^-6.
// Generated by Sollya with:
// > display = hexadecimal!;
// > for i from 0 to 16 do {
//     k = floor(2^6 * (1 + 2^(-5)) / (1 + (i + 0.5) * 2^(-4)));
//     print(k * 2^(-6));
//   };
LIBC_INLINE_VAR constexpr double RD_SMALL[17] = {
    0x1.00p0,  0x1.e0p-1, 0x1.c8p-1, 0x1.b0p-1, 0x1.98p-1, 0x1.88p-1,
    0x1.70p-1, 0x1.60p-1, 0x1.58p-1, 0x1.48p-1, 0x1.38p-1, 0x1.30p-1,
    0x1.28p-1, 0x1.18p-1, 0x1.10p-1, 0x1.08p-1, 0x1.00p-1,
};

// Lookup table for -log(RD_SMALL[i]), with lsb(hi) = 2^-43 so that
// e_x * LOG_2_HI + LOG_R_SMALL_DD[idx_x].hi is exact in double precision for
// -1074 <= e_x <= 1023. Generated by Sollya with:
// > display = hexadecimal!;
// > for i from 0 to 16 do {
//     r = RD_SMALL_K[i] * 2^-6;
//     b = nearestint(log(r) * 2^43) * 2^-43;
//     c = round(log(r) - b, D, RN);
//     print("{", -c, ", ", -b, "},");
//   };
LIBC_INLINE_VAR constexpr DoubleDouble LOG_R_SMALL_DD[17] = {
    {0.0, 0.0},
    {-0x1.7e5dd7009902cp-46, 0x1.08598b59e4p-4},
    {0x1.a89401fa71733p-46, 0x1.da72763844p-4},
    {-0x1.27023eb68981cp-46, 0x1.5bf406b544p-3},
    {-0x1.84a7e75b6f6e4p-47, 0x1.d1037f2656p-3},
    {-0x1.c210e63a5f01cp-45, 0x1.1178e8227e8p-2},
    {0x1.ebe708164c759p-45, 0x1.522ae0738ap-2},
    {-0x1.72090c812566ap-45, 0x1.7fafa3bd818p-2},
    {-0x1.52313a502d9fp-46, 0x1.973a3431358p-2},
    {-0x1.9b6ddc15249aep-45, 0x1.c7ff9c74558p-2},
    {0x1.085fa3c164935p-47, 0x1.fb358af7a48p-2},
    {0x1.f486b887e7e27p-46, 0x1.0ae76e2d054p-1},
    {0x1.4cc4ef8ab465p-46, 0x1.188ee40f23cp-1},
    {0x1.0b83f9527e6acp-46, 0x1.35028ad9d8cp-1},
    {-0x1.d984f481051f7p-48, 0x1.43d9ff2f924p-1},
    {0x1.5ccc45d257531p-47, 0x1.5322e268678p-1},
    {0x1.ef35793c7673p-45, 0x1.62e42fefa38p-1},
};

// 8-bit integer reciprocals RD_K[i] = 2^8 * RD[i] for i = 0..127, where
//   RD_K[0] = 2^8,  RD_K[127] = 2^7,
//   RD_K[i] = ceil(2^8 * (1 - 2^-8) / (1 + i * 2^-7))  for 1 <= i <= 126,
// so that dx = RD[i] * m_x - 1 is exact in double precision with
// -2^-8 <= dx < 2^-7.
//
// Generated by Sollya with:
// > for i from 0 to 127 do {
//     k = ceil(2^8 * (1 - 2^(-8)) / (1 + i * 2^(-7)));
//     if (i == 0) then k = 256;
//     print(k);
//   };
LIBC_INLINE_VAR constexpr uint16_t RD_K[128] = {
    0x100, 0xfe, 0xfc, 0xfa, 0xf8, 0xf6, 0xf4, 0xf2, 0xf0, 0xef, 0xed, 0xeb,
    0xea,  0xe8, 0xe6, 0xe5, 0xe3, 0xe2, 0xe0, 0xdf, 0xdd, 0xdc, 0xda, 0xd9,
    0xd7,  0xd6, 0xd4, 0xd3, 0xd2, 0xd0, 0xcf, 0xce, 0xcc, 0xcb, 0xca, 0xc9,
    0xc8,  0xc6, 0xc5, 0xc4, 0xc3, 0xc2, 0xc0, 0xbf, 0xbe, 0xbd, 0xbc, 0xbb,
    0xba,  0xb9, 0xb8, 0xb7, 0xb6, 0xb5, 0xb4, 0xb3, 0xb2, 0xb1, 0xb0, 0xaf,
    0xae,  0xad, 0xac, 0xab, 0xaa, 0xaa, 0xa9, 0xa8, 0xa7, 0xa6, 0xa5, 0xa5,
    0xa4,  0xa3, 0xa2, 0xa1, 0xa0, 0xa0, 0x9f, 0x9e, 0x9d, 0x9d, 0x9c, 0x9b,
    0x9a,  0x9a, 0x99, 0x98, 0x98, 0x97, 0x96, 0x96, 0x95, 0x94, 0x94, 0x93,
    0x92,  0x92, 0x91, 0x90, 0x90, 0x8f, 0x8e, 0x8e, 0x8d, 0x8d, 0x8c, 0x8b,
    0x8b,  0x8a, 0x8a, 0x89, 0x88, 0x88, 0x87, 0x87, 0x86, 0x86, 0x85, 0x85,
    0x84,  0x84, 0x83, 0x83, 0x82, 0x82, 0x81, 0x80,
};

} // namespace log_internal
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_LOG_CONSTANTS_H


namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace pow_internal {

using DFloat256 = typename fputil::DyadicFloat<256>;
using log_internal::RD_SMALL_K;

// Lookup table for -log2(R_1[i]) for i = 0..16 as Frac256 (lsb = 2^-255),
// where R_1[i] = RD_SMALL_K[i] * 2^-6.
LIBC_INLINE_VAR constexpr Frac256 LOG2_R1_FRAC256[17] = {
    // lsb = 2^-255
    Frac256({0x0000000000000000ULL, 0x0000000000000000ULL,
             0x0000000000000000ULL, 0x0000000000000000ULL}), // i = 0
    Frac256({0x9e9fded86733d3caULL, 0xbaad60b1bf6bcd42ULL,
             0x9da288fc615a727dULL, 0x0beb024b67dda633ULL}), // i = 1
    Frac256({0x6816ff4ab1e1af50ULL, 0x20909dd35a2a212aULL,
             0x8720de5377caf325ULL, 0x1563dc29ffacb20cULL}), // i = 2
    Frac256({0x4627a78c47089d0dULL, 0x4892260a8c79779fULL,
             0x8fef64f0f62e7b46ULL, 0x1f5fd8a9063e3490ULL}), // i = 3
    Frac256({0x9d7b13b46dda1849ULL, 0x885dce30d5e9e813ULL,
             0xc9d0b5ca5a8e7bb5ULL, 0x29edf7659d8b30f1ULL}), // i = 4
    Frac256({0x4429d9e262f3c8c6ULL, 0xc7395ab7fe8e9835ULL,
             0xd536fc5bec1a57b8ULL, 0x315130157f7a64ccULL}), // i = 5
    Frac256({0xe91dc50aab435aa9ULL, 0xe06bcb114a0f1719ULL,
             0xf6a2b59276887aabULL, 0x3cfbebfca715669dULL}), // i = 6
    Frac256({0x3ad4311182915175ULL, 0x60c67a245f78bb52ULL,
             0x8283ccdf555594a0ULL, 0x4531583f9a2be203ULL}), // i = 7
    Frac256({0xe61b71e474e99f75ULL, 0x75abfd08dec73401ULL,
             0xd7220e04ebb0e2a4ULL, 0x497028118efabeb7ULL}), // i = 8
    Frac256({0x2e147034099ccfcfULL, 0xb03b7d7e6bd0493fULL,
             0xe55be97611f87779ULL, 0x523bbc64c5e64350ULL}), // i = 9
    Frac256({0xf662658135c18184ULL, 0x5f0bcac4e6cfec7bULL,
             0x748d68b767f88088ULL, 0x5b77f0a9e3f18cfbULL}), // i = 10
    Frac256({0xa609c77144ded04cULL, 0xb30a91252b56f94aULL,
             0x572667587b10ca0dULL, 0x6043e946fd97f5dcULL}), // i = 11
    Frac256({0x5509d9aded608bccULL, 0xdf7d4115ebc0ee87ULL,
             0x1ee1343fe7c9cb4aULL, 0x6530a1d24b136c10ULL}), // i = 12
    Frac256({0x7ea793f02baad929ULL, 0xb0c4015f8fdff17dULL,
             0xd843902f5aad7542ULL, 0x6f73a77325861c69ULL}), // i = 13
    Frac256({0xdb6ddbdb00d73945ULL, 0x1ad7c182a716c033ULL,
             0x99d63ecf5dd4529eULL, 0x74ce04829b7674c1ULL}), // i = 14
    Frac256({0xfce168eaef943079ULL, 0xce4c86d28e4be331ULL,
             0xb27e43da520fbdb7ULL, 0x7a514b229c409e33ULL}), // i = 15
    Frac256({0x0000000000000000ULL, 0x0000000000000000ULL,
             0x0000000000000000ULL, 0x8000000000000000ULL}), // i = 16
};

// Lookup table for -log2(R_2[k2]) for k2 = -4..4 as two's-complement Frac256
// (lsb = 2^-255), where R_2[k2] = (128 - k2) * 2^-7.
LIBC_INLINE_VAR constexpr Frac256 LOG2_R2_FRAC256[9] = {
    // lsb = 2^-255
    Frac256({0xfce168eaef943079ULL, 0xce4c86d28e4be331ULL,
             0xb27e43da520fbdb7ULL, 0xfa514b229c409e33ULL}), // k2 = -4
    Frac256({0x59576b46a119898aULL, 0x254008aeb4167a33ULL,
             0x9faebec15b2e2b43ULL, 0xfbb8cb8abb32fb44ULL}), // k2 = -3
    Frac256({0x10e7d4a6c2ef9745ULL, 0x3ead121a489569ffULL,
             0xb23b03bdcfdea0d7ULL, 0xfd230d2f47a5baceULL}), // k2 = -2
    Frac256({0xa828a9bde1ec7e79ULL, 0xe33209b70d9a5be1ULL,
             0x071c84ffe86b0bbbULL, 0xfe901af4910f7ae8ULL}), // k2 = -1
    Frac256({0x0000000000000000ULL, 0x0000000000000000ULL,
             0x0000000000000000ULL, 0x0000000000000000ULL}), // k2 = 0
    Frac256({0x6e26f44a7ba5ed8aULL, 0xd4a6b5a62ff68790ULL,
             0xb5d184a2c615b70aULL, 0x0172c7ba20f73275ULL}), // k2 = 1
    Frac256({0x262f5ca40b7fa26cULL, 0x3ea8c6b85ced9bdaULL,
             0xca906c23ef817e0bULL, 0x02e87dd0c3e6aac6ULL}), // k2 = 2
    Frac256({0x95b7f4fcee92de52ULL, 0xe775fc0ab1c9f028ULL,
             0x48f836042de0dc32ULL, 0x04612e39315abe0aULL}), // k2 = 3
    Frac256({0xa3a1e195dfe2d23bULL, 0xfc9f0716c9c77bc6ULL,
             0x7970e03f821c75d5ULL, 0x05dce53276563557ULL}), // k2 = 4
};

// Polynomial approximation for log2(1 + dx):
// For |dx| <= 131 / 32768 < 2^-7.96, we approximate:
//   P(x) ~ log2(1 + x) / (2 * x)
// then:
//   log2(1 + dx) = 2 * dx * P(dx).
//
// Minimax polynomial coefficients generated by Sollya with:
// > prec = 512;
// > P = fpminimax(log2(1 + x) / (2 * x), 28, [|256...|], [-131/32768,
//                 131/32768], fixed);
// > dirtyinfnorm(log2(1 + x) - 2 * x * P, [-131/32768, 131/32768]);
//   0x1.f78ee...p-271 < 2^-270.
//
// Coefficients are stored in 3 precision tiers matching their Horner stages:
// - Degrees 0..7 in Frac256 (lsb = 2^-256)
// - Degrees 8..16 in Frac128 (lsb = 2^-128)
// - Degrees 17..28 in Frac64 (lsb = 2^-64)
LIBC_INLINE_VAR constexpr Frac256 LOG2_POLY_256[8] = {
    // lsb = 2^-256
    Frac256({0x8b25166cd1a13248ULL, 0xeb577aa8dd695a58ULL,
             0xbe87fed0691d3e88ULL, 0xb8aa3b295c17f0bbULL}), // a_0
    Frac256({0x45928b3668d0990fULL, 0x75abbd546eb4ad2cULL,
             0xdf43ff68348e9f44ULL, 0x5c551d94ae0bf85dULL}), // a_1
    Frac256({0x2e61b22445ceb3f3ULL, 0x4e727e3849cdc8c8ULL,
             0x3f82aa45785f14d8ULL, 0x3d8e13b87407fae9ULL}), // a_2
    Frac256({0x22c9459b3f6eb564ULL, 0x3ad5deaa375a5696ULL,
             0xefa1ffb41a474fa2ULL, 0x2e2a8eca5705fc2eULL}), // a_3
    Frac256({0x4f076da17511bc00ULL, 0x2f117eee92aeababULL,
             0x594e6629ae9f72e8ULL, 0x24eed8a1df37fcf2ULL}), // a_4
    Frac256({0x172f21933a77f0c1ULL, 0x27393f1c24e6e464ULL,
             0x9fc15522bc2f8a6cULL, 0x1ec709dc3a03fd74ULL}), // a_5
    Frac256({0x05837685e5671b1aULL, 0x219ec86144339f31ULL,
             0x645c921dc5df9b38ULL, 0x1a61762a7aded93fULL}), // a_6
    Frac256({0xfa3f8f34cb3f2ee5ULL, 0x1d6aef551bad2b6aULL,
             0x77d0ffda0d23a7d1ULL, 0x171547652b82fe17ULL}), // a_7
};

LIBC_INLINE_VAR constexpr Frac128 LOG2_POLY_128[9] = {
    // lsb = 2^-128
    Frac128({0x6a80e36c7d7506f2ULL, 0x1484b13d7c02a8f8ULL}), // a_8
    Frac128({0x2ca73314d74fb974ULL, 0x12776c50ef9bfe79ULL}), // a_9
    Frac128({0x5723a2cd20d41cf5ULL, 0x10c9a84994022d28ULL}), // a_10
    Frac128({0x4fe0aa915e17c536ULL, 0x0f6384ee1d01febaULL}), // a_11
    Frac128({0x711e274b1bc72c31ULL, 0x0e347ab4698bb00eULL}), // a_12
    Frac128({0xb22e490ee2efcd9bULL, 0x0d30bb153d6f6c9fULL}), // a_13
    Frac128({0x731a220de4dfd03eULL, 0x0c4f9d8b4a67fefbULL}), // a_14
    Frac128({0xbbe87fed0692488aULL, 0x0b8aa3b295c17f0bULL}), // a_15
    Frac128({0xa1cbc3b1e9a2722bULL, 0x0adcd64dba1f86a1ULL}), // a_16
};

LIBC_INLINE_VAR constexpr Frac64 LOG2_POLY_64[12] = {
    // lsb = 2^-64
    Frac64(0x0a42589ebe01547cULL), // a_17
    Frac64(0x09b81e0fa687ff32ULL), // a_18
    Frac64(0x093bb62877cdff3cULL), // a_19
    Frac64(0x08cb27637e4a486aULL), // a_20
    Frac64(0x0864d424ca011692ULL), // a_21
    Frac64(0x080766bf04010878ULL), // a_22
    Frac64(0x07b1c2770e823fbfULL), // a_23
    Frac64(0x0762f82060d60050ULL), // a_24
    Frac64(0x071a3d5995afd976ULL), // a_25
    Frac64(0x06d6e5744c41469bULL), // a_26
    Frac64(0x06988c480b11e361ULL), // a_27
    Frac64(0x06681a21fa0d204cULL), // a_28
};

// Polynomial coefficients c_k ~ (log(2))^(k+1) / (k+1)! for 2^u - 1 = u * P(u)
// on |u| < 2^-7.29, stored in 2 precision tiers:
// - Degrees 0..9 in Frac256 (lsb = 2^-256)
// - Degrees 10..19 in Frac128 (lsb = 2^-128)
LIBC_INLINE_VAR constexpr Frac256 EXP2_POLY_256[10] = {
    // lsb = 2^-256
    Frac256({0x8a0d175b8baafa2cULL, 0x40f343267298b62dULL,
             0xc9e3b39803f2f6afULL, 0xb17217f7d1cf79abULL}), // c_0
    Frac256({0x857d27776272dcddULL, 0x4744ea38619cd3a9ULL,
             0xde2d60dd92e6bf95ULL, 0x3d7f7bff058b1d50ULL}), // c_1
    Frac256({0x8ea63315bc46c28dULL, 0x4f5c47444da0110eULL,
             0x99d3b15d995e96f7ULL, 0x0e35846b82505fc5ULL}), // c_2
    Frac256({0xd336e12d33c302bfULL, 0xe48f1d4a7cc7223aULL,
             0x39977c16a7dd58a0ULL, 0x0276556df749cee5ULL}), // c_3
    Frac256({0x919b86d5480c127eULL, 0xc15db29a5b9c65c3ULL,
             0x41c5fda69452fb0cULL, 0x005761ff9e299cc4ULL}), // c_4
    Frac256({0xa92b25fedad56f0dULL, 0x9f6629ff9988f760ULL,
             0xb7a58544c3591a0fULL, 0x000a184897c363c3ULL}), // c_5
    Frac256({0xba623264ff59063bULL, 0x959c22a5d1021fdcULL,
             0x34358a8e643ec734ULL, 0x0000ffe5fe2c4586ULL}), // c_6
    Frac256({0xfab6439a0b2d00d1ULL, 0x4b0dc341ee20f572ULL,
             0x23fd8ffe606da77cULL, 0x0000162c0223a5c8ULL}), // c_7
    Frac256({0xe715fa54922e6ef4ULL, 0x08a319719553744cULL,
             0x7c3da4a70e5a4ff9ULL, 0x000001b5253d395eULL}), // c_8
    Frac256({0x308d164959a6077dULL, 0x699c540c1142cae1ULL,
             0x8ec9f6fda1d952e7ULL, 0x0000001e4cf5158bULL}), // c_9
};

LIBC_INLINE_VAR constexpr Frac128 EXP2_POLY_128[10] = {
    // lsb = 2^-128
    Frac128({0x1bb24c0f57995e47ULL, 0x00000001e8cac735ULL}), // c_10
    Frac128({0xfc2985e2b5687e18ULL, 0x000000001c3bd650ULL}), // c_11
    Frac128({0x166d0f96281ac301ULL, 0x0000000001816193ULL}), // c_12
    Frac128({0x4d5878a973f14362ULL, 0x0000000000131496ULL}), // c_13
    Frac128({0x421d82010f33d8acULL, 0x000000000000e1b7ULL}), // c_14
    Frac128({0x44d73cfc59c91c7fULL, 0x00000000000009c7ULL}), // c_15
    Frac128({0x1112d070969f5587ULL, 0x0000000000000066ULL}), // c_16
    Frac128({0xee2ed7b686d2bae6ULL, 0x0000000000000003ULL}), // c_17
    Frac128({0x24b4fd9706b8c9b6ULL, 0x0000000000000000ULL}), // c_18
    Frac128({0x0145acc4b5051358ULL, 0x0000000000000000ULL}), // c_19
};

// Exact 2-step integer range reduction for m_x = 1 + x_mant * 2^-52 in [1, 2):
//   idx1 = round(x_mant * 2^-48) in [0, 16],  r1 = RD_SMALL_K[idx1] * 2^-6
//   d1   = r1 * m_x - 1 = (mant_x * RD_SMALL_K[idx1] - 2^58) * 2^-58
//   k2   = round(d1 * 2^7) in [-4, 4],        r2 = (128 - k2) * 2^-7
//   dx   = r1 * r2 * m_x - 1 = dx_int * 2^-65, with |dx| < 2^-7.96.
LIBC_INLINE int64_t log2_range_reduce(uint64_t x_mant, unsigned &idx1,
                                      int &k2) {
  uint64_t mant_x = x_mant | (1ULL << 52); // lsb = 2^-52
  idx1 = static_cast<unsigned>((x_mant + (1ULL << 47)) >> 48);
  int64_t d1 = static_cast<int64_t>(mant_x * RD_SMALL_K[idx1]) -
               (1LL << 58);                                      // lsb = 2^-58
  k2 = static_cast<int>((d1 + (1LL << 50)) >> 51);               // lsb = 2^-7
  return static_cast<int64_t>((static_cast<uint64_t>(d1) << 7) -
                              (static_cast<uint64_t>(k2) << 58)) -
         d1 * k2; // lsb = 2^-65
}

// Multiply a in-place by 64-bit b and return the high 64-bit word.
template <size_t N>
LIBC_ALWAYS_INLINE uint64_t mul_uint64(UInt<N> &a, uint64_t b) {
  uint64_t carry = 0;
  for (size_t i = 0; i < N / 64; ++i) {
    auto prod = multiword::mul2(a.val[i], b);
    uint64_t c = 0;
    a.val[i] = add_with_carry<uint64_t>(prod[0], carry, 0, c);
    carry = prod[1] + c;
  }
  return carry;
}

// Construct a normalized DyadicFloat<N> from a mantissa whose MSB is at bit
// N - 1 or N - 2 (at most a 1-bit left shift).
template <size_t N>
LIBC_ALWAYS_INLINE fputil::DyadicFloat<N> df_norm_1bit(Sign sign, int exp,
                                                       const UInt<N> &m) {
  fputil::DyadicFloat<N> r;
  r.sign = sign;
  if (m.val[N / 64 - 1] >> 63) {
    r.exponent = exp;
    r.mantissa = m;
  } else {
    r.exponent = exp - 1;
    r.mantissa = m + m;
  }
  return r;
}

// Convert an int to a normalized DyadicFloat<N>.
template <size_t N>
LIBC_ALWAYS_INLINE fputil::DyadicFloat<N> df_from_int(int x) {
  fputil::DyadicFloat<N> r;
  r.mantissa = UInt<N>(0);
  if (LIBC_UNLIKELY(x == 0)) {
    r.sign = Sign::POS;
    r.exponent = 0;
    return r;
  }
  uint32_t m = static_cast<uint32_t>(x < 0 ? -static_cast<int64_t>(x) : x);
  int lz = cpp::countl_zero(m);
  r.sign = (x < 0) ? Sign::NEG : Sign::POS;
  r.exponent = 31 - lz - static_cast<int>(N - 1);
  r.mantissa.val[N / 64 - 1] = static_cast<uint64_t>(m) << (lz + 32);
  return r;
}

// Combine integer exponent x_e and fractional mantissa log2_m in (0, 1)
// (lsb = 2^-(N - 1)) into a normalized DyadicFloat<N>.
template <size_t N>
LIBC_INLINE fputil::DyadicFloat<N> combine_log2_df(int x_e,
                                                   const UInt<N> &log2_m) {
  Sign sign = Sign::POS;
  uint32_t m = static_cast<uint32_t>(x_e);
  UInt<N> frac = log2_m;
  if (x_e < 0) {
    sign = Sign::NEG;
    m = static_cast<uint32_t>(-x_e - 1);
    frac = (UInt<N>(1) << (N - 1)) - log2_m;
  }

  fputil::DyadicFloat<N> r;
  r.sign = sign;
  if (m == 0) {
    // Near-1.0 inputs already returned early, so frac > 2^(N - 9) and lz is
    // strictly in [1, 8].
    int lz = cpp::countl_zero(frac.val[N / 64 - 1]);
    int rsh = 64 - lz;
    r.exponent = -static_cast<int>(N - 1) - lz;
    r.mantissa.val[0] = frac.val[0] << lz;
    LIBC_LOOP_NOUNROLL
    for (size_t i = 1; i < N / 64; ++i)
      r.mantissa.val[i] = (frac.val[i] << lz) | (frac.val[i - 1] >> rsh);
    return r;
  }
  int bw = 32 - cpp::countl_zero(m);
  r.exponent = -static_cast<int>(N) + bw;
  if (bw == 1) {
    r.mantissa = frac;
    r.mantissa.val[N / 64 - 1] |= 1ULL << 63;
    return r;
  }
  int shr = bw - 1;
  int shl = 64 - shr;
  LIBC_LOOP_NOUNROLL
  for (size_t i = 0; i < N / 64 - 1; ++i)
    r.mantissa.val[i] = (frac.val[i] >> shr) | (frac.val[i + 1] << shl);
  r.mantissa.val[N / 64 - 1] =
      (frac.val[N / 64 - 1] >> shr) | (static_cast<uint64_t>(m) << (64 - bw));
  return r;
}

// Accurate log2(x) in 256-bit precision using 2-step integer range reduction:
//   x = 2^x_e * m_x, with 1 <= m_x < 2
//   log2(x) = x_e + (-log2(r1)) + (-log2(r2)) + log2(1 + dx).
// log2(1 + dx) is evaluated with a degree-28 minimax polynomial using a 3-tier
// Horner scheme (Frac64, Frac128, and Frac256).
LIBC_COLD LIBC_INLINE DFloat256 log2_f256(int x_e, uint64_t x_mant) {
  if (LIBC_UNLIKELY(x_mant == 0))
    return df_from_int<256>(x_e);

  unsigned idx1 = 0;
  int k2 = 0;
  int64_t dx_int = log2_range_reduce(x_mant, idx1, k2); // lsb = 2^-65
  bool dx_is_neg = (dx_int < 0);
  uint64_t abs_dx =
      static_cast<uint64_t>(dx_is_neg ? -dx_int : dx_int); // lsb = 2^-65

  Frac64 y64(abs_dx >> 1);                      // lsb = 2^-64
  Frac128 y128({abs_dx << 63, abs_dx >> 1});    // lsb = 2^-128
  Frac256 y({0, 0, abs_dx << 63, abs_dx >> 1}); // lsb = 2^-256

  // Step 1: 64-bit evaluation for degrees 17..28 (|dx|^17 < 2^-135.4):
  Frac64 p64 = LOG2_POLY_64[11]; // lsb = 2^-64
  LIBC_LOOP_NOUNROLL
  for (int k = 10; k >= 0; --k) {
    Frac64 py = p64 * y64;
    p64 = dx_is_neg ? (LOG2_POLY_64[k] + py)
                    : (LOG2_POLY_64[k] - py); // lsb = 2^-64
  }

  // Step 2: 128-bit evaluation for degrees 8..16 (|dx|^8 < 2^-63.7):
  Frac128 p128({0, p64.val[0]}); // lsb = 2^-128
  LIBC_LOOP_NOUNROLL
  for (int k = 8; k >= 0; --k) {
    Frac128 py = p128 * y128;
    p128 = dx_is_neg ? (LOG2_POLY_128[k] + py)
                     : (LOG2_POLY_128[k] - py); // lsb = 2^-128
  }

  // Step 3: 256-bit evaluation for degrees 0..7:
  Frac256 p({0, 0, p128.val[0], p128.val[1]}); // lsb = 2^-256
  LIBC_LOOP_NOUNROLL
  for (int k = 7; k >= 0; --k) {
    Frac256 py = p * y;
    p = dx_is_neg ? (LOG2_POLY_256[k] + py)
                  : (LOG2_POLY_256[k] - py); // lsb = 2^-256
  }

  // Normalize abs_dx before multiplying by p so near-1.0 inputs (x_e - log2(r)
  // == 0) retain full 256-bit precision without shifting out low bits.
  int lz = cpp::countl_zero(abs_dx);
  uint64_t norm_dx = abs_dx << lz;                        // lsb = 2^-(65 + lz)
  Frac256 norm_log2_1p = Frac256({0, 0, 0, norm_dx}) * p; // lsb = 2^-(256 + lz)
  if (LIBC_UNLIKELY((x_e == 0 && idx1 == 0 && k2 == 0) ||
                    (x_e == -1 && idx1 == 16 && k2 == 0))) {
    return df_norm_1bit<256>(dx_is_neg ? Sign::NEG : Sign::POS, -256 - lz,
                             UInt<256>(norm_log2_1p.val));
  }

  Frac256 log2_1p = norm_log2_1p >> static_cast<size_t>(lz + 1); // lsb = 2^-255
  Frac256 log2_rd =
      LOG2_R1_FRAC256[idx1] + LOG2_R2_FRAC256[k2 + 4]; // lsb = 2^-255
  Frac256 log2_m =
      dx_is_neg ? (log2_rd - log2_1p) : (log2_rd + log2_1p); // lsb = 2^-255

  return combine_log2_df<256>(x_e, UInt<256>(log2_m.val));
}

// Accurate 2^z in 256-bit precision reusing LOG2_R1_FRAC256 and LOG2_R2_FRAC256
// for range reduction:
//   z = hi - f, with hi = ceil(z) and f in [0, 1)
//   f ~ -log2(R_1[idx1] * R_2[k2])
//   u = (-log2(R_1[idx1]) - log2(R_2[k2])) - f, with |u| < 2^-7.29.
// Then:
//   2^z = 2^(hi - 13) * (RD_SMALL_K[idx1] * (128 - k2)) * 2^u.
LIBC_COLD LIBC_INLINE DFloat256 exp2_f256(const DFloat256 &z) {
  // Callers guarantee 2^-54 <= |z| < 1076 < 2^11, so e in [-54, 10].
  int e = z.exponent + 255;
  int int_z = 0;
  UInt<256> frac_z;
  const auto &m = z.mantissa.val;
  if (e > 0) {
    int shr = 64 - e;
    int_z = static_cast<int>(m[3] >> (shr - 1));
    frac_z = UInt<256>({m[0] << e, (m[1] << e) | (m[0] >> shr),
                        (m[2] << e) | (m[1] >> shr),
                        ((m[3] << e) | (m[2] >> shr)) &
                            0x7fff'ffff'ffff'ffffULL}); // lsb = 2^-255
  } else if (e == 0) {
    int_z = 1;
    frac_z = UInt<256>(
        {m[0], m[1], m[2], m[3] & 0x7fff'ffff'ffff'ffffULL}); // lsb = 2^-255
  } else {
    int shr = -e;
    int shl = 64 - shr;
    frac_z =
        UInt<256>({(m[0] >> shr) | (m[1] << shl), (m[1] >> shr) | (m[2] << shl),
                   (m[2] >> shr) | (m[3] << shl), m[3] >> shr}); // lsb = 2^-255
  }

  int hi = -int_z;
  Frac256 f(frac_z.val); // lsb = 2^-255
  if (z.sign != Sign::NEG) {
    if (frac_z.is_zero()) {
      hi = int_z;
    } else {
      hi = int_z + 1;
      f = Frac256(((UInt<256>(1) << 255) - frac_z).val);
    }
  }

  // Direct integer index approximation for idx1 = round(16 * (2^f - 1)) in
  // [0, 16] and k2 = round((f + log2(R_1[idx1])) * 128 * ln(2)) in [-4, 4]:
  uint64_t q = f.val[3] >> 47; // lsb = 2^-16
  uint64_t p2 = 15512 + ((q * 4561) >> 16);
  uint64_t p1 = 45462 + ((q * p2) >> 16);
  unsigned idx1 = static_cast<unsigned>((q * p1 + (1ULL << 27)) >> 28);

  int64_t rem_hi =
      static_cast<int64_t>(f.val[3] - LOG2_R1_FRAC256[idx1].val[3]);
  int k2 = static_cast<int>(((rem_hi >> 32) * 5814539LL + (1LL << 46)) >> 47);
  if (k2 < -4)
    k2 = -4;
  if (k2 > 4)
    k2 = 4;

  Frac256 log2_rd =
      LOG2_R1_FRAC256[idx1] + LOG2_R2_FRAC256[k2 + 4]; // lsb = 2^-255
  Frac256 u_signed = log2_rd - f;                      // lsb = 2^-255
  bool u_is_neg = (u_signed.val[3] >> 63) != 0;
  Frac256 abs_u = u_is_neg ? (Frac256(0) - u_signed) : u_signed;
  Frac256 u = abs_u << 1; // lsb = 2^-256

  // Step 1: 128-bit evaluation for degrees 10..19:
  Frac128 u128 = u.to_frac128();   // lsb = 2^-128
  Frac128 p128 = EXP2_POLY_128[9]; // lsb = 2^-128
  LIBC_LOOP_NOUNROLL
  for (int i = 8; i >= 0; --i) {
    Frac128 pu = p128 * u128;
    p128 = u_is_neg ? (EXP2_POLY_128[i] - pu)
                    : (EXP2_POLY_128[i] + pu); // lsb = 2^-128
  }

  // Step 2: 256-bit evaluation for degrees 0..9:
  Frac256 p({0, 0, p128.val[0], p128.val[1]}); // lsb = 2^-256
  LIBC_LOOP_NOUNROLL
  for (int i = 9; i >= 0; --i) {
    Frac256 pu = p * u;
    p = u_is_neg ? (EXP2_POLY_256[i] - pu)
                 : (EXP2_POLY_256[i] + pu); // lsb = 2^-256
  }

  // Reconstruction:
  //   2^z = 2^(hi - 13) * m_int * (1 +- t)
  //       = 2^hi * (m_int * 2^-13) * (1 +- t).
  Frac256 t = u * p; // lsb = 2^-256
  uint64_t m_int =
      static_cast<uint64_t>(RD_SMALL_K[idx1]) * static_cast<uint64_t>(128 - k2);
  UInt<256> m_256({0, 0, 0, m_int << 50}); // lsb = 2^-255
  Frac256 mt = Frac256(m_256.val) * t;     // lsb = 2^-255
  UInt<256> m_final = u_is_neg ? (m_256 - UInt<256>(mt.val))
                               : (m_256 + UInt<256>(mt.val)); // lsb = 2^-255

  return df_norm_1bit<256>(Sign::POS, hi - 255, m_final);
}

// Accurate pow(x, y) evaluating z = y * log2(x) and 2^z in 256-bit precision,
// folded with sticky bit into a normalized DyadicFloat<128> for rounding.
LIBC_COLD LIBC_NOINLINE LIBC_INLINE fputil::DyadicFloat<128>
pow_accurate_256(Sign y_sign, int exp_y, uint64_t mant_y, bool is_neg, int x_e,
                 uint64_t x_mant) {
  DFloat256 log2_x = log2_f256(x_e, x_mant);
  uint64_t z_hi = mul_uint64(log2_x.mantissa, mant_y);
  const auto &lm = log2_x.mantissa.val;

  DFloat256 z;
  z.sign = (y_sign == log2_x.sign) ? Sign::POS : Sign::NEG;
  if (z_hi >> 63) {
    z.exponent = log2_x.exponent + exp_y + 1;
    z.mantissa = UInt<256>({lm[1], lm[2], lm[3], z_hi});
  } else {
    z.exponent = log2_x.exponent + exp_y;
    z.mantissa =
        UInt<256>({(lm[1] << 1) | (lm[0] >> 63), (lm[2] << 1) | (lm[1] >> 63),
                   (lm[3] << 1) | (lm[2] >> 63), (z_hi << 1) | (lm[3] >> 63)});
  }

  DFloat256 r = exp2_f256(z);
  fputil::DyadicFloat<128> r128;
  r128.sign = is_neg ? Sign::NEG : Sign::POS;
  r128.exponent = r.exponent + 128;
  uint64_t sticky = (r.mantissa.val[0] | r.mantissa.val[1]) != 0;
  r128.mantissa = UInt<128>({r.mantissa.val[2] | sticky, r.mantissa.val[3]});
  return r128;
}

} // namespace pow_internal
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_POW_ACCURATE_256_H

//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Common utilities for double-precision pow(x, y).
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC___SUPPORT_MATH_POW_UTILS_H
#define LLVM_LIBC_SRC___SUPPORT_MATH_POW_UTILS_H


namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace pow_internal {

using FPBits = fputil::FPBits<double>;
using fputil::DoubleDouble;

// Bit masks for extracting m_x in [1, 2):
LIBC_BIT_CAST_CONSTEXPR_VAR double MANT_MASK =
    cpp::bit_cast<double>(FPBits::FRACTION_MASK);
LIBC_BIT_CAST_CONSTEXPR_VAR double ONE_MASK =
    cpp::bit_cast<double>(FPBits::one().uintval());

// Compute dx = RD[idx_x] * m_x - 1 exactly for positive normal x
// (x_u = bit_cast<uint64_t>(x)), with -2^-8 <= dx < 2^-7 (!SMALL, idx_x =
// (x_u >> 45) & 0x7f) or -35/1024 <= dx <= 1/32 (SMALL, idx_x = (((x_u >> 47)
// & 0x1f) + 1) >> 1).
// mant_mask and one_mask must equal MANT_MASK and ONE_MASK.
template <bool SMALL = false>
LIBC_ALWAYS_INLINE double
compute_dx([[maybe_unused]] double x, [[maybe_unused]] uint64_t x_u,
           unsigned idx_x, [[maybe_unused]] double mant_mask = MANT_MASK,
           [[maybe_unused]] double one_mask = ONE_MASK) {
  if constexpr (TargetCpuHasFma<double>::VALUE) {
    double x_frac = fputil::fp_and(x, mant_mask);
    double m_x = fputil::fp_or(x_frac, one_mask);
    if constexpr (SMALL)
      return fputil::multiply_sub(log_internal::RD_SMALL[idx_x], m_x, one_mask);
    else
      return fputil::multiply_sub(common_constants_internal::RD[idx_x], m_x,
                                  one_mask);
  } else {
    // Without FMA, compute k = mant_x * rd - 2^SHIFT in integer arithmetic
    // (exact, since dx = k * 2^-SHIFT with |k| < 2^53), biased by +2^54 so
    // u = k + 2^54 is unsigned. Then split u into low and high 32-bit parts:
    //   d_lo = (2^52 + u_lo) * 2^-SHIFT
    //   d_hi = (2^84 + u_hi * 2^32) * 2^-SHIFT
    //   BIAS = (2^84 + 2^52 + 2^54) * 2^-SHIFT
    // so (d_hi - BIAS) + d_lo = k * 2^-SHIFT is exact for all rounding modes.
    constexpr int SHIFT = SMALL ? 58 : 60;
    constexpr uint64_t OFFSET = (uint64_t(1) << SHIFT) - (uint64_t(1) << 54);
    uint64_t mant_x =
        (x_u & FPBits::FRACTION_MASK) | (uint64_t(1) << FPBits::FRACTION_LEN);
    uint64_t rd;
    if constexpr (SMALL)
      rd = log_internal::RD_SMALL_K[idx_x];
    else
      rd = log_internal::RD_K[idx_x];
    uint64_t u = mant_x * rd - OFFSET;
    constexpr uint64_t LO_EXP = static_cast<uint64_t>(1023 + 52 - SHIFT) << 52;
    constexpr uint64_t HI_EXP = static_cast<uint64_t>(1023 + 84 - SHIFT) << 52;
    LIBC_BIT_CAST_CONSTEXPR_VAR double BIAS =
        cpp::bit_cast<double>(HI_EXP | (uint64_t(5) << 20));
    double d_lo = cpp::bit_cast<double>(LO_EXP | static_cast<uint32_t>(u));
    double d_hi = cpp::bit_cast<double>(HI_EXP | (u >> 32));
    return (d_hi - BIAS) + d_lo;
  }
}

// Compute s.hi + s.lo ~ dx - 0.5 * dx^2, assuming |dx| <= 1/32.
// With FMA, |err| <= 2^-105 * |dx| for all rounding modes; without FMA,
// |err| <= 2^-78 * dx^2 for all rounding modes.
LIBC_ALWAYS_INLINE DoubleDouble compute_dx_mhalf_dx2(double dx) {
  if constexpr (TargetCpuHasFma<double>::VALUE) {
    double mhalf_dx = -0.5 * dx;
    double s_hi = fputil::multiply_add(mhalf_dx, dx, dx);
    LIBC_DO_NOT_OPTIMIZE_ROUNDING(s_hi);
    double s_lo = fputil::multiply_add(mhalf_dx, dx, dx - s_hi);
    return {s_lo, s_hi};
  } else {
    LIBC_BIT_CAST_CONSTEXPR_VAR double HI_MASK =
        cpp::bit_cast<double>(~((uint64_t(1) << 27) - 1));
    double dx_hi = fputil::fp_and(dx, HI_MASK);
    double dx_lo = dx - dx_hi;
    double mhalf_dx_hi = -0.5 * dx_hi;
    double sq_hi = mhalf_dx_hi * dx_hi; // exact
    double mhalf_dx_lo = -0.5 * dx_lo;
    double sq_lo = mhalf_dx_lo * (dx + dx_hi);
    DoubleDouble s = fputil::exact_add(dx, sq_hi);
    s.lo += sq_lo;
    return s;
  }
}

// Check if x^y = +-2^(e_x * y) is an exact power of 2 in [-1074, -1022]
// (including min normal 2^-1022 to avoid spurious underflow/ERANGE).
// Assumes exact integer e_x in [-1074, 1023] and 52-bit mantissa x_mant.
LIBC_ALWAYS_INLINE cpp::optional<double>
try_exact_subnormal_pow2(double y, double e_x, uint64_t x_mant, bool is_neg) {
  if (LIBC_UNLIKELY(x_mant == 0)) {
    // Since |e_x| <= 1074 has precision <= 11 <= 52, mul_dd(e_x, y) is exact
    // for all rounding modes (with or without FMA).
    DoubleDouble ex_y = fputil::mul_dd</*ACCURATE=*/true>(e_x, y);
    if (ex_y.lo == 0.0 && ex_y.hi >= -1074.0 && ex_y.hi <= -1022.0 &&
        fputil::is_integer(ex_y.hi)) {
      int k = static_cast<int>(ex_y.hi);
      int bit_idx = k + 1074;
      uint64_t mant_bit = uint64_t(1) << bit_idx;
      uint64_t sign_bit = is_neg ? FPBits::SIGN_MASK : 0ULL;
      uint64_t bits = sign_bit | mant_bit;
      return FPBits(bits).get_val();
    }
  }
  return cpp::nullopt;
}

// Return true if x or y falls outside the fast path (positive normal x != 1
// with 2^-64 <= |y| < 2^62, plus special-input prefilters when CHECK_SPECIAL is
// enabled). Expects unmasked x_exp = x_u >> 52 so negative x fails the range
// check.
template <bool CHECK_SPECIAL>
LIBC_ALWAYS_INLINE bool is_exceptional_pow_input(uint64_t x_u, uint32_t x_exp,
                                                 uint64_t y_u) {
  constexpr uint32_t Y_EXP_MIN = 0x3bfU; // biased exponent of 2^-64
  constexpr uint32_t Y_EXP_MAX = 0x43dU; // biased exponent of 2^62

  bool is_special;
  if constexpr (CHECK_SPECIAL) {
    // - x in {0, +-1, 2^k, 10, +-inf}: low 50 mantissa bits are 0.
    // - y in {0, 0.5, +-1, 2, +-inf}: all 52 mantissa bits are 0.
    is_special = ((x_u << 14) == 0) | ((y_u << 12) == 0);
  } else {
    is_special = (x_u == FPBits::one().uintval());
  }

  uint32_t y_exp = static_cast<uint32_t>(y_u >> FPBits::FRACTION_LEN) & 0x7ffU;
  bool x_not_pos_normal = (x_exp - 1U) >= 2046U;
  bool y_out_of_range = (y_exp - Y_EXP_MIN) >= (Y_EXP_MAX - Y_EXP_MIN);
  return is_special | x_not_pos_normal | y_out_of_range;
}

// Upper bound for y = 1075 / |log2(1 - 2^(-53))|, generated by Sollya:
// > y = round(-1075 / log2(1 - 2^(-53)), D, RU);
// > y;
// 0x1.74910d52d3052p62
// > printdouble(y);
// 0x43d74910d52d3052
LIBC_INLINE_VAR constexpr uint64_t Y_UPPER_BOUND = 0x43d7'4910'd52d'3052ULL;
// Lower bound for y = 2^(-54) / 1074, generated by Sollya:
// > y = round(2^(-54) / 1074, D, RD);
// > y;
// 0x1.e829f39aef509p-65
// > printdouble(y);
// 0x3bee829f39ae'f509
LIBC_INLINE_VAR constexpr uint64_t Y_LOWER_BOUND = 0x3bee'829f'39ae'f509ULL;

// Return value of check_exceptional_cases:
// - state == 0: val is the final pow(x, y) result.
// - state != 0 (EXCEPTIONAL_CONTINUE_BIT is set so state != 0 even when
//   x_mant == 0 and !is_neg): val is e_x, state & FRACTION_MASK is x_mant, and
//   (state & EXCEPTIONAL_NEG_BIT) != 0 indicates a negative output.
LIBC_INLINE_VAR constexpr uint64_t EXCEPTIONAL_CONTINUE_BIT = uint64_t(1) << 62;
LIBC_INLINE_VAR constexpr uint64_t EXCEPTIONAL_NEG_BIT = uint64_t(1) << 63;

struct ExceptionalResult {
  double val;
  uint64_t state;
};

// Handle infinities, NaNs, zeros, small/large y, subnormal x, and negative x.
// When state != 0, |x| has been normalized to 2^e_x * (1 + x_mant * 2^-52)
// with integer e_x in [-1074, 1023], |x| != 1, and
// Y_LOWER_BOUND < |y| < Y_UPPER_BOUND.
LIBC_ALWAYS_INLINE ExceptionalResult check_exceptional_cases(double x,
                                                             double y) {
  FPBits xbits(x), ybits(y);
  bool x_sign = xbits.sign() == Sign::NEG;
  bool y_sign = ybits.sign() == Sign::NEG;

  FPBits x_abs = xbits.abs();
  FPBits y_abs = ybits.abs();
  uint64_t x_a = x_abs.uintval();
  uint64_t y_a = y_abs.uintval();

  // If x or y is signaling NaN. Test for any NaN first so common exceptional
  // inputs only pay for the cheaper check.
  if (LIBC_UNLIKELY(x_abs.is_nan() || y_abs.is_nan())) {
    if (x_abs.is_signaling_nan() || y_abs.is_signaling_nan()) {
      fputil::raise_except_if_required(FE_INVALID);
      return {FPBits::quiet_nan().get_val(), 0};
    }
  }

  if (x == 1.0 || y == 0.0)
    return {1.0, 0};

  if (y == 1.0)
    return {x, 0};

  // |y| >= ceil_double(-1075 / log2(1 - 2^-53)) (including +-Inf and qNaN).
  if (y_a >= Y_UPPER_BOUND) {
    if (y_a > FPBits::inf().uintval())
      return {y, 0};
    if (x_a > FPBits::inf().uintval())
      return {x, 0};
    // pow(+-1, +-Inf) = 1.0, and finite |y| >= 2^62 is an even integer.
    if (x_a == FPBits::one().uintval())
      return {1.0, 0};
    if (y_a == FPBits::inf().uintval()) {
      return {((x_a < FPBits::one().uintval()) == y_sign)
                  ? FPBits::inf().get_val()
                  : 0.0,
              0};
    }
    // Finite |y| >= Y_UPPER_BOUND is an even integer >= 2^62.
    if (x == 0.0) {
      if (y_sign) {
        fputil::set_errno_if_required(ERANGE);
        fputil::raise_except_if_required(FE_DIVBYZERO);
        return {FPBits::inf().get_val(), 0};
      }
      return {0.0, 0};
    }
    if (x_a == FPBits::inf().uintval())
      return {y_sign ? 0.0 : FPBits::inf().get_val(), 0};
    if ((x_a < FPBits::one().uintval()) == y_sign)
      return {fputil::set_overflow<double>(Sign::POS), 0};
    return {fputil::set_underflow<double>(Sign::POS), 0};
  }

  // y is finite and non-zero.
  if (x_a > FPBits::inf().uintval())
    return {x, 0};

  // x is finite or +-inf; handle negative bases:
  bool is_neg = false;
  if (x_sign) {
    if (fputil::is_integer(y)) {
      x = -x;
      if (fputil::is_odd_integer(y))
        is_neg = true;
    } else if (x != 0.0 && x_a < FPBits::inf().uintval()) {
      // pow(negative, non-integer) = NaN
      fputil::set_errno_if_required(EDOM);
      fputil::raise_except_if_required(FE_INVALID);
      return {FPBits::quiet_nan().get_val(), 0};
    }
  }

  // x = +-0:
  if (x == 0.0) {
    if (y_sign) {
      // pow(0, negative number) = inf
      fputil::set_errno_if_required(ERANGE);
      fputil::raise_except_if_required(FE_DIVBYZERO);
      return {FPBits::inf(is_neg ? Sign::NEG : Sign::POS).get_val(), 0};
    }
    // pow(0, positive number) = 0
    return {is_neg ? -0.0 : 0.0, 0};
  }

  // x = +-1:
  if (x == 1.0)
    return {is_neg ? -1.0 : 1.0, 0};

  // x = +-inf:
  if (x_a == FPBits::inf().uintval()) {
    if (y_sign)
      return {is_neg ? -0.0 : 0.0, 0};
    return {FPBits::inf(is_neg ? Sign::NEG : Sign::POS).get_val(), 0};
  }

  // Small |y| <= Y_LOWER_BOUND: pow(x, y) is within 2^-54 of 1.0.
  if (y_a <= Y_LOWER_BOUND) {
#if defined(LIBC_MATH_HAS_NO_EXCEPT) &&                                        \
    defined(LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY)
    return {1.0, 0};
#else
    volatile double one = 1.0;
    volatile double eps =
        ((x_a < FPBits::one().uintval()) == !y_sign) ? -0x1.0p-100 : 0x1.0p-100;
    return {one + eps, 0};
#endif // LIBC_MATH_HAS_NO_EXCEPT && LIBC_MATH_HAS_ASSUME_ROUND_NEAREST_ONLY
  }

  // Normalize subnormal inputs in integer arithmetic so compilers cannot
  // speculate an FP scaling multiply on large |x| and raise spurious
  // FE_OVERFLOW.
  if (x_a < FPBits::min_normal().uintval()) {
    int lz = cpp::countl_zero(x_a) - (64 - FPBits::FRACTION_LEN - 1);
    uint64_t x_mant = (x_a << lz) & FPBits::FRACTION_MASK;
    return {static_cast<double>(1 - FPBits::EXP_BIAS - lz),
            x_mant | EXCEPTIONAL_CONTINUE_BIT |
                (is_neg ? EXCEPTIONAL_NEG_BIT : 0ULL)};
  }

  FPBits x_pos(x);
  return {static_cast<double>(x_pos.get_exponent()),
          x_pos.get_mantissa() | EXCEPTIONAL_CONTINUE_BIT |
              (is_neg ? EXCEPTIONAL_NEG_BIT : 0ULL)};
}

} // namespace pow_internal
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_POW_UTILS_H


namespace LIBC_NAMESPACE_DECL {
namespace math {
namespace pow_internal {

using DFloat128 = typename fputil::DyadicFloat<128>;

// Evaluate log2(|x|) in 128-bit precision using 2-step integer range reduction:
//   |x| = 2^x_e * (1 + x_mant * 2^-52)
//   log2(|x|) = x_e + (-log2(r1)) + (-log2(r2)) + log2(1 + dx)
// where log2(1 + dx) = 2 * dx * P(dx) is evaluated with a degree-15 polynomial
// using 2-tier Horner (Frac64 for degrees 8..15, Frac128 for degrees 0..7).
//
// Input expectations:
//   - x_e: integer exponent in [-1074, 1023].
//   - x_mant: 52-bit fractional mantissa (< 2^52).
LIBC_COLD LIBC_INLINE DFloat128 log2_f128(int x_e, uint64_t x_mant) {
  if (LIBC_UNLIKELY(x_mant == 0))
    return df_from_int<128>(x_e);

  // 2-step integer range reduction:
  //   r1 * r2 * (1 + x_mant * 2^-52) = 1 + dx, with |dx| <= 131 / 32768.
  unsigned idx1 = 0;
  int k2 = 0;
  int64_t dx_int = log2_range_reduce(x_mant, idx1, k2); // lsb = 2^-65
  bool dx_is_neg = (dx_int < 0);
  uint64_t abs_dx =
      static_cast<uint64_t>(dx_is_neg ? -dx_int : dx_int); // lsb = 2^-65

  Frac64 y64(abs_dx >> 1);                // lsb = 2^-64
  Frac128 y({abs_dx << 63, abs_dx >> 1}); // lsb = 2^-128

  // Step 1: 64-bit evaluation for degrees 8..15 (|dx|^8 < 2^-63.7):
  Frac64 p64 = LOG2_POLY_128[7].to_frac64(); // lsb = 2^-64
  LIBC_LOOP_NOUNROLL
  for (int k = 6; k >= 0; --k) {
    Frac64 py = p64 * y64;
    Frac64 c = LOG2_POLY_128[k].to_frac64();
    p64 = dx_is_neg ? (c + py) : (c - py); // lsb = 2^-64
  }

  // Step 2: 128-bit evaluation for degrees 0..7:
  Frac128 p({0, p64.val[0]}); // lsb = 2^-128
  LIBC_LOOP_NOUNROLL
  for (int k = 7; k >= 0; --k) {
    Frac128 py = p * y;
    Frac128 c = LOG2_POLY_256[k].to_frac128();
    p = dx_is_neg ? (c + py) : (c - py); // lsb = 2^-128
  }

  // Normalize abs_dx before multiplying by p so near-1 inputs (where
  // x_e - log2(r1 * r2) == 0) retain full 128-bit precision:
  int lz = cpp::countl_zero(abs_dx);
  uint64_t norm_dx = abs_dx << lz;                  // lsb = 2^-(65 + lz)
  Frac128 norm_log2_1p = Frac128({0, norm_dx}) * p; // lsb = 2^-(128 + lz)
  if (LIBC_UNLIKELY((x_e == 0 && idx1 == 0 && k2 == 0) ||
                    (x_e == -1 && idx1 == 16 && k2 == 0))) {
    return df_norm_1bit<128>(dx_is_neg ? Sign::NEG : Sign::POS, -128 - lz,
                             UInt<128>(norm_log2_1p.val));
  }

  // Combine x_e + (-log2(r1) - log2(r2)) + log2(1 + dx):
  Frac128 log2_1p = norm_log2_1p >> static_cast<size_t>(lz + 1); // lsb = 2^-127
  Frac128 log2_rd = LOG2_R1_FRAC256[idx1].to_frac128() +
                    LOG2_R2_FRAC256[k2 + 4].to_frac128(); // lsb = 2^-127
  Frac128 log2_m =
      dx_is_neg ? (log2_rd - log2_1p) : (log2_rd + log2_1p); // lsb = 2^-127

  return combine_log2_df<128>(x_e, UInt<128>(log2_m.val));
}

// Check whether |x|^y is an exact 54-bit rounding boundary (either an exact
// 53-bit double or an exact halfway midpoint), i.e.:
//   |x|^y = exact_m * 2^exact_exp
// with odd integer exact_m < 2^54 and integer exact_exp.
//
// Reference:
//   Lauter, C. and Lefevre, V., "Rounding Boundary Cases for Values of the
//   Exponential and Power Functions," IEEE Trans. Comput. 58(8):1063-1074.
//
// Two cases can produce an exact 54-bit boundary:
//   1. |x| = 2^x_e: |x|^y = 2^(x_e * y) is exact iff x_e * y is an integer.
//   2. |x| = m * 2^e, y = n * 2^f (odd m >= 3, odd n >= 1):
//      |x|^y = (m^(2^f))^n * 2^(e * y) is an exact 54-bit boundary iff:
//        - 2^-5 <= y <= 35, n <= 35, and f >= -5,
//        - e * y is an integer,
//        - when f < 0, m^(2^f) is an integer (checked via -f square roots),
//        - (m^(2^f))^n < 2^54.
//
// Input expectations:
//   - x_e, x_mant: normalized |x| = 2^x_e * (1 + x_mant * 2^-52), with
//     x_e in [-1074, 1023] and x_mant < 2^52.
//   - y: finite non-zero double with |x_e * y| < 2^31 when x_mant == 0.
//
// On success, returns true and writes exact_m and exact_exp.
LIBC_COLD LIBC_NOINLINE LIBC_INLINE bool
is_exact_rounding_boundary(int x_e, uint64_t x_mant, double y,
                           uint64_t &exact_m, int &exact_exp) {
  // Case 1: |x| = 2^x_e.
  if (x_mant == 0) {
    fputil::DoubleDouble ey =
        fputil::mul_dd</*ACCURATE=*/true>(static_cast<double>(x_e), y);
    if (ey.lo == 0.0 && fputil::is_integer(ey.hi)) {
      exact_m = 1;
      exact_exp = static_cast<int>(ey.hi);
      return true;
    }
    return false;
  }

  // Case 2: |x| is not a power of 2 (requires y in [2^-5, 35]).
  if (y < 0x1.0p-5 || y > 35.0)
    return false;

  // Decompose y = n * 2^f with n odd:
  FPBits ybits(y);
  uint64_t y_mant = ybits.get_mantissa() | (1ULL << FPBits::FRACTION_LEN);
  int tz_y = cpp::countr_zero(y_mant);
  uint64_t n = y_mant >> tz_y;
  int f = ybits.get_exponent() - static_cast<int>(FPBits::FRACTION_LEN) + tz_y;
  if (n > 35 || f < -5)
    return false;

  // Decompose |x| = cur * 2^e with cur odd >= 3:
  uint64_t full_x_mant = x_mant | (1ULL << FPBits::FRACTION_LEN);
  int tz_x = cpp::countr_zero(full_x_mant);
  uint64_t cur = full_x_mant >> tz_x;
  int e = x_e - static_cast<int>(FPBits::FRACTION_LEN) + tz_x;

  // Compute root base cur^(2^f) (when f < 0), integer power exp_int, and
  // resulting binary exponent cand_exp = e * y:
  int exp_int = 0;
  int cand_exp = 0;
  if (f < 0) {
    // Non-integer y = n / 2^shift with shift = -f in [1, 5]:
    // since n is odd, e * y is an integer iff 2^shift divides e.
    int shift = -f;
    if ((static_cast<uint32_t>(e) & ((1U << shift) - 1U)) != 0U)
      return false;

    // Check if cur^(2^f) is an integer by taking repeated square roots:
    LIBC_LOOP_NOUNROLL
    for (int i = 0; i < shift; ++i) {
      uint64_t s =
          static_cast<uint64_t>(fputil::sqrt<double>(static_cast<double>(cur)));
      if (s * s != cur)
        return false;
      cur = s;
    }
    exp_int = static_cast<int>(n);
    cand_exp = (e >> shift) * exp_int;
  } else {
    exp_int = static_cast<int>(n) << f;
    cand_exp = e * exp_int;
  }

  // Since cur >= 3 is odd, cur > 2^(63 - clz(cur)), so cur^exp_int > 2^54
  // whenever (63 - clz(cur)) * exp_int >= 54. This also ensures res * cur
  // cannot overflow uint64_t in the powering loop below.
  if ((63 - cpp::countl_zero(cur)) * exp_int >= 54)
    return false;

  // Evaluate res = cur^exp_int and reject if res > 2^54:
  uint64_t res = 1;
  LIBC_LOOP_NOUNROLL
  for (int i = 0; i < exp_int; ++i) {
    res *= cur;
    if (res > (1ULL << 54))
      return false;
  }
  exact_m = res;
  exact_exp = cand_exp;
  return true;
}

// Accurate evaluation of (-1)^is_neg * |x|^y in 128-bit precision, falling
// back to exact boundary detection or 256-bit evaluation near 54-bit rounding
// boundaries.
//
// Input expectations:
//   - y: finite normal double with Y_LOWER_BOUND < |y| < Y_UPPER_BOUND.
//   - is_neg: output sign (true for negative).
//   - x_e, x_mant: normalized |x| = 2^x_e * (1 + x_mant * 2^-52), with
//     x_e in [-1074, 1023] and x_mant < 2^52.
LIBC_COLD LIBC_NOINLINE LIBC_INLINE double
pow_accurate(double y, bool is_neg, int x_e, uint64_t x_mant) {
  if (LIBC_UNLIKELY(x_e == 0 && x_mant == 0))
    return is_neg ? -1.0 : 1.0;

  Sign out_sign = is_neg ? Sign::NEG : Sign::POS;
  FPBits ybits(y);
  int exp_y = ybits.get_exponent();
  uint64_t mant_y = (ybits.get_mantissa() | (1ULL << 52)) << 11;

  // Compute z = y * log2(|x|) in 128-bit precision:
  DFloat128 log2_x = log2_f128(x_e, x_mant);
  uint64_t z_hi = mul_uint64(log2_x.mantissa, mant_y);
  uint64_t z_lo = log2_x.mantissa.val[0];

  DFloat128 z;
  z.sign = (ybits.sign() == log2_x.sign) ? Sign::POS : Sign::NEG;
  z.exponent = log2_x.exponent + exp_y + 1;
  z.mantissa = UInt<128>({log2_x.mantissa.val[1], z_hi});

  // 2^1025 > max normal double; 2^-1076 < min subnormal double.
  int msb = static_cast<int>(z_hi >> 63);
  int z_exp = z.exponent + 126 + msb;
  if (LIBC_UNLIKELY(z_exp >= 10)) {
    uint64_t int_z = (z_exp > 10) ? 2048 : (z_hi >> (52 + msb));
    if (!z.sign.is_neg() && int_z >= 1025)
      return fputil::set_overflow<double>(out_sign);
    if (z.sign.is_neg() && int_z >= 1076)
      return fputil::set_underflow<double>(out_sign);
  }

  // For 0 < |z| < 2^-54, |x|^y is strictly in (1 - 2^-54, 1 + 2^-53) \ {1}.
  DFloat128 r;
  if (LIBC_UNLIKELY(z_exp <= -55)) {
    r.sign = out_sign;
    if (z.sign.is_neg()) {
      r.exponent = -128;
      r.mantissa = UInt<128>({~0ULL, ~0ULL});
    } else {
      r.exponent = -127;
      r.mantissa = UInt<128>({1ULL, 1ULL << 63});
    }
    return static_cast<double>(r);
  }

  // Compute r ~ (-1)^is_neg * 2^z in 128-bit precision:
  r = double_eval::exp2_df128(z, z_lo);
  r.sign = out_sign;

  int unbiased_exp = r.exponent + 127;
  if (LIBC_UNLIKELY(unbiased_exp >= 1024))
    return fputil::set_overflow<double>(out_sign);

  // Check if r is close to a 54-bit rounding boundary (either an exact 53-bit
  // double or an exact halfway midpoint):
  // For normal outputs (unbiased_exp >= -1022), the leading 54 bits occupy
  // bits [127:74] of r.mantissa, and a 54-bit boundary has bits [73:0] == 0.
  // Extract frac_hi = r.mantissa[73:10] (1 unit = 2^10 in r.mantissa).
  // The 128-bit evaluation error in r.mantissa is bounded by:
  //   32 * |y| + 2^13 < 2^(exp_y + 6) + 2^13
  //                   <= (8 + 2^max(exp_y - 4, 0)) * 2^10 = eps10 * 2^10.
  // Checking (frac_hi + eps10) < 2 * eps10 tests both sides of the boundary
  // via unsigned wraparound.
  bool is_boundary_candidate = true;
  if (LIBC_LIKELY(unbiased_exp >= -1022)) {
    uint64_t frac_hi = (r.mantissa.val[1] << 54) | (r.mantissa.val[0] >> 10);
    int shift_e = (exp_y > 4) ? (exp_y - 4) : 0;
    uint64_t eps10 = 8ULL + (1ULL << shift_e);
    is_boundary_candidate = (frac_hi + eps10) < (eps10 << 1);
  }

  // Resolve boundary candidates via exact boundary detection or 256-bit path:
  if (LIBC_UNLIKELY(is_boundary_candidate)) {
    uint64_t exact_m = 0;
    int exact_exp = 0;
    if (is_exact_rounding_boundary(x_e, x_mant, y, exact_m, exact_exp)) {
      int l = 64 - cpp::countl_zero(exact_m);
      r.exponent = exact_exp + l - 128;
      r.mantissa = UInt<128>({0, exact_m << (64 - l)});
    } else {
      r = pow_accurate_256(ybits.sign(), exp_y, mant_y, is_neg, x_e, x_mant);
    }
  }

  // Final overflow check and rounding to double:
  if (LIBC_UNLIKELY(r.exponent + 127 >= 1024))
    return fputil::set_overflow<double>(out_sign);
  double res = static_cast<double>(r);
  if (LIBC_UNLIKELY(FPBits(res).is_inf()))
    return fputil::set_overflow<double>(out_sign);
  return res;
}

// Cold path for scaling and rounding:
//   2^hi * (r_hi + r_lo) ~ (-1)^is_neg * |x|^y
// when the result may be subnormal (hi <= -1022). Falls back to 128-bit
// evaluation pow_accurate if Ziv's denormal rounding test fails.
//
// Input expectations:
//   - y: finite normal double with Y_LOWER_BOUND < |y| < Y_UPPER_BOUND.
//   - e_x, x_mant: normalized |x| = 2^e_x * (1 + x_mant * 2^-52), with exact
//     integer e_x in [-1074, 1023] and x_mant < 2^52.
//   - hi: integer exponent in [-1076, -1022].
//   - r_hi, lo_u: high part and upper-bounded low part (r_lo + err_r) of
//     (-1)^is_neg * 2^(idx_y / 2^7) * exp(u), with |r_hi| in [0.5, 2).
//   - err_r: Ziv error bound on r_hi + r_lo.
//   - is_neg: output sign (true iff r_hi < 0).
LIBC_COLD LIBC_INLINE double pow_denorm(double y, double e_x, uint64_t x_mant,
                                        int hi, double r_hi, double lo_u,
                                        double err_r, bool is_neg) {
  // Exact subnormal power of 2 when |x| = 2^e_x:
  if (auto exact = try_exact_subnormal_pow2(y, e_x, x_mant, is_neg);
      LIBC_UNLIKELY(exact.has_value()))
    return exact.value();

  // Denormal Ziv rounding test:
  double lo_mid = lo_u - err_r;
  if (auto r_denorm = ziv_test_denorm(hi, r_hi, lo_mid, err_r, is_neg);
      LIBC_LIKELY(r_denorm.has_value())) {
    double res = r_denorm.value();

    // Result rounded up to normal range (>= 2^-1022); no underflow.
    if (LIBC_UNLIKELY(FPBits(res).is_normal()))
      return res;

    // Exact subnormal results (x_mant != 0, 0 < y <= 35, exact_exp >= -1074)
    // should not raise underflow or set ERANGE.
    if (LIBC_UNLIKELY(x_mant != 0 && y > 0.0 && y <= 35.0)) {
      int e_x_int = static_cast<int>(e_x);
      uint64_t exact_m = 0;
      int exact_exp = 0;
      bool is_boundary =
          is_exact_rounding_boundary(e_x_int, x_mant, y, exact_m, exact_exp);
      if (is_boundary && exact_exp >= -1074)
        return res;
    }

    // Inexact denormal or zero result: signal underflow and ERANGE.
    fputil::set_errno_if_required(ERANGE);
    fputil::raise_underflow_except_if_required<double>();
    return res;
  }

  int e_x_int = static_cast<int>(e_x);
  return pow_accurate(y, is_neg, e_x_int, x_mant);
}

} // namespace pow_internal
} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_POW_ACCURATE_128_H


namespace LIBC_NAMESPACE_DECL {
namespace math {

namespace pow_internal {
namespace cr {

// Overview of the fast pass of pow(x, y) = x^y.
//
// Let x = 2^(e_x) * m_x > 0. Then:
//   x^y = exp(y * log(x))
//       = exp(y * (e_x * log(2) + log(m_x)))
//       = 2^hi * 2^(idx_y * 2^-7) * exp(u),
// where k = round(2^7 * y * log(x) * log2(e)) = (hi << 7) + idx_y, hi is in
// [-1075, 1024], and |u| <= 2^-8 * log(2).
//
// Range reduction for log(m_x):
//   dx = RD[idx_x] * m_x - 1   (exact, -2^-8 <= dx < 2^-7)
//   log(x) = e_x_log * log(2) - log(RD[idx_x]) + log(1 + dx),
// where e_x_log = e_x + (idx_x == 127 ? 1 : 0) and LOG_R_DD[127] = {0.0, 0.0}.
// Since |dx| <= 2^-7, evaluating dx - 0.5 * dx^2 in DoubleDouble and
// approximating higher terms with dx^3 * P(dx) gives absolute error < 2^-73
// on log(x), bounding the mantissa error of x^y by ~2^-64 for > 99.9% Ziv
// pass rate.

// Polynomial approximation for:
//   dx^2 * P(dx) ~ (log(1 + dx) - dx + 0.5 * dx^2) / dx  on [-2^-8, 2^-7]
// Generated by Sollya with:
// > f = (log(1 + x) - x + 0.5 * x^2) / x;
// > P = fpminimax(f, [|2, 3, 4, 5, 6, 7, 8|], [|D...|], [-2^-8, 2^-7],
//                 absolute);
// > dirtyinfnorm(x * (f - P), [-2^-8, 2^-7]);
//   0x1.df95...p-84 < 2^-83.
// > dirtyinfnorm(f - P, [-2^-8, 2^-7]);
//   0x1.b07c...p-75 < 2^-74.
LIBC_INLINE_VAR constexpr double POW_LOG_COEFFS[7] = {
    0x1.5555555555555p-2,  -0x1.fffffffffff7cp-3, 0x1.99999999b18c5p-3,
    -0x1.5555556e647acp-3, 0x1.249242130b1b5p-3,  -0x1.ffded43e2f82ep-4,
    0x1.b9f859bcba2b3p-4,
};

// Error bound constants for Ziv's test: err_r = |y| * POW_ERR_M + POW_ERR_C.
LIBC_INLINE_VAR constexpr double POW_ERR_M =
    TargetCpuHasFma<double>::VALUE ? 0x1.0p-72 : 0x1.cp-72;
LIBC_INLINE_VAR constexpr double POW_ERR_C =
    TargetCpuHasFma<double>::VALUE ? 0x1.4p-64 : 0x1.0p-63;

// -2^-7 * log(2) for the reduction of y * log(|x|): full double-double with
// FMA, and split so kd * POW_MLOG_2_HI is exact without FMA.
LIBC_INLINE_VAR constexpr double POW_MLOG_2_HI =
    TargetCpuHasFma<double>::VALUE
        ? -double_eval::LOG_2_DD.hi * exp_fast_internal::EXP_SCALE_INV
        : exp_fast_internal::MLOG_2_EXP2_HI;
LIBC_INLINE_VAR constexpr double POW_MLOG_2_LO =
    TargetCpuHasFma<double>::VALUE
        ? -double_eval::LOG_2_DD.lo * exp_fast_internal::EXP_SCALE_INV
        : exp_fast_internal::MLOG_2_EXP2_MID;

// Floating-point constants for the fast pass, ordered by use and read through
// details::load_constants_from() so targets like AArch64 load them pairwise
// with ldp from a single base register.
struct alignas(64) PowCrConsts {
  double mant_mask;
  double one;
  double log_coeffs[7];
  double log_2_hi;
  double log_2_lo;
  double log2_e_scale;
  double round_bias;
  double round_shift;
  double err_m;
  double err_c;
  double mlog_2_hi;
  double mlog_2_lo;
  double exp_coeffs[4];
};

LIBC_INLINE_VAR constexpr PowCrConsts POW_CR_CONSTS = {
    0x0.fffffffffffffp-1022, // bit pattern of FPBits::FRACTION_MASK
    1.0,
    {POW_LOG_COEFFS[0], POW_LOG_COEFFS[1], POW_LOG_COEFFS[2], POW_LOG_COEFFS[3],
     POW_LOG_COEFFS[4], POW_LOG_COEFFS[5], POW_LOG_COEFFS[6]},
    common_constants_internal::LOG_2_HI,
    common_constants_internal::LOG_2_LO,
    exp_fast_internal::EXP_SCALE * double_eval::LOG2_E_DD.hi,
    double_eval::ROUND_BIAS,
    double_eval::ROUND_SHIFT,
    POW_ERR_M,
    POW_ERR_C,
    POW_MLOG_2_HI,
    POW_MLOG_2_LO,
    {exp_fast_internal::EXP_P_COEFFS[0], exp_fast_internal::EXP_P_COEFFS[1],
     exp_fast_internal::EXP_P_COEFFS[2], exp_fast_internal::EXP_P_COEFFS[3]},
};

// Fast checks for special inputs:
//   x = 0, +-1, 2^k, 10, +-inf
//   y = 0, 1, 2, 0.5
LIBC_ALWAYS_INLINE cpp::optional<double> check_special_inputs(double x,
                                                              double y) {
  FPBits xbits(x), ybits(y);

  bool x_sign = xbits.sign() == Sign::NEG;
  bool y_sign = ybits.sign() == Sign::NEG;

  FPBits x_abs = xbits.abs();
  FPBits y_abs = ybits.abs();

  uint64_t x_u = xbits.uintval();
  uint64_t y_a = y_abs.uintval();

  // If x or y is signaling NaN. Test for any NaN first so common special
  // inputs only pay for the cheaper check.
  if (LIBC_UNLIKELY(x_abs.is_nan() || y_abs.is_nan())) {
    if (x_abs.is_signaling_nan() || y_abs.is_signaling_nan()) {
      fputil::raise_except_if_required(FE_INVALID);
      return FPBits::quiet_nan().get_val();
    }
  }

  if (x == 1.0 || y == 0.0)
    return 1.0;

  if (x == 0.0) {
    if (y_abs.is_nan())
      return y;
    if (y_abs.is_inf())
      return y_sign ? FPBits::inf().get_val() : 0.0;
    // Only -0 needs to know whether y is an odd integer.
    bool out_is_neg = false;
    if (LIBC_UNLIKELY(x_sign))
      out_is_neg = fputil::is_odd_integer(y);
    if (y_sign) {
      // pow(0, negative number) = inf
      fputil::set_errno_if_required(ERANGE);
      fputil::raise_except_if_required(FE_DIVBYZERO);
      return FPBits::inf(out_is_neg ? Sign::NEG : Sign::POS).get_val();
    }
    // pow(0, positive number) = 0
    return out_is_neg ? -0.0 : 0.0;
  }

  // Exact results for x = 10 or positive normal x = 2^e_x with small integer y
  // (|y| < 2^20 so y and e_x * y fit in an int).
  if ((x_u << 14) == 0 && y_a < 0x4130'0000'0000'0000ULL) {
    uint32_t x_exp = static_cast<uint32_t>(x_u >> FPBits::FRACTION_LEN);
    bool is_pos_pow2 = ((x_u << 12) == 0) && ((x_exp - 1U) < 2046U);
    if (is_pos_pow2) {
      // Test with integer operations first: converting a non-integer y to int
      // would raise FE_INEXACT.
      if (fputil::is_integer(y)) {
        int n = static_cast<int>(y);
        int e_out = (static_cast<int>(x_exp) - FPBits::EXP_BIAS) * n;
        if (e_out >= -1022 && e_out <= 1023)
          return FPBits(static_cast<uint64_t>(e_out + FPBits::EXP_BIAS)
                        << FPBits::FRACTION_LEN)
              .get_val();
        if (e_out >= -1074 && e_out < -1022)
          return FPBits(uint64_t(1) << (e_out + 1074)).get_val();
      }
    } else if (x == 10.0 && fputil::is_integer(y)) {
      int n = static_cast<int>(y);
      // 10^1, ..., 10^22 are exactly representable.
      if (static_cast<unsigned>(n - 1) < 22U)
        return double_eval::EXP10_EXACT[n - 1];
    }
  }

  if (y == 1.0)
    return x;

  if (y == 2.0) {
    uint64_t x_a = x_abs.uintval();
    // 2^-511 <= |x| < 2^512 (never overflows or underflows) or +-Inf / qNaN:
    if (LIBC_LIKELY((x_a - 0x2000'0000'0000'0000ULL) <
                        (0x5ff0'0000'0000'0000ULL - 0x2000'0000'0000'0000ULL) ||
                    x_a >= FPBits::inf().uintval()))
      return x * x;
    if (x_a >= 0x5ff0'0000'0000'0000ULL)
      return fputil::set_overflow<double>();
    // |x| < 2^-538 => x^2 < 2^-1076 strictly underflows:
    if (x_a < 0x1e50'0000'0000'0000ULL)
      return fputil::set_underflow<double>();
    // 2^-538 <= |x| < 2^-511: exact 106-bit product in DyadicFloat<128>
    // resolves exact vs inexact subnormals, ERANGE, and underflow boundary.
    fputil::DyadicFloat<128> xd(x);
    return static_cast<double>(fputil::quick_mul(xd, xd));
  }

  if (y == 0.5 && !x_sign)
    return fputil::sqrt<double>(x);

  // TODO: Add special case y = -0.5 when rsqrt is available.

  if (x == 2.0)
    return math::exp2(y);

  if (x == 10.0)
    return math::exp10(y);

  // For x = 2^(+- 2^n):
  //   x^y = 2^(+- 2^n * y).
  if (!x_sign && x_abs.is_normal() && xbits.get_mantissa() == 0 &&
      y_a > Y_LOWER_BOUND && y_a < Y_UPPER_BOUND) {
    int e_x = xbits.get_exponent();
    uint32_t abs_e = static_cast<uint32_t>(e_x > 0 ? e_x : -e_x);
    if (cpp::has_single_bit(abs_e)) {
      double ey = static_cast<double>(e_x) * y;
      if (ey >= 1024.0)
        return fputil::set_overflow<double>();
      if (ey < -1075.0)
        return fputil::set_underflow<double>();
      if (ey >= -1022.0)
        return math::exp2(ey);
    }
  }

  return cpp::nullopt;
}

// Compute log(|x|) = e_x_log * log(2) - log(RD[idx_x]) + log(1 + dx) in
// DoubleDouble precision, renormalized so |log_x.lo| <= 1.5 * ulp(log_x.hi)
// and |log(|x|) - (log_x.hi + log_x.lo)| < 2^-73.
//
// Input expectations:
//   - x, x_u: positive normal double and its bit representation.
//   - idx_x: 7 leading fractional bits of x as the index for range reduction.
//   - e_x_log: adjusted exponent value of x,
//     e_x_log = e_x + (idx_x == 127 ? 1 : 0) in [-1074, 1024]
LIBC_ALWAYS_INLINE DoubleDouble log_eval(const PowCrConsts &c, double e_x_log,
                                         double x, uint64_t x_u,
                                         unsigned idx_x) {
  // Range reduction dx = RD[idx_x] * m_x - 1 and leading terms dx - 0.5 * dx^2:
  double dx = compute_dx(x, x_u, idx_x, c.mant_mask, c.one);
  DoubleDouble s = compute_dx_mhalf_dx2(dx);

  // Higher-order polynomial dx^3 * P(dx):
  double dx2 = dx * dx;
  double dx3 = dx2 * dx;
  double p = fputil::estrin_polyeval(dx, c.log_coeffs);

  // hi = e_x_log * LOG_2_HI + LOG_R_DD[idx_x].hi is exact for all
  // -1074 <= e_x_log <= 1024, and |hi| >= |s.hi| whenever hi != 0.
  DoubleDouble log_r = common_constants_internal::LOG_R_DD[idx_x];
  double hi = fputil::multiply_add(e_x_log, c.log_2_hi, log_r.hi);
  double lo = fputil::multiply_add(e_x_log, c.log_2_lo, log_r.lo);

  // Combine hi + s.hi + (dx^3 * P(dx) + lo) + s.lo and renormalize so
  // |log_x.lo| <= 1.5 * ulp(log_x.hi) for Ziv's error bound:
  double poly_lo = fputil::multiply_add(dx3, p, lo);
  DoubleDouble log_x_hi = fputil::exact_add(hi, s.hi);
  DoubleDouble log_x = fputil::exact_add(log_x_hi.hi, poly_lo);
  double log_lo_extra = log_x_hi.lo + s.lo;
  log_x.lo += log_lo_extra;
  return log_x;
}

// Handle overflow, underflow, denormal outputs, and Ziv fallbacks.
//
// Input expectations:
//   - z_hi: round(y * log_x.hi).
//   - y: finite normal double with Y_LOWER_BOUND < |y| < Y_UPPER_BOUND.
//   - r_hi, lo_u, err_r: from exp2_mant_eval (r_hi signed by is_neg).
//   - x_u, e_x_int: normalized |x| = 2^e_x_int * (1 + x_mant * 2^-52), where
//     x_mant = x_u & FRACTION_MASK and e_x_int in [-1074, 1023].
LIBC_COLD LIBC_NOINLINE LIBC_INLINE double
pow_cr_fallback(double z_hi, double y, double r_hi, double lo_u, double err_r,
                uint64_t x_u, int e_x_int, int hi, bool ziv_ok, bool is_neg) {
  uint64_t x_mant = x_u & FPBits::FRACTION_MASK;
  uint32_t hi_offset = static_cast<uint32_t>(hi + 1021);

  // Out-of-normal-range exponent (hi < -1021 or hi > 1023):
  if (LIBC_UNLIKELY(hi_offset >= 2045U)) {
    // Check z_hi before hi, since hi can saturate or wrap when k_biased leaves
    // the ROUND_BIAS binade.
    constexpr double OVERFLOW_LOG = 1025.0 * double_eval::LOG_2_DD.hi;
    constexpr double UNDERFLOW_LOG = -1076.0 * double_eval::LOG_2_DD.hi;
    Sign out_sign = is_neg ? Sign::NEG : Sign::POS;

    if (z_hi >= OVERFLOW_LOG)
      return fputil::set_overflow<double>(out_sign);
    if (z_hi < UNDERFLOW_LOG)
      return fputil::set_underflow<double>(out_sign);

    // Overflow boundary (hi >= 1024): finite only when hi == 1024 and
    // |upper| < 1.0 (unbiased exponent -1).
    if (hi >= 1024) {
      if (ziv_ok) {
        double upper = r_hi + lo_u;
        double upper_abs = FPBits(upper).abs().get_val();
        if (hi > 1024 || upper_abs >= 1.0)
          return fputil::set_overflow<double>(out_sign);
        return fputil::scale_exp2(upper, hi);
      }
      return pow_accurate(y, is_neg, e_x_int, x_mant);
    }

    // Subnormal / underflow range (-1076 <= hi <= -1022):
    double e_x = static_cast<double>(e_x_int);
    return pow_denorm(y, e_x, x_mant, hi, r_hi, lo_u, err_r, is_neg);
  }

  // Normal-range Ziv failure: fall back to 128/256-bit evaluation.
  return pow_accurate(y, is_neg, e_x_int, x_mant);
}

// Evaluate (-1)^is_neg * exp(y * log(|x|)) with Ziv's rounding test and
// accurate fallback.
//
// Input expectations:
//   - log_x: from log_eval (|log_x.lo| <= 1.5 * ulp(log_x.hi), err < 2^-73).
//   - y: finite normal double with Y_LOWER_BOUND < |y| < Y_UPPER_BOUND.
//   - x_u: bit representation of positive normal x when !IS_NEG_POSSIBLE
//     (e_x_int and is_neg unused); otherwise low 52 bits = x_mant with
//     e_x_int in [-1074, 1023] and output sign is_neg.
template <bool IS_NEG_POSSIBLE = false>
LIBC_ALWAYS_INLINE double
exp2_pow_eval(const PowCrConsts &c, const DoubleDouble &log_x, double y,
              uint64_t x_u, [[maybe_unused]] int e_x_int = 0,
              [[maybe_unused]] bool is_neg = false) {
  using namespace double_eval;

  // Range reduction:
  //   y * log(|x|) = k * (2^-7 * log(2)) + u,  k = (hi << 7) + idx_y.
  double y_log2_e_scale = y * c.log2_e_scale;
  DoubleDouble z = fputil::mul_dd(y, log_x.hi);
  double k_biased =
      fputil::multiply_add(y_log2_e_scale, log_x.hi, c.round_bias);

  // Extract k, integer exponent hi, and table index idx_y:
  uint64_t k_bits = cpp::bit_cast<uint64_t>(k_biased);
  uint32_t k_u32 = static_cast<uint32_t>(k_bits >> 32);
  int hi = static_cast<int32_t>(k_u32 - ROUND_SHIFT_HI) >>
           exp_fast_internal::EXP_N_BITS;
  unsigned idx_y = k_u32 & static_cast<unsigned>(exp_fast_internal::EXP_MASK);

  double kd = fputil::fp_and(k_biased, ROUND_MASK) - c.round_shift;

  DoubleDouble exp2_mid = EXP2_MID[idx_y];
  if constexpr (IS_NEG_POSSIBLE) {
    if (LIBC_UNLIKELY(is_neg))
      exp2_mid = {-exp2_mid.lo, -exp2_mid.hi};
  }

  double y_abs = FPBits(y).abs().get_val();
  double err_r = fputil::multiply_add(y_abs, c.err_m, c.err_c);

  // Compute reduced argument u and evaluate 2^(idx_y * 2^-7) * exp(u):
  Exp2MantResult m;
  if constexpr (TargetCpuHasFma<double>::VALUE) {
    double t1 = fputil::multiply_add(kd, c.mlog_2_hi, z.hi); // exact
    double d0 = fputil::multiply_add(kd, c.mlog_2_lo, z.lo);
    double d = fputil::multiply_add(y, log_x.lo, d0);
    m = exp2_mant_eval</*LARGE_U_LO=*/true>(exp2_mid, {d, t1}, err_r,
                                            c.exp_coeffs);
  } else {
    double t1 = fputil::multiply_add(kd, c.mlog_2_hi, z.hi); // exact
    double t2 = kd * c.mlog_2_lo;
    double u_hi = (t1 + SPLIT_30) - SPLIT_30; // exact, lsb = 2^-30
    double t1_lo = t1 - u_hi;                 // exact
    double z_lo = fputil::multiply_add(y, log_x.lo, z.lo);
    double t1_t2 = t1_lo + t2;
    double u_lo = t1_t2 + z_lo;
    m = exp2_mant_eval(exp2_mid, {u_lo, u_hi}, err_r, c.exp_coeffs);
  }

  // Ziv's rounding test: hi_offset < 2045U iff k_biased stayed in the
  // ROUND_BIAS binade with -1021 <= hi <= 1023 (so |kd| < 2^18 and
  // scale_exp2(upper, hi) cannot overflow or underflow).
  double upper = m.r_hi + m.lo_u;
  double lower = m.r_hi + m.lo_l;
  uint32_t hi_offset = static_cast<uint32_t>(hi + 1021);
  bool ziv_ok = (upper == lower);

  if (LIBC_LIKELY(ziv_ok && hi_offset < 2045U))
    return fputil::scale_exp2(upper, hi);

  // Out-of-range exponent or Ziv failure: tail-call the cold fallback.
  if constexpr (!IS_NEG_POSSIBLE) {
    int e_x_pos =
        static_cast<int>(x_u >> FPBits::FRACTION_LEN) - FPBits::EXP_BIAS;
    return pow_cr_fallback(z.hi, y, m.r_hi, m.lo_u, err_r, x_u, e_x_pos, hi,
                           ziv_ok, /*is_neg=*/false);
  } else {
    return pow_cr_fallback(z.hi, y, m.r_hi, m.lo_u, err_r, x_u, e_x_int, hi,
                           ziv_ok, is_neg);
  }
}

// Outline exceptional handling so pow stays a leaf function via tail call.
LIBC_COLD LIBC_NOINLINE LIBC_INLINE double pow_cr_exceptional(double x,
                                                              double y) {
  FPBits xbits(x), ybits(y);
  uint64_t x_u = xbits.uintval();
  uint64_t y_u = ybits.uintval();

  // Check special inputs (x in {0, +-1, 2^k, 10, +-inf} or
  // y in {0, 0.5, +-1, 2, +-inf}):
  if (((x_u << 14) == 0) || ((y_u << 12) == 0)) {
    if (auto r = check_special_inputs(x, y); LIBC_LIKELY(r.has_value()))
      return r.value();
  }

  // Handle remaining exceptional inputs (negative/subnormal x, small/large y):
  uint64_t y_a = ybits.abs().uintval();
  double e_x;
  uint64_t x_mant;
  bool is_neg = false;
  if ((static_cast<uint32_t>(x_u >> 52) - 1U) < 2046U &&
      (y_a - (Y_LOWER_BOUND + 1)) < (Y_UPPER_BOUND - (Y_LOWER_BOUND + 1))) {
    // Positive normal x and Y_LOWER_BOUND < |y| < Y_UPPER_BOUND: continue to
    // the main evaluation.
    e_x = static_cast<double>(xbits.get_exponent());
    x_mant = xbits.get_mantissa();
  } else {
    ExceptionalResult r = check_exceptional_cases(x, y);
    if (LIBC_LIKELY(r.state == 0))
      return r.val;
    e_x = r.val;
    x_mant = r.state & FPBits::FRACTION_MASK;
    is_neg = (r.state & EXCEPTIONAL_NEG_BIT) != 0;
  }

  // Normalize |x| into [1, 2) and continue to main evaluation:
  int e_x_int = static_cast<int>(e_x);
  x_u = x_mant | FPBits::one().uintval();
  double x_norm = FPBits(x_u).get_val();

  unsigned idx_x =
      static_cast<unsigned>(x_u >> (FPBits::FRACTION_LEN - 7)) & 0x7fU;
  double e_x_log = (idx_x == 127U) ? (e_x + 1.0) : e_x;

  const PowCrConsts &c = *details::load_constants_from(&POW_CR_CONSTS);
  DoubleDouble log_x = log_eval(c, e_x_log, x_norm, x_u, idx_x);
  return exp2_pow_eval</*IS_NEG_POSSIBLE=*/true>(c, log_x, y, x_u, e_x_int,
                                                 is_neg);
}

} // namespace cr
} // namespace pow_internal

namespace double_eval {

LIBC_ALWAYS_INLINE double pow(double x, double y) {
  using namespace pow_internal;

  uint64_t x_u = FPBits(x).uintval();
  uint64_t y_u = FPBits(y).uintval();
  uint32_t shifted = static_cast<uint32_t>(x_u >> (FPBits::FRACTION_LEN - 7));
  uint32_t x_exp = shifted >> 7;

  if (LIBC_UNLIKELY(
          is_exceptional_pow_input</*CHECK_SPECIAL=*/true>(x_u, x_exp, y_u)))
    return cr::pow_cr_exceptional(x, y);

  unsigned idx_x = shifted & 0x7fU;
  double e_x_log = static_cast<double>(static_cast<int>((shifted + 1U) >> 7) -
                                       FPBits::EXP_BIAS);
  const cr::PowCrConsts &c = *details::load_constants_from(&cr::POW_CR_CONSTS);
  DoubleDouble log_x = cr::log_eval(c, e_x_log, x, x_u, idx_x);
  return cr::exp2_pow_eval</*IS_NEG_POSSIBLE=*/false>(c, log_x, y, x_u);
}

} // namespace double_eval

} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_POW_DOUBLE_EVAL_H

#else
#error "Unsupported LIBC_MATH_POW_IMPL"
#endif // LIBC_MATH_IMPL_IS

namespace LIBC_NAMESPACE_DECL {
namespace math {

using LIBC_MATH_POW_IMPL::pow;

} // namespace math
} // namespace LIBC_NAMESPACE_DECL

#undef LIBC_MATH_POW_IMPL

#endif // LLVM_LIBC_SRC___SUPPORT_MATH_POW_H


namespace LIBC_NAMESPACE_DECL {
namespace shared {

using math::pow;

} // namespace shared
} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SHARED_MATH_POW_H
