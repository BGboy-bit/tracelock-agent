add_library(qt_client_common STATIC
    JsonUtils.cpp
    StringUtils.cpp
)

target_include_directories(qt_client_common
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_common
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Core
)
