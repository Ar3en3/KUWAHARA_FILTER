cmake_minimum_required(VERSION 3.10)
project(kuwahara)

find_package(OpenCV REQUIRED)

add_executable(kuwahara kuwahara.cpp)
target_link_libraries(kuwahara ${OpenCV_LIBS})