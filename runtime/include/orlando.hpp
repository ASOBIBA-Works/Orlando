/**
 * @file
 * @brief orlando 공개 API 매크로와 시작 메시지 인터페이스를 선언합니다.
 */

#pragma once

#if defined(_WIN32) && defined(ORLANDO_DYNAMIC)
#    if defined(ORLANDO_RUNTIME_EXPORTS)
#        define ORLANDO_API __declspec(dllexport)
#    else
#        define ORLANDO_API __declspec(dllimport)
#    endif
#else
#    define ORLANDO_API
#endif

namespace orlando
{
    [[nodiscard]] ORLANDO_API const char* DoSomething() noexcept;
}
