add_library(qt_client_content_extractor STATIC
    ContentExtractor.cpp
)

target_include_directories(qt_client_content_extractor
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_content_extractor
    PUBLIC
        qt_client_common
        Qt${QT_VERSION_MAJOR}::Core
)
