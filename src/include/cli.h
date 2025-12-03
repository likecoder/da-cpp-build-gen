#ifndef CLI_H
#define CLI_H

#include <string>
#include <vector>
#include <filesystem>
#include "project_config.h"

namespace fs = std::filesystem;

// 命令行参数解析结果
struct CLIResult {
    enum class Command {
        GENERATE,    // 生成构建文件
        INIT,        // 初始化项目
        HELP,        // 显示帮助
        VERSION      // 显示版本
    };
    
    Command command = Command::HELP;
    std::string builder_type = "cmake";  // 默认使用CMake
    ProjectConfig config;
    fs::path project_directory = ".";
    bool verbose = false;
};

class CLI {
public:
    // 解析命令行参数
    static CLIResult parse(int argc, char* argv[]);
    
    // 显示帮助信息
    static void show_help();
    
    // 显示版本信息
    static void show_version();
    
    // 初始化项目脚手架
    static bool initialize_project(const fs::path& directory, const std::string& project_name);
    
private:
    // 创建标准目录结构
    static bool create_directory_structure(const fs::path& root);
    
    // 创建默认的源文件
    static bool create_default_source_file(const fs::path& src_dir, const std::string& project_name);
    
    // 创建默认的头文件
    static bool create_default_header_file(const fs::path& include_dir, const std::string& project_name);
    
    // 创建.gitignore文件
    static bool create_gitignore_file(const fs::path& root);
    
    // 创建README.md文件
    static bool create_readme_file(const fs::path& root, const std::string& project_name);
};

#endif // CLI_H
