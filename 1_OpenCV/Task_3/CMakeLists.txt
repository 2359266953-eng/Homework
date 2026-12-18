cmake_minimum_required(VERSION 3.28.3)

project(Task_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV 4 REQUIRED)

add_library(armor_detector_impl SHARED
    src/armor_detector_impl.cpp
)

target_include_directories(armor_detector_impl PUBLIC
    include
)

target_link_libraries(armor_detector_impl PUBLIC
    opencv_core
    opencv_imgproc
    opencv_highgui
)

add_executable(armor_detector
    src/armor_detector.cpp
)

target_link_libraries(armor_detector PRIVATE
    armor_detector_impl
    opencv_imgcodecs
    opencv_videoio
    opencv_highgui
)