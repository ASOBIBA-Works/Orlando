file(GLOB_RECURSE ORLANDO_EDITOR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB_RECURSE ORLANDO_EDITOR_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

if(ORLANDO_EDITOR_SOURCES)
    add_executable(orlando_editor ${ORLANDO_EDITOR_SOURCES} ${ORLANDO_EDITOR_HEADERS})
    add_executable(orlando::editor ALIAS orlando_editor)
    target_compile_features(orlando_editor PRIVATE cxx_std_23)
    set_target_properties(orlando_editor PROPERTIES
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    target_link_libraries(orlando_editor PRIVATE orlando::runtime)

    if(WIN32 AND BUILD_SHARED_LIBS)
        add_custom_command(TARGET orlando_editor POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                $<TARGET_RUNTIME_DLLS:orlando_editor>
                $<TARGET_FILE_DIR:orlando_editor>
            COMMAND_EXPAND_LISTS
        )
    endif()
else()
    message(STATUS "[orlando] No .cpp source files found in editor/src/. orlando_editor target creation skipped.")
endif()
