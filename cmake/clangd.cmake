include_guard(GLOBAL)

if(PROJECT_IS_TOP_LEVEL AND CMAKE_GENERATOR MATCHES "^(Ninja( Multi-Config)?|.*Makefiles.*|Watcom WMake)$")
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    set(_orlando_clangd_dir "${PROJECT_SOURCE_DIR}/out/clangd")
    cmake_path(IS_PREFIX _orlando_clangd_dir "${CMAKE_BINARY_DIR}" NORMALIZE _orlando_build_inside_link)
    set(_orlando_build_dir "${CMAKE_BINARY_DIR}")
    cmake_path(IS_PREFIX _orlando_build_dir "${_orlando_clangd_dir}" NORMALIZE _orlando_link_inside_build)
    if(_orlando_build_inside_link OR _orlando_link_inside_build)
        message(WARNING "[orlando] Skipping clangd setup because the build and link directories overlap.")
        return()
    endif()

    file(MAKE_DIRECTORY "${PROJECT_SOURCE_DIR}/out")
    file(LOCK "${PROJECT_SOURCE_DIR}/out/clangd.lock" TIMEOUT 10 RESULT_VARIABLE _orlando_lock_result)
    if(NOT _orlando_lock_result STREQUAL "0")
        message(WARNING "[orlando] Could not lock the clangd path: ${_orlando_lock_result}")
        return()
    endif()
    if(CMAKE_HOST_WIN32)
        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E env
                "ORLANDO_CLANGD_DIR=${_orlando_clangd_dir}"
                "ORLANDO_BUILD_DIR=${CMAKE_BINARY_DIR}"
                powershell.exe -NoProfile -NonInteractive -Command [=[
                    $ErrorActionPreference = 'Stop'
                    $path = $env:ORLANDO_CLANGD_DIR
                    $target = [IO.Path]::GetFullPath($env:ORLANDO_BUILD_DIR)
                    $link = Get-Item -Force -LiteralPath $path -ErrorAction SilentlyContinue
                    if ($link) {
                        if ($link.LinkType -ne 'Junction') {
                            throw "Existing path is not a junction: $path"
                        }
                        if ($link.Target -contains $target) {
                            exit 0
                        }
                        [IO.Directory]::Delete($link.FullName)
                    }
                    New-Item -ItemType Junction -Path $path -Target $target | Out-Null
                ]=]
            RESULT_VARIABLE _orlando_link_result)
    elseif(IS_SYMLINK "${_orlando_clangd_dir}" OR NOT EXISTS "${_orlando_clangd_dir}")
        file(CREATE_LINK "${CMAKE_BINARY_DIR}" "${_orlando_clangd_dir}" SYMBOLIC
            RESULT _orlando_link_result)
    else()
        set(_orlando_link_result "Existing path is not a symbolic link")
    endif()
    file(LOCK "${PROJECT_SOURCE_DIR}/out/clangd.lock" RELEASE)

    if(NOT _orlando_link_result STREQUAL "0")
        message(WARNING "[orlando] Could not update ${_orlando_clangd_dir}: ${_orlando_link_result}")
    endif()
endif()
