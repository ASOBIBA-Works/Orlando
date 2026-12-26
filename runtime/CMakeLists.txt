file(GLOB_RECURSE ORLANDO_RUNTIME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB_RECURSE ORLANDO_RUNTIME_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

if(ORLANDO_RUNTIME_SOURCES)
    add_library(orlando_runtime ${ORLANDO_RUNTIME_SOURCES} ${ORLANDO_RUNTIME_HEADERS})
    add_library(orlando::runtime ALIAS orlando_runtime)
    target_compile_features(orlando_runtime PUBLIC cxx_std_23)
    set_target_properties(orlando_runtime PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        DEFINE_SYMBOL ORLANDO_RUNTIME_EXPORTS
    )
    target_compile_definitions(orlando_runtime PUBLIC
        $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ORLANDO_DYNAMIC,ORLANDO_STATIC>
    )

    target_include_directories(orlando_runtime
        PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )

    target_precompile_headers(orlando_runtime PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src/precompiled.hpp"
    )
else()
    message(STATUS "[orlando] No .cpp source files found in runtime/src/. orlando_runtime target creation skipped.")
endif()
