/**
 * @file
 * @brief 심볼 가시성, 인라인 제어, 디버그 중단점 등 플랫폼별 컴파일러 매크로를 선언합니다.
 */

#pragma once

#include "detection.hpp"

#if defined(ORLANDO_DYNAMIC)
#    if ORLANDO_PLATFORM_WINDOWS
#        if defined(ORLANDO_RUNTIME_EXPORTS)
#            define ORLANDO_API __declspec(dllexport)
#        else
#            define ORLANDO_API __declspec(dllimport)
#        endif
#    elif ORLANDO_COMPILER_GCC || ORLANDO_COMPILER_CLANG || ORLANDO_COMPILER_APPLE_CLANG
#        define ORLANDO_API __attribute__((visibility("default")))
#    else
#        define ORLANDO_API
#    endif
#else
#    define ORLANDO_API
#endif

#if ORLANDO_COMPILER_MSVC || ORLANDO_COMPILER_CLANG_CL
#    define ORLANDO_FORCE_INLINE __forceinline
#    define ORLANDO_NO_INLINE __declspec(noinline)
#elif ORLANDO_COMPILER_GCC || ORLANDO_COMPILER_CLANG || ORLANDO_COMPILER_APPLE_CLANG
#    define ORLANDO_FORCE_INLINE inline __attribute__((always_inline))
#    define ORLANDO_NO_INLINE __attribute__((noinline))
#else
#    define ORLANDO_FORCE_INLINE inline
#    define ORLANDO_NO_INLINE
#endif

#if ORLANDO_COMPILER_MSVC || ORLANDO_COMPILER_CLANG_CL
#    define ORLANDO_DEBUG_BREAK() __debugbreak()
#elif defined(__has_builtin) && __has_builtin(__builtin_debugtrap)
#    define ORLANDO_DEBUG_BREAK() __builtin_debugtrap()
#elif (ORLANDO_COMPILER_GCC || ORLANDO_COMPILER_CLANG || ORLANDO_COMPILER_APPLE_CLANG) && ORLANDO_ARCHITECTURE_X64
#    define ORLANDO_DEBUG_BREAK() __asm__ volatile("int $0x03")
#elif (ORLANDO_COMPILER_GCC || ORLANDO_COMPILER_CLANG || ORLANDO_COMPILER_APPLE_CLANG) && ORLANDO_ARCHITECTURE_ARM64
#    define ORLANDO_DEBUG_BREAK() __asm__ volatile("brk #0")
#else
#    define ORLANDO_DEBUG_BREAK() ((void)0)
#endif

#if ORLANDO_COMPILER_MSVC || ORLANDO_COMPILER_CLANG_CL
#    define ORLANDO_FUNCTION_SIGNATURE __FUNCSIG__
#elif ORLANDO_COMPILER_GCC || ORLANDO_COMPILER_CLANG || ORLANDO_COMPILER_APPLE_CLANG
#    define ORLANDO_FUNCTION_SIGNATURE __PRETTY_FUNCTION__
#else
#    define ORLANDO_FUNCTION_SIGNATURE __func__
#endif
