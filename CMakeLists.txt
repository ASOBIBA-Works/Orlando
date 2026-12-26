cmake_minimum_required(VERSION 3.22)

project(orlando VERSION 0.1.0 LANGUAGES CXX)

include(cmake/clangd.cmake)

set(ORLANDO_DEBUG FALSE)
set(ORLANDO_RELEASE FALSE)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(ORLANDO_DEBUG TRUE)
elseif(CMAKE_BUILD_TYPE)
    set(ORLANDO_RELEASE TRUE)
endif()

set(ORLANDO_STATIC FALSE)
set(ORLANDO_DYNAMIC FALSE)
if(BUILD_SHARED_LIBS)
    set(ORLANDO_DYNAMIC TRUE)
    add_compile_definitions(ORLANDO_DYNAMIC)
    message(STATUS "[orlando] Linkage: Dynamic (BUILD_SHARED_LIBS=ON)")
else()
    set(ORLANDO_STATIC TRUE)
    add_compile_definitions(ORLANDO_STATIC)
    message(STATUS "[orlando] Linkage: Static (BUILD_SHARED_LIBS=OFF)")
endif()

add_compile_definitions(
    $<$<CONFIG:Debug>:ORLANDO_DEBUG>
    $<$<NOT:$<CONFIG:Debug>>:ORLANDO_RELEASE>
)

if(CMAKE_BUILD_TYPE)
    message(STATUS "[orlando] Build Type: ${CMAKE_BUILD_TYPE}")
endif()

include(cmake/platform-detection.cmake)
include(cmake/architecture_detection.cmake)
include(cmake/compiler-detection.cmake)
include(cmake/dependencies.cmake)

option(ORLANDO_BUILD_RUNTIME "Build the orlando runtime library target" ON)
option(ORLANDO_BUILD_EDITOR "Build the orlando editor executable target" OFF)

if(ORLANDO_BUILD_EDITOR AND NOT ORLANDO_BUILD_RUNTIME)
    message(STATUS "[orlando] ORLANDO_BUILD_EDITOR requires runtime. Enabling ORLANDO_BUILD_RUNTIME.")
    set(ORLANDO_BUILD_RUNTIME ON)
endif()

if(ORLANDO_BUILD_RUNTIME)
    add_subdirectory(runtime)
endif()

if(ORLANDO_BUILD_EDITOR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/editor/CMakeLists.txt")
        add_subdirectory(editor)
    else()
        message(STATUS "[orlando] editor/CMakeLists.txt not found yet. Skipping editor target.")
    endif()
endif()
