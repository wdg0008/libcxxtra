cmake_minimum_required(VERSION 3.15)

project(cxxtra CXX)

# cmake . [-DCXXTRA_BUILD_SHARED=OFF|ON]
option(CXXTRA_BUILD_SHARED "Build shared library" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR "${PROJECT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL "" FORCE)

file(GLOB SOURCES "${SRC_DIR}/*.cpp")

# Shared libraries require position-independent code.
if(CXXTRA_BUILD_SHARED)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
    set(SHARED_NAME "${PROJECT_NAME}_shared")
endif()

set(INTERFACE_NAME "${PROJECT_NAME}_config")
set(OBJ_NAME "${PROJECT_NAME}_obj")
set(STATIC_NAME "${PROJECT_NAME}_static")

add_library(${INTERFACE_NAME} INTERFACE)
# Compiler detection and specific flags
if (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
    target_compile_options(${INTERFACE_NAME} INTERFACE
        -Wall
        -Wextra
        -Wpedantic
    )
elseif (CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(${INTERFACE_NAME} INTERFACE
        /W4
        /permissive-
    )
endif()
target_include_directories(${INTERFACE_NAME} INTERFACE ${INCLUDE_DIR})

add_library(${OBJ_NAME} OBJECT ${SOURCES})
target_link_libraries(${OBJ_NAME} PUBLIC ${INTERFACE_NAME})

add_library(${STATIC_NAME} STATIC $<TARGET_OBJECTS:${OBJ_NAME}>)
target_include_directories(${STATIC_NAME} PUBLIC ${INCLUDE_DIR})

if(CXXTRA_BUILD_SHARED)
    add_library(${SHARED_NAME} SHARED $<TARGET_OBJECTS:${OBJ_NAME}>)
    target_include_directories(${SHARED_NAME} PUBLIC ${INCLUDE_DIR})
endif()

# Tests
add_executable(test_quaternion tests/quaternionTest.cpp)
target_link_libraries(test_quaternion PRIVATE ${INTERFACE_NAME})