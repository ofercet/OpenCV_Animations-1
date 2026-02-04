cmake_minimum_required(VERSION 3.10)
project(OpenCV_Anim)

set(CMAKE_CXX_STANDARD 17)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Source files
file(GLOB_RECURSE SRC_FILES
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/anim/*.cpp"
)

add_executable(OpenCV_Anim ${SRC_FILES})

target_include_directories(OpenCV_Anim PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/anim
)

target_link_libraries(OpenCV_Anim PRIVATE ${OpenCV_LIBS})
