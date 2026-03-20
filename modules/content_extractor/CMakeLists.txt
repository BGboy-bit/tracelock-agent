add_library(dlp_content_extractor STATIC
    src/contentextractor.cpp
    include/contentextractor.h
)

target_include_directories(dlp_content_extractor
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_content_extractor
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Core
)
