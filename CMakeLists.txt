cmake_minimum_required(VERSION 3.16)
project(CourseProject76 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Если CLion не находит Qt, укажите путь к своему комплекту, например:
# set(CMAKE_PREFIX_PATH "C:/Qt/6.8.0/mingw_64")

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(CourseProject76
        main.cpp
        mainwindow.h
        mainwindow.cpp
        src/date.h
        src/date.cpp
        src/employee.h
        src/employee.cpp)

target_link_libraries(CourseProject76 PRIVATE Qt6::Widgets)

if(WIN32)
    set_target_properties(CourseProject76 PROPERTIES WIN32_EXECUTABLE ON)
elseif(APPLE)
    set_target_properties(CourseProject76 PROPERTIES MACOSX_BUNDLE ON)
endif()
