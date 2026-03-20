cmake_minimum_required(VERSION 3.21)

if(WIN32)
    option(
        USE_QT_TOOLS_TOOLCHAIN
        "Prefer the MinGW toolchain under D:/Qt/Tools when configuring this project."
        ON
    )
    set(
        QT_TOOLS_ROOT
        "D:/Qt/Tools"
        CACHE PATH
        "Root path to Qt Tools (contains mingw, CMake and Ninja)."
    )
    set(
        QT_ROOT
        "D:/Qt"
        CACHE PATH
        "Root path to Qt SDK installations."
    )

    if(USE_QT_TOOLS_TOOLCHAIN AND EXISTS "${QT_TOOLS_ROOT}")
        file(GLOB _qt_tools_mingw_bins LIST_DIRECTORIES TRUE "${QT_TOOLS_ROOT}/mingw*/bin")
        list(SORT _qt_tools_mingw_bins COMPARE NATURAL ORDER DESCENDING)

        if(_qt_tools_mingw_bins)
            list(GET _qt_tools_mingw_bins 0 _qt_tools_mingw_bin)

            if(NOT CMAKE_C_COMPILER AND EXISTS "${_qt_tools_mingw_bin}/gcc.exe")
                set(CMAKE_C_COMPILER "${_qt_tools_mingw_bin}/gcc.exe" CACHE FILEPATH "C compiler" FORCE)
            endif()
            if(NOT CMAKE_CXX_COMPILER AND EXISTS "${_qt_tools_mingw_bin}/g++.exe")
                set(CMAKE_CXX_COMPILER "${_qt_tools_mingw_bin}/g++.exe" CACHE FILEPATH "C++ compiler" FORCE)
            endif()

            if(NOT CMAKE_MAKE_PROGRAM)
                if(CMAKE_GENERATOR MATCHES "Ninja")
                    if(EXISTS "${QT_TOOLS_ROOT}/Ninja/ninja.exe")
                        set(CMAKE_MAKE_PROGRAM "${QT_TOOLS_ROOT}/Ninja/ninja.exe" CACHE FILEPATH "Build tool" FORCE)
                    endif()
                elseif(CMAKE_GENERATOR MATCHES "MinGW Makefiles|MSYS Makefiles")
                    if(EXISTS "${_qt_tools_mingw_bin}/mingw32-make.exe")
                        set(CMAKE_MAKE_PROGRAM "${_qt_tools_mingw_bin}/mingw32-make.exe" CACHE FILEPATH "Build tool" FORCE)
                    endif()
                else()
                    if(EXISTS "${QT_TOOLS_ROOT}/Ninja/ninja.exe")
                        set(CMAKE_MAKE_PROGRAM "${QT_TOOLS_ROOT}/Ninja/ninja.exe" CACHE FILEPATH "Build tool" FORCE)
                    elseif(EXISTS "${_qt_tools_mingw_bin}/mingw32-make.exe")
                        set(CMAKE_MAKE_PROGRAM "${_qt_tools_mingw_bin}/mingw32-make.exe" CACHE FILEPATH "Build tool" FORCE)
                    endif()
                endif()
            endif()

            list(PREPEND CMAKE_PROGRAM_PATH
                "${QT_TOOLS_ROOT}/CMake_64/bin"
                "${QT_TOOLS_ROOT}/Ninja"
                "${_qt_tools_mingw_bin}"
            )
            message(STATUS "Using Qt Tools MinGW toolchain from: ${_qt_tools_mingw_bin}")
        else()
            message(WARNING "No MinGW toolchain found under ${QT_TOOLS_ROOT}/mingw*/bin")
        endif()
    endif()

    if((NOT DEFINED CMAKE_PREFIX_PATH OR CMAKE_PREFIX_PATH STREQUAL "") AND EXISTS "${QT_ROOT}")
        file(GLOB _qt_mingw_cmake_dirs LIST_DIRECTORIES TRUE "${QT_ROOT}/6*/mingw_64/lib/cmake")
        list(SORT _qt_mingw_cmake_dirs COMPARE NATURAL ORDER DESCENDING)
        if(_qt_mingw_cmake_dirs)
            list(GET _qt_mingw_cmake_dirs 0 _qt_latest_cmake_prefix)
            list(PREPEND CMAKE_PREFIX_PATH "${_qt_latest_cmake_prefix}")
            message(STATUS "Detected Qt CMake prefix path: ${_qt_latest_cmake_prefix}")
        endif()
    endif()
endif()

project(QtClient VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC OFF)

option(BUILD_TESTING "Build GoogleTest based unit tests." ON)
option(ENABLE_COVERAGE "Enable line coverage instrumentation." OFF)

if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-O0 -g --coverage)
    add_link_options(--coverage)
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Network Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Network Test)

include(CTest)

add_subdirectory(res)
add_subdirectory(src/common)
add_subdirectory(src/content_extractor)
add_subdirectory(src/rule_engine)
add_subdirectory(src/log_manager)
add_subdirectory(src/api_client)
add_subdirectory(src/detection_service)
add_subdirectory(src/file_monitor)
add_subdirectory(src/ui)
add_subdirectory(app)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
