cmake_minimum_required(VERSION 3.20)
project(i2c)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(SOURCE_FILES main.cpp Device.cpp Device.h Slider.cpp Slider.h
        ComboBox.cpp
        ComboBox.h)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(${CMAKE_PROJECT_NAME} ${SOURCE_FILES})
target_link_libraries(${CMAKE_PROJECT_NAME} Qt5::Widgets)
