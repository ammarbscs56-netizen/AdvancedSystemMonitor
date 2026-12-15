
cmake_minimum_required(VERSION 3.16)

project(AdvancedSystemMonitor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    Charts
)

add_executable(AdvancedSystemMonitor
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h

    ui/dashboard.cpp
    ui/dashboard.h

    ui/process_page.cpp
    ui/process_page.h

    monitors/cpu_monitor.cpp
    monitors/cpu_monitor.h

    monitors/memory_monitor.cpp
    monitors/memory_monitor.h

    monitors/process_monitor.cpp
    monitors/process_monitor.h

    managers/process_manager.cpp
    managers/process_manager.h
)


target_link_libraries(AdvancedSystemMonitor
    PRIVATE
    Qt6::Widgets
    Qt6::Charts
)
