cmake_minimum_required(VERSION 3.28.3)

project(opencv_task2 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV 4 REQUIRED COMPONENTS
    core
    imgproc
    imgcodecs
)

add_executable(part1_sign_detection
    src/part1_sign_detection.cpp
)

target_link_libraries(part1_sign_detection PRIVATE
    opencv_core
    opencv_imgproc
    opencv_imgcodecs
)