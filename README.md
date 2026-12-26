# orlando

> **orlando - 2D 및 3D 게임을 위한 오픈 소스 및 크로스 플랫폼 C++ 게임 프레임워크**

![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.22%2B-064F8C?logo=cmake&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-0078D6?logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green.svg)

[![Build (Windows)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/build-windows.yml/badge.svg?branch=develop)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/build-windows.yml)
[![Build (Linux)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/build-linux.yml/badge.svg?branch=develop)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/build-linux.yml)
[![Build (macOS)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/build-macos.yml/badge.svg?branch=develop)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/build-macos.yml)
[![Check Format](https://github.com/ASOBIBA-Works/orlando/actions/workflows/check-format.yml/badge.svg?branch=develop)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/check-format.yml)
[![Check Tidy](https://github.com/ASOBIBA-Works/orlando/actions/workflows/check-tidy.yml/badge.svg?branch=develop)](https://github.com/ASOBIBA-Works/orlando/actions/workflows/check-tidy.yml)

---

## 개요

**orlando**는 2D 및 3D 게임 개발을 위해 설계된 오픈 소스 크로스 플랫폼 C++ 게임 프레임워크 및 에디터 프로젝트입니다.

### 진행 상황

| 구분 | 진행 상황 |
| :--- | :--- |
| **Runtime** | 진행 중 |
| **Editor** | 진행 중 |

### 프로젝트 구조

```text
orlando/
├── CMakeLists.txt    # 최상위 빌드 설정
├── cmake/            # 플랫폼·아키텍처·컴파일러 감지 및 의존성 모듈
├── runtime/          # 런타임 라이브러리 (orlando::runtime)
└── editor/           # 에디터 실행 파일 (orlando::editor)
```

### 지원 플랫폼

| 플랫폼 | 아키텍처 | 지원 상태 |
| :--- | :--- | :--- |
| **Windows** | `x64`, `ARM64` | 지원 |
| **Linux** | `x64`, `ARM64` | 지원 예정 |
| **macOS** | `x64`, `ARM64` | 지원 예정 |

## 시작하기

### 빌드 환경

시작하기에 앞서 **orlando**를 빌드하기 위해서는 다음과 같은 환경이 필요합니다.

| 항목 | 요구사항 |
| :--- | :--- |
| **CMake** | 3.22 이상 |
| **컴파일러** | C++23 지원 컴파일러 (GCC, Clang(AppleClang 포함), MSVC) |
| **아키텍처** | 64비트 (`x64`, `ARM64`) |

### 프로젝트 빌드

환경이 갖추어졌다면 [`CMakePresets.json`](CMakePresets.json)에 정의된 프리셋(`debug`, `debug-static`, `release`, `release-static`)을 사용하여 다음과 같이 구성 및 빌드할 수 있습니다.

```bash
# 구성 및 빌드 (Debug - Dynamic)
cmake --preset debug
cmake --build --preset debug

# 구성 및 빌드 (Debug - Static)
cmake --preset debug-static
cmake --build --preset debug-static

# 구성 및 빌드 (Release - Dynamic)
cmake --preset release
cmake --build --preset release

# 구성 및 빌드 (Release - Static)
cmake --preset release-static
cmake --build --preset release-static
```

각 프리셋은 `out/<프리셋>`에 빌드 파일을 생성합니다.

### 라이브러리 연결 및 사용

CMake에서 orlando를 하위 프로젝트로 추가한 경우, 사용하는 타깃에 `orlando::runtime`를 링크합니다.

```cmake
add_subdirectory(orlando)
target_link_libraries(my_app PRIVATE orlando::runtime)
```

사용 예시는 다음과 같습니다.

```cpp
#include <cstdio>

#include "orlando.hpp"

int main()
{
    std::puts(orlando::DoSomething());
}
```

## 의존성

**orlando**는 다음과 같은 라이브러리를 사용합니다.

| 라이브러리 | 사용 목적 |
| :--- | :--- |
| (없음) | (없음) |

## 레퍼런스

**orlando**는 다음과 같은 프로젝트에서 크고 작은 영감을 받았습니다.

| 프로젝트 | 참고 내용 |
| :--- | :--- |
| **[Abseil](https://github.com/abseil/abseil-cpp)** | 컴파일러·속성 감지 및 최적화 힌트 매크로 |
| **[bx](https://github.com/bkaradzic/bx)** | 크로스 플랫폼 감지, 설정, 유틸리티 매크로 구조 |
| **[EABase](https://github.com/electronicarts/EABase)** | 게임 라이브러리용 플랫폼·컴파일러 추상화 |
| **[ETL](https://github.com/ETLCPP/etl)** | 프로파일 기반 환경 설정 패턴 |

## 라이선스

**orlando**는 MIT 라이선스를 준수합니다 - 자세한 내용은 [LICENSE](LICENSE) 파일을 참고하세요.
