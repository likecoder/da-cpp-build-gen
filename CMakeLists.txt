cmake_minimum_required(VERSION 3.16)
project(cpp-build-gen VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译器警告设置
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror)
endif()

# 可执行文件输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 源文件
set(SOURCE_FILES
    src/source/main.cpp
    src/source/file_scanner.cpp
    src/source/project_config.cpp
    src/source/builder.cpp
    src/source/cli.cpp
)

# 头文件目录
include_directories(src/include)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

# 链接filesystem库（针对C++17的兼容性）
if(MSVC)
    target_link_libraries(${PROJECT_NAME} stdc++fs)
else()
    target_link_libraries(${PROJECT_NAME} stdc++fs)
endif()

# 安装规则
install(TARGETS ${PROJECT_NAME} DESTINATION bin)

# 测试
enable_testing()
add_subdirectory(tests)
