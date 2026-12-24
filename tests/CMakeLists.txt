cmake_minimum_required(VERSION 3.20)

project(PicoXACTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(testReportQueue
    unit/testReportQueue.cpp
)

target_include_directories(testReportQueue PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

add_test(NAME ReportQueue COMMAND testReportQueue)

add_executable(testControllerMapping
    unit/testControllerMapping.cpp
    ../src/controllerMapping.cpp
)

target_include_directories(testControllerMapping PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

add_test(NAME ControllerMapping COMMAND testControllerMapping)

add_executable(testHidUtils
    unit/testHidUtils.cpp
    ../src/detail/hidUtils.cpp
)

target_include_directories(testHidUtils PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

add_test(NAME HidUtils COMMAND testHidUtils)
