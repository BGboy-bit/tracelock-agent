if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_resources(QT_CLIENT_RESOURCE_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/QtClient.qrc
    )
else()
    qt5_add_resources(QT_CLIENT_RESOURCE_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/QtClient.qrc
    )
endif()

add_library(qt_client_resources STATIC
    ${QT_CLIENT_RESOURCE_SOURCES}
)

target_link_libraries(qt_client_resources
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Core
)
