cmake_minimum_required(VERSION 3.10)
project(StudentsV1 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Speed tests only make sense with optimizations on
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

file(GLOB SOURCES "*.cpp")
add_executable(students ${SOURCES})
