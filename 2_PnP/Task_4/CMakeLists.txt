cmake_minimum_required(VERSION 3.28.3)

project(Task_4 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV 4 REQUIRED)
find_package(Eigen3 3.3 REQUIRED NO_MODULE)

add_library(armor_detector_impl SHARED
    src/armor_detector_impl.cpp
)

target_include_directories(armor_detector_impl PUBLIC
    include
)

target_link_libraries(armor_detector_impl PUBLIC
    opencv_core
    opencv_imgproc
)

add_executable(pnp_solver
    src/pnp_solver.cpp
)

target_link_libraries(pnp_solver PUBLIC
    armor_detector_impl
    opencv_imgproc
    opencv_imgcodecs
    opencv_videoio
    opencv_highgui
    opencv_calib3d
    Eigen3::Eigen

)