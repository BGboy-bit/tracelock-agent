add_library(dlp_file_monitor STATIC
    src/filemonitor.cpp
    include/filemonitor.h
)

target_include_directories(dlp_file_monitor
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_file_monitor
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Core
)
