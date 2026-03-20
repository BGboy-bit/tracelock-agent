add_library(qt_client_file_monitor STATIC
    ${PROJECT_SOURCE_DIR}/include/file_monitor/FileMonitor.h
    FileMonitor.cpp
)

target_include_directories(qt_client_file_monitor
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_file_monitor
    PUBLIC
        qt_client_common
        Qt${QT_VERSION_MAJOR}::Core
)
