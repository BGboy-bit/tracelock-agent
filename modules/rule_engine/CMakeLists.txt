add_library(dlp_rule_engine STATIC
    src/ruleengine.cpp
    include/ruleengine.h
)

target_include_directories(dlp_rule_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_rule_engine
    PUBLIC
        dlp_common
        Qt${QT_VERSION_MAJOR}::Core
)
