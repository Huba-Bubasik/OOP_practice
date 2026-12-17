cmake_minimum_required(VERSION 3.16)

project(MDI VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

set(PROJECT_SOURCES
    main.cpp
    appexceptions.h
    logger.h
    logger.cpp
    person.h
    person.cpp
    patient.h
    patient.cpp
    doctor.h
    doctor.cpp
    sqlitedbmanager.h
    sqlitedbmanager.cpp
    mainwindow.h
    mainwindow.cpp
    mainwindow.ui
    patientdialog.h
    patientdialog.cpp
    patientdialog.ui
    doctordialog.h
    doctordialog.cpp
    doctordialog.ui
    patientlistdialog.h
    patientlistdialog.cpp
    patientlistdialog.ui
    doctorlistdialog.h
    doctorlistdialog.cpp
    doctorlistdialog.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(MDI
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(MDI
        ${PROJECT_SOURCES}
    )
endif()

target_link_libraries(MDI PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

set_target_properties(MDI PROPERTIES
    WIN32_EXECUTABLE TRUE
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(MDI)
endif()
