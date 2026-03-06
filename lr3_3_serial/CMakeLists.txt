cmake_minimum_required(VERSION 3.14)
project(LR3_Serial CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Путь к исходникам первого задания
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../lr3_1")

set(STRUCT_SOURCES
    ${SRC_DIR}/DynamicArray.cpp
    ${SRC_DIR}/LinkedList.cpp
    ${SRC_DIR}/DoubleLinkedList.cpp
    ${SRC_DIR}/LifoStack.cpp
    ${SRC_DIR}/FifoQueue.cpp
    ${SRC_DIR}/BinaryTree.cpp
    ${SRC_DIR}/HashSet.cpp
)

include_directories(${SRC_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

add_executable(lr3_serial
    main_serial.cpp
    ${STRUCT_SOURCES}
)

target_compile_options(lr3_serial PRIVATE -Wall -Wextra -pedantic)
