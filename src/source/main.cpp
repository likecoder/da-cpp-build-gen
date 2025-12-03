#include <iostream>
#include <stdexcept>
#include <memory>
#include "file_scanner.h"
#include "project_config.h"
#include "builder.h"
#include "cli.h"

int main(int argc, char* argv[]) {
    try {
        // 解析命令行参数
        CLIResult result = CLI::parse(argc, argv);
        
        switch (result.command) {
            case CLIResult::Command::HELP:
                CLI::show_help();
                return 0;
                
            case CLIResult::Command::VERSION:
                CLI::show_version();
                return 0;
                
            case CLIResult::Command::INIT: {
                bool success = CLI::initialize_project(result.project_directory, result.config.get_project_name());
                return success ? 0 : 1;
            }
                
            case CLIResult::Command::GENERATE:
                break;
        }
        
        // 切换到项目目录
        if (!result.project_directory.empty() && result.project_directory != ".") {
            if (!fs::exists(result.project_directory)) {
                std::cerr << "Error: Directory not found: " << result.project_directory << std::endl;
                return 1;
            }
            fs::current_path(result.project_directory);
        }
        
        // 扫描源文件和头文件
        FileScanner scanner;
        scanner.scan_directory(fs::current_path());
        
        if (result.verbose) {
            std::cout << "Scanned directory: " << fs::current_path() << std::endl;
            std::cout << "Found " << scanner.get_source_files().size() << " source files" << std::endl;
            std::cout << "Found " << scanner.get_header_files().size() << " header files" << std::endl;
            
            std::vector<fs::path> include_dirs = scanner.get_include_directories();
            std::cout << "Include directories (" << include_dirs.size() << "):" << std::endl;
            for (const auto& dir : include_dirs) {
                std::cout << "  - " << dir << std::endl;
            }
        }
        
        // 创建构建器
        BuilderFactory::BuilderType builder_type = BuilderFactory::parse_builder_type(result.builder_type);
        std::unique_ptr<Builder> builder = BuilderFactory::create_builder(builder_type, result.config, scanner);
        
        if (result.verbose) {
            std::cout << "Using " << builder->get_type() << " generator" << std::endl;
            std::cout << "Project name: " << result.config.get_project_name() << std::endl;
            std::cout << "Target type: " << result.config.get_target_type_string() << std::endl;
            std::cout << "C++ standard: " << result.config.get_cpp_standard_string() << std::endl;
            std::cout << "Build mode: " << result.config.get_build_mode_string() << std::endl;
        }
        
        // 生成构建文件
        bool success = builder->generate(fs::current_path());
        
        if (success) {
            std::cout << "Successfully generated " << builder->get_type() << " build files" << std::endl;
            std::cout << "Output directory: " << fs::current_path() << std::endl;
            return 0;
        } else {
            std::cerr << "Error: Failed to generate build files" << std::endl;
            return 1;
        }
        
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cerr << "Use --help for usage information" << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Error: Unknown error occurred" << std::endl;
        return 1;
    }
}
