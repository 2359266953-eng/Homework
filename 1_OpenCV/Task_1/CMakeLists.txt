cmake_minimum_required(VERSION 3.28.3)

project(opencv_task1 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV 4 REQUIRED COMPONENTS core imgproc imgcodecs highgui)

add_executable(part1_coin_extraction
            src/part1_coin_extraction.cpp)
target_link_libraries(part1_coin_extraction
PRIVATE
    opencv_core
    opencv_imgproc
    opencv_imgcodecs)

add_executable(part2_contour_area
            src/part2_contour_area.cpp)
target_link_libraries(part2_contour_area
PRIVATE
    opencv_core
    opencv_imgproc
    opencv_imgcodecs
    opencv_highgui)