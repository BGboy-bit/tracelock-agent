add_library(qt_client_log_manager STATIC
    LogManager.cpp
)

target_include_directories(qt_client_log_manager
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_log_manager
    PUBLIC
        qt_client_common
        Qt${QT_VERSION_MAJOR}::Core
)
