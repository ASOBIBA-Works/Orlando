/**
 * @file
 * @brief 엔진 전역에서 사용하는 기본 타입 별칭을 선언합니다.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>
#if defined(__has_include) && __has_include(<stdfloat>)
#    include <stdfloat>
#endif

namespace orlando
{
    /**
     * @brief 참과 거짓을 표현하는 불리언 타입입니다.
     */
    using Boolean = bool;

    /**
     * @brief 부호 있는 8비트 정수 타입입니다.
     */
    using Int8 = std::int8_t;

    /**
     * @brief 부호 있는 16비트 정수 타입입니다.
     */
    using Int16 = std::int16_t;

    /**
     * @brief 부호 있는 32비트 정수 타입입니다.
     */
    using Int32 = std::int32_t;

    /**
     * @brief 부호 있는 64비트 정수 타입입니다.
     */
    using Int64 = std::int64_t;

    /**
     * @brief 부호 없는 8비트 정수 타입입니다.
     */
    using UInt8 = std::uint8_t;

    /**
     * @brief 부호 없는 16비트 정수 타입입니다.
     */
    using UInt16 = std::uint16_t;

    /**
     * @brief 부호 없는 32비트 정수 타입입니다.
     */
    using UInt32 = std::uint32_t;

    /**
     * @brief 부호 없는 64비트 정수 타입입니다.
     */
    using UInt64 = std::uint64_t;

    /**
     * @brief 32비트 단정밀도 부동소수점 타입입니다.
     */
#if defined(__STDCPP_FLOAT32_T__) && (__STDCPP_FLOAT32_T__ == 1)
    using Float32 = std::float32_t;
#else
    using Float32 = float;
    static_assert(sizeof(Float32) == 4, "Float32는 4바이트여야 합니다.");
#endif

    /**
     * @brief 64비트 배정밀도 부동소수점 타입입니다.
     */
#if defined(__STDCPP_FLOAT64_T__) && (__STDCPP_FLOAT64_T__ == 1)
    using Float64 = std::float64_t;
#else
    using Float64 = double;
    static_assert(sizeof(Float64) == 8, "Float64는 8바이트여야 합니다.");
#endif

    /**
     * @brief 메모리 크기 및 컨테이너 인덱스를 나타내는 부호 없는 정수 타입입니다.
     */
    using Size = std::size_t;

    /**
     * @brief 두 포인터 사이의 차이를 나타내는 부호 있는 정수 타입입니다.
     */
    using PtrDiff = std::ptrdiff_t;

    /**
     * @brief 포인터 값을 저장할 수 있는 부호 있는 정수 타입입니다.
     */
    using IntPtr = std::intptr_t;

    /**
     * @brief 포인터 값을 저장할 수 있는 부호 없는 정수 타입입니다.
     */
    using UIntPtr = std::uintptr_t;

    /**
     * @brief 원시 메모리 단위를 표현하는 바이트 타입입니다.
     */
    using Byte = std::byte;

    /**
     * @brief 기본 문자 타입입니다.
     */
    using Char = char;

    /**
     * @brief UTF-8 코드 단위를 나타내는 문자 타입입니다.
     */
    using Char8 = char8_t;

    /**
     * @brief UTF-16 코드 단위를 나타내는 문자 타입입니다.
     */
    using Char16 = char16_t;

    /**
     * @brief UTF-32 코드 단위를 나타내는 문자 타입입니다.
     */
    using Char32 = char32_t;

    /**
     * @brief 플랫폼 기본 와이드 문자 타입입니다.
     */
    using WideChar = wchar_t;

    /**
     * @brief 값의 존재 여부를 함께 표현하는 타입입니다.
     * @tparam TValue 보관할 값의 타입입니다.
     */
    template <typename TValue>
    using Optional = std::optional<TValue>;

    /**
     * @brief 성공 값 또는 실패 원인을 함께 반환하는 결과 타입입니다.
     * @tparam TSuccess 성공 시 반환할 값의 타입입니다.
     * @tparam TFailure 실패 시 반환할 오류의 타입입니다.
     */
    template <typename TSuccess, typename TFailure>
    using Result = std::expected<TSuccess, TFailure>;

    /**
     * @brief 실패 결과 값을 감싸는 타입입니다.
     * @tparam TFailure 실패 원인의 타입입니다.
     */
    template <typename TFailure>
    using Failure = std::unexpected<TFailure>;
} // namespace orlando
