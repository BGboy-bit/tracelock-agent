add_library(dlp_ui STATIC
    src/mainwindow.cpp
    include/mainwindow.h
    include/appstyle.h
)

target_include_directories(dlp_ui
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(dlp_ui
    PUBLIC
        dlp_detection_service
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Gui
        Qt${QT_VERSION_MAJOR}::Widgets
)
