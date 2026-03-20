add_library(dlp_log_manager STATIC
    src/logmanager.cpp
    include/logmanager.h
)

target_include_directories(dlp_log_manager
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_log_manager
    PUBLIC
        dlp_common
        Qt${QT_VERSION_MAJOR}::Core
)
