cmake_minimum_required(VERSION 3.10)

project(cpp-build-gen
    LANGUAGES CXX
    VERSION 1.0.0
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/Builder.cpp
    src/MakefileBuilder.cpp
    src/CMakeBuilder.cpp
    src/SourceScanner.cpp
    src/ProjectInitializer.cpp
    src/CommandLineParser.cpp
)

# Create executable
target_sources(cpp-build-gen PRIVATE ${SOURCES})

# Compiler warnings
if(MSVC)
    target_compile_options(cpp-build-gen PRIVATE /W4 /WX)
else()
    target_compile_options(cpp-build-gen PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

# Installation
install(TARGETS cpp-build-gen
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
