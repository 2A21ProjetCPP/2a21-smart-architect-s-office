cmake_minimum_required(VERSION 3.16)

project(Gemployee VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets PrintSupport Sql 3DCore 3DRender 3DExtras Charts SerialPort TextToSpeech)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets SerialPort PrintSupport Sql 3DCore 3DRender 3DExtras Charts Network TextToSpeech)
find_package(CURL REQUIRED)

set(PROJECT_SOURCES
        main.cpp
        gemployee.cpp
        gemployee.h
        gemployee.ui
        chantier.h
        chantier.cpp
        icons.qrc
	ressources.cpp
	ressources.h
        clients.cpp
        clients.h
        smssender.h
        fournisseurs.cpp
        fournisseurs.h
        qrcode.h
        qrcode.cpp
        projet.h
        projet.cpp
)

file(GLOB SMTP_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/SmtpClient-for-Qt/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SmtpClient-for-Qt/src/*.h
)

list(APPEND PROJECT_SOURCES ${SMTP_SOURCES})
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Gemployee
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        employee.h employee.cpp
        connection.h connection.cpp
        resources.qrc
        arduino.h arduino.cpp

    )
else()
    if(ANDROID)
    add_library(Gemployee SHARED
        ${PROJECT_SOURCES}
    )
    else()
        add_executable(Gemployee
            ${PROJECT_SOURCES}
        )
    endif()
endif()
#include_directories("C:/opencv/build/include")
target_link_libraries(Gemployee PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Charts Qt${QT_VERSION_MAJOR}::Sql Qt${QT_VERSION_MAJOR}::SerialPort Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::3DCore Qt${QT_VERSION_MAJOR}::3DRender Qt${QT_VERSION_MAJOR}::3DExtras Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::TextToSpeech CURL::libcurl)
# optimized "C:/opencv/build/x64/vc16/lib/opencv_world4110.lib" debug     "C:/opencv/build/x64/vc16/lib/opencv_world4110d.lib" zidha target_link_libraries

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Gemployee)
endif()
set_target_properties(Gemployee PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Gemployee
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Gemployee)
endif()
