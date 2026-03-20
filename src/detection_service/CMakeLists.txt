add_library(qt_client_detection_service STATIC
    DetectionService.cpp
)

target_include_directories(qt_client_detection_service
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_detection_service
    PUBLIC
        qt_client_common
        qt_client_content_extractor
        qt_client_rule_engine
        Qt${QT_VERSION_MAJOR}::Core
)
