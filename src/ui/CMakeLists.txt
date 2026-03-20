add_library(qt_client_ui STATIC
    ${PROJECT_SOURCE_DIR}/include/ui/MainWindowWidget.h
    MainWindowWidget.cpp
)

target_include_directories(qt_client_ui
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_ui
    PUBLIC
        qt_client_common
        qt_client_rule_engine
        qt_client_log_manager
        qt_client_api_client
        qt_client_detection_service
        qt_client_file_monitor
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Network
)
