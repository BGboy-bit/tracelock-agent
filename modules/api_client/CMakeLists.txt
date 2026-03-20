add_library(dlp_api_client STATIC
    src/apiclient.cpp
    include/apiclient.h
)

target_include_directories(dlp_api_client
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_api_client
    PUBLIC
        dlp_common
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Network
)
