cmake_minimum_required(VERSION 3.21)
project(VillagePilotPro VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(PROJECT_SOURCES
    src/main.cpp
    src/Models.h
    src/PlannerEngine.h
    src/PlannerEngine.cpp
    src/MainWindow.h
    src/MainWindow.cpp
)

qt_add_executable(VillagePilotPro WIN32 ${PROJECT_SOURCES})

target_include_directories(VillagePilotPro PRIVATE src)
target_link_libraries(VillagePilotPro PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

if(MSVC)
    target_compile_options(VillagePilotPro PRIVATE /utf-8)
endif()