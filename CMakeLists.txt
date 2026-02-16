cmake_minimum_required(VERSION 3.10)
project(LiveFaceAnonymizer)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(src)

file(GLOB SOURCES "src/*.cpp")

add_executable(LiveFaceAnonymizer ${SOURCES})
target_link_libraries(LiveFaceAnonymizer ${OpenCV_LIBS})

# Copy assets to build directory for easy access
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})




