set(GTEST_SOURCE_DIR "${PROJECT_SOURCE_DIR}/third_party/googletest")

if(EXISTS "${GTEST_SOURCE_DIR}/CMakeLists.txt")
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory(
        "${GTEST_SOURCE_DIR}"
        "${CMAKE_BINARY_DIR}/third_party/googletest-build"
        EXCLUDE_FROM_ALL
    )
else()
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(QtClientTests
    TestMain.cpp
    StringUtilsTest.cpp
    JsonUtilsTest.cpp
    ContentExtractorTest.cpp
    RuleParserTest.cpp
    RuleEngineTest.cpp
    LogManagerTest.cpp
    DetectionServiceTest.cpp
    FileMonitorTest.cpp
    ApiClientTest.cpp
)

target_include_directories(QtClientTests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(QtClientTests
    PRIVATE
        GTest::gtest
        GTest::gtest_main
        qt_client_common
        qt_client_content_extractor
        qt_client_rule_engine
        qt_client_log_manager
        qt_client_api_client
        qt_client_detection_service
        qt_client_file_monitor
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Network
        Qt${QT_VERSION_MAJOR}::Test
)

include(GoogleTest)
gtest_discover_tests(QtClientTests DISCOVERY_MODE PRE_TEST)

if(ENABLE_COVERAGE)
    find_program(GCOVR_EXECUTABLE gcovr)

    if(GCOVR_EXECUTABLE)
        add_custom_target(coverage
            COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
            COMMAND ${GCOVR_EXECUTABLE}
                --root ${PROJECT_SOURCE_DIR}
                --filter ${PROJECT_SOURCE_DIR}/src
                --exclude ${PROJECT_SOURCE_DIR}/src/ui
                --exclude ${PROJECT_SOURCE_DIR}/app
                --exclude ${PROJECT_SOURCE_DIR}/tests
                --html-details ${CMAKE_BINARY_DIR}/coverage.html
                --xml-pretty ${CMAKE_BINARY_DIR}/coverage.xml
                --print-summary
                --fail-under-line 85
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            DEPENDS QtClientTests
            COMMENT "Running GoogleTest and checking line coverage >= 85%"
        )
    else()
        message(WARNING "gcovr not found, coverage target will not be generated.")
    endif()
endif()
