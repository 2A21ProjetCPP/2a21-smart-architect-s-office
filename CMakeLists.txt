cmake_minimum_required(VERSION 3.16)

# Correct project declaration - version comes after project name
project(projet VERSION 0.1 LANGUAGES CXX)

# Enable Qt automatic processing
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt packages including NetworkAuth
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS
    Core Widgets Sql Charts Multimedia TextToSpeech Network SerialPort NetworkAuth
)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
    Core Widgets Sql Charts Multimedia TextToSpeech Network SerialPort NetworkAuth
)

# Find CURL library
find_library(CURL_LIBRARY_PATH libcurl
    PATHS "C:/Users/brahim/Desktop/curl-8.13.0_2-win64-mingw/lib"
    REQUIRED
)
include_directories("C:/Users/brahim/Desktop/curl-8.13.0_2-win64-mingw/include")

# Add SmtpClient subdirectory
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/SmtpClient-for-Qt/SmtpClient-for-Qt/src")

# Project sources
set(PROJECT_SOURCES
    main.cpp
    projet.cpp
    projet.h
    projet.ui
    gprojet.h
    gprojet.cpp
    connection.h
    connection.cpp
    resource.qrc
    arduino.h
    arduino.cpp
)

# Create executable
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(projet MANUAL_FINALIZATION ${PROJECT_SOURCES})
else()
    add_executable(projet ${PROJECT_SOURCES})
endif()

# Include directories
target_include_directories(projet PRIVATE
    "C:/Users/brahim/Desktop/curl-8.13.0_2-win64-mingw/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/SmtpClient-for-Qt/SmtpClient-for-Qt/src"
)

# Link libraries, including QtNetworkAuth
target_link_libraries(projet PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::Charts
    Qt${QT_VERSION_MAJOR}::Multimedia
    Qt${QT_VERSION_MAJOR}::TextToSpeech
    Qt${QT_VERSION_MAJOR}::Network
    Qt${QT_VERSION_MAJOR}::SerialPort
    Qt${QT_VERSION_MAJOR}::NetworkAuth
    ${CURL_LIBRARY_PATH}
    SmtpClient
)

# Platform-specific settings
if(APPLE)
    set_target_properties(projet PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER com.example.projet
    )
endif()

if(WIN32)
    set_target_properties(projet PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# Finalize for Qt6
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(projet)
endif()
