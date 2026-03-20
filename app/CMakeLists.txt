set(kAppTargetName QtClientApp)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_executable(${kAppTargetName}
        MANUAL_FINALIZATION
        Main.cpp
    )
else()
    add_executable(${kAppTargetName}
        Main.cpp
    )
endif()

target_include_directories(${kAppTargetName}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(${kAppTargetName}
    PRIVATE
        qt_client_ui
        qt_client_resources
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Network
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${kAppTargetName})
endif()
