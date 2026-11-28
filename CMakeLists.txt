cmake_minimum_required(VERSION 3.10)
project(lomiri-info-app VERSION 0.1.0 LANGUAGES CXX)

option(CLICK_MODE "Build as a click package" ON)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Qml Quick)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/systeminfo.cpp
    src/systeminfo.h
    src/osrelease.cpp
    src/osrelease.h
    qml.qrc
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Gui Qt5::Qml Qt5::Quick)

find_path(DEVICEINFO_INCLUDE_DIR NAMES deviceinfo.h PATH_SUFFIXES deviceinfo)
find_library(DEVICEINFO_LIBRARY NAMES deviceinfo)

if(DEVICEINFO_INCLUDE_DIR AND DEVICEINFO_LIBRARY)
    message(STATUS "libdeviceinfo found: ${DEVICEINFO_LIBRARY}")
    target_include_directories(${PROJECT_NAME} PRIVATE ${DEVICEINFO_INCLUDE_DIR})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${DEVICEINFO_LIBRARY})
    target_compile_definitions(${PROJECT_NAME} PRIVATE ENABLE_DEVICEINFO=1)
else()
    message(STATUS "libdeviceinfo not found, using DMI and device tree only")
endif()

if(CLICK_MODE)
    target_compile_definitions(${PROJECT_NAME} PRIVATE CLICK_MODE=1)

    if(NOT CLICK_FRAMEWORK)
        set(CLICK_FRAMEWORK "ubuntu-sdk-20.04")
    endif()

    if(NOT CLICK_ARCH)
        execute_process(
            COMMAND dpkg-architecture -qDEB_HOST_ARCH
            OUTPUT_VARIABLE CLICK_ARCH
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
    endif()

    set(DESKTOP_ICON "assets/logo.svg")

    configure_file(manifest.json.in ${CMAKE_CURRENT_BINARY_DIR}/manifest.json @ONLY)
    configure_file(info.desktop.in ${CMAKE_CURRENT_BINARY_DIR}/info.desktop @ONLY)

    install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION /)
    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/manifest.json
        ${CMAKE_CURRENT_BINARY_DIR}/info.desktop
        info.apparmor
        DESTINATION /
    )
    install(DIRECTORY assets DESTINATION /)
else()
    include(GNUInstallDirs)

    set(DESKTOP_ICON "${PROJECT_NAME}")

    configure_file(info.desktop.in ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.desktop @ONLY)

    install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
    )
    install(FILES assets/logo.svg
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps
        RENAME ${PROJECT_NAME}.svg
    )
endif()
