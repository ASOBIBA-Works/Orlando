/**
 * @file
 * @brief 대상 플랫폼, 아키텍처, 컴파일러를 판별하는 전처리 매크로를 선언합니다.
 */

#pragma once

#if !defined(ORLANDO_PLATFORM_WINDOWS) && !defined(ORLANDO_PLATFORM_LINUX) && !defined(ORLANDO_PLATFORM_MACOS)
#    if defined(_WIN32)
#        define ORLANDO_PLATFORM_WINDOWS 1
#    elif defined(__APPLE__) && defined(__MACH__)
#        include <TargetConditionals.h>
#        if defined(TARGET_OS_MAC) && TARGET_OS_MAC && !TARGET_OS_IPHONE && !TARGET_IPHONE_SIMULATOR
#            define ORLANDO_PLATFORM_MACOS 1
#        else
#            error "orlando는 Windows, Linux, macOS 데스크톱 플랫폼만 지원합니다."
#        endif
#    elif defined(__linux__)
#        define ORLANDO_PLATFORM_LINUX 1
#    else
#        error "orlando는 Windows, Linux, macOS 데스크톱 플랫폼만 지원합니다."
#    endif
#endif

#ifndef ORLANDO_PLATFORM_WINDOWS
#    define ORLANDO_PLATFORM_WINDOWS 0
#endif
#ifndef ORLANDO_PLATFORM_LINUX
#    define ORLANDO_PLATFORM_LINUX 0
#endif
#ifndef ORLANDO_PLATFORM_MACOS
#    define ORLANDO_PLATFORM_MACOS 0
#endif

#if (ORLANDO_PLATFORM_WINDOWS + ORLANDO_PLATFORM_LINUX + ORLANDO_PLATFORM_MACOS) != 1
#    error "ORLANDO_PLATFORM_* 매크로는 정확히 하나만 1로 정의되어야 합니다."
#endif

#if !defined(ORLANDO_ARCHITECTURE_X64) && !defined(ORLANDO_ARCHITECTURE_ARM64)
#    if defined(_M_X64) || defined(__x86_64__) || defined(__amd64__)
#        define ORLANDO_ARCHITECTURE_X64 1
#    elif defined(_M_ARM64) || defined(__aarch64__)
#        define ORLANDO_ARCHITECTURE_ARM64 1
#    else
#        error "orlando는 64비트 x64 및 ARM64 아키텍처만 지원합니다."
#    endif
#endif

#ifndef ORLANDO_ARCHITECTURE_X64
#    define ORLANDO_ARCHITECTURE_X64 0
#endif
#ifndef ORLANDO_ARCHITECTURE_ARM64
#    define ORLANDO_ARCHITECTURE_ARM64 0
#endif

#if (ORLANDO_ARCHITECTURE_X64 + ORLANDO_ARCHITECTURE_ARM64) != 1
#    error "ORLANDO_ARCHITECTURE_* 매크로는 정확히 하나만 1로 정의되어야 합니다."
#endif

#if !defined(ORLANDO_COMPILER_APPLE_CLANG) && !defined(ORLANDO_COMPILER_CLANG)
#    if !defined(ORLANDO_COMPILER_MSVC) && !defined(ORLANDO_COMPILER_GCC)
#        if defined(__clang__)
#            if defined(__apple_build_version__)
#                define ORLANDO_COMPILER_APPLE_CLANG 1
#            else
#                define ORLANDO_COMPILER_CLANG 1
#            endif
#        elif defined(_MSC_VER)
#            define ORLANDO_COMPILER_MSVC 1
#        elif defined(__GNUC__)
#            define ORLANDO_COMPILER_GCC 1
#        else
#            error "orlando는 MSVC, Clang, AppleClang, GCC 컴파일러만 지원합니다."
#        endif
#    endif
#endif

#ifndef ORLANDO_COMPILER_APPLE_CLANG
#    define ORLANDO_COMPILER_APPLE_CLANG 0
#endif
#ifndef ORLANDO_COMPILER_CLANG
#    define ORLANDO_COMPILER_CLANG 0
#endif
#ifndef ORLANDO_COMPILER_MSVC
#    define ORLANDO_COMPILER_MSVC 0
#endif
#ifndef ORLANDO_COMPILER_GCC
#    define ORLANDO_COMPILER_GCC 0
#endif
#ifndef ORLANDO_COMPILER_CLANG_CL
#    if ORLANDO_COMPILER_CLANG && defined(_MSC_VER)
#        define ORLANDO_COMPILER_CLANG_CL 1
#    else
#        define ORLANDO_COMPILER_CLANG_CL 0
#    endif
#endif

#if (ORLANDO_COMPILER_APPLE_CLANG + ORLANDO_COMPILER_CLANG + ORLANDO_COMPILER_MSVC + ORLANDO_COMPILER_GCC) != 1
#    error "ORLANDO_COMPILER_* 매크로(CLANG_CL 제외)는 정확히 하나만 1로 정의되어야 합니다."
#endif

static_assert(sizeof(void*) == 8, "orlando는 64비트 포인터 아키텍처만 지원합니다.");
