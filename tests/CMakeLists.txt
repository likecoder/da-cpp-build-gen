cmake_minimum_required(VERSION 3.16)

# 测试项目名称
project(cpp-build-gen-tests LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 头文件目录
include_directories(
    ${CMAKE_SOURCE_DIR}/src/include
)

# 测试源文件
set(TEST_SOURCES
    test_file_scanner.cpp
    test_project_config.cpp
    test_builder.cpp
    test_cli.cpp
)

# 主项目源文件（用于测试）
set(MAIN_SOURCES
    ${CMAKE_SOURCE_DIR}/src/source/file_scanner.cpp
    ${CMAKE_SOURCE_DIR}/src/source/project_config.cpp
    ${CMAKE_SOURCE_DIR}/src/source/builder.cpp
    ${CMAKE_SOURCE_DIR}/src/source/cli.cpp
)

# 创建测试可执行文件
foreach(TEST_SOURCE ${TEST_SOURCES})
    get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
    add_executable(${TEST_NAME} ${TEST_SOURCE} ${MAIN_SOURCES})
    target_link_libraries(${TEST_NAME} stdc++fs)
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach()
