cmake_minimum_required(VERSION 3.10)
project(CppBuildGen LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

add_executable(cppbuildgen main.cpp)

# Link against filesystem library for C++17
if(MSVC)
    target_link_libraries(cppbuildgen PRIVATE stdc++fs)
else()
    target_link_libraries(cppbuildgen PRIVATE stdc++fs)
endif()
