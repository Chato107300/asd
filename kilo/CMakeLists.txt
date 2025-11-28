cmake_minimum_required(VERSION 3.16)
project(NeuroSysSpoofer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/logindialog.cpp
    src/mainwindow.cpp
    src/database.cpp
    src/spoofer.cpp
)

set(HEADERS
    include/logindialog.h
    include/mainwindow.h
    include/database.h
    include/spoofer.h
)

qt_add_executable(NeuroSysSpoofer ${SOURCES} ${HEADERS})

target_link_libraries(NeuroSysSpoofer PRIVATE Qt6::Widgets Qt6::Sql sqlite3)

target_include_directories(NeuroSysSpoofer PRIVATE include)