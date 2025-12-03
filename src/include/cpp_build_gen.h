#ifndef CPP_BUILD_GEN_H
#define CPP_BUILD_GEN_H

// C++ Build Generator - 项目主头文件
// 一个智能的C++构建文件生成器，支持Makefile和CMakeLists.txt生成

#include <string>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

// 版本信息
#define CPP_BUILD_GEN_VERSION "1.0.0"
#define CPP_BUILD_GEN_AUTHOR "C++ Build Generator Team"

// 核心模块头文件
#include "file_scanner.h"
#include "project_config.h"
#include "builder.h"
#include "cli.h"

#endif // CPP_BUILD_GEN_H
