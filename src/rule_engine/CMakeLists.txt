add_library(qt_client_rule_engine STATIC
    RuleEngine.cpp
    RuleParser.cpp
)

target_include_directories(qt_client_rule_engine
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(qt_client_rule_engine
    PUBLIC
        qt_client_common
        Qt${QT_VERSION_MAJOR}::Core
)
