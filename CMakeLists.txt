cmake_minimum_required(VERSION 3.16)
project(Gchantier VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_PREFIX_PATH "/home/khalil/Qt/6.7.3/gcc_64" ${CMAKE_PREFIX_PATH})

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql PrintSupport Charts 3DCore 3DRender 3DExtras SerialPort)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql PrintSupport Charts 3DCore 3DRender 3DExtras SerialPort)

set(PROJECT_SOURCES
    main.cpp
    gchantier.cpp
    gchantier.h
    gchantier.ui
    connexion.h
    connexion.cpp
    chantier.h
    chantier.cpp
    icons.qrc
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Gchantier MANUAL_FINALIZATION ${PROJECT_SOURCES}
        arduino.h arduino.cpp)
else()
    add_executable(Gchantier ${PROJECT_SOURCES})
endif()

target_link_libraries(Gchantier PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Sql Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::Charts Qt${QT_VERSION_MAJOR}::3DCore Qt${QT_VERSION_MAJOR}::3DRender Qt${QT_VERSION_MAJOR}::3DExtras Qt${QT_VERSION_MAJOR}::SerialPort)

set_target_properties(Gchantier PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

install(TARGETS Gchantier
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Gchantier)
endif()
