cmake_minimum_required(VERSION 3.14)
project(LR3_Tests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Coverage flags
option(ENABLE_COVERAGE "Enable coverage reporting" ON)
if(ENABLE_COVERAGE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage -fprofile-arcs -ftest-coverage -O0 -g")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif()

# Google Test
find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

# Путь к исходникам (первое задание)
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../lr3_1")

# Исходники структур данных
set(STRUCT_SOURCES
    ${SRC_DIR}/DynamicArray.cpp
    ${SRC_DIR}/LinkedList.cpp
    ${SRC_DIR}/DoubleLinkedList.cpp
    ${SRC_DIR}/LifoStack.cpp
    ${SRC_DIR}/FifoQueue.cpp
    ${SRC_DIR}/BinaryTree.cpp
    ${SRC_DIR}/HashSet.cpp
    ${SRC_DIR}/ArrayLinkedList.cpp
    ${SRC_DIR}/LRUCache.cpp
    ${SRC_DIR}/TreeSet.cpp
)

include_directories(${SRC_DIR})

# Тестовый исполняемый файл
add_executable(lr3_tests
    test_dynamic_array.cpp
    test_linked_list.cpp
    test_double_linked_list.cpp
    test_lifo_stack.cpp
    test_fifo_queue.cpp
    test_binary_tree.cpp
    test_hash_set.cpp
    test_array_linked_list.cpp
    test_lru_cache.cpp
    test_tree_set.cpp
    benchmark_test.cpp
    ${STRUCT_SOURCES}
)

target_link_libraries(lr3_tests
    GTest::GTest
    GTest::Main
)

enable_testing()
add_test(NAME LR3Tests COMMAND lr3_tests)

# Цель для генерации HTML отчёта о покрытии
if(ENABLE_COVERAGE)
    find_program(LCOV lcov)
    find_program(GENHTML genhtml)

    if(LCOV AND GENHTML)
        add_custom_target(coverage
            COMMAND ${LCOV} --capture --directory . --output-file coverage.info
                    --ignore-errors mismatch,unused,empty,gcov --exclude "*gtest*" --exclude "*/usr/*"
            COMMAND ${GENHTML} coverage.info --output-directory coverage_report
            COMMAND ${CMAKE_COMMAND} -E echo "Coverage report: coverage_report/index.html"
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Generating HTML coverage report..."
        )
    else()
        message(WARNING "lcov/genhtml not found. Coverage report target not available.")
    endif()
endif()
