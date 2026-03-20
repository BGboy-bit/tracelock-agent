add_library(dlp_common INTERFACE)

target_include_directories(dlp_common
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_common
    INTERFACE
        Qt${QT_VERSION_MAJOR}::Core
)
