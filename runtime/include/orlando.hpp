/**
 * @file
 * @brief orlando 공개 API 매크로와 시작 메시지 인터페이스를 선언합니다.
 */

#pragma once

#include "orlando/core.hpp"

namespace orlando
{
    [[nodiscard]] ORLANDO_API const char* DoSomething() noexcept;
}
