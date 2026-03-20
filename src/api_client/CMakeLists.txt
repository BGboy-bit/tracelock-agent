add_library(qt_client_api_client STATIC
    ${PROJECT_SOURCE_DIR}/include/api_client/ApiClient.h
    ApiClient.cpp
)

target_include_directories(qt_client_api_client
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_api_client
    PUBLIC
        qt_client_common
        qt_client_rule_engine
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Network
)
