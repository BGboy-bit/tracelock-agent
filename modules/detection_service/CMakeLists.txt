add_library(dlp_detection_service STATIC
    src/detectionservice.cpp
    include/detectionservice.h
)

target_include_directories(dlp_detection_service
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_detection_service
    PUBLIC
        dlp_api_client
        dlp_content_extractor
        dlp_file_monitor
        dlp_log_manager
        dlp_rule_engine
        Qt${QT_VERSION_MAJOR}::Core
)
