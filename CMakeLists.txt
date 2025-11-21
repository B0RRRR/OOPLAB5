cmake_minimum_required(VERSION 3.16)
project(RotationFigures LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SRC_FILES
    ${CMAKE_SOURCE_DIR}/src/main.cpp
    ${CMAKE_SOURCE_DIR}/src/memory_resource.cpp
)

add_executable(Labuse ${SRC_FILES})

file(GLOB TEST_SRC ${CMAKE_SOURCE_DIR}/tests/*.cpp)
list(REMOVE_ITEM TEST_SRC ${CMAKE_SOURCE_DIR}/tests/main.cpp)

list(APPEND TEST_SRC ${CMAKE_SOURCE_DIR}/src/memory_resource.cpp)

add_executable(UnitTests ${TEST_SRC})

find_package(GTest REQUIRED)
if(GTest_FOUND)
    target_include_directories(UnitTests PRIVATE ${GTEST_INCLUDE_DIRS})
    target_link_libraries(UnitTests PRIVATE ${GTEST_BOTH_LIBRARIES} pthread)
endif()

enable_testing()
include(GoogleTest)
gtest_discover_tests(UnitTests)
